// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/io/CMemoryWriteFile.h"
#include <cstring>

namespace glitch { namespace io {

CMemoryWriteFile::CMemoryWriteFile(unsigned long reserve)
    : IWriteFile(), m_pos(0)
{
    m_data.reserve(reserve);
}

CMemoryWriteFile::~CMemoryWriteFile()
{
}

unsigned int CMemoryWriteFile::write(const void *data, unsigned int size)
{
    if (m_pos + size > m_data.size()) {
        if (m_pos + size > m_data.capacity())
            m_data.reserve((m_pos + size) * 2);
        m_data.resize(m_pos + size);
    }
    memcpy(&m_data[m_pos], data, size);
    m_pos += static_cast<int>(size);
    return size;
}

bool CMemoryWriteFile::seek(long offset, bool relative)
{
    if (relative) {
        m_pos += static_cast<int>(offset);
        m_pos = std::max(m_pos, 0);
        if (static_cast<unsigned int>(m_pos) > m_data.size()) {
            if (static_cast<unsigned int>(m_pos) > m_data.capacity())
                m_data.reserve(static_cast<unsigned int>(m_pos) * 2 + 2);
            m_data.resize(static_cast<unsigned int>(m_pos) + 1);
        }
    }
    return true;
}

void CMemoryWriteFile::flush()
{
}

long CMemoryWriteFile::getPos() const
{
    return m_pos;
}

char *CMemoryWriteFile::getFileName() const
{
    return const_cast<char *>("<memory>");
}

const char *CMemoryWriteFile::getFullPath() const
{
    return "<memory>";
}

unsigned char *CMemoryWriteFile::getBuffer() const
{
    return const_cast<unsigned char *>(&*m_data.begin());
}

int CMemoryWriteFile::getBufferSize() const
{
    return m_data.size();
}

}}
