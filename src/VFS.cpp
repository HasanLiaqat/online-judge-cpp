// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: VFS.cpp
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// This is the implementation of our Virtual File System.
//
// We are using a hybrid approach here — there is an
// in memory tree of VFSNodes for fast lookups, and
// the actual data is also written to real disk so it
// persists between program runs.
//
// Jab program start hota hai, VFS apne aap vfs_storage
// folder se sab kuch load kar leta hai memory mein.
// Jab koi file likhi jati hai, dono jagah update hoti hai
// — (memory tree mein bhi aur disk par bhi.))))))
//
//      This way data never gets lost even if program closes.
 //the tree concept is used as required in the folder, help is taken from AI for this specific part cuz i have to be honest at first i didnt know how to implement all of this and my group membrs also had some problems so i was alone
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#include "VFS.h"
#include <iostream>
#include <fstream>
#include <sys/stat.h> // this give us the mkdir function to create folders on disk
#include <dirent.h> // this gives us the ability to read folder contents from disk

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// PRIVATE HELPERS
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

VFSNode* VFS::traversePath(const String& path) const
{
    if(path == "/" || path == "")
    {
        return root;
    }

    // Split path by '/' to get each part
    int partCount = 0;
    String* parts = path.split('/', partCount);

    VFSNode* current = root;

    for(int i=0; i<partCount; i++)
    {
        // Skip empty parts (from leading slash)
        if(parts[i].isEmpty())
        {
            continue;
        }

        VFSNode* next = current->findChild(parts[i]);

        if(next == nullptr)
        {
            delete[] parts;
            return nullptr;
        }

        current = next;
    }

    delete[] parts;
    return current;
}

VFSNode* VFS::getParentNode(const String& path) const
{
    // find the positions of the slash in the path 
    int lastSlash = -1;

    for(  int i = path.length() - 1;i >= 0; i--)
    {
        if(path[i] == '/')
        {
            lastSlash = i;
                    break;
        }
    }

    if(lastSlash <= 0)
    {
        return root;
    }

    String parentPath = path.substring(0, lastSlash);
    return traversePath(parentPath);
}

String VFS::getNameFromPath(const String& path) const
{
    int lastSlash = -1;

    for(int i = path.length() - 1; i >= 0; i--)
    {
        if(path[i] == '/')
        {
            lastSlash = i;
                    break;
        }
    }

    if(lastSlash == -1)
    {
        return path;
    }

    return path.substring(lastSlash + 1, path.length() - lastSlash - 1);
}

void VFS::createDiskFolder(const String& path) const
{
    mkdir(path.toCStr(), 0777);
}

void VFS::writeToDisk(const String& path, const String& content) const
{
    std::ofstream file(path.toCStr());

    if(file.is_open())
    {
        file << content.toCStr();
        file.close();
    }
}

String VFS::readFromDisk(const String& path) const
{
    std::ifstream file(path.toCStr());

    if(!file.is_open())
    {
        return String("");
    }

    String result;
    char buffer[4096];

    while(file.getline(buffer, 4096))
    {
        result.append(buffer);
        result.append('\n');
    }

    file.close();

    return result.trim();
}

void VFS::deleteFromDisk(const String& path) const
{
    remove(path.toCStr());
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// CONSTRUCTOR
// Sets up root node and creates default folders
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

VFS::VFS()
{
    storagePath = String("vfs_storage");

    // Create root node in memory
    root = new VFSNode(String("root"), true);

    // Create vfs_storage folder on real disk if not there
    createDiskFolder(storagePath);

    // Create the 5 default folders both in memory and disk
    String defaultFolders[5];
    defaultFolders[0] = String("users");
    defaultFolders[1] = String("problems");
    defaultFolders[2] = String("submissions");
    defaultFolders[3] = String("contests");
    defaultFolders[4] = String("temp");

    for(int i=0; i<5; i++)
    {
        // Add to memory tree
        VFSNode* folderNode = new VFSNode(defaultFolders[i], true);
        root->addChild(folderNode);

        // Create on real disk
        String diskPath = storagePath + String("/") + defaultFolders[i];
        createDiskFolder(diskPath);
    }

    // Load existing files from disk into memory tree
    for(int i = 0; i < 5; i++)
    {
        String vfsFolder  = String("/") + defaultFolders[i];
        String diskFolder = storagePath + String("/") + defaultFolders[i];

        DIR* dir = opendir(diskFolder.toCStr());

        if(dir == nullptr)
        {
            continue;
        }

        struct dirent* entry;

        while((entry = readdir(dir)) != nullptr)
        {
            String entryName(entry->d_name);

            // Skip . and .. entries
            if(entryName == "." || entryName == "..")
            {
                continue;
            }

            // Load file content from disk
            String diskFilePath = diskFolder + String("/") + entryName;
            String fileContent  = readFromDisk(diskFilePath);

            // Add to memory tree
            VFSNode* parentNode = traversePath(vfsFolder);

            if(parentNode != nullptr)
            {
                VFSNode* fileNode = new VFSNode(entryName, false);
                fileNode->setContent(fileContent);
                parentNode->addChild(fileNode);
            }
        }

        closedir(dir);
    }
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// DESTRUCTOR
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

VFS::~VFS()
{
    delete root;
    root = nullptr;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// PUBLIC FUNCTIONS
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

bool VFS::createDir(const String& path)
{
    if(exists(path))
    {
        return false;
    }

    VFSNode* parentNode = getParentNode(path);

    if(parentNode == nullptr)
    {
        return false;
    }

    String dirName = getNameFromPath(path);

    // Add to memory tree
    VFSNode* newDir = new VFSNode(dirName, true);
    parentNode->addChild(newDir);

    // Create on real disk
    String diskPath = toRealPath(path);
    createDiskFolder(diskPath);

    return true;
}

bool VFS::createFile(const String& path, const String& content)
{
    if(exists(path))
    {
        return writeFile(path, content);
    }

    VFSNode* parentNode = getParentNode(path);

    if(parentNode == nullptr)
    {
        return false;
    }

    String fileName = getNameFromPath(path);

    // Add to memory tree
    VFSNode* newFile = new VFSNode(fileName, false);
    newFile->setContent(content);
    parentNode->addChild(newFile);

    // Write to real disk
    String diskPath = toRealPath(path);
    writeToDisk(diskPath, content);

    return true;
}

String VFS::readFile(const String& path) const
{
    VFSNode* node = traversePath(path);

    if(node == nullptr || node->isDirectory())
    {
        return String("");
    }

    return node->getContent();
}

bool VFS::writeFile(const String& path, const String& content)
{
    VFSNode* node = traversePath(path);

    if(node == nullptr || node->isDirectory())
    {
        return false;
    }

    // Update memory tree
    node->setContent(content);

    // Update real disk
    String diskPath = toRealPath(path);
    writeToDisk(diskPath, content);

    return true;
}

bool VFS::deleteFile(const String& path)
{
    VFSNode* node = traversePath(path);

    if(node == nullptr)
    {
        return false;
    }

    VFSNode* parentNode = getParentNode(path);

    if(parentNode == nullptr)
    {
        return false;
    }

    String fileName = getNameFromPath(path);

    // Remove from memory tree
    parentNode->removeChild(fileName);

    // Delete from real disk
    String diskPath = toRealPath(path);
    deleteFromDisk(diskPath);

    return true;
}

bool VFS::exists(const String& path) const
{
    VFSNode* node = traversePath(path);
    return node != nullptr;
}

String* VFS::listDir(const String& path, int& count) const
{
    VFSNode* node = traversePath(path);

    if(node == nullptr || !node->isDirectory())
    {
        count = 0;
        return nullptr;
    }

    count = node->getChildCount();

    if(count == 0)
    {
        return nullptr;
    }

    String* names = new String[count];

    for(int i=0; i<count; i++)
    {
        names[i] = node->getChild(i)->getName();
    }

    return names;
}

String VFS::toRealPath(const String& vfsPath) const
{
    return storagePath + vfsPath;
}