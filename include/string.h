// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: String.h
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// This is our custom String class — std::string ki jagah
// yeh class poore project mein use hogi.
//


// PURPOSE:
// Manage a character array manually with full control
// over memory. Every text value in this project —
// usernames, paths, verdicts, everything — uses this.
//
// CONNECTIONS:
// - Used by literally every other file in the project
// - DynamicArray stores String objects
// - VFS uses String for paths and file content
// - Judge uses String for code and verdicts
//
// Ek baar sahi likh lo — baaki sab is par khara hoga.
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#ifndef STRING_H
#define STRING_H

#include <iostream>

class String
{
private:

    char* data;
    int len;
    int cap;

    void allocate(int newCap);
    void copyFrom(const char* source, int length);

public:

    // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
    // Constructors aur Destructor
    // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

    String();
    String(const char* text);
    String(const String& other);
    ~String();

    // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
    // Operators
    // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

    String& operator=(const String& other);
    String& operator=(const char* text);
    String operator+(const String& other) const;
    String operator+(const char* text) const;
    bool operator==(const String& other) const;
    bool operator==(const char* text) const;
    bool operator!=(const String& other) const;
    char operator[](int index) const;

    friend std::ostream& operator<<(std::ostream& out, const String& s);
    friend std::istream& operator>>(std::istream& in, String& s);

    // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
    // Utility Functions
    // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

    int length() const;
    bool isEmpty() const;
    const char* toCStr() const;
    int toInt() const;
    static String fromInt(int num);
    bool startsWith(const String& prefix) const;
    bool startsWith(const char* prefix) const;
    int find(const String& target) const;
    int find(const char* target) const;
    String* split(char separator, int& count) const;
    String trim() const;
    String toLower() const;
    String substring(int start, int subLen) const;
    void append(const String& other);
    void append(const char* text);
    void append(char c);
};

#endif