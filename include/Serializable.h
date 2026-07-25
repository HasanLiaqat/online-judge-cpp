// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Serializable.h
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Abstract base class for all objects that can be
// saved and loaded from VFS storage.
//
// Yeh inheritance aur polymorphism ka demonstration hai.
// Every class that stores data in VFS inherits from this.
// Pure virtual functions force every subclass to implement
// their own serialize and deserialize logic.
//
// Classes that inherit from this:
// - User
// - Problem
// - Submission
// - Contest
// - Leaderboard
//
// RELATIONS:
// - Inherited by: User, Problem, Submission, Contest, Leaderboard
// - No dependencies — base of the hierarchy
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef SERIALIZABLE_H
#define SERIALIZABLE_H

#include "string.h"

class Serializable
{
public:

    // *****************
    // Virtual destructor — zaroori hai inheritance mein
    // warna derived class destructor call nahi hoga
    // *****************
    virtual ~Serializable() {}

    // *****************
    // Pure virtual — har subclass apna khud ka
    // serialize aur deserialize implement karega
    // *****************
    virtual String serialize() const = 0;
    virtual void   deserialize(const String& data) = 0;

    // *****************
    // Concrete helper — saves serialized data to a string
    // and returns it. Subclasses can override if needed.
    // *****************
    virtual String toString() const
    {
        return serialize();
    }
};

#endif