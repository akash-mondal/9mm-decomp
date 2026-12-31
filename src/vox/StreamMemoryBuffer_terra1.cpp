// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/StreamMemoryBuffer.h"
#include "vox/StreamMemoryBufferCursor.h"
#include "vox/StreamCursorInterface.h"
#include "functions.h"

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
