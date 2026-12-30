#include "glitch/io/CLimitReadFile.h"
#include "functions.h"
#include "globals.h"

char *glitch::io::CLimitReadFile::getFullPath() const
{
    return const_cast<char *>(m_fullPath.c_str());
}

long glitch::io::CLimitReadFile::getPos() const
{
    return m_unk_20 - m_unk_14;
}

long glitch::io::CLimitReadFile::getSize() const
{
    return m_unk_18 - m_unk_14;
}

const char *glitch::io::CLimitReadFile::getFileName() const
{
    return const_cast<char *>(m_fileName.c_str());
}
