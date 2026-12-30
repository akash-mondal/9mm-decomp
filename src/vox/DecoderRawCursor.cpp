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
    if (static_cast<unsigned int>(m_trackParams.m_numSamples) < value) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }
    m_streamCursor->Seek((m_trackParams.m_bitsPerSample >> 3) * m_trackParams.m_numChannels * value, 0);
    return 0;
}

int vox::DecoderRawCursor::DecodeRef(void *&data, int value)
{
    vox::StreamCursorInterface *streamCursorInterface = m_streamCursor;
    if (streamCursorInterface->AllowBufferReference()) {
        int number = m_streamCursor->ReadRef(*reinterpret_cast<unsigned char **>(&data), value);
        if (m_loop) {
            streamCursorInterface = m_streamCursor;
            if (streamCursorInterface->EndOfStream()) {
                m_streamCursor->Seek(0, 0);
            }
        }
        return number;
    }
    void *data2 = data;
    return Decode(data2, value);
}
