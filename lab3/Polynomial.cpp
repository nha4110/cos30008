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
	Polynomial result;
	result.fDegree = fDegree + aRHS.fDegree;
	for (int i = 0; i <= fDegree; i++) {
		for (int j = 0; j <= aRHS.fDegree; j++) {
			result.fCoeffs[i + j] += fCoeffs[i] * aRHS.fCoeffs[j];
		}
	}
	return Polynomial();
}

bool Polynomial::operator==(const Polynomial& aRHS) const
{
	if (fDegree != aRHS.fDegree) return false;
	if (fDegree == aRHS.fDegree) {
		for (int i = 0; i <= fDegree; i++) {
			if (fCoeffs[i] != aRHS.fCoeffs[i]) return false;
		}
		return true;
	}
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

std::ostream& operator<<(std::ostream& aOutput, const Polynomial& aObject)
{
	// TODO: insert return statement here
	bool firstTerm = true;

	for (int i = aObject.fDegree; i >= 0; i--) {
		if (aObject.fCoeffs[i] == 0)	continue;
		if (!firstTerm) aOutput << " + ";

		switch (i) {
			case 0:
				aOutput << aObject.fCoeffs[i];
				break;
			case 1:
				aOutput << aObject.fCoeffs[i] << "x";
				break;
			default:
				aOutput << aObject.fCoeffs[i] << "x^" << i;
				break;
		}
		firstTerm = false;
	}
	return aOutput;
}
