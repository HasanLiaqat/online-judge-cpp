// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Submission.cpp
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Implementation of Submission class.
//
// Most important functions here are serialize and
// deserialize — yeh dono VFS ke saath kaam karte hain.
//
// serialize() sab fields ko ek lambi string mein
// convert karta hai | se separate karke.
// deserialize() us string ko wapas tod ke fields
// mein daal deta hai.
//
// Code field is stored last in serialize because
// it can contain any character including | so we
// treat everything after the 8th separator as code.
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "Submission.h"
#include <ctime>

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// constructor and destructor
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

Submission::Submission()
{
    executionTime = 0.0f;
    testCasesPassed = 0;
    totalTestCases = 0;
}

Submission::Submission(const String& subId,const String& user,const String& probId,const String& submittedCode,const String& result,const String& time,float execTime,int passed,int total)
{
    submissionId = subId;
    username = user;
    problemId = probId;
    code = submittedCode;
    verdict = result;
    timestamp = time;
    executionTime = execTime;
    testCasesPassed = passed;
    totalTestCases = total;

    // Add this line inside the parameterized constructor
    vfsPath = String("/submissions/") + subId + String(".txt");
}

Submission::~Submission()
{
    // String objects clean themselves up
    // float and int need no cleanup
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// getters
// 

String Submission::getSubmissionId() const
{
    return submissionId;
}

String Submission::getUsername() const
{
    return username;
}

String Submission::getProblemId() const
{
    return problemId;
}

String Submission::getCode() const
{
    return code;
}

String Submission::getVerdict() const
{
    return verdict;
}

String Submission::getTimestamp() const
{
    return timestamp;
}

float Submission::getExecutionTime()const
{
    return executionTime;
}

int Submission::getTestCasesPassed() const
{
    return testCasesPassed;
}

int Submission::getTotalTestCases() const
{
    return totalTestCases;
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// setters
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

void Submission::setVerdict(const String& newVerdict)
{
    verdict = newVerdict;
}

void Submission::setExecutionTime(float time)
{
    executionTime = time;
}

void Submission::setTestCasesPassed(int passed)
{
    testCasesPassed = passed;
}

void Submission::setTotalTestCases(int total)
{
    totalTestCases= total;
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// SERIALIZE AND DESERIALIZE
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Submission::serialize() const
{
    // Format:
    // id|username|problemId|verdict|execTime|passed|total|timestamp|code
    // Code is always last because it can contain
    // any special characters inside it

    String biscuit = submissionId
                   + String("|") + username
                   + String("|") + problemId
                   + String("|") + verdict
                   + String("|") + String::fromInt((int)executionTime)
                   + String("|") + String::fromInt(testCasesPassed)
                   + String("|") + String::fromInt(totalTestCases)
                   + String("|") + timestamp
                   + String("|") + code;

    return biscuit;
}

void Submission::deserialize(const String& data)
{
    // We manually parse because code field can contain
    // pipe characters  so we only split first 8 pipes
    // and treat the rest as code

    int    pipeCount   = 0;
    String fields[8];
    String codeField;

    int dataLen = data.length();

    int fieldStart = 0;

    for(int i=0; i<=dataLen; i++)
    {
        if(i == dataLen || (data[i] == '|' && pipeCount < 8))
        {
            if(pipeCount < 8)
            {
                fields[pipeCount] = data.substring(fieldStart, i - fieldStart);
                pipeCount++;
                fieldStart = i + 1;
            }
        }
    }

    // Everything after 8th pipe is the code
    if(fieldStart < dataLen)
    {
        codeField = data.substring(fieldStart, dataLen - fieldStart);
    }

    submissionId = fields[0];
    username = fields[1];
    problemId = fields[2];
    verdict = fields[3];
    executionTime  = (float)fields[4].toInt();
    testCasesPassed = fields[5].toInt();
    totalTestCases = fields[6].toInt();
    timestamp = fields[7];
    code = codeField;
}
