#include <cmath>
#include "Polynomial.h"
// 2026-10-17

// Default constructor
Polynomial::Polynomial()
{
    fDegree = 0;

    for (size_t i = 0; i <= MAX_DEGREE; i++) {
        fCoeffs[i] = 0.0;
    }
}
// Multiply two polynomials and return the resulting polynomial
Polynomial Polynomial::operator*(const Polynomial& aRHS) const
{
    Polynomial result;
    result.fDegree = fDegree + aRHS.fDegree;

    for (size_t i = 0; i <= fDegree; i++) {
        for (size_t j = 0; j <= aRHS.fDegree; j++) {
            result.fCoeffs[i + j] += fCoeffs[i] * aRHS.fCoeffs[j];
        }
    }

    return result;
}
// Compare two polynomials for structural equality
bool Polynomial::operator==(const Polynomial& aRHS) const
{
    if (fDegree != aRHS.fDegree) {
        return false;
    }

    for (size_t i = 0; i <= fDegree; i++) {
        if (fCoeffs[i] != aRHS.fCoeffs[i]) {
            return false;
        }
    }

    return true;
}
// Read polynomial degree and coefficients from an input stream
std::istream& operator>>(std::istream& aIStream, Polynomial& aObject)
{
    aIStream >> aObject.fDegree;

    for (int i = static_cast<int>(aObject.fDegree); i >= 0; i--) {
        aIStream >> aObject.fCoeffs[i];
    }

    return aIStream;
}
// Output a polynomial in descending order of degree
std::ostream& operator<<(std::ostream& aOStream, const Polynomial& aObject)
{
    for (int i = static_cast<int>(aObject.fDegree); i >= 0; i--) {
        if (i < static_cast<int>(aObject.fDegree)) {
            aOStream << " + ";
        }

        aOStream << aObject.fCoeffs[i] << "x^" << i;
    }

    return aOStream;
}
// problem 2 main four functions
// coefficient * x^power for each term.
double Polynomial::operator()(double aX) const
{
    double fResult = 0.0;

    for (size_t i = 0; i < fDegree + 1; i++) {
		double fTerm = fCoeffs[i] * std::pow(aX, i);
        fResult += fTerm;
    }

    return fResult;
}
// Compute and return the derivative polynomial
// Each coefficient is multiplied by its power and - 1 degree
Polynomial Polynomial::getDerivative() const
{
    Polynomial fResult;
    if (fDegree == 0) {
		fResult.fDegree = 0;
		fResult.fCoeffs[0] = 0.0;
		return fResult;
    }
    else	fResult.fDegree = fDegree - 1;
    for (size_t i = 1; i < fDegree + 1; i++) {
        fResult.fCoeffs[i - 1] = fCoeffs[i] * i;
    }

    return fResult;
}
// Compute and return the indefinite integral
Polynomial Polynomial::getIndefiniteIntegral() const
{
    Polynomial fResult;
    if (fDegree == MAX_DEGREE) {
        fResult.fDegree = MAX_DEGREE;
        fResult.fCoeffs[MAX_DEGREE] = 0;
        return fResult;
    }
    else fResult.fDegree = fDegree + 1;

    for (size_t i = 0; i < fDegree + 1; i++) {
        fResult.fCoeffs[i + 1] = fCoeffs[i] / (i + 1);
    }

    return fResult;
}
// Findex(xHigh) - Findex(xLow), where F is the indefinite integral
double Polynomial::getDefiniteIntegral(double aXLow, double aXHigh) const
{
    Polynomial  fIndefiniteIntegral = getIndefiniteIntegral();
	return fIndefiniteIntegral(aXHigh) - fIndefiniteIntegral(aXLow);
}

