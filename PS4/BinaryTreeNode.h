
// COS30008, Problem Set 4, Problem 1, 2022

#pragma once

#include <stdexcept>
#include <algorithm>

template<typename T>
struct BinaryTreeNode
{
    using BNode = BinaryTreeNode<T>;
    using BTreeNode = BNode*;
    
    T key;
    BTreeNode left;
    BTreeNode right;
    
    static BNode NIL;
    
    const T& findMax() const
    {
        if ( empty() )
        {
            throw std::domain_error( "Empty tree encountered." );
        }
        
        return right->empty() ? key : right->findMax();
    }

    const T& findMin() const
    {
        if ( empty() )
        {
            throw std::domain_error( "Empty tree encountered." );
        }
        
        return left->empty() ? key : left->findMin();
    }

    bool remove( const T& aKey, BTreeNode aParent )
    {
        BTreeNode x = this;
        BTreeNode y = aParent;

        while ( !x->empty() )
        {
            if ( aKey == x->key )
            {
                break;
            }

            y = x;                                      // new parent
            
            x = aKey < x->key ? x->left : x->right;
        }

        if ( x->empty() )
        {
            return false;                               // delete failed
        }
        
        if ( !x->left->empty() )
        {
            const T& lKey = x->left->findMax();         // find max to left
            x->key = lKey;
            x->left->remove( lKey, x );
        }
        else
        {
            if ( !x->right->empty() )
            {
                const T& lKey = x->right->findMin();    // find min to right
                x->key = lKey;
                x->right->remove( lKey, x );
            }
            else
            {
                if ( y != &NIL )                        // y can be NIL
                {
                    if ( y->left == x )
                    {
                        y->left = &NIL;
                    }
                    else
                    {
                        y->right = &NIL;
                    }
                }
                
                delete x;                               // free deleted node
            }
        }

        return true;
    }

    // PS4 starts here
    
    BinaryTreeNode();
    BinaryTreeNode( const T& aKey );
    BinaryTreeNode( T&& aKey );

    ~BinaryTreeNode();
    
    bool empty() const;
    bool leaf() const;
    size_t height() const;

    bool insert( const T& aKey );
};
// problem 1 implement
template<typename T>
BinaryTreeNode<T> BinaryTreeNode<T>::NIL;

template<typename T>
inline BinaryTreeNode<T>::BinaryTreeNode()
    : left(this),
    right(this)
{
}

template<typename T>
inline BinaryTreeNode<T>::BinaryTreeNode(const T& aKey)
    : key(aKey),
    left(&NIL),
    right(&NIL)
{
}

template<typename T>
inline BinaryTreeNode<T>::BinaryTreeNode(T&& aKey)
    : key(std::move(aKey)),
    left(&NIL),
    right(&NIL)
{
}

template<typename T>
inline BinaryTreeNode<T>::~BinaryTreeNode()
{
    if (!empty())
    {
        if (left != &NIL)
        {
            delete left;
        }

        if (right != &NIL)
        {
            delete right;
        }
    }
}

template<typename T>
inline bool BinaryTreeNode<T>::empty() const
{
    return this == &NIL;
}

template<typename T>
inline bool BinaryTreeNode<T>::leaf() const
{
    return !empty() &&
        left->empty() &&
        right->empty();
}

template<typename T>
inline size_t BinaryTreeNode<T>::height() const
{
    if (empty())
    {
        throw std::domain_error("Empty tree has no height.");
    }

    size_t lHeight = 0;
    size_t rHeight = 0;

    if (!left->empty())
    {
        lHeight = left->height() + 1;
    }

    if (!right->empty())
    {
        rHeight = right->height() + 1;
    }

    return std::max(lHeight, rHeight);
}

template<typename T>
inline bool BinaryTreeNode<T>::insert(const T& aKey)
{
    if (empty())
    {
        return false;
    }

    if (aKey == key)
    {
        return false;           
    }

    if (aKey < key)
    {
        if (left->empty())
        {
            left = new BNode(aKey);
            return true;
        }

        return left->insert(aKey);
    }
    else
    {
        if (right->empty())
        {
            right = new BNode(aKey);
            return true;
        }

        return right->insert(aKey);
    }
}
