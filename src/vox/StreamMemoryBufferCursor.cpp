#include "vox/StreamMemoryBufferCursor.h"
#include "functions.h"
#include "globals.h"

bool vox::StreamMemoryBufferCursor::AllowBufferReference()
{
    return 1;
}

int vox::StreamMemoryBufferCursor::Tell()
{
    return reinterpret_cast<int>(m_fileInterface);
}

bool vox::StreamMemoryBufferCursor::IsSeekable()
{
    return 1;
}
