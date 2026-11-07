#include "List.h"

template<typename T, int CAPACITY>
List<T, CAPACITY>::List() {
	fSize = 0;
}

template<typename T, int CAPACITY>
bool List<T, CAPACITY> ::add(const T& aElement) {
	if (fSize == CAPACITY) {
		return false;
	}
	else {
		fElements[fSize] = aElement;
		fSize++;
		return true;
	}	
}

template<typename T, int CAPACITY>
int List<T, CAPACITY>::size() const {
	return fSize;
}

template<typename T, int CAPACITY>
T& List<T, CAPACITY>::operator[](int aIndex) {
	return fElements[aIndex]; 

}

template<typename T, int CAPACITY>
const T& List<T, CAPACITY>::operator[](int aIndex) const {
	return fElements[aIndex];
}

template<typename T, int CAPACITY>
template<typename Operation>
void List<T, CAPACITY>::foreach(Operation aOperation) const {
	for (size_t i = 0; i < fSize; i++ ) {
		return aOperation(fElements[i]);
	}
}

