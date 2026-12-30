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
