#include "FibonacciSequenceIterator.h"

FibonacciSequenceIterator::FibonacciSequenceIterator(const FibonacciSequence& aSequenceObject, uint64_t aStart)
{
	aStart = 1;

}

FibonacciSequenceIterator::FibonacciSequenceIterator(uint64_t aLimit, uint64_t aStart)
{
}

const uint64_t& FibonacciSequenceIterator::operator*() const
{
	// TODO: insert return statement here
	return fSequenceObject.current();
}

FibonacciSequenceIterator& FibonacciSequenceIterator::operator++()
{
	// TODO: insert return statement here
	return *this;
}

FibonacciSequenceIterator FibonacciSequenceIterator::operator++(int)
{
	return FibonacciSequenceIterator();
}

bool FibonacciSequenceIterator::operator==(const FibonacciSequenceIterator& aOther) const
{
	return false;
}

bool FibonacciSequenceIterator::operator!=(const FibonacciSequenceIterator& aOther) const
{
	return false;
}

FibonacciSequenceIterator FibonacciSequenceIterator::begin() const
{
	return FibonacciSequenceIterator();
}

FibonacciSequenceIterator FibonacciSequenceIterator::end() const
{
	return FibonacciSequenceIterator();
}
