#include "SortableIntVector.h"
#include "IntVector.h"

SortableIntVector::SortableIntVector(const int aArrayOfIntegers[], size_t aNumberOfElements) : IntVector(aArrayOfIntegers, aNumberOfElements) {}
// sort assending order
void SortableIntVector::sort(Comparable aOrderFunction) 
{
    for (size_t i = 0; i < size(); i++) {
        for (size_t j = 0; j < size() - 1; j++) {
            if (!aOrderFunction((*this)[j], (*this)[j + 1]))
            {
                swap(j, j + 1);
            }
        }
    }
}