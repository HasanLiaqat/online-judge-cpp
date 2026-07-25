// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Judge.h

// THE MYTH, THE LEGEND, THE HEART OF THE SYSTEM.

// This is the most important file in the whole project.
// Jab koi user code submit karta hai, Judge us code ko
// compile karta hai, run karta hai, aur verdict deta hai.
//
// Step by step kaam:
// 1. Submitted code ko temp folder mein likhta hai
// 2. g++ se compile karta hai
// 3. Har test case ke against run karta hai
// 4. Output compare karta hai expected se
// 5. Verdict decide karta hai
// 6. Submission object banata hai aur VFS mein save karta hai
// 7. Temp files delete karta hai
// 8. Verdict string return karta hai Server ko
//
// This is the heart of the online judge system.
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef JUDGE_H
#define JUDGE_H

#include "string.h"
#include "VFS.h"
#include "Submission.h"

class Judge
{
    private:

        VFS* vfs;
        String tempPath;
        int defaultTimeLimit;

        // *****************
        // internal helper(maid)
        // *****************

        // Writes code to temp/solution.cpp on real disk *writing ._.*
        bool writeCodeToDisk(const String& code) const;

        // Compiles temp/solution.cpp using g++
        // Returns true if compilation succeeded *compilation '_'*
        bool compile() const;

        // Runs solution against one test case * testing the case ;)*
        // Writes input, runs program, reads output
        String runTestCase(const String& input) const;

        // Compares actual output with expected output
        // Trims whitespace before comparing
        bool compareOutput(const String& actual,const String& expected) const;
                        

        // Generates a unique submission id
        // based on username problemId and time
        String generateId(const String& username,const String& problemId) const;
                        

        // Gets current timestamp as string
        String getCurrentTime() const;

        // Saves submission object to VFS
        void saveSubmission(const Submission& sub) const;

        // Deletes all temp files after judging *deletion*
        void cleanTemp() const;

        // Reads problem test cases from VFS
        // Returns test case count and fills input/output arrays
        int loadTestCases(const String& problemId,String*& inputs,String*& expectedOutputs) const;
                        
                        

    public:

        // *****************
        // constructor and destructor of thye judge file
        // *****************

        Judge(VFS* vfsPtr);
        ~Judge();

        // *****************
        // Main judge function
        // Server calls this when user submits code
        // Returns verdict string
        // *****************

        String judge(const String&  username,  const  String& problemId, const String& code);
};

#endif