// glitch/io/CWriteFile.cpp
// A file on the disk. After CWriteFile.cpp of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/io/CWriteFile.h"
#include "glitch/io/CFile.h"
#include "glitch/io/CFileSystem.h"
#include "functions.h"
#include <stdio.h>

namespace glitch { namespace io {

IWriteFile *createWriteFile(const char *fileName, bool append)
{
    CWriteFile *file = new CWriteFile(fileName, append);
    if (file->isOpen())
        return file;

    file->drop();
    return 0;
}

CWriteFile::CWriteFile(const char *fileName, bool append)
    : m_size(0)
{
    m_pos = fileName;
    openFile(append);
}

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

CWriteFile::~CWriteFile()
{
}

const char *CWriteFile::getFullPath() const
{
    return m_file->m_unk_8.c_str();
}

bool CWriteFile::seek(long finalPos, bool relativeMovement)
{
    if (!isOpen())
        return false;

    return fseek(m_file->m___sFILE, finalPos, relativeMovement ? SEEK_CUR : SEEK_SET) == 0;
}

unsigned int CWriteFile::write(const void *buffer, unsigned int sizeToWrite)
{
    if (!isOpen())
        return 0;

    return fwrite(buffer, 1, sizeToWrite, m_file->m___sFILE);
}

long CWriteFile::getPos() const
{
    return ftell(m_file->m___sFILE);
}

void CWriteFile::flush()
{
    if (isOpen())
        fflush(m_file->m___sFILE);
}

const char *CWriteFile::getFileName() const
{
    return m_pos.c_str();
}

} }
