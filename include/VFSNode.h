// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: VFSNode.h
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// This is a single node in our fake file system tree.
// Think of it like one file or folder on your computer.
// Every file and folder in our VFS is made of these nodes.
//
// Each node knows its own name, whether its a file or
// folder, its content if its a file, who its parent is
// and who its children are.
//
// VFS class manages all these nodes — bahar se koi
// directly VFSNode use nahi karta, sirf VFS karta hai.
//
// Tree structure looks like this in memory:
// root (dir)
//   users (dir)
//     ahmed.txt (file) -> "ahmed|pass|email|Admin"
//   problems (dir)
//     001.txt (file) -> "001|Sum of Numbers|Easy"
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>




#ifndef VFSNODE_H
#define VFSNODE_H

#include "string.h"

class VFSNode
{
private:

    String name;
    String content;
    bool isDir;
    VFSNode* parent;
    VFSNode** children;
    int childCount;
    int childCap;

    // *****************************************************
    // Internal helper to grow children array when full
    // *****************************************************
    void resizeChildren();

public:

    // *****************************************************
    // Constructor for making a file or directory node
    // *****************************************************
    VFSNode(const String& nodeName, bool isDirectory);

    // *****************************************************
    // Destructor — deletes all children recursively
    // recursion is used in deleteNode() function in VFS.cpp, but we also need to make sure that if a node is deleted directly, its children are also deleted to avoid memory leaks.
    // *****************************************************
    ~VFSNode();

    // *****************************************************
    // Children management
    // children are stored in a dynamic array (children, childCount, childCap)
    void addChild(VFSNode* node);
    void removeChild(const String& childName);
    VFSNode* findChild(const String& childName) const;

    // *****************************************************
    // Getters and Setters
    // *****************************************************
    String getName() const;
    String getContent() const;
    void setContent(const String& newContent);
    bool isDirectory() const;
    VFSNode* getParent() const;
    void setParent(VFSNode* parentNode);
    int getChildCount() const;
    VFSNode* getChild(int index) const;
};

#endif