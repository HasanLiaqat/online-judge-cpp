// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: VFSNode.cpp
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// Actual implementation of VFSNode class.
//
// Most important thing here is memory managment.
// When a node is deleted, it deletes all its children
// too automatically. This way when VFS deletes root,
// the entire tree gets cleaned up properly.
//
// children is a dynamic array of pointers  jab bhar
// jaye to resize ho jata hai automatically.
//
// One thing to remeber  only VFS.cpp should be
// creating and deleting these nodes directly.
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#include "VFSNode.h"

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// private helper4
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

void VFSNode::resizeChildren()
{
    int newCap = childCap * 2;
    VFSNode** newArr = new VFSNode*[newCap];

    for(int i=0; i<childCount; i++)
    {
        newArr[i] = children[i];
    }

    delete[] children;
    children = newArr;
    childCap = newCap;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// constructor
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

VFSNode::VFSNode(const String& nodeName, bool isDirectory)
{
    name = nodeName;
    isDir = isDirectory;
    parent = nullptr;
    childCount = 0;
    childCap = 4;
    children = new VFSNode*[childCap];
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// destructor
// Recursively deletes all children so no memory leaks
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

VFSNode::~VFSNode()
{
    for(int i=0; i < childCount; i++)
    {
        delete children[i];
        children[i] = nullptr;
    }

    delete[] children;
    children= nullptr;
    childCount = 0;
    childCap = 0;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// children management
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

void VFSNode::addChild(VFSNode* node)
{
    if(childCount == childCap)
    {
        resizeChildren();
    }

    node->setParent(this);
    children[childCount] = node;
    childCount++;
}

void VFSNode::removeChild(const String& childName)
{
    int foundIndex = -1;

    for(int i=0; i<childCount; i++)
    {
        if(children[i]->getName() == childName)
        {
            foundIndex = i;
            break;
        }
    }

    if(foundIndex == -1)
    {
        return;
    }

    delete children[foundIndex];
    children[foundIndex] = nullptr;

    for(int i=foundIndex; i<childCount - 1; i++)
    {
        children[i]= children[i + 1];
    }

    childCount--;
}

VFSNode* VFSNode::findChild(const String& childName) const
{
    for(int i=0; i<childCount; i++)
    {
        if(children[i]->getName() == childName)
        {
            return children[i];
        }
    }

    return nullptr;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// getter and setters
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

String VFSNode::getName() const
{
    return name;
}

String VFSNode::getContent() const
{
    return content;
}

void VFSNode::setContent(const String& newContent)
{
    content = newContent;
}

bool VFSNode::isDirectory() const
{
    return isDir;
}

VFSNode* VFSNode::getParent() const
{
    return parent;
}

void VFSNode::setParent(VFSNode* parentNode)
{
    parent = parentNode;
}

int VFSNode::getChildCount() const
{
    return childCount;
}

VFSNode* VFSNode::getChild(int index) const
{
    if( (index < 0) || (index >= childCount) )
    {
        return nullptr;
    }

    return children[index];
}
