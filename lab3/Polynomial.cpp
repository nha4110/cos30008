#include "Polynomial.h"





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

std::istream& operator>>(std::istream&, Polynomial&)
{
	// TODO: insert return statement here

}

std::ostream& operator<<(std::ostream&, const Polynomial&)
{
	// TODO: insert return statement here
}
