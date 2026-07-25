// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: VFS.h
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// This is our Virtual File System — the storage backbone
// of the entire project. Every single piece of data in
// this project gets saved and loaded through this class.
//
// Instead of a real database, hum apna khud ka file
// system bana rahe hain. Real disk par ek folder hoga
// jiska naam vfs_storage hoga aur usme sab kuch store
// hoga just like a real file system.
//
// Anyone who wants to save or load data calls VFS.
// Auth saves users here. Judge saves submissions here.
// ProblemBank saves problems here. Everyone uses VFS.
//
// Paths work just like real file paths:
// "/users/ahmed.txt"
// "/problems/001.txt"
// "/submissions/ahmed_001.txt"
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#ifndef VFS_H
#define VFS_H

#include "string.h"
#include "VFSNode.h"

class VFS
{
private:

    VFSNode* root;
    String   storagePath;

    // *****************************************************
    // Internal helper  walks the tree and finds a node
    // at the given path. Returns nullptr if not found.
    // *****************************************************
    VFSNode* traversePath(const String& path) const;

    // *****************************************************
    // Internal helper — splits path and returns the parent
    // node where a new file or folder should be created
    // *****************************************************
    VFSNode* getParentNode(const String& path) const;

    // *****************************************************
    // Internal helper — extracts just the file or folder
    // name from a full path
    // like "/users/ahmed.txt" gives back "ahmed.txt"
    // *****************************************************
    String getNameFromPath(const String& path) const;

    // *****************************************************
    // Internal  creates actual folder on real disk
    // *****************************************************
    void createDiskFolder(const String& path) const;

    // *****************************************************
    // Internal writes content to real disk file
    // *****************************************************
    void writeToDisk(const String& path, const String& content) const;

    // *****************************************************
    // Internal reads content from real disk file
    // *****************************************************
    String readFromDisk(const String& path) const;

    // *****************************************************
    // Internal deletes a real disk file
    // *****************************************************
    void deleteFromDisk(const String& path) const;

public:

    // *****************************************************
    // Constructor sets up root node and default folders
    // *****************************************************
    VFS();

    // *****************************************************
    // Destructor cleans up the entire node tree
    // *****************************************************
    ~VFS();

    // *****************************************************
    // Create a new directory at the given path
    // *****************************************************
    bool createDir(const String& path);

    // *****************************************************
    // Create a new file with content at the given path
    // *****************************************************
    bool createFile(const String& path, const String& content);

    // *****************************************************
    // Read content of a file at the given path
    // *****************************************************
    String readFile(const String& path) const;

    // *****************************************************
    // Update content of an existing file
    // *****************************************************
    bool writeFile(const String& path, const String& content);

    // *****************************************************
    // Delete a file at the given path
    // *****************************************************
    bool deleteFile(const String& path);

    // *****************************************************
    // Check if a file or folder exists at the given path
    // *****************************************************
    bool exists(const String& path) const;

    // *****************************************************
    // Get all filenames inside a directory
    // count is set to number of files found
    // *****************************************************
    String* listDir(const String& path, int& count) const;

    // *****************************************************
    // Converts VFS path to real disk path
    // like "/users/ahmed.txt" becomes
    // "vfs_storage/users/ahmed.txt"
    // *****************************************************
    String toRealPath(const String& vfsPath) const;
};

#endif