// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: Leaderboard.cpp

// Implementation of Leaderboard class.
// Scores track ho rahe hain manually managed
// arrays mein. Bubble sort use kiya hai kyunke
// STL sort allowed nahi hai.
//
// Serialize format:
// count|user1|score1|solved1|user2|score2|solved2...
//
// RELATIONS:
// Needs: string.h, Leaderboard.h
//  Used by: Contest.cpp
//  Server.cpp reads serialized data for JSON response
// relation with other file  is associated with Contest.cpp because Leaderboard is a member of Contest and Server.cpp reads the serialized data of Leaderboard to build JSON response for the frontend.
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "Leaderboard.h"
#include <iostream>

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// private helper to resize arrays when full
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

void Leaderboard::resize()
    {
        int newCap = capacity *2;
        String* newNames = new String[newCap];
        int* newScores = new int[newCap];
        int*newSolved = new int[newCap];

        for(int i=0; i<participantCount; i++)
        {
            newNames[i] = usernames[i];
            newScores[i] = scores[i];
            newSolved[i] = problemsSolved[i];
        }

        delete[] usernames;
        delete[] scores;
        delete[] problemsSolved;

        usernames = newNames;
        scores = newScores;
        problemsSolved = newSolved;
        capacity = newCap;
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// constructor and destructor
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

Leaderboard::Leaderboard()
    {
        capacity = 8; // no of people who can participate in a contest at the max is 8 because of this line :P
        participantCount = 0;
        usernames = new String[capacity];
        scores = new int[capacity];
        problemsSolved = new int[capacity];

        for(int i=0; i<capacity; i++)
        {
            scores[i] = 0;

            problemsSolved[i] = 0;
        }
    }

Leaderboard::Leaderboard(const Leaderboard& other)
    {
        capacity = other.capacity;
        participantCount = other.participantCount;
        usernames = new String[capacity];
        scores = new int[capacity];
        problemsSolved = new int[capacity];

        for(int i=0; i<participantCount; i++)
        {
            usernames[i]= other.usernames[i];
            scores[i] = other.scores[i];
            problemsSolved[i] = other.problemsSolved[i];
        }
    }

Leaderboard& Leaderboard::operator=(const Leaderboard& other)
    {
        if(this == &other)
        {
            return *this;
        }

        delete[] usernames;
        delete[] scores;
        delete[] problemsSolved;

        capacity = other.capacity;
        participantCount = other.participantCount;
        usernames = new String[capacity];
        scores = new int[capacity];
        problemsSolved = new int[capacity];

        for(int i=0; i<participantCount; i++)
        {

            usernames[i] = other.usernames[i];
            scores[i] = other.scores[i];
            problemsSolved[i] = other.problemsSolved[i];

        }

        return *this;
    }

Leaderboard::~Leaderboard()
    {
        delete[] usernames;
        delete[] scores;
        delete[] problemsSolved;

        usernames = nullptr;
        scores = nullptr;
        problemsSolved = nullptr;
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// core function
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

void Leaderboard::addParticipant(const String& username)
    {
        if(hasParticipant(username))
        {
            return;
        }

        if(participantCount == capacity)
        {
            resize();
        }

        usernames[participantCount] = username;
        scores[participantCount] = 0;
        problemsSolved[participantCount] = 0;

        participantCount++;

    }

void Leaderboard::updateScore(const String& username, int points)
    {
        for(int i=0; i<participantCount; i++)
        {
            if((usernames[i]) == (username))
            {
                scores[i] = scores[i]+ points;
                problemsSolved[i] = problemsSolved[i]+ 1;

                return;
            }
        }
    }
// Bubble sort — highest score first (bonus tou bantai hai na :P)
void Leaderboard::sortByScore()
    {
        // Bubble sort — highest score first
        for(int i=0; i<participantCount - 1; i++)
        {
            for(int j=0; j<participantCount - i - 1; j++)
            {
                if(scores[j] < scores[j + 1])
                {
                    // Swap scores
                    int tempScore = scores[j];
                    scores[j] = scores[j + 1];
                    scores[j + 1] = tempScore;

                    // Swap solved counts
                    int tempSolved = problemsSolved[j];
                    problemsSolved[j] = problemsSolved[j + 1];
                    problemsSolved[j + 1] = tempSolved;

                    // Swap usernames
                    String tempName = usernames[j];
                    usernames[j] = usernames[j + 1];
                    usernames[j + 1] = tempName;
                }
            }
        }
    }

int Leaderboard::getRank(const String& username) const
    {
        for(int i=0; i<participantCount; i++)
        {
            if(usernames[i] == username)
            {
                return i + 1;
            }
        }

        return -1;
    }

int Leaderboard::getParticipantCount() const
    {
        return participantCount;
    }

bool Leaderboard::hasParticipant(const String& username) const
    {
        for(int i=0; i<participantCount; i++)
        {
            if(usernames[i] == username)
            {
                return true;
            }
        }

        return false;
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// gettter
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Leaderboard::getUsername(int index) const
    {
        if((index < 0) || (index >= participantCount))
        {
            return String("");
        }

        return usernames[index];
    }

int Leaderboard::getScore(int index) const
    {
        if((index<0) || (index>=participantCount))
        {
            return 0;
        }

        return scores[index];
    }

int Leaderboard::getProblemsSolved(int index) const
    {
        if((index<0) || (index>=participantCount))
        {
            return 0;
        }

        return problemsSolved[index];
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// SERIALIZE AND DESERIALIZE
// Format: count|user1|score1|solved1|user2|score2|solved2...
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

String Leaderboard::serialize() const
    {
        String result = String::fromInt(participantCount);

        for(int i=0; i<participantCount; i++)
        {
            result.append("|");
            result.append(usernames[i]);
            result.append("|");
            result.append(String::fromInt(scores[i]));
            result.append("|");
            result.append(String::fromInt(problemsSolved[i]));
        }

        return result;
    }

void Leaderboard::deserialize(const String& data)
    {
        if(data.isEmpty())
        {
            return;
        }

        int partCount = 0;
        String* parts = data.split('|', partCount);

        if(partCount < 1)
        {
            delete[] parts;
            return;
        }

        int count = parts[0].toInt();

        for(int i=0; i<count; i++)
        {
            int baseIndex= 1+ (i* 3);

            if((baseIndex + 2) < partCount)
            {
                addParticipant(parts[baseIndex]);

                int slot = participantCount - 1;
                scores[slot] = parts[baseIndex + 1].toInt();
                problemsSolved[slot] = parts[baseIndex + 2].toInt();
            }
        }

        delete[] parts;
    }