#include "vox/StreamMemoryBuffer.h"
#include "vox/StreamMemoryBufferCursor.h"
#include "vox/StreamMemoryBufferParams.h"
#include "functions.h"
#include "globals.h"
#include <cstring>
#include "vox/StreamCursorInterface.h"
#include "vox/StreamInterface.h"


namespace vox { struct _VoxNewTag {}; }
inline void *operator new(size_t, void *p, vox::_VoxNewTag)
{
    return p;
}
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxNewTag)
{
    return VoxAlloc(size, hint);
}

namespace vox {

StreamMemoryBuffer::StreamMemoryBuffer(StreamMemoryBufferParams *params)
{
    m_unk_8 = 0;
    m_unk_C = true;
    if (params) {
        m_unk_4 = params->m_unk_4;
        m_unk_C = params->m_unk_8 ? true : params->m_unk_9;
        if (params->m_unk_8 && !params->m_unk_9) {
            if (m_unk_4 > 0) {
                m_unk_8 = static_cast<unsigned char *>(VoxAlloc(m_unk_4));
                if (m_unk_8)
                    std::memcpy(m_unk_8, reinterpret_cast<const void *>(static_cast<unsigned long>(params->m_unk_0)), m_unk_4);
                else
                    m_unk_4 = 0;
            }
        } else {
            m_unk_8 = reinterpret_cast<unsigned char *>(static_cast<unsigned long>(params->m_unk_0));
        }
    }
}


StreamCursorInterface *StreamMemoryBuffer::CreateNewCursor()
{
    if (!m_unk_8)
        return 0;
    StreamMemoryBufferCursor *cursor = static_cast<StreamMemoryBufferCursor *>(VoxAlloc(sizeof(StreamMemoryBufferCursor), static_cast<VoxMemHint>(0)));
    cursor->m_streamInterface = this;
    new (cursor, vox::_VoxNewTag()) StreamMemoryBufferCursor;
    cursor->m_fileInterface = 0;
    return cursor;
}

void StreamMemoryBuffer::DestroyCursor(StreamCursorInterface *cursor)
{
    if (cursor) {
        cursor->~StreamCursorInterface();
        VoxFree(cursor);
    }
}

bool StreamMemoryBuffer::GetType()
{
    return false;
}

}

namespace vox {
StreamInterface *StreamMemoryBufferFactory(void *params)
{
    StreamMemoryBuffer *result = new (static_cast<VoxMemHint>(0), _VoxNewTag()) StreamMemoryBuffer(static_cast<StreamMemoryBufferParams *>(params));
    return result;
}

} // namespace vox

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc


namespace vox {

StreamMemoryBuffer::~StreamMemoryBuffer()
{
    if (m_unk_8 && m_unk_C) {
        VoxFree(reinterpret_cast<void *>(m_unk_8));
    }
}

StreamMemoryBufferCursor::~StreamMemoryBufferCursor() {}

int StreamCursorInterface::ReadRef(unsigned char *&buf, int size)
{
    return Read(buf, size);
}

}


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
    int result = 0;
    StreamInterface *stream = m_streamInterface;
    if (out && stream->m_unk_8 && stream && count > 0) {
        int n = stream->Size() - reinterpret_cast<int &>(m_fileInterface);
        if (n > count)
            n = count;
        result = n;
        reinterpret_cast<int &>(m_fileInterface) += n;
        std::memcpy(out, stream->m_unk_8 + reinterpret_cast<int &>(m_fileInterface), n);
    }
    return result;
}

int StreamMemoryBufferCursor::ReadRef(unsigned char *&out, int count)
{
    vox::StreamInterface *stream = m_streamInterface;
    if (!stream || !stream->m_unk_8)
        return 0;
    if (count <= 0)
        return 0;
    const int size = stream->Size();
    const int pos = reinterpret_cast<int>(m_fileInterface);
    const int avail = size - pos;
    const int remaining = avail > count ? count : avail;
    out = stream->m_unk_8 + pos;
    m_fileInterface = reinterpret_cast<FileInterface *>(reinterpret_cast<int>(m_fileInterface) + remaining);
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
