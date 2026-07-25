// PURPOSE:
// Problem objects represent individual coding challenges.
// This file handles problem creation, test case management,
// and saving/loading problems through VFS.
//
// BASIC IDEA:
// Each problem is stored as a separate file in VFS.
// The first line stores basic metadata.
// DESC: line stores the full problem statement.
// TC: lines store test cases, one per line.
//
// DESC: and TC: prefixes help deserialize() identify
// what kind of data each line contains
//
// MEMORY:
// DynamicArray and String manage their own memory.
// split() allocates heap memory, so delete[] is always used.
//
// Har problem VFS mein alag file ki form mein store hui hai
// aur judge evaluation ke time getTestCase() use karega

#include "Problem.h"

Problem::Problem()
    {
        problemId = String("");
        title = String("");
        description = String("");
        difficulty = String("Easy scene");
        timeLimit = 1;
        memoryLimit = 256;
        createdBy = String("");
    }

Problem::Problem(const String& id, const String& ttl, const String& desc, const String& diff, int timeLim, int memLim, const String& creator)
    {
        problemId = id;
        title = ttl;
        description = desc;
        difficulty = diff;
        timeLimit = timeLim;
        memoryLimit = memLim;
        createdBy = creator;
    }

Problem::Problem(const Problem& other)
    {
        problemId = other.problemId;
        title = other.title;
        description = other.description;
        difficulty = other.difficulty;
        timeLimit = other.timeLimit;
        memoryLimit = other.memoryLimit;
        createdBy = other.createdBy;
        testCases = other.testCases;
    }

Problem& Problem::operator=(const Problem& other)
    {
        if(this == &other)
        {
            return *this;
        }

        problemId = other.problemId;
        title = other.title;
        description = other.description;
        difficulty = other.difficulty;
        timeLimit = other.timeLimit;
        memoryLimit = other.memoryLimit;
        createdBy = other.createdBy;
        testCases = other.testCases;

        return *this;
    }

Problem::~Problem()
    {
        // String and DynamicArray objects clean themselves up so grown up 
    }

const String& Problem::getProblemId()const
    {
        return problemId;
    }

const String& Problem::getTitle()const
    {
        return title;
    }

const String& Problem::getDescription() const
    {
        return description;
    }

const String& Problem::getDifficulty() const
    {
        return difficulty;
    }

int Problem::getTimeLimit() const
    {
        return timeLimit;
    }

int Problem::getMemoryLimit() const
    {
        return memoryLimit;
    }

const String& Problem::getCreatedBy() const
    {
        return createdBy;
    }

int Problem::getTestCaseCount() const
    {
        return testCases.getSize();
    }

void Problem::setProblemId(const String& id)
    {
        problemId = id;
    }

void Problem::setTitle(const String& ttl)
    {
        title = ttl;
    }

void Problem::setDescription(const String& desc)
    {
        description = desc;
    }

void Problem::setDifficulty(const String& diff)
    {
        difficulty = diff;
    }

void Problem::setTimeLimit(int timeLim)
    {
        timeLimit = timeLim;
    }

void Problem::setMemoryLimit(int memLim)
    {
        memoryLimit = memLim;
    }

void Problem::setCreatedBy(const String& creator)
    {
        createdBy = creator;
    }

void Problem::addTestCase(const String& inp, const String& output)
    {
        TestCase tc(inp, output);
        testCases.add(tc);
    }

const TestCase& Problem::getTestCase(int index) const
    {
        return testCases.get(index);
    }

String Problem::serialize() const
    {
        String result;

        result = problemId+ String("|") + title + String("|") + difficulty + String("|") + String::fromInt(timeLimit) + String("|") + String::fromInt(memoryLimit) + String("|") + createdBy + String("\n");

        result = result + String("DESC:") + description + String("\n");

        for(int i=0; i<testCases.getSize(); i++)
        {
            result = result + String("TC:") + testCases.get(i).serialize() + String("\n");
        }

        return result;
    }

void Problem::deserialize(const String& data)
    {
        int lineCount = 0;
        String* lines = data.split('\n', lineCount);

        for(int i=0; i<lineCount; i++)
        {
            String line = lines[i].trim();

            if(line.isEmpty())
            {
                continue;
            }

            if(i==0)
            {
                int fieldCount = 0;
                String* fields = line.split('|', fieldCount);

                if(fieldCount >= 1) 
                {
                    problemId = fields[0];
                }

                if(fieldCount >= 2) 
                {
                    title = fields[1];
                }

                if(fieldCount >= 3) 
                {
                    difficulty = fields[2];
                }

                if(fieldCount >= 4) 
                {
                    timeLimit = fields[3].toInt();
                }

                if(fieldCount >= 5)
                { 
                    memoryLimit = fields[4].toInt();
                }

                if(fieldCount >= 6) 
                {
                    createdBy = fields[5];
                }

                delete[] fields;
            }

            else if(line.startsWith("DESC:"))
            {
                description = line.substring(5, line.length() - 5);
            }

            else if(line.startsWith("TC:"))
            {
                String tcData = line.substring(3, line.length() - 3);
                TestCase tc;
                tc.deserialize(tcData);
                testCases.add(tc);
            }
        }

        delete[] lines;
    }

    