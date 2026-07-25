// Handles all user identity operations on the platform
// registration, verification, login, logout, and deletion
//
// vfs = pointer to shared VFS, Auth does not own this
// loggedInUser = pointer to current active user, nullptr if nobody
// sessionActive = true when a user is successfully logged in
//
// registerUser() creates account and sends verification email
// verifyAccount() confirms email using token
// login() checks credentials and starts session
// logout() saves user data and ends session
// deleteAccount() wipes all user data from VFS completely
// No contest or problem feature works unless isLoggedIn() is true
//
// VFS layout for one user named "hassan"
// /users/hassan.txt   -> serialized User object
// /submissions/hassan/  -> all their code submissions
// /contests/hassan/    -> their contest records
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#ifndef AUTH_H
#define AUTH_H

#include "string.h" // for String class
#include "User.h" // for User class and user data management
#include "VFS.h" // so use VFS for persistence of user data and session management

class Auth
{
private:

    VFS* vfs;
    User* loggedInUser;
    bool sessionActive;

    String generateToken() const;

    void sendVerificationEmail(const String& email, const String& username, const String& token) const;

    String hashPassword(const String& plain) const;
    String userFilePath(const String& username) const;

    void createUserDirectories(const String& username);
    void deleteDirectory(const String& path);

public:

    Auth(VFS* vfsPtr);
    ~Auth();

    bool registerUser(const String& username, const String& pass, const String& email, const String& role);

    bool verifyAccount(const String& username, const String& token);

    bool login(const String& username, const String& pass);

    void logout();

    bool deleteAccount(const String& username);

    bool isLoggedIn() const;



    User* getCurrentUser() const;

    bool userExists(const String& username) const;

    bool saveCurrentUser();

    User* loadUser(const String& username) const;
};

#endif
