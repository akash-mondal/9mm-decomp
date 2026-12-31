#include "vox/StreamMemoryBufferCursor.h"
#include "vox/StreamInterface.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

namespace vox {

int StreamMemoryBufferCursor::Seek(int offset, int origin)
{
    int pos = reinterpret_cast<int>(m_fileInterface);
    switch (origin) {
    case 0:
        pos = offset;
        break;
    case 1:
        pos += offset;
        break;
    case 2: {
        int size = m_streamInterface ? m_streamInterface->Size() : 0;
        pos = size - offset - 1;
        break;
    }
    }
    if (pos >= 0) {
        int size = m_streamInterface ? m_streamInterface->Size() : 0;
        if (pos <= size) {
            m_fileInterface = reinterpret_cast<FileInterface *>(pos);
            return 0;
        }
    }
    return -1;
}

bool StreamMemoryBufferCursor::EndOfStream()
{
    int size = m_streamInterface ? m_streamInterface->Size() : 0;
    return size == reinterpret_cast<int>(m_fileInterface);
}

int StreamMemoryBufferCursor::Read(unsigned char *out, int count)
{
    if (!out || !m_streamInterface || !m_streamInterface->m_unk_8 || count <= 0)
        return 0;
    int pos = reinterpret_cast<int>(m_fileInterface);
    int remaining = m_streamInterface->Size() - pos;
    if (count < remaining)
        remaining = count;
    std::memcpy(out, m_streamInterface->m_unk_8 + pos, remaining);
    m_fileInterface = reinterpret_cast<FileInterface *>(pos + remaining);
    return remaining;
}

int StreamMemoryBufferCursor::ReadRef(unsigned char *&out, int count)
{
    if (!m_streamInterface || !m_streamInterface->m_unk_8 || count <= 0)
        return 0;
    int pos = reinterpret_cast<int>(m_fileInterface);
    int remaining = m_streamInterface->Size() - pos;
    if (count < remaining)
        remaining = count;
    out = m_streamInterface->m_unk_8 + pos;
    m_fileInterface = reinterpret_cast<FileInterface *>(pos + remaining);
    return remaining;
}

bool StreamMemoryBufferCursor::AllowBufferReference()
{
    return true;
}

int StreamMemoryBufferCursor::Tell()
{
    return reinterpret_cast<int>(m_fileInterface);
}

bool StreamMemoryBufferCursor::IsSeekable()
{
    return true;
}

} // namespace vox
