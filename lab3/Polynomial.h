#pragma once
#include <iostream>
#define MAX_POLYNOMIAL 10
#define MAX_DEGREE MAX_POLYNOMIAL*2


class Polynomial
{
private:
	size_t fDegree;
	double fCoeffs[MAX_DEGREE + 1];

public:
    Polynomial(); // constructor for fdegree and fCoeffs
    Polynomial operator*(const Polynomial& aRHS) const;

    bool operator==(const Polynomial& aRHS) const;

    friend std::istream& operator>>(std::istream&, Polynomial&);
    friend std::ostream& operator<<(std::ostream&, const Polynomial&);
};

