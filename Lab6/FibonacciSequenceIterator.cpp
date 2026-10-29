#include "FibonacciSequenceIterator.h"

FibonacciSequenceIterator::FibonacciSequenceIterator(const FibonacciSequence& aSequenceObject, uint64_t aStart)
{
	fSequenceObject = aSequenceObject;
	fIndex = aStart;

}

FibonacciSequenceIterator::FibonacciSequenceIterator(uint64_t aLimit, uint64_t aStart)
{
	fSequenceObject = FibonacciSequence(aLimit);
	fIndex = aStart;
}

const uint64_t& FibonacciSequenceIterator::operator*() const
{
	// TODO: insert return statement here
	return fSequenceObject.current();
}

FibonacciSequenceIterator& FibonacciSequenceIterator::operator++()
{
	// TODO: insert return statement here
	fSequenceObject.advance();
	fIndex++;
	return *this;
}

FibonacciSequenceIterator FibonacciSequenceIterator::operator++(int)
{
	FibonacciSequenceIterator old = *this;
	++(*this);
	return FibonacciSequenceIterator();
}

bool FibonacciSequenceIterator::operator==(const FibonacciSequenceIterator& aOther) const
{
	return fIndex == aOther.fIndex;
}

bool FibonacciSequenceIterator::operator!=(const FibonacciSequenceIterator& aOther) const
{
	return !(*this == aOther);
}


FibonacciSequenceIterator FibonacciSequenceIterator::begin() const
{
	return FibonacciSequenceIterator(fSequenceObject, 0);
}

FibonacciSequenceIterator FibonacciSequenceIterator::end() const
{
	if (fSequenceObject.getLimit() == 0) {
		return FibonacciSequenceIterator(fSequenceObject, 0);
	}
	return FibonacciSequenceIterator(fSequenceObject, fSequenceObject.getLimit() + 1);
}
