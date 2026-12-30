#include "vox/DecoderRawCursor.h"
#include "vox/StreamCursorInterface.h"
#include "functions.h"
#include "globals.h"

bool vox::DecoderRawCursor::AllowBufferReference()
{
    vox::StreamCursorInterface *streamCursorInterface = m_streamCursor;
    if (!streamCursorInterface) {
        return 0;
    }
    return streamCursorInterface->AllowBufferReference();
}

int vox::DecoderRawCursor::Seek(unsigned int value)
{
    if (static_cast<unsigned int>(m_unk_10) < value) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }
    m_streamCursor->Seek((m_unk_C >> 3) * reinterpret_cast<int>(m_unk_4) * value, 0);
    return 0;
}
