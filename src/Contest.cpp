// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Contest.cpp



// Implementation of Contest class.
//
// Purpose of this file is to represent one timed contest with multiple problems and participants.
// It also manages the contest leaderboard.( veruy good explicitly made by Mr. Ezaan Athar , the friend of Mr. Muhammad Ahmed Waseem (me) (fortnite name: Ahm._.eed) :)   )
// PARTICIPANTS line now only fills participants array.
// LEADERBOARD line fully restores leaderboard data.
// 
//
// RELATIONS:
// - Needs: string.h, DynamicArray.h, Leaderboard.h
// - Used by: Server.cpp
// - Saves to: VFS /contests/contestId.txt
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "Contest.h"
#include <iostream>
using namespace std;
// *****************
// constructors and the destructors for this explicit file
// *****************

Contest::Contest()
    {
        contestId = String("");
        name = String("");
        createdBy = String("");
        startTime = 0;
        durationMinutes = 60; // 60 because i thought contest should be for an hour at the least you knwo :(
        isActive = false;
    }

Contest::Contest(const String& id,const String& contestName,const String& creator,int  duration)
    {
        contestId = id;
        name = contestName;
        createdBy = creator;
        startTime = 0;
        durationMinutes = duration;
        isActive = false;

        // purpose for this line is to set the VFS path for this contest object based on its ID
        vfsPath = String("/contests/") + id + String(".txt");
    }

Contest::Contest(const Contest& other)
    {
        contestId = other.contestId;
        name = other.name;
        createdBy = other.createdBy;
        startTime = other.startTime;
        durationMinutes = other.durationMinutes;
        problemIds = other.problemIds;
        participants = other.participants;
        leaderboard = other.leaderboard;
        isActive = other.isActive;
    }

Contest& Contest::operator=(const Contest& other)
    {
        if(this == &other)
        {
            return *this;
        }

        contestId = other.contestId;
        name = other.name;
        createdBy = other.createdBy;
        startTime = other.startTime;
        durationMinutes = other.durationMinutes;
        problemIds = other.problemIds;
        participants = other.participants;
        leaderboard = other.leaderboard;
        isActive = other.isActive;

        return *this;
    }

Contest::~Contest()
    {
        // DynamicArray and Leaderboard handle their own cleanup seperately so mature enough to delete themselves Pround moment
}

// *****************
// CORE functions of this file related to contest took alot of time to fix this
// *****************

void Contest::start()
    {
        startTime = time(0);
        isActive  = true;

        cout << "[CONTEST] Started: " << name << "\n";
    }

void Contest::end()
{
    isActive = false;

    cout << "[CONTEST] Ended: " << name << "\n";
}

bool Contest::addProblem(const String& problemId)
    {
        if(problemIds.contains(problemId))
        {
            return false;
        }

        problemIds.add(problemId);
        return true;
    }

bool Contest::addParticipant(const String& username)
    {
        if(participants.contains(username))
        {
            return false;
        }

        participants.add(username);
        leaderboard.addParticipant(username);
        return true;
    }

int Contest::getRemainingTime() const
    {
        if(!isActive)
        {
            return 0;
        }

        time_t nowTime = time(0);
        int elapsed = (int)(nowTime - startTime);
        int totalSecs = durationMinutes * 60;
        int remaining = totalSecs - elapsed;

        if(remaining < 0)
        {
            return 0;
        }

        return remaining;
    }

bool Contest::isExpired() const
    {
        if(!isActive)
        {
            return false;
        }

        return getRemainingTime() == 0;
    }

bool Contest::isRunning() const
    {
        return isActive && !isExpired();
    }

void Contest::updateScore(const String& username, int points)

    {
        leaderboard.updateScore(username, points);
        leaderboard.sortByScore();
    }

int Contest::calculateScore(int timeTaken, int attemptNumber) const
    {
        // Base 20 points
        // Faster solve = more bonus (2 pts per minute saved)
        // Each wrong attempt before this costs 10 points
        // Minimum score is 10

        int totalSecs = durationMinutes * 60; 
        int timeBonus = ((totalSecs - timeTaken) / 60) * 2;
        int penalty = (attemptNumber - 1) * 10;
        int finalScore = 20 + timeBonus - penalty;

        if(finalScore < 10)
        {
            finalScore = 10;
        }

        return finalScore;
    }

// *****************
// getter functions 
// *****************

String Contest::getContestId() const
    {
        return contestId;
    }

String Contest::getName() const
    {
        return name;
    }

String Contest::getCreatedBy() const
    {
        return createdBy;
    }

int Contest::getDuration() const
    {
        return durationMinutes;
    }

bool Contest::getIsActive() const
    {
        return isActive;
    }

int Contest::getProblemCount() const
    {
        return problemIds.getSize();
    }

int Contest::getParticipantCount() const
    {
        return participants.getSize();
    }

String Contest::getProblemId(int index) const
    {
        if((index<0) || (index>=problemIds.getSize()))
        {
            return String("");
        }

        return problemIds.get(index);
    }

Leaderboard Contest::getLeaderboard() const
    {
        return leaderboard;
    }

// *****************
// Serialize
// *****************
// purpose of this function is to convert the entire contest object into a string format that can be saved to a file. It includes all the contest details, problem IDs, participants, and the leaderboard data.
// format ive followed is aimple and custom a=, you could check thme in the file 

String Contest::serialize() const
    {
        String result = contestId+ String("|") + name + String("|") + createdBy+ String("|") + String::fromInt((int)startTime) + String("|") + String::fromInt(durationMinutes)  + String("|") + String(isActive ? "1" : "0")+ String("\n");

        result.append("PROBLEMS:");

        for(int i=0; i<problemIds.getSize(); i++)
        {
            if(i>0)
            {
                result.append("|");
            }

            result.append(problemIds.get(i));
        }

        result.append("\n");

        result.append("PARTICIPANTS:");

        for(int i=0; i<participants.getSize(); i++)
        {
            if(i>0)
            {
                result.append("|");
            }

            result.append(participants.get(i));
        }

        result.append("\n");

        result.append("LEADERBOARD:");

        result.append(leaderboard.serialize());
        result.append("\n");

        return result;
    }

// *****************
// deserialize
// purpose of this function is to take the string data from the file and reconstruct the Contest object
// 
// LEADERBOARD line restores all scores properly
// *****************

void Contest::deserialize(const String& data)
    {
        int lineCount = 0;
        String* lines = data.split('\n', lineCount);

        for(int i=0; i<lineCount; i++)
        {
            String line = lines[i].trim();

            if(line.isEmpty())
            {
                continue;
            }

            if(i == 0)
            {
                int fieldCount = 0;
                String* fields = line.split('|', fieldCount);

                if(fieldCount >= 1) 
                {
                    contestId = fields[0];
                }
                if(fieldCount >= 2)
                {
                    name = fields[1];
                }
                if(fieldCount >= 3) 
                {
                    createdBy = fields[2];
                }
                if(fieldCount >= 4) 
                {
                    startTime = (time_t)fields[3].toInt();
                }
                if(fieldCount >= 5) 
                {
                    durationMinutes = fields[4].toInt();
                }
                if(fieldCount >= 6) 
                {
                    isActive = (fields[5].toInt() == 1);
                }

                delete[] fields;
            }
            else if(line.startsWith("PROBLEMS:"))
            {
                String probData = line.substring(9, line.length() - 9);

                if(!probData.isEmpty())
                {
                    int pCount = 0;
                    String* pids = probData.split('|', pCount);

                    for(int j=0; j<pCount; j++)
                    {
                        if(!pids[j].isEmpty())
                        {
                            problemIds.add(pids[j]);
                        }
                    }

                    delete[] pids;
                }
            }
            else if(line.startsWith("PARTICIPANTS:"))
            {
                String partData = line.substring(13, line.length() - 13);

                if(!partData.isEmpty())
                {
                    int pCount = 0;
                    String* parts = partData.split('|', pCount);

                    for(int j=0; j<pCount; j++)
                    {
                        if(!parts[j].isEmpty())
                        {
                            // Only add to participants list
                            // NOT to leaderboard  that is handled below
                            participants.add(parts[j]);
                        }
                    }

                    delete[] parts;
                }
            }
            else if(line.startsWith("LEADERBOARD:"))
            {
                String lbData = line.substring(12, line.length() - 12);

                // This fully restores all scores and solved counts
                leaderboard.deserialize(lbData);
            }
        }

        delete[] lines;
    }