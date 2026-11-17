
// COS30008, Problem Set 4, Problem 2, 2022

#pragma once

#include "BinaryTreeNode.h"

#include <stdexcept>

// Problem 3 requirement
template<typename T>
class BinarySearchTreeIterator;

template<typename T>
class BinarySearchTree
{
private:

    using BNode = BinaryTreeNode<T>;
    using BTreeNode = BNode*;

    BTreeNode fRoot;
    
public:

    BinarySearchTree();

    ~BinarySearchTree();

    bool empty() const;
    size_t height() const;
    
    bool insert( const T& aKey );
    bool remove( const T& aKey );

	// Problem 3 methods
    
    using Iterator = BinarySearchTreeIterator<T>;

    // Allow iterator to access private member variables
    friend class BinarySearchTreeIterator<T>;

    Iterator begin() const;
    Iterator end() const;
};
// problem 2 & 3 implement
template<typename T>
inline BinarySearchTree<T>::BinarySearchTree()
    : fRoot(&BNode::NIL)
{
}

template<typename T>
inline BinarySearchTree<T>::~BinarySearchTree()
{
    if (!empty())
    {
        delete fRoot;
    }
}

template<typename T>
inline bool BinarySearchTree<T>::empty() const
{
    return fRoot->empty();
}

template<typename T>
inline size_t BinarySearchTree<T>::height() const
{
    return fRoot->height();
}

template<typename T>
inline bool BinarySearchTree<T>::insert(const T& aKey)
{
    if (empty())
    {
        fRoot = new BNode(aKey);
        return true;
    }

    return fRoot->insert(aKey);
}

template<typename T>
inline bool BinarySearchTree<T>::remove(const T& aKey)
{
    if (empty())
    {
        return false;
    }

    if (fRoot->leaf() && fRoot->key == aKey)
    {
        delete fRoot;
        fRoot = &BNode::NIL;
        return true;
    }

    return fRoot->remove(aKey, &BNode::NIL);
}
// PS3
template<typename T>
inline typename BinarySearchTree<T>::Iterator
BinarySearchTree<T>::begin() const
{
    return Iterator(*this);
}

template<typename T>
inline typename BinarySearchTree<T>::Iterator
BinarySearchTree<T>::end() const
{
    return Iterator(*this).end();
}