#include "glitch/io/CUnzipReadFile.h"
#include "functions.h"
#include "globals.h"

glitch::io::CUnzipReadFile::~CUnzipReadFile()
{
}

char *glitch::io::CUnzipReadFile::getFileName() const
{
    return const_cast<char *>(m_fileName.c_str());
}
