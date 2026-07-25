// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Server.h
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// This is the brain of the whole system.
// the file with the most burden stressed out file in the whole project. ( just like me in this project :P )

// Yeh continuously command.txt padhta rehta hai,
// sahi class ko call karta hai, aur result
// state.json mein likh deta hai.
//
// HTML side jo bhi button click kare, woh
// command.txt mein likhta hai. Server us
// command ko process kar ke state.json update
// karta hai. HTML state.json padh ke display
// update karta hai.
//
// RELATIONS:
//  Needs: string.h, VFS.h, Auth.h, Judge.h, Contest.h
//  Used by: main.cpp only
//  Reads from: command.txt on real disk
//  Writes to: state.json on real disk
//  Connects: HTML frontend to all C++ classes
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

// THis is the file you could say THE FILE that connects all the dots as a file through bridge and evry communication between the frontend and backend happens through this file. Just like karakoram highway connects pakistan and china :P

#ifndef SERVER_H
#define SERVER_H

#include "string.h"
#include "VFS.h"
#include "Auth.h"
#include "Judge.h"
#include "Contest.h"
#include "Leaderboard.h"
#include <ctime> // used for contest timing

class Server
{
private:

    VFS* vfs;
    Auth* auth;
    Judge*judge;
    Contest* activeContest;
    bool running;

    // *****************
    // file bridge functions
    // *****************
    String readCommand() const;
    void clearCommand()const;
    void writeState(const String& json) const;

    // *****************
    // json helper
    // *****************
    String parseField(const String& json,const String& key) const;

    // *****************
    // action handlers (refrence from 86 anime)
    // *****************
    void handleLogin(const String& cmd) const;
    void handleRegister(const String& cmd) const;
    void handleVerify(const String& cmd) const;
    void handleLogout() const;
    void handleGetProblems() const;
    void handleGetProblem(const String& cmd)const;
    void handleSubmit(const String& cmd) const;
    void handleGetSubmissions(const String& cmd)const;
    void handleDeleteAccount(const String& cmd) const;
    void handleCreateContest(const String& cmd)const;
    void handleStartContest(const String& cmd) const;
    void handleJoinContest(const String& cmd) const;
    void handleGetLeaderboard(const String& cmd) const;
    void handleGetContests() const;
    void handleGetContestProblems(const String& cmd) const;
    void handleGetProfile() const;

    // *****************
    // routes command to correct handler
    // *****************
    void processCommand(const String& cmd) const;

    // *****************
    // json builder helpers
    // *****************
    String buildProblemsJson() const;
    String buildProblemJson(const String& problemId) const;
    String buildSubmissionsJson(const String& username) const;

public:

    Server(VFS* vfsPtr, Auth* authPtr, Judge* judgePtr);
    ~Server();

    void start();
};

#endif