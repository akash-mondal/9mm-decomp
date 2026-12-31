#include "vox/DecoderRaw.h"
#include "vox/DecoderRawCursor.h"
#include "vox/TrackParams.h"
#include "game/stb_vorbis.h"
#include "functions.h"
#include "globals.h"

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
    DecoderRawCursor *cursor = static_cast<DecoderRawCursor *>(VoxAlloc(sizeof(DecoderRawCursor), static_cast<VoxMemHint>(0)));
    cursor->m_trackParams.m_numChannels = 0;
    cursor->m_trackParams.m_samplingRate = 0;
    cursor->m_trackParams.m_bitsPerSample = 0;
    cursor->m_trackParams.m_numSamples = 0;
    cursor->m_decoderInterface = this;
    cursor->m_streamCursor = stream;
    cursor->m_loop = false;
    new (cursor) DecoderRawCursor;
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

DecoderInterface *DecoderRawFactory(void *param)
{
    return new (VoxAlloc(sizeof(DecoderRaw), static_cast<VoxMemHint>(0))) DecoderRaw(static_cast<TrackParams *>(param));
}

} // namespace vox
