// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: String.cpp
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// This file contains the actual implementation of every
// function declared in String.h
//
// MEMORY RULE:
// Jab bhi naya data aaye — pehle purani memory delete karo,
// phir nai allocate karo. Yeh rule har function mein follow
// kiya gaya hai to avoid memory leaks.
//
// KEY IDEA:
// - data[] stores the actual characters
// - len = how many characters are currently stored
// - cap = how much memory is allocated total
// - Always keep data[len] = '\0' (null terminator)
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#include "string.h"
#include <iostream>

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// PRIVATE HELPERS
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

void String::allocate(int newCap)
{
    data = new char[newCap];
    cap  = newCap;
}

void String::copyFrom(const char* source, int length)
{
    for(int i = 0; i < length; i++)
    {
        data[i] = source[i];
    }

    data[length] = '\0';
    len = length;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// CONSTRUCTORS AND DESTRUCTOR
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

String::String()
{
    allocate(16);
    data[0] = '\0';
    len = 0;
}

String::String(const char* text)
{
    int textLen = 0;

    while(text[textLen] != '\0')
    {
        textLen++;
    }

    allocate(textLen + 1);
    copyFrom(text, textLen);
}

String::String(const String& other)
{
    allocate(other.cap);
    copyFrom(other.data, other.len);
}

String::~String()
{
    delete[] data;
    data = nullptr;
    len  = 0;
    cap  = 0;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// OPERATORS
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

String& String::operator=(const String& other)
{
    if(this == &other)
    {
        return *this;
    }

    delete[] data;
    allocate(other.cap);
    copyFrom(other.data, other.len);

    return *this;
}

String& String::operator=(const char* text)
{
    int textLen = 0;

    while(text[textLen] != '\0')
    {
        textLen++;
    }

    delete[] data;
    allocate(textLen + 1);
    copyFrom(text, textLen);

    return *this;
}

String String::operator+(const String& other) const
{
    int newLen = len + other.len;

    String result;
    delete[] result.data;
    result.allocate(newLen + 1);

    for(int i=0; i<len; i++)
    {
        result.data[i] = data[i];
    }

    for(int i=0; i<other.len; i++)
    {
        result.data[len + i] = other.data[i];
    }

    result.data[newLen] = '\0';
    result.len = newLen;

    return result;
}

String String::operator+(const char* text) const
{
    String temp(text);

    return *this + temp;
}

bool String::operator==(const String& other) const
{
    if(len != other.len)
    {
        return false;
    }

    for(int i=0; i<len; i++)
    {
        if(data[i] != other.data[i])
        {
            return false;
        }
    }

    return true;
}

bool String::operator==(const char* text) const
{
    String temp(text);

    return *this == temp;
}

bool String::operator!=(const String& other) const
{
    return !(*this == other);
}

char String::operator[](int index) const
{
    if(index<0 || index>=len)
    {
        return '\0';
    }

    return data[index];
}

std::ostream& operator<<(std::ostream& out, const String& s)
{
    for(int i=0; i<s.len; i++)
    {
        out << s.data[i];
    }

    return out;
}

std::istream& operator>>(std::istream& in, String& s)
{
    char buffer[2048];
    in >> buffer;
    s = buffer;

    return in;
}

// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// UTILITY FUNCTIONS
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

int String::length() const
{
    return len;
}

bool String::isEmpty() const
{
    return len == 0;
}

const char* String::toCStr() const
{
    return data;
}

int String::toInt() const
{
    int result = 0;
    int i = 0;
    bool negative = false;

    if(len > 0 && data[0] == '-')
    {
        negative = true;
        i = 1;
    }

    for(; i<len; i++)
    {
        if(data[i] >= '0' && data[i] <= '9')
        {
            result = result * 10 + (data[i] - '0');
        }
    }

    if(negative)
    {
        result = -result;
    }

    return result;
}

String String::fromInt(int num)
{
    if(num == 0)
    {
        return String("0");
    }

    char buffer[20];
    int i = 0;
    bool negative = false;

    if(num < 0)
    {
        negative = true;
        num = -num;
    }

    while(num > 0)
    {
        buffer[i] = '0' + (num % 10);
        i++;
        num = num / 10;
    }

    if(negative)
    {
        buffer[i] = '-';
        i++;
    }

    int start = 0;
    int end = i - 1;

    while(start < end)
    {
        char temp = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = temp;
        start++;
        end--;
    }

    buffer[i] = '\0';

    return String(buffer);
}

bool String::startsWith(const String& prefix) const
{
    if(prefix.len > len)
    {
        return false;
    }

    for(int i=0; i<prefix.len; i++)
    {
        if(data[i] != prefix.data[i])
        {
            return false;
        }
    }

    return true;
}

bool String::startsWith(const char* prefix) const
{
    String temp(prefix);

    return startsWith(temp);
}

int String::find(const String& target) const
{
    if(target.len > len)
    {
        return -1;
    }

    for(int i=0; i<=len - target.len; i++)
    {
        bool found = true;

        for(int j=0; j<target.len; j++)
        {
            if(data[i + j] != target.data[j])
            {
                found = false;
                break;
            }
        }

        if(found)
        {
            return i;
        }
    }

    return -1;
}

int String::find(const char* target) const
{
    String temp(target);

    return find(temp);
}

String* String::split(char separator, int& count) const
{
    count = 1;

    for(int i=0; i<len; i++)
    {
        if(data[i] == separator)
        {
            count++;
        }
    }

    String* pieces = new String[count];
    int pieceIndex = 0;
    int startIndex = 0;

    for(int i=0; i<=len; i++)
    {
        if(i == len || data[i] == separator)
        {
            int pieceLen = i - startIndex;
            char* buffer = new char[pieceLen + 1];

            for(int j=0; j<pieceLen; j++)
            {
                buffer[j] = data[startIndex + j];
            }

            buffer[pieceLen] = '\0';
            pieces[pieceIndex] = String(buffer);
            pieceIndex++;
            startIndex = i + 1;

            delete[] buffer;
        }
    }

    return pieces;
}

String String::trim() const
{
    int start = 0;
    int end = len - 1;

    while(start<len && data[start] == ' ')
    {
        start++;
    }

    while(end >= 0 && (data[end] == ' ' || data[end] == '\n' || data[end] == '\r'))
    {
        end--;
    }

    if(start > end)
    {
        return String("");
    }

    int newLen = end - start + 1;
    char* buffer = new char[newLen + 1];

    for(int i=0; i<newLen; i++)
    {
        buffer[i] = data[start + i];
    }

    buffer[newLen] = '\0';

    String result(buffer);
    delete[] buffer;

    return result;
}

String String::toLower() const
{
    String result(*this);

    for(int i=0; i<result.len; i++)
    {
        if(result.data[i] >= 'A' && result.data[i] <= 'Z')
        {
            result.data[i] = result.data[i] + 32;
        }
    }

    return result;
}

String String::substring(int start, int subLen) const
{
    if(start < 0 || start >= len || subLen <= 0)
    {
        return String("");
    }

    if(start + subLen > len)
    {
        subLen = len - start;
    }

    char* buffer = new char[subLen + 1];

    for(int i=0; i<subLen; i++)
    {
        buffer[i] = data[start + i];
    }

    buffer[subLen] = '\0';

    String result(buffer);
    delete[] buffer;

    return result;
}

void String::append(const String& other)
{
    *this = *this + other;
}

void String::append(const char* text)
{
    *this = *this + text;
}

void String::append(char c)
{
    char buffer[2];
    buffer[0] = c;
    buffer[1] = '\0';

    *this = *this + buffer;
}