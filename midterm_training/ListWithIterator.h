// base on module 7: Linked Lists & Dynamic Memory
#pragma once

#include <iostream>

template<typename T>
class LinkedList
{
private:
    // Nested Node class for storing data and pointer to the next element
    class Node
    {
    public:
        T fValue;
        Node* fNext;

        // Constructor for Node
        Node(const T& aValue, Node* aNext = nullptr);
    };

    Node* fHead;  // Pointer to the first node in the list
    size_t fSize; // Number of elements in the list

public:
    // base on module 1 & 7: Constructor & Destructor
    LinkedList();
    virtual ~LinkedList();

    // base on module 4: Basic Operations
    void add(const T& aElement);
    size_t size() const;

    // base on module 4: Indexer operator (read-only)
    const T& operator[](size_t aIndex) const;

    // Stream operator for output
    template<typename U>
    friend std::ostream& operator<<(std::ostream& aOStream, const LinkedList<U>& aObject);
};