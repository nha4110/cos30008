#include "DataWrapper.h"
#include <fstream>
#include <iostream>



DataWrapper::DataWrapper()
{
    fSize = 0;
    fData = nullptr;
}

DataWrapper::~DataWrapper()
{
    delete[] fData;
}

bool DataWrapper::load(const std::string& aFileName)
{
    std::ifstream f(aFileName);

    if (!f.is_open()) return false;

    f >> fSize;

    fData = new DataMap[fSize];
    for (size_t i = 0; i < fSize; ++i) {
        f >> fData[i].fIndex >> fData[i].fDatum;
    }

    return true;
}

size_t DataWrapper::size() const
{
    return fSize;
}

const DataMap& DataWrapper::operator[](size_t aIndex) const
{
    // TODO: insert return statement here
    return fData[aIndex];
}

const char DataWrapper::get(size_t aIndex, Callable aSelector)
{
    return aSelector(aIndex);
}

const char DataMap::getAsChar() const
{
    return fDatum;
}