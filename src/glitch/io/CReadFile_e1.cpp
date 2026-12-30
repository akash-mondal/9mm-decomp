#include "glitch/io/CReadFile.h"
#include "functions.h"
#include "globals.h"

char *glitch::io::CReadFile::getFullPath() const
{
    return reinterpret_cast<char **>(m_unk_C)[2];
}

const char *glitch::io::CReadFile::getFileName() const
{
    return const_cast<char *>(m_fileName.c_str());
}

long glitch::io::CReadFile::getSize() const
{
    return m_size;
}
