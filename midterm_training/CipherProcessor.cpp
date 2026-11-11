#include "CipherProcessor.h"
#include <string>
#include <iostream>
#include <cctype>
#include <cassert>


using namespace std;
template<typename T>
string CipherProcessor<T>::cleanToken(const string& aInput) noexcept {
	string temp;
	for (char c : aInput) {
		if (isalpha(c)) {
			temp += toupper(c);
		}
	}
	return temp;
}

template<typename T>
CipherProcessor<T>::CipherProcessor(const std::string& aToken, size_t aCapacity) noexcept {
	fCapacity = aCapacity;
	fSize = 0;
	fData = new T[fCapacity];
	fToken = cleanToken(aToken);
}

template<typename T>
CipherProcessor<T>::~CipherProcessor()
{
	delete[] fData;
}

template<typename T>
bool CipherProcessor<T>::add(const T& aElement) noexcept {
	if (fSize == fCapacity) {
		return false;
	}
	else {
		fData[fSize++] = aElement;
		return true;
	}
}

template<typename T>
size_t CipherProcessor<T>::size() const noexcept {
	return fSize;
}

template<typename T>
string CipherProcessor<T>::getToken() const noexcept {
	return fToken;
}

template<typename T>
T& CipherProcessor<T>::operator[](size_t aIndex) {
	return fData[aIndex];
}

template<typename T>
const T& CipherProcessor<T>::operator[](size_t aIndex) const{
	return fData[aIndex];
}

template<typename T>
bool CipherProcessor<T>::operator==(const CipherProcessor& aOther) const noexcept {
	return (fSize == aOther.fSize);
}

template<typename T>
bool CipherProcessor<T>::operator!=(const CipherProcessor& aOther) const noexcept {
	return !(*this == aOther);
}

template<typename T>
template<typename Operation>
void CipherProcessor<T>::foreach(Operation aOperation) const {
	for (size_t i = 0; i < fSize; i++) {
		aOperation(fData[i]);
	}
}

template<typename T>
CipherIterator<T>
CipherProcessor<T>::begin() const noexcept {
	return CipherIterator<T>(*this, 0);
}

template<typename T>
CipherIterator<T>
CipherProcessor<T>::end() const noexcept {
	return CipherIterator<T>(*this, fSize);
}

template<typename T>
CipherIterator<T>::CipherIterator(const CipherProcessor<T>& aCollection, size_t aIndex) noexcept : fCollection(aCollection), fIndex(aIndex) {

}

template<typename T>
const T& CipherIterator<T>::operator*() const noexcept {
	return fCollection[fIndex];
}

template<typename T>
CipherIterator<T>& CipherIterator<T>::operator++() noexcept {
	fIndex++;
	return *this;
}

template<typename T>
CipherIterator<T> CipherIterator<T>::operator++(int) noexcept {
	CipherIterator<T> temp = *this;
	fIndex++;
	return temp;
}

template<typename T>
bool CipherIterator<T>::operator==(const CipherIterator& aOther) const noexcept {
	return (fIndex == aOther.fIndex);
}

template<typename T>
bool CipherIterator<T>::operator!=(const CipherIterator& aOther) const noexcept {
	return !(*this == aOther);
}