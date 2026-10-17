#include <iostream>
#include <iomanip>
#include "Combination.h" 
// 2026-10-17
// problem 3
// Constructor
Combination::Combination(size_t aN, size_t aK)
{
	fN = aN;
	fK = aK;
}
// return n and k
size_t Combination::getN() const
{
	return fN;
}

size_t Combination::getK() const
{
	return fK;
}
// Calculate the binomial coefficient (n choose k)
unsigned long long Combination::operator()() const
{
	if (fK > fN) {
		return 0;
	}
	unsigned long long result = 1;
	size_t k = fK;
	size_t n = fN;
	if (k > (n - k))
	{
		k = (n - k);
	}

	for (size_t i = 1; i <= k; i++) {
		result = result * (n - k + i);
		result = result / i;
	}
	return result;
}

