// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: VFSObject.h
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Second level of the inheritance hierarchy.
// Inherits from Serializable and adds VFS path
// awareness — every object that lives in VFS
// knows its own storage path.
//
// This demonstrates multi-level inheritance:
// Serializable -> VFSObject -> User/Contest/Submission
//
// RELATIONS:
// - Inherits from: Serializable
// - Inherited by: User, Submission, Contest
// - Needs: string.h, Serializable.h
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef VFSOBJECT_H
#define VFSOBJECT_H

#include "Serializable.h"
#include "string.h"

class VFSObject : public Serializable
{
protected:

    String vfsPath;

public:

    VFSObject()
    {
        vfsPath = String("");
    }

    virtual ~VFSObject() {}

    // *****************
    // Set and get the VFS storage path for this object
    // e.g. "/users/ahmed.txt" or "/submissions/ahmed_001.txt"
    // *****************
    void setVFSPath(const String& path)
    {
        vfsPath = path;
    }

    String getVFSPath() const
    {
        return vfsPath;
    }

    // *****************
    // getTypeName — polymorphism demonstration
    // Each subclass returns its own type name
    // *****************
    virtual String getTypeName() const = 0;
};

#endif