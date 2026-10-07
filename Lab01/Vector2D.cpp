#include "Vector2D.h"
#include <ostream>



float Vector2D::getX() const
{
	return 0.0f;
}

float Vector2D::getY() const
{
	return 0.0f;
}

Vector2D Vector2D::operator+(const Vector2D& aVector) const
{
	return Vector2D(this->fX+aVector.fX, this->fY + aVector.fY);
}

Vector2D Vector2D::operator-(const Vector2D& aVector) const
{
	return Vector2D(this->fX - aVector.fX, this->fY - aVector.fY);
}

void Vector2D::setX(float aX)
{
	fX = aX;
}

void Vector2D::setY(float aY)
{
	fY = aY;
}


std::ostream& operator<<(std::ostream& aOStream, const Vector2D& aVector)
{
	return aOStream << aVector.fX << ", " << aVector.fY;
}


