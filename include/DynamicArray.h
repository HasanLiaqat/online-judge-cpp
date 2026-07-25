// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// FILE: DynamicArray.h
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>
// This is basically our own vector since STL is not allowed.
// Whenever we need a list anywhere in the project, this
// class will be used instead of vector.
//
// Simple idea — ek array hai jo full hone par
// automatically double ho jata hai. Thats it.
//
// Problem testcases, contest participants, anything
// that needs a list goes through this class.
//
// Its a template so one class works for String, int,
// TestCase or any other type we need.
//
// No seperate .cpp file for this one because thats
// just how template classes work in C++, full code
// has to be in the header file itself.
// <<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>

#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <iostream>

template <typename T>
// Template is used for different data types but inside the same class structure. T is a placeholder for the actual type (like String, int, etc.) that will be specified when creating an object of DynamicArray.
// explain to me by sir sheryar ,from department of CSS, i took a CS class with my friend as he allows anyone took his class such an OG teacher and not to forget to mention out lab LD too
class DynamicArray
{
    private:

        T* arr;
        int size;
        int cap;

        // *****************************************************
        // Internal — doubles the capacity when array is full
        // *****************************************************
        void resize()
        {
            int newCap = cap * 2;
            T* newArr  = new T[newCap];

            for(int i=0; i<size; i++)
            {
                newArr[i] = arr[i];
            }

            delete[] arr;
            arr = newArr;
            cap = newCap;
        }

    public:

        // *****************************************************
        // Constructor — starts with capacity of 4 (initial value cuz my lucky number is 7)
        // *****************************************************
        DynamicArray()
        {
            cap  = 7;
            size = 0;
            arr = new T[cap];
        }

        // *****************************************************
        // Copy Constructor
        // *****************************************************
        DynamicArray(const DynamicArray& other)
        {
            cap  = other.cap;
            size = other.size;
            arr  = new T[cap];

            for(int i=0; i<size; i++)
            {
                arr[i] = other.arr[i];
            }
        }

        // *****************************************************
        // Assignment operator , favourite concept of mine from the whole OOP course
        // *****************************************************
        DynamicArray& operator=(const DynamicArray& other)
        {
            if(this == &other)
            {
                return *this;
            }

            delete[] arr;

            cap  = other.cap;
            size = other.size;
            arr  = new T[cap];

            for(int i=0; i<size; i++)
            {
                arr[i] = other.arr[i];
            }

            return *this;
        }

        // *****************************************************
        // Destructor — memory free karta hai
        // *****************************************************
        ~DynamicArray()
        {
            delete[] arr;
            arr = nullptr;
            size = 0;
            cap = 0;
        }

        // *****************************************************
        // Add item at the end
        // *****************************************************
        void add(const T& item)
        {
            if(size == cap)
            {
                resize();
            }

            arr[size] = item;
            size++;
        }

        // *****************************************************
        // Remove item at a specific index
        // Baaki sab ko ek position peeche shift karta hai
        // *****************************************************
        void remove(int index)
        {
            if((index<0) || (index>=size))
            {
                return;
            }

            for(int i = index; i<size - 1; i++)
            {
                arr[i] = arr[i + 1];
            }

            size--;
        }

        // *****************************************************
        // Get item at index
        // *****************************************************
        T& get(int index)
        {
            return arr[index];
        }

        // *****************************************************
        // Get item at index — const version
        // *****************************************************
        const T& get(int index) const
        {
            return arr[index];
        }

        // *****************************************************
        // operator[] — arr[i] ki tarah use kar sakte hain
        // *****************************************************
        T& operator[](int index)
        {
            return arr[index];
        }

        const T& operator[](int index) const
        {
            return arr[index];
        }

        // *****************************************************
        // Current number of items stored
        // *****************************************************
        int getSize() const
        {
            return size;
        }

        // *****************************************************
        // Check if array is empty
        // *****************************************************
        bool isEmpty() const
        {
            return size == 0;
        }

        // *****************************************************
        // Clear everything — size zero par reset
        // *****************************************************
        void clear()
        {
            size = 0;
        }

        // *****************************************************
        // Check if a specific item exists
        // T must have operator== defined for this to work
        // *****************************************************
        bool contains(const T& item) const
        {
            for(int i=0; i<size; i++)
            {
                if(arr[i] == item)
                {
                    return true;
                }
            }

            return false;
        }
};

#endif