#include "glitch/io/CMemoryWriteFile.h"
#include "functions.h"
#include "globals.h"

char *glitch::io::CMemoryWriteFile::getFileName() const
{
    return "<memory>";
}

long glitch::io::CMemoryWriteFile::getPos() const
{
    return reinterpret_cast<int>(const_cast<char *>(m_pos.c_str()));
}

void glitch::io::CMemoryWriteFile::flush()
{
}
