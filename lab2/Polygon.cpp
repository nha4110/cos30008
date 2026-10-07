#include "Polygon.h"

Polygon::Polygon() : fNumberOfVertices(0)
{
}

size_t Polygon::getNumberOfVertices() const
{
	return fNumberOfVertices;
}

const Vector2D& Polygon::getVertex(size_t aIndex) const
{
	if (aIndex < fNumberOfVertices) {
		return fVertices[aIndex];
	}
	else {
		throw std::out_of_range("index of out of boundary");
	}
}

void Polygon::readData(std::istream& aIStream)
{
	while (aIStream >> fVertices[fNumberOfVertices]) {
		fNumberOfVertices++;
	}
}

float Polygon::getPerimeter() const
{
	float sum = 0;
	for (size_t i = 0; i < fNumberOfVertices; i++) {
		float edge_length = (fVertices[i] - fVertices[(i + 1) % fNumberOfVertices]).length();
		sum += edge_length;
	}
	return sum;
}

Polygon Polygon::scale(float aScalar)
{
	return Polygon();
}
