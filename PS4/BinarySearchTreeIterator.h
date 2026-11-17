
// COS30008, Problem Set 4, Problem 3, 2022

#pragma once

#include "BinarySearchTree.h"

#include <stack>

template<typename T>
class BinarySearchTreeIterator
{
private:
    
    using BSTree = BinarySearchTree<T>;
    using BNode = BinaryTreeNode<T>;
    using BTreeNode = BNode*;
    using BTNStack = std::stack<BTreeNode>;

    const BSTree& fBSTree;		// binary search tree
    BTNStack fStack;			// DFS traversal stack
    
    void pushLeft( BTreeNode aNode );
    
public:
    
    using Iterator = BinarySearchTreeIterator<T>;
    
    BinarySearchTreeIterator( const BSTree& aBSTree );

    const T& operator*() const;
    Iterator& operator++();
    Iterator operator++(int);
    bool operator==( const Iterator& aOtherIter ) const;
    bool operator!=( const Iterator& aOtherIter ) const;
    
    Iterator begin() const;
    Iterator end() const;
};
// problem 3 implement
template<typename T>
inline void BinarySearchTreeIterator<T>::pushLeft(BTreeNode aNode)
{
    while (!aNode->empty())
    {
        fStack.push(aNode);
        aNode = aNode->left;
    }
}

template<typename T>
inline BinarySearchTreeIterator<T>::BinarySearchTreeIterator(
    const BSTree& aBSTree)
    : fBSTree(aBSTree)
{
    pushLeft(fBSTree.fRoot);
}

template<typename T>
inline const T& BinarySearchTreeIterator<T>::operator*() const
{
    return fStack.top()->key;
}

template<typename T>
inline typename BinarySearchTreeIterator<T>::Iterator&
BinarySearchTreeIterator<T>::operator++()
{
    if (!fStack.empty())
    {
        BTreeNode current = fStack.top();
        fStack.pop();

        if (!current->right->empty())
        {
            pushLeft(current->right);
        }
    }

    return *this;
}

template<typename T>
inline typename BinarySearchTreeIterator<T>::Iterator
BinarySearchTreeIterator<T>::operator++(int)
{
    Iterator old = *this;
    ++(*this);

    return old;
}

template<typename T>
inline bool BinarySearchTreeIterator<T>::operator==(
    const Iterator& aOtherIter) const
{
    if (fStack.empty() && aOtherIter.fStack.empty())
    {
        return true;
    }

    if (fStack.empty() || aOtherIter.fStack.empty())
    {
        return false;
    }

    return fStack.top() == aOtherIter.fStack.top();
}

template<typename T>
inline bool BinarySearchTreeIterator<T>::operator!=(
    const Iterator& aOtherIter) const
{
    return !(*this == aOtherIter);
}

template<typename T>
inline typename BinarySearchTreeIterator<T>::Iterator
BinarySearchTreeIterator<T>::begin() const
{
    return Iterator(fBSTree);
}

template<typename T>
inline typename BinarySearchTreeIterator<T>::Iterator
BinarySearchTreeIterator<T>::end() const
{
    Iterator result(fBSTree);
    result.fStack = BTNStack();
    return result;
}
