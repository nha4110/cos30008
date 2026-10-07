#pragma once
#include <iostream>
class Vector2D
{
private:
	float fX;
	float fY;
public:
	float getX() const;
	float getY() const;

	Vector2D(float aX, float aY) :fX(aX), fY(aY) {};

	friend std::ostream& operator<<(std::ostream& aOStream, const Vector2D& aVector);

	Vector2D operator+(const Vector2D& aVector) const;
	Vector2D operator-(const Vector2D& aVector) const;

	void setX(float aX);
	void setY(float aY);


};

