#include "glitch/io/CWriteFile.h"
#include "functions.h"
#include "globals.h"

const char *glitch::io::CWriteFile::getFileName() const
{
    return const_cast<char *>(m_pos.c_str());
}
