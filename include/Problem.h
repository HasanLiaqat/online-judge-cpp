// Holds everything about one coding challenge in the
// problem bank of the Online Judge platform
//
// problemId = unique id like "P001" or "P042"
// title = short display name of the problem
// description = full problem statement
// difficulty = "Easy" "Medium" or "Hard"
// timeLimit = seconds allowed for evaluation
// memoryLimit = megabytes allowed
// testCases = all input/output pairs for this problem
// createdBy = admin username who added this problem
//
// Problems are read only from user perspective
// They are seeded into VFS at startup and loaded
// into memory for browsing and contest assignment
//
// Har problem ek file hoti me hai /problems/id.txt me
// jisme serialize() ka output stored hota hai
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#ifndef PROBLEM_H
#define PROBLEM_H

#include "string.h"
#include "DynamicArray.h"
#include "TestCase.h"

class Problem
{
    private:

        String problemId;
        String title;
        String description;
        String difficulty;
        int timeLimit;
        int memoryLimit;
        DynamicArray<TestCase> testCases; // template concept used to create dynamic array of TestCase objects
        String createdBy;

    public:

        Problem();
        Problem(const String& id, const String& ttl, const String& desc, const String& diff, int timeLim, int memLim, const String& creator);
        Problem(const Problem& other);
        Problem& operator=(const Problem& other);
        ~Problem();

        const  String& getProblemId()const;
        const String& getTitle() const;
        const  String& getDescription() const;
        const String& getDifficulty()const;
        int getTimeLimit()const;
        int getMemoryLimit() const;
        const String& getCreatedBy()const;
        int getTestCaseCount() const;

        void setProblemId(const String& id);
        void setTitle(const String& ttl);
        void setDescription(const String& desc);
        void setDifficulty(const String& diff);
        void setTimeLimit(int timeLim);
        void setMemoryLimit(int memLim);
        void setCreatedBy(const String& creator);

        void addTestCase(const String& inp, const String& output);

        const TestCase& getTestCase(int index) const;

        String serialize() const;

        void deserialize(const String& data);
};

#endif