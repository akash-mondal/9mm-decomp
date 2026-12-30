#include "glitch/io/CMemoryReadFile.h"
#include "functions.h"
#include "globals.h"

long glitch::io::CMemoryReadFile::getPos() const
{
    return m_pos;
}

bool glitch::io::CMemoryReadFile::isAllInMemory() const
{
    return 1;
}

long glitch::io::CMemoryReadFile::getSize() const
{
    return m_size;
}

const char *glitch::io::CMemoryReadFile::getFileName() const
{
    return const_cast<char *>(m_fullPath.c_str());
}

char *glitch::io::CMemoryReadFile::getFullPath() const
{
    return const_cast<char *>(m_fullPath.c_str());
}

void *glitch::io::CMemoryReadFile::getBuffer(long *values)
{
    if (values) {
        *values = m_pos;
    }
    return m_unk_C;
}

int glitch::io::CMemoryReadFile::read(void *data, unsigned int value)
{
    int number = value + m_pos;
    if (m_size < number) {
        value -= number - m_size;
    }
    if (static_cast<int>(value) >= 1) {
        memcpy(data, reinterpret_cast<void *>(m_pos + reinterpret_cast<int>(m_unk_C)), value);
        m_pos = m_pos + value;
    } else {
        value = 0;
    }
    return value;
}
