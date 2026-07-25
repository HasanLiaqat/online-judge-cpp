// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Submission.h
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Represents one code submission record.
// Inherits from VFSObject which inherits from Serializable.
//
// getTypeName() returns "Submission"  polymorphism.
// serialize/deserialize fulfill Serializable contract.
//
// Stored at: /submissions/username_problemId_timestamp.txt
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef SUBMISSION_H
#define SUBMISSION_H

#include "string.h"
#include "VFSObject.h"

class Submission : public VFSObject
{
private:

    String submissionId;
    String username;
    String problemId;
    String code;
    String verdict;
    String timestamp;
    float  executionTime;
    int testCasesPassed;
    int totalTestCases;

public:

    Submission();
    Submission(const String& subId,const String& user,const String& probId, const String& submittedCode,const String& result, const String& time, float execTime,int passed, int total);
    ~Submission();

    // *****************
    // Getters
    // *****************
    String getSubmissionId()const;
    String getUsername() const;
    String getProblemId() const;
    String getCode() const;
    String getVerdict() const;
    String getTimestamp() const;
    float getExecutionTime() const;
    int getTestCasesPassed() const;
    int getTotalTestCases() const;

    // *****************
    // Setters
    // *****************
    void setVerdict(const String& newVerdict);
    void setExecutionTime(float time);
    void setTestCasesPassed(int passed);
    void setTotalTestCases(int total);

    // *****************
    // VFSObject overrides — polymorphism
    // *****************
    String getTypeName() const override
    {
        return String("Submission");
    }

    // *****************
    // Serializable overrides
    // *****************
    String serialize() const override;
    void deserialize(const String& data) override;
};

#endif