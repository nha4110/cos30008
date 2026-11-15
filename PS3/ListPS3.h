
// COS30008, List, Problem Set 3, 2022

#pragma once

#include "DoublyLinkedList.h"
#include "DoublyLinkedListIterator.h"

#include <stdexcept>

template<typename T>
class List
{
private:
	// auxiliary definition to simplify node usage
	using Node = DoublyLinkedList<T>;

	Node* fRoot;	// the first element in the list
	size_t fCount;	// number of elements in the list

public:
	// auxiliary definition to simplify iterator usage
    using Iterator = DoublyLinkedListIterator<T>;

	~List()                                                             // destructor - frees all nodes
    {
        while ( fRoot != nullptr )
        {
            if ( fRoot != &fRoot->getPrevious() )                       // more than one element
            {
                Node* lTemp = const_cast<Node*>(&fRoot->getPrevious()); // select last
                
                lTemp->isolate();                                       // remove from list
                delete lTemp;                                           // free
            }
            else
            {
                delete fRoot;                                           // free last
                break;                                                  // stop loop
            }
        }
    }

    void remove( const T& aElement )	                                // remove first match from list
    {
        Node* lNode = fRoot;                                            // start at first
        
        while ( lNode != nullptr )                                      // Are there still nodes available?
        {
            if ( **lNode == aElement )                                  // Have we found the node?
            {
                break;                                                  // stop the search
            }

            if ( lNode != &fRoot->getPrevious() )                       // not reached last
            {
                lNode = const_cast<Node*>(&lNode->getNext());           // go to next
            }
            else
            {
                lNode = nullptr;                                        // stop search
            }
        }
        
        // At this point we have either reached the end or found the node.
        if ( lNode != nullptr )                                         // We have found the node.
        {
            if ( fCount != 1 )                                          // not the last element
            {
                if ( lNode == fRoot )
                {
                    fRoot = const_cast<Node*>(&fRoot->getNext());       // make next root
                }
            }
            else
            {
                fRoot = nullptr;                                        // list becomes empty
            }
            
            lNode->isolate();                                           // isolate node
            delete lNode;                                               // release node's memory
            fCount--;                                                   // decrement count
        }
    }

	//////////////////////////////////////////////////////////////////
    //// PS3
    //////////////////////////////////////////////////////////////////
    
	// P1

    List(); // default constructor.


	bool empty() const;	                        // Is list empty?
	size_t size() const;                		// list size

	void push_front( const T& aElement );	    // adds aElement at front

    Iterator begin() const;                     // return a forward iterator
    Iterator end() const;                       // return a forward end iterator
    Iterator rbegin() const;                    // return a backwards iterator
    Iterator rend() const;                      // return a backwards end iterator


	// P2
	
	void push_back( const T& aElement );        // adds aElement at back

	// P3

    const T& operator[]( size_t aIndex ) const;	// list indexer

	// P4
	
    List( const List& aOtherList );             // copy constructor
    List& operator=( const List& aOtherList );	// assignment operator
    
	// P5

    List( List&& aOtherList );            		// move constructor
    List& operator=( List&& aOtherList );       // move assignment operator

    void push_front( T&& aElement );			// move push_front
    void push_back( T&& aElement );				// move push_back
};
// PB1
template<typename T>
inline List<T>::List()
{
    fCount = 0;
    fRoot = nullptr;
}

template<typename T>
inline bool List<T>::empty() const
{
    return fCount == 0;
}

template<typename T>
inline size_t List<T>::size() const
{
    return fCount;
}

template<typename T>
inline void List<T>::push_front(const T& aElement)
{
    Node* lNode = new Node(aElement);

    if (fRoot == nullptr)
    {
        fRoot = lNode;
    }
    else
    {
        fRoot = &fRoot->push_front(*lNode);
    }
    fCount++;
}

template<typename T>
inline typename List<T>::Iterator List<T>::begin() const
{
    return Iterator(fRoot).begin();
}

template<typename T>
inline typename List<T>::Iterator List<T>::end() const
{
    return Iterator(fRoot).end();
}

template<typename T>
inline typename List<T>::Iterator List<T>::rbegin() const
{
    return Iterator(fRoot).rbegin();
}

template<typename T>
inline typename List<T>::Iterator List<T>::rend() const
{
    return Iterator(fRoot).rend();
}
// PB2
template<typename T>
inline void List<T>::push_back(const T& aElement)
{
	Node* lNode = new Node(aElement);
	if (fRoot == nullptr)
	{
		fRoot = lNode;
	}
	else
	{
        const_cast<Node*>(&fRoot->getPrevious())->push_back(*lNode);
	}
	fCount++;
}
//PB3
template<typename T>
inline const T& List<T>::operator[](size_t aIndex) const
{
    if (aIndex >= fCount) throw std::out_of_range("Index out of bounds.");

    Iterator iter = begin();

    for (size_t i = 0; i < aIndex; i++) {
        iter++;
    }
    return *iter;
}
// PB4
template<typename T>
inline List<T>::List(const List& aOtherList)
{
    fCount = aOtherList.fCount;
	if (aOtherList.fRoot == nullptr)
	{
        fRoot = nullptr;
	}
	else
	{
		fRoot = new Node(**aOtherList.fRoot);
		Node* currentNode = fRoot;
		const Node* otherCurrentNode = &aOtherList.fRoot->getNext();
		while (otherCurrentNode != aOtherList.fRoot)
		{
			Node* newNode = new Node(**otherCurrentNode);
			currentNode->push_back(*newNode);
			currentNode = newNode;
			otherCurrentNode = &otherCurrentNode->getNext();
		}
	}
}

template<typename T>
inline List<T>& List<T>::operator=(const List<T>& aOtherList)
{
    if (this != &aOtherList)
    {
        while (!empty())
        {
            remove(**fRoot);
        }

        for (const T& item : aOtherList)
        {
            push_back(item);
        }
    }

    return *this;
}
// PB5

template<typename T>
inline List<T>::List(List&& aOtherList)
{
    fCount = aOtherList.fCount;
    fRoot = aOtherList.fRoot;

    aOtherList.fCount = 0;
    aOtherList.fRoot = nullptr;
}

template<typename T>
inline List<T>& List<T>::operator=(List<T>&& aOtherList)
{
    if (this != &aOtherList)
    {
        while (!empty())
        {
            remove(**fRoot);
        }

        fCount = aOtherList.fCount;
        fRoot = aOtherList.fRoot;

        aOtherList.fCount = 0;
        aOtherList.fRoot = nullptr;
    }

    return *this;
}

template<typename T>
inline void List<T>::push_front(T&& aElement)
{
    Node* lNode = new Node(std::move(aElement));

    if (fRoot == nullptr)
    {
        fRoot = lNode;
    }
    else
    {
        fRoot = &fRoot->push_front(*lNode);
    }

    fCount++;
}

template<typename T>
inline void List<T>::push_back(T&& aElement)
{
    Node* lNode = new Node(std::move(aElement));

    if (fRoot == nullptr)
    {
        fRoot = lNode;
    }
    else
    {
        const_cast<Node*>(&fRoot->getPrevious())->push_back(*lNode);
    }

    fCount++;
}



