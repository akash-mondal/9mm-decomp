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

int glitch::io::CMemoryWriteFile::getBufferSize() const
{
    return m_data.size();
}

unsigned char *glitch::io::CMemoryWriteFile::getBuffer() const
{
    return &*m_data.begin();
}

const char *glitch::io::CMemoryWriteFile::getFullPath() const
{
    return "<memory>";
}

glitch::io::CMemoryWriteFile::~CMemoryWriteFile()
{
}
