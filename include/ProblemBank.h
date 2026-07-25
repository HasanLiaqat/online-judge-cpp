
// FILE: ProblemBank.h


// This file seeds all 30 problems into VFS at startup.
// Ek baar chalta hai aur sab problems load ho jaate hain.
// After this Judge and Server read problems from VFS.
//
// RELATIONS:
//  Needs: string.h, VFS.h, Problem.h, TestCase.h
//  Used by: main.cpp only, runs once at startup
//  Writes to: VFS /problems/ folder
// Judge.cpp reads what this file writes
//  Hassan's Problem.deserialize() reads our format
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef PROBLEMBANK_H
#define PROBLEMBANK_H

#include "string.h"
#include "VFS.h"
#include "Problem.h"

class ProblemBank
    {
    private:

        VFS* vfs;

        // *****************
        // Internal helper  builds one problem and saves to VFS
        // using Hassan's Problem serialize format
        // *****************
        void createProblem(const String& id,const String& title, const String& description,const String& difficulty,int timeLimit,int memLimit,const String& creator,String* inputs,String* outputs,int  tcCount) const;

    public:

        ProblemBank(VFS* vfsPtr);
        ~ProblemBank();

        // *****************
        // Call this once in main.cpp before server starts
        // *****************
        void initialize() const;
};

#endif