#include "FibonacciSequence.h"
#include "FibonacciSequenceIterator.h"
#include <stdexcept>

FibonacciSequence::FibonacciSequence(uint64_t aLimit)
{
	fLimit = aLimit;
	fPosition = 0;
	fPrevious = 0;
	fCurrent = 1;
}

const uint64_t& FibonacciSequence::current() const
{
	// TODO: insert return statement here
	return fCurrent;
}

void FibonacciSequence::advance()
{
	if (fPosition == fLimit) {
		throw std::out_of_range("over limit");
	}
	fPosition++;

	uint64_t next = fPrevious + fCurrent;
	fPrevious = fCurrent;
	fCurrent = next;
}

const uint64_t& FibonacciSequence::getLimit() const
{
	// TODO: insert return statement here
	return fLimit;
}

void FibonacciSequence::reset()
{
	fPosition = 0;
	fPrevious = 0;
	fCurrent = 1;
}

//FibonacciSequenceIterator FibonacciSequence::begin() const
//{
	//return FibonacciSequenceIterator(*this, 0);

//}

//FibonacciSequenceIterator FibonacciSequence::end() const
//{
	//return FibonacciSequenceIterator(*this, fLimit);
//}

