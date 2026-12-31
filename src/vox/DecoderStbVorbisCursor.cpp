#include "vox/DecoderStbVorbisCursor.h"
#include "functions.h"
#include "globals.h"

namespace vox {

DecoderStbVorbisCursor::DecoderStbVorbisCursor(DecoderInterface *decoder, StreamCursorInterface *stream)
{
    m_trackParams.m_numChannels = 0;
    m_trackParams.m_samplingRate = 0;
    m_trackParams.m_bitsPerSample = 0;
    m_decoderInterface = decoder;
    m_streamCursor = stream;
    m_loop = false;
    m_stb_vorbis = 0;
    m_unk_24 = 0;
    m_trackParams.m_numSamples = 0;

    int error;
    m_stb_vorbis = stb_vorbis_open_file(stream, 0, &error, 0);
    if (m_stb_vorbis) {
        glitch::core::aabbox3df info = stb_vorbis_get_info(m_stb_vorbis);
        const int *fields = reinterpret_cast<const int *>(&info);
        m_trackParams.m_bitsPerSample = 16;
        m_trackParams.m_numChannels = fields[1];
        m_trackParams.m_samplingRate = fields[0];
        m_trackParams.m_numSamples = stb_vorbis_stream_length_in_samples(m_stb_vorbis);
    } else {
        printf("[VOX W%d] Could not open vorbis stream, error %d\n", 3, error);
        m_trackParams.m_numChannels = 0;
        m_trackParams.m_samplingRate = 0;
        m_trackParams.m_bitsPerSample = 0;
        m_trackParams.m_numSamples = 0;
    }
}

DecoderStbVorbisCursor::~DecoderStbVorbisCursor()
{
    if (m_stb_vorbis) {
        stb_vorbis_close(m_stb_vorbis);
    }
}

int DecoderStbVorbisCursor::Seek(unsigned int position)
{
    if (position == 0) {
        if (m_stb_vorbis) {
            stb_vorbis_seek_start(m_stb_vorbis);
            m_unk_24 = 0;
            return 0;
        }
    } else {
        printf("[VOX W%d] Assertion failed (%s:%d): Vorbis decoder can only seek to 0\n", 1, __FUNCTION__, 228);
        if (static_cast<unsigned int>(m_trackParams.m_numSamples) < position)
            printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
    }
    return -1;
}

int DecoderStbVorbisCursor::Decode(void *out, int size)
{
    int samples = 0;
    if (m_stb_vorbis) {
        if (m_trackParams.m_bitsPerSample == 32) {
            samples = stb_vorbis_get_samples_float_interleaved(
                m_stb_vorbis, m_trackParams.m_numChannels, static_cast<float *>(out), static_cast<unsigned int>(size) >> 2);
        } else {
            samples = stb_vorbis_get_samples_short_interleaved(
                m_stb_vorbis, m_trackParams.m_numChannels, static_cast<short *>(out), static_cast<unsigned int>(size) >> 1);
        }
        m_unk_24 += samples;
        if ((samples == 0 || m_unk_24 == static_cast<unsigned int>(m_trackParams.m_numSamples)) && m_loop)
            Seek(0);
    }
    return ((m_trackParams.m_bitsPerSample >> 3) * m_trackParams.m_numChannels) * samples;
}

bool DecoderStbVorbisCursor::HasData()
{
    if (!m_streamCursor) return 0;
    int number = m_unk_24;
    if (static_cast<unsigned int>(m_trackParams.m_numSamples) <= (number) && m_loop != 0) {
                Seek(0);
                number = m_unk_24;
            }
    return number < static_cast<unsigned int>(m_trackParams.m_numSamples);
}

} // namespace vox

bool fclose(vox::StreamCursorInterface *)
{
    printf("[VOX W%d] Assertion failed (%s:%d): Must not use this method\n", 1, __FUNCTION__, 51);
    return false;
}
