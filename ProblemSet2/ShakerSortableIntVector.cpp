#include "ShakerSortableIntVector.h"

ShakerSortableIntVector::ShakerSortableIntVector(const int aArrayOfIntegers[], size_t aNumberOfElements): SortableIntVector(aArrayOfIntegers, aNumberOfElements){}
// sort assend and descend order
void ShakerSortableIntVector::sort(Comparable aOrderFunction)
{
    size_t a = size() - 1;
    size_t b = 0;
    while (b < a) {
		// Forward pass
        for (size_t j = b; j < a; j++) {
            if (!aOrderFunction((*this)[j + 1], (*this)[j]))
            {
                swap(j + 1, j);
            }
        } a--;
		// Backward pass
        for (size_t i = a; i > b; i--) {
            if (!aOrderFunction((*this)[i], (*this)[i - 1]))
            {
                swap(i - 1, i);
            }
        } b++;
    }
}
