#include "DataWrapper.h"

const char DataMap::getAsChar() const
{
    return 0;
}

DataWrapper::DataWrapper()
{
}

DataWrapper::~DataWrapper()
{
}

bool DataWrapper::load(const std::string& aFileName)
{

    return false;
}

size_t DataWrapper::size() const
{
    return size_t();
}

const DataMap& DataWrapper::operator[](size_t aIndex) const
{
    // TODO: insert return statement here
    return;
}

const char DataWrapper::get(size_t aIndex, Callable aSelector)
{
    return 0;
}
