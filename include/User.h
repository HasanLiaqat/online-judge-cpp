// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: User.h


// Represents one registered user in the system.
// Inherits from VFSObject which inherits from Serializable.
// This demonstrates multi-level inheritance.
//
// serialize() and deserialize() fulfill the
// Serializable contract pure virtual functions
// implemented here demonstrate polymorphism.
//
// getTypeName() returns "User"  demonstrates
// runtime polymorphism through virtual functions.
//
// Har user ka ek file hoga VFS mein /users/username.txt
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef USER_H
#define USER_H

#include "string.h"
#include "VFSObject.h"

class User : public VFSObject
{
private:

    String username;
    String password;
    String email;
    String role;
    int totalScore;
    bool isVerified;
    int solvedCount;
    String verificationToken;
    String contestGroup;
    String solvedProblemIds;

public:

    User();
    User(const String& uname,const String& pass,  const String& mail,const String& userRole);
    User(const User& other);
    User& operator=(const User& other);
    ~User();

    // *****************
    // Getters
    // *****************
    const String& getUsername() const;
    const String& getPassword() const;
    const String& getEmail() const;
    const String& getRole() const;
    int getTotalScore() const;
    bool getIsVerified() const;
    int getSolvedCount()const;
    const String& getVerificationToken() const;
    const String& getContestGroup() const;

    // *****************
    // Setters
    // *****************
    void setUsername(const String& uname);
    void setPassword(const String& pass);
    void setEmail(const String& mail);
    void setRole(const String& userRole);
    void setTotalScore(int score);
    void setIsVerified(bool verified);
    void setSolvedCount(int count);
    void setVerificationToken(const String& token);
    void setContestGroup(const String& group);

    void addScore(int points);
    void incrementSolvedCount();

    bool hasSolvedProblem(const String& problemId)  const;
    void markProblemSolved(const String& problemId);

    // *****************
    // VFSObject overrides — polymorphism in action
    // *****************
    String getTypeName() const override
    {
        return String("User");
    }

    // *****************
    // Serializable overrides
    // *****************
    String serialize() const override;
    void   deserialize(const String& data) override;
};

#endif
