#include "glitch/io/CMemoryWriteFile.h"
#include "functions.h"
#include "globals.h"

char *glitch::io::CMemoryWriteFile::getFileName() const
{
    return "<memory>";
}

long glitch::io::CMemoryWriteFile::getPos() const
{
    return m_pos;
}

void glitch::io::CMemoryWriteFile::flush()
{
}
