#include "glitch/ps/PSConstants.h"
#include "glitch/io/CWriteFile.h"
#include "glitch/io/CFile.h"
#include "glitch/io/CFileSystem.h"
#include "functions.h"
#include <stdio.h>



namespace glitch {
namespace io {
IWriteFile *createWriteFile(const char *fileName, bool append)
{
    CWriteFile *file = new CWriteFile(fileName, append);
    if (file->isOpen())
        return file;

    file->drop();
    return 0;
}
}
}

namespace glitch {
namespace io {
CWriteFile::CWriteFile(const char *fileName, bool append)
    : m_size(0)
{
    m_pos = fileName;
    openFile(append);
}
}
}

namespace glitch {
namespace io {
void CWriteFile::openFile(bool append)
{
    if (m_pos.size() == 0) {
        m_file = 0;
        return;
    }

    m_file = CFileSystem::open(m_pos.c_str(), append ? "ab" : "wb");
    if (m_file) {
        fseek(m_file->m___sFILE, 0, SEEK_END);
        m_size = ftell(m_file->m___sFILE);
        fseek(m_file->m___sFILE, 0, SEEK_SET);
    }
}
}
}

namespace glitch {
namespace io {
CWriteFile::~CWriteFile()
{
}
}
}

namespace glitch {
namespace io {
const char *CWriteFile::getFullPath() const
{
    return m_file->m_unk_8.c_str();
}
}
}

namespace glitch {
namespace io {
bool CWriteFile::seek(long finalPos, bool relativeMovement)
{
    if (!isOpen())
        return false;

    return fseek(m_file->m___sFILE, finalPos, relativeMovement ? SEEK_CUR : SEEK_SET) == 0;
}
}
}

namespace glitch {
namespace io {
unsigned int CWriteFile::write(const void *buffer, unsigned int sizeToWrite)
{
    if (!isOpen())
        return 0;

    return fwrite(buffer, 1, sizeToWrite, m_file->m___sFILE);
}
}
}

namespace glitch {
namespace io {
long CWriteFile::getPos() const
{
    return ftell(m_file->m___sFILE);
}
}
}

namespace glitch {
namespace io {
void CWriteFile::flush()
{
    if (isOpen())
        fflush(m_file->m___sFILE);
}
}
}

namespace glitch {
namespace io {
const char *CWriteFile::getFileName() const
{
    return m_pos.c_str();
}
}
}
