#include "Polynomial.h"

#include <iostream>
#include <istream>

Polynomial::Polynomial()
{
	fDegree = 0;
	for (size_t i = 0; i < MAX_DEGREE + 1; i++) {
		fCoeffs[i] = 0.0;
	}
}

Polynomial Polynomial::operator*(const Polynomial& aRHS) const
{
	return Polynomial();
}

bool Polynomial::operator==(const Polynomial& aRHS) const
{
	return false;
}

std::istream& operator>>(std::istream& aInput, Polynomial& aObject)
{
	// TODO: insert return statement here
	aInput >> aObject.fDegree;

	for (int i = aObject.fDegree; i >= 0 ; i--) {
		aInput >> aObject.fCoeffs[i];
	}
	return aInput;
}

std::ostream& operator<<(std::ostream& aInput, const Polynomial& aObject)
{
	// TODO: insert return statement here

	return 0;
}
