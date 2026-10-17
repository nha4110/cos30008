#include "Polygon.h"
// 2026-10-17
// problem 1
// Computes the signed area of a polygon using the shoelace formula.
float Polygon::getSignedArea() const
{
    float fTotal = 0.0f;
    for (size_t i = 0; i < getNumberOfVertices(); i++) {
        Vector2D fNext;
        Vector2D fCurrent = getVertex(i);
        // if last vertex -> fNext = first vertex
        if (i == getNumberOfVertices() - 1) {
            fNext = getVertex(0);
        }
        else {
            fNext = getVertex(i + 1);
        }

		// Calculate the cross product of the current and next vertex
        float fCross = fCurrent.getX() * fNext.getY() - fCurrent.getY() * fNext.getX();
        fTotal = fTotal + fCross;
    }
    return fTotal / 2.0f;
}

