// PURPOSE:
// User.cpp handles how account data is stored in memory
// how scores and solve counts update over time
// how user data converts to and from a String for VFS storage
//
// BASIC IDEA:
// Every user gets one file at /users/username.txt in VFS
// Auth.cpp calls serialize() before saving to that file
// Auth.cpp calls deserialize() after reading from that file
//
// MEMORY
// All members are String or int or bool
// String handles its own heap so nothing extra to free here
//
// VFS mein har user ka data ek single line string ki form mein store hota hai
// jab user login karta hai, wohi string wapas read hoti hai aur us se
// User object dobara ban jata hai

#include "User.h"

User::User()
{
    username = String("");
    password = String("");
    email = String("");
    role = String("Contestant");
    totalScore = 0;
    isVerified = false;
    solvedCount = 0;
    verificationToken = String("");
    contestGroup = String("1");
    solvedProblemIds = String("");

    
}

User::User(const String& uname, const String& pass, const String& mail, const String& userRole)
{
    username = uname;
    password = pass;
    email = mail;
    role = userRole;
    totalScore = 0;
    isVerified = false;
    solvedCount = 0;
    verificationToken = String("");
    contestGroup = String("1");
    solvedProblemIds = String("");

    // Set VFS path for this user
    vfsPath = String("/users/") + uname + String(".txt");
}

User::User(const User& other)
{
    username = other.username;
    password = other.password;
    email = other.email;
    role = other.role;
    totalScore = other.totalScore;
    isVerified = other.isVerified;
    solvedCount = other.solvedCount;
    verificationToken = other.verificationToken;
    contestGroup = other.contestGroup;
    solvedProblemIds = other.solvedProblemIds;
}

User& User::operator=(const User& other)
{
    if(this == &other)
    {
        return *this;
    }

    username = other.username;
    password = other.password;
    email = other.email;
    role = other.role;
    totalScore = other.totalScore;
    isVerified = other.isVerified;
    solvedCount = other.solvedCount;
    verificationToken = other.verificationToken;
    contestGroup = other.contestGroup;
    solvedProblemIds = other.solvedProblemIds;

    return *this;
}

User::~User()
{
    //empty bcz String members clean their own memory
}

const String& User::getUsername() const
{
    return username;
}

const String& User::getPassword() const
{
    return password;
}

const String& User::getEmail() const
{
    return email;
}

const String& User::getRole() const
{
    return role;
}

int User::getTotalScore() const
{
    return totalScore;
}

bool User::getIsVerified() const
{
    return isVerified;
}

int User::getSolvedCount() const
{
    return solvedCount;
}

const String& User::getVerificationToken() const
{
    return verificationToken;
}

const String& User::getContestGroup() const
{
    return contestGroup;
}

void User::setUsername(const String& uname)
{
    username = uname;
}

void User::setPassword(const String& pass)
{
    password = pass;
}

void User::setEmail(const String& mail)
{
    email = mail;
}

void User::setRole(const String& userRole)
{
    role = userRole;
}

void User::setTotalScore(int score)
{
    totalScore = score;
}

void User::setIsVerified(bool verified)
{
    isVerified = verified;
}

void User::setSolvedCount(int count)
{
    solvedCount = count;
}

void User::setVerificationToken(const String& token)
{
    verificationToken = token;
}

void User::setContestGroup(const String& group)
{
    contestGroup = group;
}

void User::addScore(int points)
{
    totalScore = totalScore + points;
}

void User::incrementSolvedCount()
{
    solvedCount = solvedCount + 1;
}

bool User::hasSolvedProblem(const String& problemId) const
{
    // solvedProblemIds is pipe-separated: "001|003|007"
    // Check if problemId appears as a complete token
    if(solvedProblemIds.isEmpty())
    {
        return false;
    }

    // Search for exact match surrounded by pipes or at start/end
    int     count = 0;
    String* ids   = solvedProblemIds.split('|', count);

    for(int i = 0; i < count; i++)
    {
        if(ids[i].trim() == problemId)
        {
            delete[] ids;
            return true;
        }
    }

    delete[] ids;
    return false;
}

void User::markProblemSolved(const String& problemId)
{
    if(hasSolvedProblem(problemId))
    {
        return; // already recorded
    }

    if(solvedProblemIds.isEmpty())
    {
        solvedProblemIds = problemId;
    }
    else
    {
        solvedProblemIds.append('|');
        solvedProblemIds.append(problemId);
    }
}

String User::serialize() const
{
    String verified = isVerified ? String("1") : String("0");

    return username
         + String("|") + password
         + String("|") + email
         + String("|") + role
         + String("|") + String::fromInt(totalScore)
         + String("|") + verified
         + String("|") + String::fromInt(solvedCount)
         + String("|") + verificationToken
         + String("|") + contestGroup
         + String("|") + solvedProblemIds;  // field 10: pipe-separated solved IDs
}

void User::deserialize(const String& data)
{
    int fieldCount = 0;
    String* fields = data.trim().split('|', fieldCount);

    if(fieldCount >= 1)  username = fields[0];
    if(fieldCount >= 2)  password = fields[1];
    if(fieldCount >= 3)  email = fields[2];
    if(fieldCount >= 4)  role= fields[3];
    if(fieldCount >= 5)  totalScore = fields[4].toInt();
    if(fieldCount >= 6)  isVerified = (fields[5].toInt() == 1);
    if(fieldCount >= 7)  solvedCount = fields[6].toInt();
    if(fieldCount >= 8)  verificationToken = fields[7];
    if(fieldCount >= 9)  contestGroup = fields[8];
    if(fieldCount >= 10) solvedProblemIds = fields[9]; // solved problem IDs

    delete[] fields;
}