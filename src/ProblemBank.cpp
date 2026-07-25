// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: ProblemBank.cpp
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// Seeds 30 problems into VFS at startup.
// 10 Easy (001-010), 10 Medium (011-020), 10 Hard (021-030)
// Split into 3 logical groups of difficulty for contests.
//
// Format per problem file:
//   id|title|difficulty|timeLimit|memLimit|creator
//   DESC:description text
//   TC:input|expectedOutput
//
// createProblem() checks vfs->exists() first so
// already seeded problems are never overwritten.
// This file also save the test cases for each problem in the format that Judge.cpp expects,
// RELATIONS:
// - Needs: string.h, VFS.h, Problem.h, ProblemBank.h
// - Used by: main.cpp only
// - Writes to: /problems/001.txt .. /problems/030.txt
// - Judge.cpp and Server.cpp read from these paths
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

#include "ProblemBank.h"
#include <iostream>

using namespace std;

ProblemBank::ProblemBank(VFS* vfsPtr)
    {
        vfs = vfsPtr;
    }

ProblemBank::~ProblemBank()
    {
        vfs = nullptr;
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// PRIVATE HELPER
// Builds Problem object and saves to VFS
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

void ProblemBank::createProblem(const String& id,const String& title, const String& description, const String& difficulty,int timeLimit,int memLimit,const String& creator, String* inputs, String* outputs, int tcCount) const
    {
        String path = String("/problems/") + id + String(".txt");

        if((*vfs).exists(path))
        {
            return;
        }

        Problem p(id, title, description, difficulty,timeLimit,memLimit, creator);

        for(int i=0; i<tcCount; i++)
        {
            p.addTestCase(inputs[i], outputs[i]);
        }

        (*vfs).createFile(path, p.serialize());
    }

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// INITIALIZE — 30 problems total
// Group A: Easy   001-010
// Group B: Medium 011-020
// Group C: Hard   021-030
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

void ProblemBank::initialize() const
    {
        // 
        // GROUP A  EASY (001 - 010)
        // 

        // 001  Sum of Two Numbers
        {
            String in[3], out[3];
            in[0] = String("3 5");    out[0] = String("8");
            in[1] = String("10 20");  out[1] = String("30");
            in[2] = String("0 0");    out[2] = String("0");
            createProblem(String("001"), String("Sum of Two Numbers"),
                String("Given two integers A and B, print their sum."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 002  Reverse a Number
        {
            String in[3], out[3];
            in[0] = String("1234");  out[0] = String("4321");
            in[1] = String("100");   out[1] = String("1");
            in[2] = String("9");     out[2] = String("9");
            createProblem(String("002"), String("Reverse a Number"),
                String("Given an integer N, print its digits in reverse order."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 003  Even or Odd
        {
            String in[3], out[3];
            in[0] = String("4");  out[0] = String("Even");
            in[1] = String("7");  out[1] = String("Odd");
            in[2] = String("0");  out[2] = String("Even");
            createProblem(String("003"), String("Even or Odd"),
                String("Given an integer N, print 'Even' if it is divisible by 2, otherwise print 'Odd'."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 004  Check Prime
        {
            String in[3], out[3];
            in[0] = String("7");   out[0] = String("Prime");
            in[1] = String("10");  out[1] = String("Not Prime");
            in[2] = String("2");   out[2] = String("Prime");
            createProblem(String("004"), String("Check Prime"),
                String("Given an integer N, print 'Prime' if it is a prime number, otherwise print 'Not Prime'."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 005  Absolute Value
        {
            String in[3], out[3];
            in[0] = String("-5");   out[0] = String("5");
            in[1] = String("3");    out[1] = String("3");
            in[2] = String("0");    out[2] = String("0");
            createProblem(String("005"), String("Absolute Value"),
                String("Given an integer N, print its absolute value."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 006  Max of Three
        {
            String in[3], out[3];
            in[0] = String("3 7 5");   out[0] = String("7");
            in[1] = String("10 2 8");  out[1] = String("10");
            in[2] = String("1 1 1");   out[2] = String("1");
            createProblem(String("006"), String("Max of Three"),
                String("Given three integers A, B, and C, print the largest of the three."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 007  Sum of Digits
        {
            String in[3], out[3];
            in[0] = String("123");   out[0] = String("6");
            in[1] = String("9");     out[1] = String("9");
            in[2] = String("1001");  out[2] = String("2");
            createProblem(String("007"), String("Sum of Digits"),
                String("Given an integer N, print the sum of its digits."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 008  Count Digits
        {
            String in[3], out[3];
            in[0] = String("12345");  out[0] = String("5");
            in[1] = String("9");      out[1] = String("1");
            in[2] = String("1000");   out[2] = String("4");
            createProblem(String("008"), String("Count Digits"),
                String("Given an integer N, print the total number of digits it contains."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 009  Multiply Two Numbers
        {
            String in[3], out[3];
            in[0] = String("3 4");    out[0] = String("12");
            in[1] = String("0 100");  out[1] = String("0");
            in[2] = String("7 8");    out[2] = String("56");
            createProblem(String("009"), String("Multiply Two Numbers"),
                String("Given two integers A and B, print their product."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // 010  Power of Two
        {
            String in[3], out[3];
            in[0] = String("8");   out[0] = String("Yes");
            in[1] = String("10");  out[1] = String("No");
            in[2] = String("1");   out[2] = String("Yes");
            createProblem(String("010"), String("Power of Two"),
                String("Given an integer N, print 'Yes' if it is a power of 2, otherwise print 'No'."),
                String("Easy"), 5, 256, String("admin"), in, out, 3);
        }

        // <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>
        // GROUP B  MEDIUM (011 - 020)
        // 

        // 011  Fibonacci Series
        {
            String in[3], out[3];
            in[0] = String("5");  out[0] = String("0 1 1 2 3");
            in[1] = String("7");  out[1] = String("0 1 1 2 3 5 8");
            in[2] = String("1");  out[2] = String("0");
            createProblem(String("011"), String("Fibonacci Series"),
                String("Given N, print the first N Fibonacci numbers separated by spaces, starting from 0."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 012  Palindrome Check
        {
            String in[3], out[3];
            in[0] = String("racecar");  out[0] = String("Palindrome");
            in[1] = String("hello");    out[1] = String("Not Palindrome");
            in[2] = String("madam");    out[2] = String("Palindrome");
            createProblem(String("012"), String("Palindrome Check"),
                String("Given a string, print 'Palindrome' if it reads the same forwards and backwards, otherwise print 'Not Palindrome'."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 013  GCD of Two Numbers
        {
            String in[3], out[3];
            in[0] = String("12 8");    out[0] = String("4");
            in[1] = String("100 75");  out[1] = String("25");
            in[2] = String("7 5");     out[2] = String("1");
            createProblem(String("013"), String("GCD of Two Numbers"),
                String("Given two integers A and B, print their Greatest Common Divisor."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 014  LCM of Two Numbers
        {
            String in[3], out[3];
            in[0] = String("4 6");    out[0] = String("12");
            in[1] = String("3 5");    out[1] = String("15");
            in[2] = String("7 14");   out[2] = String("14");
            createProblem(String("014"), String("LCM of Two Numbers"),
                String("Given two integers A and B, print their Least Common Multiple."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 015  Count Vowels
        {
            String in[3], out[3];
            in[0] = String("hello");   out[0] = String("2");
            in[1] = String("aeiou");   out[1] = String("5");
            in[2] = String("rhythm");  out[2] = String("0");
            createProblem(String("015"), String("Count Vowels"),
                String("Given a lowercase string, print the number of vowels (a, e, i, o, u) it contains."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 016  Reverse a String
        {
            String in[3], out[3];
            in[0] = String("hello");   out[0] = String("olleh");
            in[1] = String("abcde");   out[1] = String("edcba");
            in[2] = String("a");       out[2] = String("a");
            createProblem(String("016"), String("Reverse a String"),
                String("Given a string, print it reversed."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 017  Sum of Array
        {
            String in[3], out[3];
            in[0] = String("5~1 2 3 4 5");   out[0] = String("15");
            in[1] = String("3~10 20 30");     out[1] = String("60");
            in[2] = String("4~0 0 0 1");      out[2] = String("1");
            createProblem(String("017"), String("Sum of Array"),
                String("Given N integers on the second line, print their sum. First line contains N."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 018  Min of Array
        {
            String in[3], out[3];
            in[0] = String("5~3 1 4 1 5");   out[0] = String("1");
            in[1] = String("3~7 2 9");        out[1] = String("2");
            in[2] = String("4~10 20 5 8");    out[2] = String("5");
            createProblem(String("018"), String("Minimum of Array"),
                String("Given N integers on the second line, print the smallest value. First line contains N."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 019  String Length
        {
            String in[3], out[3];
            in[0] = String("hello");   out[0] = String("5");
            in[1] = String("a");       out[1] = String("1");
            in[2] = String("abcdef");  out[2] = String("6");
            createProblem(String("019"), String("String Length"),
                String("Given a string, print its length."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 020  Is Armstrong Number
        {
            String in[3], out[3];
            in[0] = String("153");  out[0] = String("Yes");
            in[1] = String("10");   out[1] = String("No");
            in[2] = String("371");  out[2] = String("Yes");
            createProblem(String("020"), String("Armstrong Number"),
                String("Given a 3-digit integer N, print 'Yes' if it is an Armstrong number (sum of cubes of digits equals N), otherwise print 'No'."),
                String("Medium"), 5, 256, String("admin"), in, out, 3);
        }

        // 
        // GROUP C HARD (021 - 030)
        // 

        // 021  Factorial using Recursion
        {
            String in[3], out[3];
            in[0] = String("5");  out[0] = String("120");
            in[1] = String("0");  out[1] = String("1");
            in[2] = String("7");  out[2] = String("5040");
            createProblem(String("021"), String("Factorial Recursion"),
                String("Given N, print the factorial of N. You must use recursion in your solution."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 022  Binary Search
        {
            String in[3], out[3];
            in[0] = String("5~1 3 5 7 9~5");   out[0] = String("Found at index 2");
            in[1] = String("5~1 3 5 7 9~4");   out[1] = String("Not Found");
            in[2] = String("5~2 4 6 8 10~8");  out[2] = String("Found at index 3");
            createProblem(String("022"), String("Binary Search"),
                String("Given a sorted array of N integers and a target value, print 'Found at index X' if found or 'Not Found' otherwise. First line is N, second line is the array, third line is the target."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 023  Bubble Sort
        {
            String in[3], out[3];
            in[0] = String("5~5 3 1 4 2");  out[0] = String("1 2 3 4 5");
            in[1] = String("3~9 1 5");       out[1] = String("1 5 9");
            in[2] = String("4~4 3 2 1");     out[2] = String("1 2 3 4");
            createProblem(String("023"), String("Bubble Sort"),
                String("Given N integers, sort them using bubble sort and print the sorted array. First line is N, second line is the array."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 024  Count Primes up to N
        {
            String in[3], out[3];
            in[0] = String("10");  out[0] = String("4");
            in[1] = String("20");  out[1] = String("8");
            in[2] = String("2");   out[2] = String("1");
            createProblem(String("024"), String("Count Primes"),
                String("Given N, print the count of prime numbers from 1 to N (inclusive)."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 025  Second Largest in Array
        {
            String in[3], out[3];
            in[0] = String("5~3 1 4 1 5");   out[0] = String("4");
            in[1] = String("4~10 20 5 8");    out[1] = String("10");
            in[2] = String("3~7 7 7");        out[2] = String("7");
            createProblem(String("025"), String("Second Largest"),
                String("Given N integers, print the second largest value. If all values are equal, print the same value. First line is N, second line is the array."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 026  Reverse Array
        {
            String in[3], out[3];
            in[0] = String("5~1 2 3 4 5");   out[0] = String("5 4 3 2 1");
            in[1] = String("3~7 8 9");        out[1] = String("9 8 7");
            in[2] = String("1~42");           out[2] = String("42");
            createProblem(String("026"), String("Reverse Array"),
                String("Given N integers, print them in reverse order. First line is N, second line is the array."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 027  Check Perfect Number
        {
            String in[3], out[3];
            in[0] = String("6");    out[0] = String("Perfect");
            in[1] = String("12");   out[1] = String("Not Perfect");
            in[2] = String("28");   out[2] = String("Perfect");
            createProblem(String("027"), String("Perfect Number"),
                String("Given an integer N, print 'Perfect' if the sum of its proper divisors equals N, otherwise print 'Not Perfect'."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 028  Matrix Diagonal Sum
        {
            String in[3], out[3];
            in[0] = String("2~1 2~3 4");         out[0] = String("5");
            in[1] = String("3~1 2 3~4 5 6~7 8 9");  out[1] = String("15");
            in[2] = String("1~7");                  out[2] = String("7");
            createProblem(String("028"), String("Matrix Diagonal Sum"),
                String("Given an N x N matrix, print the sum of its main diagonal elements. First line is N, followed by N lines each with N integers."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 029  String Frequency
        {
            String in[3], out[3];
            in[0] = String("hello~l");   out[0] = String("2");
            in[1] = String("aabbcc~a");  out[1] = String("2");
            in[2] = String("xyz~a");     out[2] = String("0");
            createProblem(String("029"), String("Character Frequency"),
                String("Given a string on the first line and a character on the second line, print how many times that character appears in the string."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        // 030  Selection Sort
        {
            String in[3], out[3];
            in[0] = String("5~64 25 12 22 11");  out[0] = String("11 12 22 25 64");
            in[1] = String("4~3 2 1 4");          out[1] = String("1 2 3 4");
            in[2] = String("3~5 5 5");             out[2] = String("5 5 5");
            createProblem(String("030"), String("Selection Sort"),
                String("Given N integers, sort them using selection sort and print the sorted array. First line is N, second line is the array."),
                String("Hard"), 5, 256, String("admin"), in, out, 3);
        }

        cout << "ProblemBank ready — 30 problems loaded into VFS.\n";
        cout << "  <<<>>> Group A (Easy):   001-010<<<>>>\n";
        cout << "  <<<>>> Group B (Medium): 011-020<<<>>>\n";
        cout << "  <<<>>> Group C (Hard):   021-030<<<>>>\n";
    }