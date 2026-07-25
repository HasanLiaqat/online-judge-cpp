// <<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// Auth.cpp coordinates between User objects

// VFS for persistence, and email system for verification (this is imp class as it handles login, logut etc)
//
// BASIC IDEA:

// registerUser() creates VFS structure and sends token email to the terminal for user
// login() loads user file, checks verification that wether account is verified or not, and sets session active
// logout() saves updated data back to VFS before clearing everything
// deleteAccount() wipes every VFS path belonging to that user *cleans everything*
//
// PASSWORD HASHING
// Each character is XORed with its position and accumulated 
// A simple method to avoid plain text storage in VFS, not meant to be secure against attacks
// Not cryptographic but prevents plain text storage in VFS
//
// MEMORY
// loggedInUser is heap allocated and owned by Auth
// freed in logout() and destructor
// loadUser() returns heap pointer, caller must delete it
//
// VFS pointer is provided from outside, so Auth does not delete it.
// loggedInUser ko Auth khud manage karti hai 
// lkn baaki objects ki memory caller handle karega.

#include "Auth.h"
#include <iostream>
#include <cstdlib> // for rand() and srand()
#include <ctime> // for token generation
using namespace std;

Auth::Auth(VFS* vfsPtr)
{
    vfs = vfsPtr;
    loggedInUser = nullptr;
    sessionActive = false;
}

Auth::~Auth()
{
    if(loggedInUser != nullptr)
    {
        delete loggedInUser;
        loggedInUser = nullptr;
    }
}

String Auth::generateToken() const
{
    // trying to generate a random token for user email verification 
    int seed = (int)time(nullptr);
    int token = (seed % 900000) + 100000;

    return String::fromInt(token);
}

void Auth::sendVerificationEmail(const String& email, const String& username, const String& token) const
{
    cout << "\n[VERIFICATION] Account created for: " << username <<endl;
    cout << "[VERIFICATION] Your token is: " << token <<endl;
    cout << "[VERIFICATION] Email would be sent to: " << email <<endl<<endl;

#ifndef _WIN32 // Purpose of this line is to make sure this code only runs on Unix-like systems where 'mail' command is available( i had to implement this as i myself only works on linux , use windows rarely, even rn its 1 30 am ,im listening ot Empire people in linux ubuntu)
    String body = String("Hello ") + username + String(". Your verification token is: ") + token + String(". Enter this in the platform to activate your account.");

    String cmd = String("echo \"") + body + String("\" | mail -s \"Online Judge - Verify your account\" ") + email + String(" 2>/dev/null");

    system(cmd.toCStr()); // purpose of this line is to execute the command in the terminal to send email using the 'mail' command, which is common on Unix-like systems. The '2>/dev/null' part is to suppress any error messages if the mail command fails (e.g., if it's not configured properly).
#endif
}

String Auth::hashPassword(const String& plain) const
{
    int hash = 0;

    for(int i=0; i<(plain.length()); i++)
    {
        hash = hash * 31 + (plain[i] ^ i);
    }
    // purpose for this check i add to hash was to makesure  that hash value is always positive
    if(hash<0)
    {
        hash = -hash;
    }

    return String::fromInt(hash);
}
//*********************** */
//purpose of this below function is to just generate the file path for a given username
String Auth::userFilePath(const String& username) const
{
    return String("/users/") + username + String(".txt");
}
// Making the directories
void Auth::createUserDirectories(const String& username)
{
    vfs->createDir(String("/submissions/") + username);
    vfs->createDir(String("/contests/") + username);
}

void Auth::deleteDirectory(const String& path)
{
    int childCount = 0;
    String* childre = vfs->listDir(path, childCount);

    if(childre != nullptr)
    {
        for(int i=0; i<childCount; i++)
        {
            String childPath = path + String("/") + childre[i];

            if(!vfs->deleteFile(childPath))
            {
                deleteDirectory(childPath);
            }
        }

        delete[] childre;
    }

    vfs->deleteFile(path);
}

bool Auth::registerUser(const String& username, const String& pass, const String& email, const String& role)
{
    if(userExists(username))
    {
        cout << "[AUTH] Username already taken: " << username <<endl;
        return false;
    }

    String hashed = hashPassword(pass);
    String token  = generateToken();

    User newUser(username, hashed, email, role);
    newUser.setVerificationToken(token);
    newUser.setIsVerified(false);

    int userCount = 0;
    String* existingUsers = vfs->listDir("/users", userCount);

    if(existingUsers != nullptr)
    {
        delete[] existingUsers;
    }

    int groupNum = (userCount % 3) + 1;
    newUser.setContestGroup(String::fromInt(groupNum));

    vfs->createFile(userFilePath(username), newUser.serialize());

    createUserDirectories(username);

    sendVerificationEmail(email, username, token);

    cout << "[AUTH] User registered successfully: " << username <<endl;
    return true;
}

bool Auth::verifyAccount(const String& username, const String& token)
{
    if(!userExists(username))
    {
        std::cout << "[AUTH] User not found: " << username <<endl;
        return false;
    }

    User* user = loadUser(username);

    if(user == nullptr)
    {
        return false;
    }

    if(user->getVerificationToken() != token)
    {
        cout << "[AUTH] Token mismatch for: " << username <<endl;
        delete user;
        return false;
    }

    user->setIsVerified(true);
    user->setVerificationToken(String(""));

    vfs->writeFile(userFilePath(username), user->serialize());

    std::cout << "[AUTH] Account verified: " << username <<endl;

    delete user;
    return true;
}

bool Auth::login(const String& username, const String& pass)
{
    if(sessionActive)
    {
        cout << "[AUTH] Already logged in. Logout first.\n";
        return false;
    }

    if(!userExists(username))
    {
        cout << "[AUTH] Username not found: " << username <<endl;
        return false;
    }

    User* user = loadUser(username);

    if(user == nullptr)
    {
        cout << "[AUTH] Failed to load user data.\n";
        return false;
    }

    if(user->getPassword() != hashPassword(pass))
    {
        cout << "[AUTH] Incorrect password.\n";
        delete user;
        return false;
    }

    if(!user->getIsVerified())
    {
        cout << "[AUTH] Account not verified. Check your email.\n";
        delete user;
        return false;
    }

    loggedInUser  = user;
    sessionActive = true;

    cout << "[AUTH] Login successful. Welcome, " << username <<endl;
    return true;
}

void Auth::logout()
{
    if(!sessionActive || loggedInUser == nullptr)
    {
        cout << "[AUTH] No active session.\n";
        return;
    }

    saveCurrentUser();

    cout << "[AUTH] Goodbye, " << loggedInUser->getUsername() <<endl;

    delete loggedInUser;
    loggedInUser = nullptr;
    sessionActive = false;
}

bool Auth::deleteAccount(const String& username)
{
    if(!userExists(username))
    {
        std::cout << "[AUTH] User not found: " << username <<endl;
        return false;
    }

    if(sessionActive && loggedInUser != nullptr)
    {
        if(loggedInUser->getUsername() == username)
        {
            delete loggedInUser;
            loggedInUser = nullptr;
            sessionActive = false;
        }
    }

    vfs->deleteFile(userFilePath(username));

    String submissionsPath = String("/submissions/") + username;
    if(vfs->exists(submissionsPath))
    {
        deleteDirectory(submissionsPath);
    }

    String contestsPath = String("/contests/") + username;
    if(vfs->exists(contestsPath))
    {
        deleteDirectory(contestsPath);
    }

    cout << "[AUTH] Account deleted: " << username <<endl;
    return true;
}

bool Auth::isLoggedIn() const
{
    return sessionActive;
}

User* Auth::getCurrentUser() const
{
    if(!sessionActive)
    {
        return nullptr;
    }

    return loggedInUser;
}

bool Auth::userExists(const String& username) const
{
    return vfs->exists(userFilePath(username));
}

bool Auth::saveCurrentUser()
{
    if(!sessionActive || loggedInUser == nullptr)
    {
        return false;
    }

    return vfs->writeFile(userFilePath(loggedInUser->getUsername()), loggedInUser->serialize());
}

User* Auth::loadUser(const String& username) const
{
    String content = vfs->readFile(userFilePath(username));

    if(content.isEmpty())
    {
        return nullptr;
    }

    User* user = new User();
    user->deserialize(content);

    return user;
}