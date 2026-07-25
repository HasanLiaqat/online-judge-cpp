// This class represents one input-output pair used for judging a solution.
//
// PURPOSE:
// Every problem contains multiple test cases.
// Each test case stores the input given to the program and the expected output.
// The judge runs the user’s program on each test case and compares results
// to decide if the solution is correct.
//
// CONNECTIONS:
// Problem class stores multiple TestCase objects (DynamicArray)
// Judge engine uses TestCase for evaluation
// VFS stores TestCase using serialized format
//
// SERIALIZE FORMAT:
// "input|expectedOutput"
//
// We assume input and expectedOutput will NOT contain the '|' character.
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#ifndef TESTCASE_H
#define TESTCASE_H

#include "string.h"

class TestCase
{
private:

    String input;
    String expectedOutput;

public:

    TestCase();
    TestCase(const String& inp, const String& expected);
    TestCase(const TestCase& other);
    TestCase& operator=(const TestCase& other);
    ~TestCase();

    const String& getInput() const;
    const String& getExpected() const;

    void setInput(const String& inp);
    void setExpected(const String& expected);

    String serialize() const;

    void deserialize(const String& data);
};

#endif