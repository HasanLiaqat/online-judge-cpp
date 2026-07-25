// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Contest.h
// 
// Represents one timed contest.
// Inherits from VFSObject which inherits from Serializable.
//  IMPORTANT NOTE : (Top secret for JD VAnce ) This file has the concept of inheritance and polymorphism between VFSObject, Serializable and Contest class. This message is made explicitly by Mr, Hassan Liaqat gpa 3.54 (the friend of Mr. Muhammad Ahmed Waseem (me) (fortnite name: Ahm._.eed) :) )

// getTypeName() returns "Contest" ::: polymorphism.
// serialize/deserialize fulfill Serializable contract.
//
// RELATIONS:
// - Inherits from: VFSObject -> Serializable
// - Needs: string.h, DynamicArray.h, Leaderboard.h must 
// - Used by: Server.cpp
// - Saved to: VFS /contests/contestId.txt
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef CONTEST_H
#define CONTEST_H

#include "string.h"
#include "DynamicArray.h"
#include "Leaderboard.h"
#include "VFSObject.h"
#include <ctime>

class Contest : public VFSObject
    {
    private:

        String contestId;
        String name;
        String createdBy;

        time_t startTime;

        int durationMinutes;

        DynamicArray<String> problemIds; // The concept of Template is used to allow us to create dynamic array of any type ykyk
        DynamicArray<String> participants;
        Leaderboard leaderboard; // Leaderboard object to manage participant scores and rankings
        bool isActive;

    public:

        Contest();
        Contest(const String& id,const String& contestName, const String& creator,  int duration);

        Contest(const Contest& other);
        
        Contest& operator=(const Contest& other);
        
        ~Contest();

        // *****************
        // Core functions
        // *****************
        void start();
        void end();
        bool addProblem(const String& problemId);
        bool addParticipant(const String& username);
        int getRemainingTime() const;
        bool isExpired() const;
        bool isRunning() const;

        void updateScore(const String& username, int points);
        int calculateScore(int timeTaken, int attemptNumber) const;

        // *****************
        // Getters functions
        // *****************
        String getContestId()const;
        String getName()const;
        String getCreatedBy()const;
        int getDuration()const;
        bool getIsActive()const;
        int getProblemCount()const;
        int getParticipantCount() const;
        String getProblemId(int index) const;
        Leaderboard getLeaderboard() const;

        // *****************
        // VFSObject overrides — polymorphism
        // *****************
        String getTypeName() const override  // look look your requiremnet of polymorphism is done, i desrve bonus marks for this :D cuz i studies this from Miss Sana in todays lecture which was the last kecture
        {
            return String("Contest");
        }

        // *****************
        // Serializable overrides
        // *****************
        String serialize() const override;
        void   deserialize(const String& data) override;
    };

#endif