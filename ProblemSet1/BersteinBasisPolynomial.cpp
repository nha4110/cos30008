#include "BernsteinBasisPolynomial.h"

#include <cmath>
// 2026-10-17
// problem 4
// Construct a Bernstein basis polynomial by storing
BernsteinBasisPolynomial::BernsteinBasisPolynomial(unsigned int aV, unsigned int aN)
{
	size_t N = aN;
	size_t V = aV;
	fFactor = Combination(N, V);
}
// Evaluate the Bernstein basis polynomial
double BernsteinBasisPolynomial::operator()(double aX) const
{
	size_t V = fFactor.getK();
	size_t N = fFactor.getN();
	double fCombine = fFactor();
	double xPower = std::pow(aX, V);
	double MinusOnePow = std::pow((1.0 - aX), (N - V));

	return fCombine * xPower * MinusOnePow;
}