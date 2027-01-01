#include "vox/DecoderRaw.h"
#include "vox/DecoderRawCursor.h"
#include "vox/TrackParams.h"
#include "game/stb_vorbis.h"
#include "functions.h"
#include "globals.h"

#include "vox/VoxNew.h"
namespace vox {

DecoderRaw::DecoderRaw(TrackParams *params)
    : m_param(0)
    , m_unk_8(0)
    , m_unk_C(0)
    , m_unk_10(0)
{
    if (params) {
        m_param = reinterpret_cast<stb_vorbis *>(params->m_numChannels);
        m_unk_8 = params->m_samplingRate;
        m_unk_C = params->m_bitsPerSample;
        m_unk_10 = params->m_numSamples;
    }
}

stb_vorbis **DecoderRaw::GetParam()
{
    return &m_param;
}

int DecoderRaw::GetType()
{
    return 0;
}

DecoderCursorInterface *DecoderRaw::CreateNewCursor(StreamCursorInterface *stream)
{
    DecoderRawCursor *cursor = new ((VoxMemHint)0, _VoxNewTag()) DecoderRawCursor(this, stream);
    cursor->m_trackParams.m_numChannels = static_cast<int>(reinterpret_cast<unsigned long>(m_param));
    cursor->m_trackParams.m_samplingRate = m_unk_8;
    cursor->m_trackParams.m_bitsPerSample = m_unk_C;
    cursor->m_trackParams.m_numSamples = m_unk_10;
    return cursor;
}

void DecoderRaw::DestroyCursor(DecoderCursorInterface *cursor)
{
    if (cursor) {
        cursor->~DecoderCursorInterface();
        VoxFree(cursor);
    }
}

static inline DecoderRaw *placeDecoder(void *memory, TrackParams *params)
{
    return new (memory) DecoderRaw(params);
}

}
struct DecoderRawPlaceTag {};
inline void *operator new(size_t, DecoderRawPlaceTag, void *memory)
{
    return memory;
}
#include "vox/VoxNew.h"
namespace vox {

DecoderInterface *DecoderRawFactory(void *param)
{
    return new (DecoderRawPlaceTag(), VoxAlloc(sizeof(DecoderRaw), static_cast<VoxMemHint>(0))) DecoderRaw(static_cast<TrackParams *>(param));
}

} // namespace vox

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

int vox::DecoderRawCursor::Decode(void *out, int size)
{
    int decoded = 0;
    int remaining = size;
    while (decoded < size) {
        int readBytes = m_streamCursor->Read(static_cast<unsigned char *>(out) + decoded, remaining);
        if (readBytes <= 0)
            return decoded;
        decoded += readBytes;
        if (m_loop && m_streamCursor->EndOfStream()) {
            if (m_streamCursor->Seek(0, 0) != 0)
                return decoded;
        }
        remaining -= readBytes;
    }
    return decoded;
}

bool vox::DecoderRawCursor::HasData()
{
    if (m_loop && m_streamCursor->EndOfStream())
        Seek(0);
    return !m_streamCursor->EndOfStream();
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

vox::DecoderRawCursor::~DecoderRawCursor()
{
}

vox::DecoderRaw::~DecoderRaw()
{
}
