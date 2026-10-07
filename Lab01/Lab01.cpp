// Lab01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Vector2D.h"

int main()
{
	
    /*
    std::cout << "Hello World! Hoang\n";
    Vector2D v = Vector2D();
    v.setX(6);
    v.setY(7);
    std::cout << "\nVector X: " << v.getX() << "\n Y: " << v.getY() << std::endl;
    */
	Vector2D a = Vector2D(10, 20);
	Vector2D b = Vector2D(15, 25);
    std::cout << "vector a:" << std::endl;
    std::cout << a << std::endl;
    std::cout << "vector b:" << std::endl;
    std::cout << b << std::endl;

    std::cout << "a + b: " << std::endl;
    std::cout << (a + b) << std::endl;

	std::cout << "\na - b: " << std::endl; 
	std::cout << (a - b) << std::endl;
    return 0;
}
