#include "IntVector.h"
#include <stdexcept>
// Copy Constructor
IntVector::IntVector(const int aArrayOfIntegers[], size_t aNumberOfElements)
{
	fNumberOfElements = aNumberOfElements;
	fElements = new int[fNumberOfElements];
	for (size_t i = 0; i < fNumberOfElements; ++i) {
		fElements[i] = aArrayOfIntegers[i];
	}
}

IntVector::~IntVector()
{
	delete[] fElements;
}

size_t IntVector::size() const
{
	return fNumberOfElements;
}

const int IntVector::get(size_t aIndex) const
{
	return (*this)[aIndex];
}
// swap integer values
void IntVector::swap(size_t aSourceIndex, size_t aTargetIndex)
{
	// Check out of range and return swap target index
	if (aSourceIndex < fNumberOfElements && aTargetIndex < fNumberOfElements) {
		int Swap = (fElements)[aSourceIndex];
		(fElements)[aSourceIndex] = (fElements)[aTargetIndex];
		(fElements)[aTargetIndex] = Swap;
	}
	else {
		throw std::out_of_range("Illegal vector indices");
	}
}

const int IntVector::operator[](size_t aIndex) const
{
	// Return the element at the specified index, or throw an exception if the index is out of range
	if (aIndex < fNumberOfElements) return fElements[aIndex];
	else throw std::out_of_range("Illegal vector indices");
}
