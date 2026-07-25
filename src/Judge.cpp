// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Judge.cpp
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Implementation of Judge class.
//
// Real disk use hoti hai sirf temp files ke liye —
// kyunke g++ compiler ko real files chahiye hoti hain.
// Baaki sab VFS se jaata hai.
//
// Temp folder mein yeh files banti hain:
// temp/solution.cpp  -> submitted code
// temp/solution      -> compiled binary
// temp/input.txt     -> test case input
// temp/output.txt    -> program output
// temp/error.txt     -> compilation errors
//
// Sab kuch judge() ke baad delete ho jaata hai.
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "Judge.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib> // purpose is to use system() for running compilation and execution commands
#include <sys/stat.h> // purpose is to use mkdir for creating temp folder on disk

using namespace std;

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// constructor and destructor
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

Judge::Judge(VFS* vfsPtr)
    {
        vfs = vfsPtr;
        tempPath = String("temp/");
        defaultTimeLimit = 5;

        // Create temp folder on real disk if not there
        mkdir("temp", 0777);
        // number 0777 is used  to set permissions for the folder, allowing read,write,and execute permission for everyone.
    }

Judge::~Judge()
    {
        // vfs pointer is not owned by Judge
        // so we do not delete it here
        vfs = nullptr;
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// private helpers
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

bool Judge::writeCodeToDisk(const String& code) const
    {
        ofstream ghostFile("temp/solution.cpp");

        if(!ghostFile.is_open())
        {
            return false;
        }
        cout << "\n<<<>>> RECEIVED CODE <<<<>>>>\n";
        cout << code.toCStr(); 
        cout << "\n=======<<<<>>>>=========\n";
        ghostFile.write(code.toCStr(), code.length());
        ghostFile.close();

        return true;
    }

bool Judge::compile() const
    {
        // Compile and redirect errors to error.txt
        int result = system("g++ temp/solution.cpp -o temp/solution 2>temp/error.txt");

        // system() returns 0 if successful
        if(result != 0)
    {
        ifstream errFile("temp/error.txt");

        if(errFile.is_open())
        {
            char line[1024];

            cout << "\n <<<>>> = COMPILER ERROR = <<<>>>\n";

            while(errFile.getline(line, 1024))
            {
                cout << line << endl;
            }

            cout << "=======<<<<>>>>======\n";

            errFile.close();
        }

        return false;
    }

    return true;
    }

String Judge::runTestCase(const String& input) const
    {
        // Write input to temp/input.txt
        // ~ is used as a newline placeholder in stored test cases
        // (because real \n breaks the TC:input|output line format)
        // Convert ~ back to \n before feeding to the program
        ofstream inputFile("temp/input.txt");

        if(!inputFile.is_open())
        {
            return String("");
        }

        for(int ci = 0; ci < input.length(); ci++)
        {
            if(input[ci] == '~')
            {
                inputFile.put('\n');
            }
            else
            {
                inputFile.put(input[ci]);
            }
        }
        inputFile.close();

        // Run solution with input redirected
        system("./temp/solution <temp/input.txt >temp/output.txt 2>/dev/null");

        // Read output from temp/output.txt
        std::ifstream outputFile("temp/output.txt");

        if(!outputFile.is_open())
        {
            return String("");
        }

        String walkerBhai;
        char buffer[4096];

        while(outputFile.getline(buffer, 4096))
        {
            walkerBhai.append(buffer);
            walkerBhai.append('\n');
        }

        outputFile.close();

        return walkerBhai.trim();
    }

bool Judge::compareOutput(const String& actual,  const String& expected) const
    {
        return (actual.trim() == expected.trim());
    }

String Judge::generateId(const String& username, const String& problemId) const
    {
        time_t crunchTime = time(0);
        String timeStr = String::fromInt((int)crunchTime);

        return username + String("_") + problemId + String("_") + timeStr;
    }

String Judge::getCurrentTime() const
    {
        time_t crunchTime = time(0);

        return String::fromInt((int)crunchTime);
    }

void Judge::saveSubmission(const Submission& sub) const
    {
        String path = String("/submissions/") + sub.getSubmissionId() + String(".txt");

        vfs->createFile(path, sub.serialize());
    }
// cleaning the temo files after judging cuz they are garbage
void Judge::cleanTemp() const
    {
        remove("temp/solution.cpp");
        remove("temp/solution");
        remove("temp/input.txt");
        remove("temp/output.txt");
        remove("temp/error.txt");
    }

int Judge::loadTestCases(const String& problemId, String*& inputs, String*& expectedOutputs) const
    {
        // Problem file path in VFS
        String problemPath = String("/problems/") + problemId + String(".txt");

        String problemData = vfs->readFile(problemPath);

        if(problemData.isEmpty())
        {
            inputs = nullptr;
            expectedOutputs = nullptr;
            return 0;
        }

        // Problem format (actual format written by ProblemBank):
        // id|title|difficulty|timeLimit|memLimit|creator
        // DESC:description text
        // TC:input|expectedOutput
        // TC:input|expectedOutput
        // ...

        // First pass — count TC: lines
        int lineCount = 0;
        String* lines = problemData.split('\n', lineCount);

        int tcCount = 0;
        for(int i=0; i<lineCount; i++)
        {
            if(lines[i].startsWith("TC:"))
            {
                tcCount++;
            }
        }

        if(tcCount == 0)
        {
            delete[] lines;
            inputs = nullptr;
            expectedOutputs = nullptr;
            return 0;
        }

        inputs = new String[tcCount];
        expectedOutputs = new String[tcCount];

        // Second pass extract input and expected output from each TC: line
        int idx = 0;
        for(int i=0; i<lineCount; i++)
        {
            String line = lines[i].trim();

            if(line.startsWith("TC:"))
            {
                // TC:input|expectedOutput
                // skip the first 3 chars "TC:"
                String tcData = line.substring(3, line.length() - 3);

                int pCount = 0;
                String* parts = tcData.split('|', pCount);

                if(pCount >= 1) 
                {
                    inputs[idx] = parts[0].trim();
                }
                if(pCount >= 2) 
                {
                    expectedOutputs[idx] = parts[1].trim();
                }

                delete[] parts;
                idx++;
            }
        }

        delete[] lines;

        return tcCount;
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// main judge function , you could say that its the most important function in the whole project
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Judge::judge(const String& username,    const String& problemId,   const String& code)
    {
        String verdict;
        int passed = 0;

        // write code to disk
        if(!writeCodeToDisk(code))
        {
            return String("Runtime Error");
        }

        // compile
        if(!compile())
        {
            cleanTemp();

            Submission sub(generateId(username, problemId),username, problemId,code,String("Compilation Error"), getCurrentTime(),0.0f,0,0);

            saveSubmission(sub);

            return String("Compilation Error!!!!!!!!!!!!!");
        }

        // load test cases from VFS
        String* inputs = nullptr;
        String* expectedOutputs = nullptr;

        int tcCount = loadTestCases(problemId, inputs, expectedOutputs);

        if(tcCount == 0)
        {
            cleanTemp();
            return String("No Test Cases Found");
        }

        // run against each test case
        time_t startTime = time(0);
        bool allPassed = true;

        for(int i=0; i<tcCount; i++)
        {
            String actualOutput = runTestCase(inputs[i]);

            // Check time limit
            time_t nowTime = time(0);

            int crunchTime = (int)(nowTime - startTime);

            if(crunchTime >= defaultTimeLimit)
            {
                verdict = String("Time Limit Exceeded");
                allPassed = false;

                break;
            }

            if(compareOutput(actualOutput, expectedOutputs[i]))
            {
                passed++;
            }
            else
            {
                verdict = String("Wrong Answer");
                allPassed = false;

                break;
            }
        }

        if(allPassed)
        {
            verdict = String("Accepted");
            passed = tcCount;
        }

        // calculate execution time
        time_t endTime = time(0);
        float  executionTime = (float)(endTime - startTime);

        // save submission to VFS
        Submission sub(generateId(username, problemId),username, problemId,code,verdict,  getCurrentTime(),executionTime, passed,tcCount);

        saveSubmission(sub);
        // clean temp files
        cleanTemp();
        // free memory
        delete[] inputs;
        delete[] expectedOutputs;

        return verdict;
    }