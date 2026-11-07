#pragma once

template<typename T, int CAPACITY = 100>
class List
{
private:
    T fElements[CAPACITY]; // storage for elements
    int fSize;             // current number of elements

public:
    // Constructor
    List();

    // Adds an element to the list, returns true if successful
    bool add(const T& aElement);

    // Returns the current size of the list
    int size() const;

    // Indexer operator[] for read-write access
    T& operator[](int aIndex);

    // Indexer operator[] for read-only access
    const T& operator[](int aIndex) const;

    // Higher-order method: applies a lambda or function object to each element
    template<typename Operation>
    void foreach(Operation aOperation) const;
};