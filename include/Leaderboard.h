// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Leaderboard.h
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// This file tracks scores of all participants
// during a contest. Jab koi Accepted verdict
// aata hai, leaderboard update hoti hai.
//
// Sorting is done manually using bubble sort (Bonus tou banta hai yawr )
// because STL sort is not allowed.
//
// RELATIONS:
// - Needs: string.h
// - Used by: Contest.h
// - Updated by: Server.cpp when verdict is Accepted
// - Read by: Server.cpp to build leaderboard JSON
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include "string.h"

class Leaderboard
{
    private:

        String* usernames;
        int* scores;
        int* problemsSolved;
        int participantCount;
        int capacity;

        // *****************
        // Internal doubles capacity when full
        // *****************
        void resize();

    public:

        // *****************
        // constructor and destructor
        // *****************
        Leaderboard();
        Leaderboard(const Leaderboard& other);
        Leaderboard& operator=(const Leaderboard& other);
        ~Leaderboard();

        // *****************
        // Core functions 
        // *****************
        void addParticipant(const String& username);
        void updateScore(const String& username, int points);
        void sortByScore();
        int getRank(const String& username) const;
        int getParticipantCount()const;
        bool hasParticipant(const String& username)const;

        // *****************
        // Getters for individual entries
        // *****************
        String getUsername(int index)const;
        int getScore(int index) const;
        int getProblemsSolved(int index) const;

        // *****************
        // Storage functions
        // *****************
        String serialize()const;
        void   deserialize(const String& data);
};

#endif