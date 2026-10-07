#include <iostream>
using namespace std;
#include "Polygon.h"
#include <fstream>

int main()
{	
	cout << "read file" << endl;
	Polygon p = Polygon();
	std::ifstream lInput("Data.txt");
	if (lInput.good()) {
		p.readData(lInput);
	}
	else cout << "no file" << endl;
	for (int i = 0; i < p.getNumberOfVertices();i++) {
		cout << p.getVertex(i) << endl;
	}
	lInput.close();
	
	cout << "Perimeter: " << p.getPerimeter() << endl;
}
