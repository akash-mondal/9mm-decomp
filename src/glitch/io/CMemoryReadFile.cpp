// glitch/io/CMemoryReadFile.cpp
// A file in memory. After CMemoryReadFile.cpp of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/io/CMemoryReadFile.h"
#include "functions.h"

namespace glitch { namespace io {

inline CMemoryReadFile::CMemoryReadFile()
    : m_unk_C(0), m_size(0), m_pos(0)
{
}

IReadFile *createMemoryReadFile(void *memory, long size, const char *fileName, bool deleteMemoryWhenDropped)
{
    CMemoryReadFile *file = new CMemoryReadFile(memory, size, fileName, deleteMemoryWhenDropped);
    return file;
}

IReadFile *CMemoryReadFile::clone(bool keepPosition) const
{
    CMemoryReadFile *file = new CMemoryReadFile;
    file->m_unk_C = m_unk_C;
    file->m_unk_10 = m_unk_10;
    file->m_size = m_size;
    if (keepPosition)
        file->m_pos = m_pos;
    file->m_fullPath = m_fullPath;
    return file;
}

CMemoryReadFile::CMemoryReadFile(void *memory, long size, const char *fileName, bool deleteMemoryWhenDropped)
    : m_unk_C(memory), m_size(size), m_pos(0), m_fullPath(fileName)
{
    if (deleteMemoryWhenDropped)
        m_unk_10.reset(static_cast<char *>(memory));
}

CMemoryReadFile::~CMemoryReadFile()
{
}

const char *CMemoryReadFile::getFileName() const
{
    return m_fullPath.c_str();
}

int CMemoryReadFile::read(void *buffer, unsigned int sizeToRead)
{
    int amount = static_cast<int>(sizeToRead);
    if (m_pos + amount > m_size)
        amount -= m_pos + amount - m_size;
    if (amount <= 0)
        return 0;

    char *data = static_cast<char *>(m_unk_C);
    memcpy(buffer, data + m_pos, amount);
    m_pos += amount;
    return amount;
}

char *CMemoryReadFile::getFullPath() const
{
    return const_cast<char *>(m_fullPath.c_str());
}

bool CMemoryReadFile::isAllInMemory() const
{
    return true;
}

void *CMemoryReadFile::getBuffer(long *size)
{
    if (size)
        *size = m_pos;
    return m_unk_C;
}

long CMemoryReadFile::getPos() const
{
    return m_pos;
}

long CMemoryReadFile::getSize() const
{
    return m_size;
}

bool CMemoryReadFile::seek(long finalPos, bool relativeMovement)
{
    if (relativeMovement) {
        if (m_pos + finalPos > m_size)
            return false;
        m_pos += finalPos;
    } else {
        if (finalPos > m_size)
            return false;
        m_pos = finalPos;
    }
    return true;
}

bool CMemoryReadFile::readAsync(void *buffer, unsigned int sizeToRead, long position, void (*callback)(int, int, IReadFile *, void *), void *userData)
{
    seek(position, false);
    const int bytesRead = read(buffer, sizeToRead);
    callback(bytesRead, bytesRead == 0, this, userData);
    return true;
}

bool CMemoryReadFile::readAsync(void *buffer, unsigned int sizeToRead, void (*callback)(int, int, IReadFile *, void *), void *userData)
{
    const int bytesRead = read(buffer, sizeToRead);
    callback(bytesRead, bytesRead == 0, this, userData);
    return true;
}

} }
