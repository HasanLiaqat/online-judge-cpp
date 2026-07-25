// This file implements TestCase class functions
//
// PURPOSE:
// A TestCase is an input-output pair used by the judge system
// to evaluate a user's program.
//
// BASIC IDEA:
// input = data given to the program
// expectedOutput = correct result to compare against
//
// Getters return references to avoid unnecessary copying
// serialize() combines input and output into "input|expectedOutput"
// deserialize() splits the string and restores both fields
// Safe checks are used to avoid invalid or incomplete data
//
// MEMORY
// split() allocates memory on heap, so we always use delete[]
// to prevent memory leaks
//
// Is class ka kaam hai ke input aur expected output ko safely store karna, aur judge ke liye easily convert karna aur wapas read karna.

#include "TestCase.h"

TestCase::TestCase()
{
    input = String("");
    expectedOutput = String("");
}

TestCase::TestCase(const String& inp, const String& expected)
{
    input = inp;
    expectedOutput = expected;
}

TestCase::TestCase(const TestCase& other)
{
    input = other.input;
    expectedOutput = other.expectedOutput;
}

TestCase& TestCase::operator=(const TestCase& other)
{
    if(this == &other)
    {
        return *this;
    }

    input = other.input;
    expectedOutput = other.expectedOutput;

    return *this;
}

TestCase::~TestCase()
{
    // empty bcz string destructors handle all cleanup automatically
}

const String& TestCase::getInput() const
{
    return input;
}

const String& TestCase::getExpected() const
{
    return expectedOutput;
}

void TestCase::setInput(const String& inp)
{
    input = inp;
}

void TestCase::setExpected(const String& expected)
{
    expectedOutput = expected;
}

String TestCase::serialize() const
{
    return input + "|" + expectedOutput;
}

void TestCase::deserialize(const String& data)
{
    input = String("");
    expectedOutput = String("");

    int partCount = 0;
    String* parts = data.split('|', partCount);

    if(partCount >= 2)
    {
        input = parts[0];
        expectedOutput = parts[1];
    }

    delete[] parts;
}