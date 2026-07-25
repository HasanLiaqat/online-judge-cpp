// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Server.cpp
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// This is the main loop of the entire system.
// Har second command.txt check hota hai.
// Agar koi command aaye tou process karo
// aur state.json update karo.
//
// JSON format we use is simple key value pairs
// wrapped in curly braces. No library needed.
// We build and parse it manually using String class.
//
// RELATIONS:
// - Needs: string.h, VFS.h, Auth.h, Judge.h
//          Contest.h, Leaderboard.h, Server.h
// - Used by: main.cpp
// - Reads: command.txt
// - Writes: state.json
// - Calls: Auth for user actions
// - Calls: Judge for code submissions
// - Calls: Contest for contest actions
// - Reads: VFS for problems and submissions
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "Server.h"
#include "Problem.h"
#include "Submission.h"
#include "Contest.h"
#include "Leaderboard.h"
#include <iostream>
#include <fstream>
#include <unistd.h> // purpose of this library is to use sleep function for making the server sleep for a while before checking command.txt again to avoid busy waiting and high CPU usage
#include <ctime>

using namespace std;
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// constructor and destructor
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

Server::Server(VFS* vfsPtr, Auth* authPtr, Judge* judgePtr)
{
    vfs = vfsPtr;
    auth = authPtr;
    judge = judgePtr;
    activeContest = nullptr;
    running = true;
}

Server::~Server()
{
    if(activeContest != nullptr)
    {
        delete activeContest;
        activeContest = nullptr;
    }

    vfs = nullptr;
    auth = nullptr;
    judge = nullptr;
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// file bridge functions
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Server::readCommand() const
{
    ifstream file("command.txt");

    if(!file.is_open())
    {
        return String("");
    }

    String result;
    char buffer[8192];

    while(file.getline(buffer, 8192))
    {
        result.append(buffer);
        result.append('\n');
    }

    file.close();

    return result.trim();
}

void Server::clearCommand() const
{
    ofstream file("command.txt");
    file << "";
    file.close();
}

void Server::writeState(const String& json) const
{
    ofstream file("state.json");

    if(file.is_open())
    {
        file << json.toCStr();
        file.close();
    }
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// json helper
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Server::parseField(const String& json, const String& key) const
{
    String searchKey = String("\"") + key + String("\":");

    int startPos = json.find(searchKey);

    if(startPos == -1)
    {
        return String("");
    }

    int valueStart = startPos + searchKey.length();

    // Skip whitespaces
    while(valueStart < json.length() && (json[valueStart] == ' ' || json[valueStart] == '\t'))
    {
        valueStart++;
    }

    // Check if we're at the end finding the end
    if(valueStart >= json.length())
    {
        return String("");
    }

    // string
    if(json[valueStart] == '"')
    {
        valueStart++;

        String result;
        bool escape = false;

        for(int i=valueStart; i<json.length(); i++)
        {
            char c = json[i];

            // Handle escaped characters
            if(escape)
            {
                if(c == 'n')
                {
                    result.append('\n');
                }
                else if(c == 't')
                {
                    result.append('\t');
                }
                else if(c == '\\')
                {
                    result.append('\\');
                }
                else if(c == '"')
                {
                    result.append('"');
                }
                else
                {
                    result.append(c);
                }

                escape = false;
                continue;
            }

            // Escape start
            if(c == '\\')
            {
                escape = true;
                continue;
            }

            // Real ending quote
            if(c == '"')
            {
                break;
            }

            result.append(c);
        }

        return result;
    }

    // number / boolean / null valuee
    String result;

    for(int i=valueStart; i<json.length(); i++)
    {
        char c = json[i];
        
        // Stop at comma, closing brace, or whitespace
        if(c == ',' || c == '}' || c == ' ' || c == '\t' || c == '\n')
        {
            break;
        }

        result.append(c);
    }

    return result.trim();
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// json builder helpers
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Server::buildProblemsJson() const
{
    int count = 0;
    String* fileList = (*vfs).listDir(String("/problems"), count);

    String json = String("{\"screen\":\"problems\",\"problems\":[");

    for( int i=0; i<count; i++)
    {
        String filePath = String("/problems/") + fileList[i];
        String data = (*vfs).readFile(filePath);

        if(data.isEmpty())
        {
            continue;
        }

        int lineCount = 0;
        String* lines = data.split('\n', lineCount);

        if(lineCount > 0)
        {
            int fieldCount = 0;
            String* fields = lines[0].split('|', fieldCount);

            if(fieldCount >= 3)
            {
                if(i > 0)
                {
                    json.append(",");
                }

                // Check if current user has already solved this problem
                String solvedFlag = String("0");
                User* curUser = (*auth).getCurrentUser();
                if(curUser != nullptr && curUser->hasSolvedProblem(fields[0]))
                {
                    solvedFlag = String("1");
                }

                json.append("{\"id\":\"");
                json.append(fields[0]);
                json.append("\",\"title\":\"");
                json.append(fields[1]);
                json.append("\",\"difficulty\":\"");
                json.append(fields[2]);
                json.append("\",\"solved\":\"");
                json.append(solvedFlag);
                json.append("\"}");
            }

            delete[] fields;
        }

        delete[] lines;
    }

    json.append("]}");

    if(fileList != nullptr)
    {
        delete[] fileList;
    }

    return json;
}

String Server::buildProblemJson(const String& problemId) const
{
    String filePath = String("/problems/") + problemId + String(".txt");
    String data = (*vfs).readFile(filePath);

    if(data.isEmpty())
    {
        return String("{\"error\":\"Problem not found\"}");
    }

    Problem p;
    p.deserialize(data);

    String json = String("{\"screen\":\"problem\",\"id\":\"");
    json.append(p.getProblemId());
    json.append("\",\"title\":\"");
    json.append(p.getTitle());
    json.append("\",\"difficulty\":\"");
    json.append(p.getDifficulty());
    json.append("\",\"timeLimit\":\"");
    json.append(String::fromInt(p.getTimeLimit()));
    json.append("\",\"memLimit\":\"");
    json.append(String::fromInt(p.getMemoryLimit()));
    json.append("\",\"description\":\"");
    json.append(p.getDescription());
    json.append("\"}");

    return json;
}

String Server::buildSubmissionsJson(const String& username) const
{
    int count = 0;
    String* fileList = (*vfs).listDir(String("/submissions"), count);

    String json = String("{\"screen\":\"submissions\",\"submissions\":[");
    bool first = true;

    for(int i=0; i<count; i++)
    {
        if(!fileList[i].startsWith(username))
        {
            continue;
        }

        String filePath = String("/submissions/") + fileList[i];
        String data = (*vfs).readFile(filePath);

        if(data.isEmpty())
        {
            continue;
        }

        Submission sub;
        sub.deserialize(data);

        if(!first)
        {
            json.append(",");
        }

        json.append("{\"id\":\"");
        json.append(sub.getSubmissionId());
        json.append("\",\"problemId\":\"");
        json.append(sub.getProblemId());
        json.append("\",\"verdict\":\"");
        json.append(sub.getVerdict());
        json.append("\",\"passed\":\"");
        json.append(String::fromInt(sub.getTestCasesPassed()));
        json.append("\",\"total\":\"");
        json.append(String::fromInt(sub.getTotalTestCases()));
        json.append("\"}");

        first = false;
    }

    json.append("]}");

    if(fileList != nullptr)
    {
        delete[] fileList;
    }

    return json;
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// action handler
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

void Server::handleLogin(const String& cmd) const
{
    // parsefield se username aur password nikal lo
    String username = parseField(cmd, "username"); 
    String password = parseField(cmd, "password");

    if((username.isEmpty()) || (password.isEmpty()))
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Username or password missing\",\"success\":\"0\"}"));
        return;
    }

    bool success = (*auth).login(username, password);

    if(success)
    {
        User* user = (*auth).getCurrentUser();
        String role = user->getRole();

        String json = String("{\"screen\":\"dashboard\",\"user\":\"");
        json.append(username);
        json.append("\",\"role\":\"");
        json.append(role);
        json.append("\",\"score\":\"");
        json.append(String::fromInt(user->getTotalScore()));
        json.append("\",\"solved\":\"");
        json.append(String::fromInt(user->getSolvedCount()));
        json.append("\",\"success\":\"1\",\"message\":\"Login successful\"}");

        writeState(json);
    }
    else
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Invalid credentials or account not verified\",\"success\":\"0\"}"));
    }
}

void Server::handleRegister(const String& cmd) const
{
    String username = parseField(cmd, "username");
    String password = parseField(cmd, "password");
    String email = parseField(cmd, "email");
    String role = parseField(cmd, "role");

    if(username.isEmpty() || password.isEmpty() || email.isEmpty())
    {
        writeState(String("{\"screen\":\"register\",\"message\":\"All fields are required\",\"success\":\"0\"}"));
        return;
    }

    if(role.isEmpty())
    {
        role = String("Contestant");
    }

    bool success = (*auth).registerUser(username, password, email, role);

    if(success)
    {
        writeState(String("{\"screen\":\"verify\",\"message\":\"Account created. Check console for verification token.\",\"success\":\"1\",\"username\":\"") + username + String("\"}"));
    }
    else
    {
        writeState(String("{\"screen\":\"register\",\"message\":\"Username already taken\",\"success\":\"0\"}"));
    }
}

void Server::handleVerify(const String& cmd) const
{
    String username = parseField(cmd, "username");
    String token = parseField(cmd, "token");

    if(username.isEmpty() || token.isEmpty())
    {
        writeState(String("{\"screen\":\"verify\",\"message\":\"Username and token required\",\"success\":\"0\"}"));
        return;
    }

    bool success = (*auth).verifyAccount(username, token);

    if(success)
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Account verified. You can now login.\",\"success\":\"1\"}"));
    }
    else
    {
        writeState(String("{\"screen\":\"verify\",\"message\":\"Invalid token. Try again.\",\"success\":\"0\"}"));
    }
}

void Server::handleLogout() const
{
    (*auth).logout();
    writeState(String("{\"screen\":\"login\",\"message\":\"Logged out successfully\",\"success\":\"1\"}"));
}

void Server::handleGetProblems() const
{
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String json = buildProblemsJson();
    writeState(json);
}

void Server::handleGetProblem(const String& cmd) const
{
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String problemId = parseField(cmd, "problemId");

    if(problemId.isEmpty())
    {
        writeState(String("{\"error\":\"Problem ID missing\"}"));
        return;
    }

    String json = buildProblemJson(problemId);
    writeState(json);
}

void Server::handleSubmit(const String& cmd) const
{
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String username = parseField(cmd, "username");
    String problemId = parseField(cmd, "problemId");
    String code = parseField(cmd, "code");
    String contestId = parseField(cmd, "contestId");

    if(username.isEmpty() || problemId.isEmpty() || code.isEmpty())
    {
        writeState(String("{\"screen\":\"verdict\",\"verdict\":\"Error\",\"message\":\"Missing fields\",\"success\":\"0\"}"));
        return;
    }

    String verdict = (*judge).judge(username, problemId, code);

    if(verdict == String("Accepted"))
    {
        User* user = (*auth).getCurrentUser();

        if(user != nullptr)
        {
            if(!user->hasSolvedProblem(problemId))
            {
                user->addScore(100);
                user->incrementSolvedCount();
                user->markProblemSolved(problemId);
                (*auth).saveCurrentUser();
            }
            else
            {
                verdict = String("Already Solved bro don't waste your time");
            }
        }
 
        // Update contest leaderboard only for new solves
        if(!contestId.isEmpty() && verdict != String("Already Solved bro don't waste your time"))
        {
            String contestPath = String("/contests/") + contestId + String(".txt");
            String contestData = vfs->readFile(contestPath);

            if(!contestData.isEmpty())
            {
                Contest* contest = new Contest();
                contest->deserialize(contestData);

                if(contest->isRunning())
                {
                    int timeTaken = (contest->getDuration() * 60)
                                  - contest->getRemainingTime();
                    int score     = contest->calculateScore(timeTaken, 1);

                    contest->updateScore(username, score);
                    vfs->writeFile(contestPath, contest->serialize());

                    cout << "[SERVER] Leaderboard updated: "<< username << " +" << score << "\n";
                }

                delete contest;
            }
        }
    }

    User* u = (*auth).getCurrentUser();
    String updatedScore  = u ? String::fromInt(u->getTotalScore())  : String("0");
    String updatedSolved = u ? String::fromInt(u->getSolvedCount()) : String("0");

    String json = String("{\"screen\":\"verdict\",\"verdict\":\"");
    json.append(verdict);
    json.append("\",\"score\":\"");
    json.append(updatedScore);
    json.append("\",\"solved\":\"");
    json.append(updatedSolved);
    json.append("\",\"success\":\"1\"}");

    writeState(json);
}
void Server::handleGetSubmissions(const String& cmd) const
{
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String username = parseField(cmd, "username");

    if(username.isEmpty())
    {
        writeState(String("{\"error\":\"Username missing\"}"));
        return;
    }

    String json = buildSubmissionsJson(username);
    writeState(json);
}

void Server::handleDeleteAccount(const String& cmd) const
{
    String username = parseField(cmd, "username");

    if(username.isEmpty())
    {
        writeState(String("{\"error\":\"Username missing\"}"));
        return;
    }

    bool success = (*auth).deleteAccount(username);

    if(success)
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Account deleted\",\"success\":\"1\"}"));
    }
    else
    {
        writeState(String("{\"error\":\"Delete failed\"}"));
    }
}

void Server::handleCreateContest(const String& cmd) const
{
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    User* user = (*auth).getCurrentUser();

    if(user->getRole() != String("Admin"))
    {
        writeState(String("{\"error\":\"Only admins can create contests\",\"success\":\"0\"}"));
        return;
    }

    String name = parseField(cmd, "name");
    String duration = parseField(cmd, "duration");
    String problems = parseField(cmd, "problems");

    if(name.isEmpty() || duration.isEmpty())
    {
        writeState(String("{\"error\":\"Name and duration required\",\"success\":\"0\"}"));
        return;
    }

    String contestId = String("C") + String::fromInt((int)time(0));

    Contest* newContest = new Contest(contestId,name, user->getUsername(),duration.toInt());

    if(!problems.isEmpty())
    {
        int pCount = 0;
        String* pids = problems.split(',', pCount);

        for(int i=0; i<pCount; i++)
        {
            newContest->addProblem(pids[i].trim());
        }

        delete[] pids;
    }

    String path = String("/contests/") + contestId + String(".txt");
    (*vfs).createFile(path, newContest->serialize());

    String json = String("{\"screen\":\"dashboard\",\"message\":\"Contest created successfully\",\"contestId\":\"");
    json.append(contestId);
    json.append("\",\"success\":\"1\"}");

    writeState(json);

    delete newContest;
}

void Server::handleStartContest(const String& cmd) const
{
    if(!auth->isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String contestId = parseField(cmd, "contestId");

    if(contestId.isEmpty())
    {
        writeState(String("{\"error\":\"Contest ID required\",\"success\":\"0\"}"));
        return;
    }

    String path = String("/contests/") + contestId + String(".txt");
    String data =(*vfs).readFile(path);

    if(data.isEmpty())
    {
        writeState(String("{\"error\":\"Contest not found\",\"success\":\"0\"}"));
        return;
    }

    Contest* contest = new Contest();
    contest->deserialize(data);
    contest->start();

    vfs->writeFile(path, contest->serialize());

    writeState(String("{\"screen\":\"contest\",\"message\":\"Contest started\",\"success\":\"1\",\"contestId\":\"") + contestId + String("\"}"));

    delete contest;
}

void Server::handleJoinContest(const String& cmd) const
{
    if(!auth->isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String contestId = parseField(cmd, "contestId");
    String username = parseField(cmd, "username");

    if(contestId.isEmpty() || username.isEmpty())
    {
        writeState(String("{\"error\":\"Contest ID and username required\",\"success\":\"0\"}"));
        return;
    }

    String path = String("/contests/") + contestId + String(".txt");
    String data = vfs->readFile(path);

    if(data.isEmpty())
    {
        writeState(String("{\"error\":\"Contest not found\",\"success\":\"0\"}"));
        return;
    }

    Contest* contest = new Contest();
    contest->deserialize(data);

    if(!contest->isRunning())
    {
        writeState(String("{\"error\":\"Contest is not running\",\"success\":\"0\"}"));
        delete contest;
        return;
    }

    contest->addParticipant(username);
    vfs->writeFile(path, contest->serialize());

    int remaining = contest->getRemainingTime();

    String json = String("{\"screen\":\"contest\",\"success\":\"1\",\"contestId\":\"");
    json.append(contestId);
    json.append("\",\"remaining\":\"");
    json.append(String::fromInt(remaining));
    json.append("\",\"message\":\"Joined contest successfully\"}");

    writeState(json);

    delete contest;
}

void Server::handleGetLeaderboard(const String& cmd) const
{
    String contestId = parseField(cmd, "contestId");

    if(contestId.isEmpty())
    {
        writeState(String("{\"error\":\"Contest ID required\",\"success\":\"0\"}"));
        return;
    }

    String path = String("/contests/") + contestId + String(".txt");
    String data = vfs->readFile(path);

    if(data.isEmpty())
    {
        writeState(String("{\"error\":\"Contest not found\",\"success\":\"0\"}"));
        return;
    }
    // new contest yaha par bann raha hai
    Contest* contest = new Contest();
    contest->deserialize(data);

    Leaderboard lb = contest->getLeaderboard();

    String json = String("{\"screen\":\"leaderboard\",\"contestId\":\"");
    json.append(contestId);
    json.append("\",\"contestName\":\"");
    json.append(contest->getName());
    json.append("\",\"entries\":[");

    for(int i=0; i<lb.getParticipantCount(); i++)
    {
        if(i>0)
        {
            json.append(",");
        }

        json.append("{\"rank\":\"");
        json.append(String::fromInt(i + 1));
        json.append("\",\"username\":\"");
        json.append(lb.getUsername(i));
        json.append("\",\"score\":\"");
        json.append(String::fromInt(lb.getScore(i)));
        json.append("\",\"solved\":\"");
        json.append(String::fromInt(lb.getProblemsSolved(i)));
        json.append("\"}");
    }

    json.append("],\"remaining\":\"");
    json.append(String::fromInt(contest->getRemainingTime()));
    json.append("\",\"isOver\":\"");
    json.append(contest->isExpired() ? String("1") : String("0"));
    json.append("\",\"winner\":\"");

    if(contest->isExpired() && lb.getParticipantCount()>0)
    {
        json.append(lb.getUsername(0));
    }

    json.append("\"}");

    writeState(json);

    delete contest;
}
void Server::handleGetContests() const
{
    int count = 0;
    String* fileList = (*vfs).listDir(String("/contests"), count);

    String json = String("{\"screen\":\"contests\",\"contests\":[");
    bool first = true;

    for(int i=0; i<count; i++)
    {
        String filePath = String("/contests/") + fileList[i];
        String data = (*vfs).readFile(filePath);

        if(data.isEmpty())
        {
            continue;
        }

        Contest* contest = new Contest();
        contest->deserialize(data);

        if(!first)
        {
            json.append(",");
        }

        json.append("{\"id\":\"");
        json.append(contest->getContestId());
        json.append("\",\"name\":\"");
        json.append(contest->getName());
        json.append("\",\"duration\":\"");
        json.append(String::fromInt(contest->getDuration()));
        json.append("\",\"active\":\"");
        json.append(contest->getIsActive() ? String("1") : String("0"));
        json.append("\",\"remaining\":\"");
        json.append(String::fromInt(contest->getRemainingTime()));
        json.append("\"}");

        first = false;

        delete contest;
    }

    json.append("]}");

    if(fileList != nullptr)
    {
        delete[] fileList;
    }

    writeState(json);
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// process command and route to correct handler
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

void Server::handleGetContestProblems(const String& cmd) const
{
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Please login first\",\"success\":\"0\"}"));
        return;
    }

    String contestId = parseField(cmd, "contestId");

    if(contestId.isEmpty())
    {
        writeState(String("{\"error\":\"Contest ID required\",\"success\":\"0\"}"));
        return;
    }

    // Load the contest to get its problem list
    String contestPath = String("/contests/") + contestId + String(".txt");
    String contestData = vfs->readFile(contestPath);

    if(contestData.isEmpty())
    {
        writeState(String("{\"error\":\"Contest not found\",\"success\":\"0\"}"));
        return;
    }

    Contest* contest = new Contest();
    contest->deserialize(contestData);

    String json = String("{\"screen\":\"contestProblems\",\"contestId\":\"");
    json.append(contestId);
    json.append("\",\"contestName\":\"");
    json.append(contest->getName());
    json.append("\",\"remaining\":\"");
    json.append(String::fromInt(contest->getRemainingTime()));
    json.append("\",\"problems\":[");

    bool first = true;

    for(int i=0; i<contest->getProblemCount(); i++)
    {
        String pid = contest->getProblemId(i);
        String filePath = String("/problems/") + pid + String(".txt");
        String data = (*vfs).readFile(filePath);

        if(data.isEmpty()) continue;

        int lineCount = 0;
        String* lines = data.split('\n', lineCount);

        if(lineCount > 0)
        {
            int fieldCount = 0;
            String* fields = lines[0].split('|', fieldCount);

            if(fieldCount >= 3)
            {
                if(!first) json.append(",");

                // Check if current user has already solved this problem
                String solvedFlag = String("0");
                User* curUser2 = (*auth).getCurrentUser();
                if(curUser2 != nullptr && curUser2->hasSolvedProblem(fields[0]))
                {
                    solvedFlag = String("1");
                }

                json.append("{\"id\":\"");
                json.append(fields[0]);
                json.append("\",\"title\":\"");
                json.append(fields[1]);
                json.append("\",\"difficulty\":\"");
                json.append(fields[2]);
                json.append("\",\"solved\":\"");
                json.append(solvedFlag);
                json.append("\"}");

                first = false;
            }

            delete[] fields;
        }

        delete[] lines;
    }

    json.append("]}");

    delete contest;
    writeState(json);
}

void Server::handleGetProfile() const
{
    // Returns current logged-in user data without requiring password
    // Used by frontend to refresh score/solved count on dashboard
    if(!(*auth).isLoggedIn())
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Session expired\",\"success\":\"0\"}"));
        return;
    }

    User* user = auth->getCurrentUser();

    if(user == nullptr)
    {
        writeState(String("{\"screen\":\"login\",\"message\":\"Session error\",\"success\":\"0\"}"));
        return;
    }

    String json = String("{\"screen\":\"dashboard\",\"user\":\"");
    json.append(user->getUsername());
    json.append("\",\"role\":\"");
    json.append(user->getRole());
    json.append("\",\"score\":\"");
    json.append(String::fromInt(user->getTotalScore()));
    json.append("\",\"solved\":\"");
    json.append(String::fromInt(user->getSolvedCount()));
    json.append("\",\"success\":\"1\"}");

    writeState(json);
}

void Server::processCommand(const String& cmd) const
{
    String action = parseField(cmd, "action");

    cout << "[SERVER] Action has been received: " << action << "\n";
    // all of the checks for each possible action user can take
    if(action == String("login"))
    {
        handleLogin(cmd);
    }
    else if(action == String("register"))
    {
        handleRegister(cmd);
    }
    else if(action == String("verify"))
    {
        handleVerify(cmd);
    }
    else if(action == String("logout"))
    {
        handleLogout();
    }
    else if(action == String("getProblems"))
    {
        handleGetProblems();
    }
    else if(action == String("getProblem"))
    {
        handleGetProblem(cmd);
    }
    else if(action == String("submit"))
    {
        handleSubmit(cmd);
    }
    else if(action == String("getSubmissions"))
    {
        handleGetSubmissions(cmd);
    }
    else if(action == String("deleteAccount"))
    {
        handleDeleteAccount(cmd);
    }
    else if(action == String("createContest"))
    {
        handleCreateContest(cmd);
    }
    else if(action == String("startContest"))
    {
        handleStartContest(cmd);
    }
    else if(action == String("joinContest"))
    {
        handleJoinContest(cmd);
    }
    else if(action == String("getLeaderboard"))
    {
        handleGetLeaderboard(cmd);
    }
    else if(action == String("getContests"))
    {
        handleGetContests();
    }
    else if(action == String("getContestProblems"))
    {
        handleGetContestProblems(cmd);
    }
    else if(action == String("getProfile"))
    {
        handleGetProfile();
    }
    else
    {
        writeState(String("{\"error\":\"Unknown action\"}"));
    }
}

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// main loop that starts everything by the command of ./onlinejudge
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>


void Server::start()
{
    cout << "<<<>>> [SERVER] Online Judge started <<<>>>\n";
    cout << "<<<>>> [SERVER] Waiting for commands Master <<<>>>\n";

    clearCommand();
    writeState(String("{\"screen\":\"login\",\"message\":\"Welcome to Online Judge\"}"));

    while(running)
    {
        String cmd = readCommand();

        if(!cmd.isEmpty())
        {
            processCommand(cmd);
            clearCommand();
        }

        sleep(1); // Sleep for 1 second to avoid busy waiting
        // we make it sleep for 1 second to avoid busy waiting and high CPU usage. This way the server checks for new commands every second without consuming too much resources when idle.
    }
}