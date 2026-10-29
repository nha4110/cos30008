// lab7-example.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include "SinglyLinkedListTemplate.h"
#include "SinglyLinkedListIterator.h"



int main()
{
    std::cout << "Hello World!\n";
    SinglyLinkedList<std::string> One("AAA");
    SinglyLinkedList<std::string> Second("BBB",&One);
    SinglyLinkedList<std::string> Third("CCC", &Second);
    
	std::cout << Third.fData << std::endl;
    std::cout << Second.fData << std::endl;
    std::cout << One.fData << std::endl;

    SinglyLinkedList<std::string>* p = &Third;
    while (p !=nullptr) {
        std::cout << p->fData << std::endl;
        p = p->fNext;   
    }
	std::cout << std::endl << "Using iterator" << std::endl;
    for (const std::string& s :SinglyLinkedListIterator<std::string>(&Third))
    {
        std::cout << s << std::endl;
    }
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
