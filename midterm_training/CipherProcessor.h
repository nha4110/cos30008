#pragma once

#include <string>
#include <iostream>
#include <cctype>
#include <cassert>
using namespace std;
template<typename T>
class CipherIterator;

template<typename T>
class CipherProcessor
{
private:
    T* fData;            // Dynamic heap array
    size_t fCapacity;    // Maximum capacity
    size_t fSize;        // Current element count
    std::string fToken;  // Processed string token

    // Preprocessing helper: keeps only alphanumeric characters and uppercase
	std::string cleanToken(const std::string& aInput) noexcept;

public:
    // Constructor: allocates heap, initializes size, cleans token
    CipherProcessor(const std::string& aToken, size_t aCapacity) noexcept ;

    // Destructor: cleans up heap memory
    virtual ~CipherProcessor();


    // Collection management: adds element if space permits
    bool add(const T& aElement) noexcept;

    // Getters
    size_t size() const noexcept;
    std::string getToken() const noexcept;

    // Indexer operators (read/write and read-only)
    T& operator[](size_t aIndex);
    const T& operator[](size_t aIndex) const;


    // Comparison operators
    bool operator==(const CipherProcessor& aOther) const noexcept;
    bool operator!=(const CipherProcessor& aOther) const noexcept;

    // Higher-order lambda method
    template<typename Operation>
    void foreach(Operation aOperation) const;

    // Iterator factory methods
    CipherIterator<T> begin() const noexcept;
    CipherIterator<T> end() const noexcept;

    friend class CipherIterator<T>;
};

// Forward Iterator Class
template<typename T>
class CipherIterator
{
private:
    const CipherProcessor<T>& fCollection;
    size_t fIndex;

public:
    CipherIterator(const CipherProcessor<T>& aCollection, size_t aIndex = 0) noexcept;

    const T& operator*() const noexcept;
    CipherIterator& operator++() noexcept;       // Prefix
    CipherIterator operator++(int) noexcept;    // Postfix

    bool operator==(const CipherIterator& aOther) const noexcept;
    bool operator!=(const CipherIterator& aOther) const noexcept;
};