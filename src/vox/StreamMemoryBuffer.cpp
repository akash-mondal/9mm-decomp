#include "vox/StreamMemoryBuffer.h"
#include "vox/StreamMemoryBufferCursor.h"
#include "vox/StreamMemoryBufferParams.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

namespace vox {

StreamMemoryBuffer::StreamMemoryBuffer(StreamMemoryBufferParams *params)
{
    m_unk_4 = 0;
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

StreamMemoryBuffer::~StreamMemoryBuffer()
{
    if (m_unk_8 && m_unk_C)
        VoxFree(m_unk_8);
}

StreamCursorInterface *StreamMemoryBuffer::CreateNewCursor()
{
    if (!m_unk_8)
        return 0;
    StreamMemoryBufferCursor *cursor = static_cast<StreamMemoryBufferCursor *>(VoxAlloc(sizeof(StreamMemoryBufferCursor), static_cast<VoxMemHint>(0)));
    new (cursor) StreamMemoryBufferCursor;
    cursor->m_streamInterface = this;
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

StreamInterface *StreamMemoryBufferFactory(void *params)
{
    return new (VoxAlloc(sizeof(StreamMemoryBuffer), static_cast<VoxMemHint>(0))) StreamMemoryBuffer(static_cast<StreamMemoryBufferParams *>(params));
}

} // namespace vox
