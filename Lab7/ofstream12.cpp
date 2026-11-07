#include "ofstream12.h"

void ofstream12::init()
{
    if (fBuffer) {
        memset(fBuffer, 0, fBufferSize);
    }
    fByteIndex = 0;
    fBitIndex = 7;
}

void ofstream12::completeWriteBit()
{
    if (fBitIndex == 0) {
        // If we reached the end of the buffer, flush before incrementing index
        if (fByteIndex >= fBufferSize - 1) {
            flush();
        }
        else {
            fBitIndex = 7;
            ++fByteIndex;
        }
    }
    else {
        --fBitIndex;
    }
}

void ofstream12::writeBit0()
{
    // Buffer is zero-initialized, so '0' bits just require advancing the bit index.
    completeWriteBit();
}

void ofstream12::writeBit1()
{
    if (fByteIndex < fBufferSize) {
        fBuffer[fByteIndex] |= static_cast<byte>(1 << fBitIndex);
    }
    completeWriteBit();
}

ofstream12::ofstream12(const char* aFileName, size_t aBufferSize)
{
    fBufferSize = aBufferSize;
    fBuffer = new byte[fBufferSize];
    init();
    if (aFileName != nullptr) {
        open(aFileName);
    }
}

ofstream12::~ofstream12()
{
    close();
    delete[] fBuffer;
}

void ofstream12::open(const char* aFileName)
{
    if (aFileName != nullptr) {
        fOStream.open(aFileName, std::ios::binary);
    }
}

void ofstream12::close()
{
    if (fOStream.is_open()) {
        flush(); // Ensure any remaining bits are written before closing
        fOStream.close();
    }
}

bool ofstream12::good() const
{
    return fOStream.good();
}

bool ofstream12::isOpen() const
{
    return fOStream.is_open();
}

void ofstream12::flush()
{
    size_t bytesToWrite = fByteIndex;
    if (fBitIndex < 7) {
        bytesToWrite++; // Include the partially filled byte if any bits were written
    }
    if (bytesToWrite > fBufferSize) {
        bytesToWrite = fBufferSize;
    }

    if (bytesToWrite > 0) {
        fOStream.write((char*)fBuffer, bytesToWrite);
    }

    memset(fBuffer, 0, fBufferSize);
    fByteIndex = 0;
    fBitIndex = 7;
}

ofstream12& ofstream12::operator<<(size_t aValue)
{
    for (size_t i = 0; i < 12; i++) // Write 12 bits
    {
        if (aValue & 0x01) // The current lowest bit is set.
            writeBit1();
        else
            writeBit0();
        aValue >>= 1; // aValue := aValue / 2
    }
    return *this;
}