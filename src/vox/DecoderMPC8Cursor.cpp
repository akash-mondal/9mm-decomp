// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DecoderMPC8Cursor.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

struct mpc_frame_info {
    float *buffer;
    unsigned int samples;
    unsigned int bits;
};

extern "C" {
int mpc_demux_exit(int);
int mpc_demux_seek_sample(int, long long);
int mpc_demux_decode(int, mpc_frame_info *);
}

static inline void convert_floats_to_shorts(short *dst, const float *src, int count)
{
    for (int i = 0; i < count; ++i) {
        int s = static_cast<int>(src[i] * 32768.0f);
        if (static_cast<unsigned int>(s + 0x8000) > 0xffffu) {
            s = (s >> 31) & 1;
            s += 0x7fff;
        }
        dst[i] = static_cast<short>(s);
    }
}

vox::DecoderMPC8Cursor::~DecoderMPC8Cursor()
{
    if (m_unk_2C) {
        mpc_demux_exit(m_unk_2C);
    }
    if (m_unk_48) {
        VoxFree(m_unk_48);
    }
}

int vox::DecoderMPC8Cursor::Seek(unsigned int sample)
{
    if (sample == 0) {
        return -1;
    }
    if (mpc_demux_seek_sample(m_unk_2C, 0) != 0) {
        return -1;
    }
    m_unk_20 = 0;
    return 0;
}

int vox::DecoderMPC8Cursor::Decode(void *dst, int bytes)
{
    int channels = m_trackParams.m_numChannels;
    int bits = m_trackParams.m_bitsPerSample;
    int bytes_per_sample = bits >> 3;
    int wanted = bytes / (channels * bytes_per_sample);
    unsigned char *out = static_cast<unsigned char *>(dst);
    float *pcm = reinterpret_cast<float *>(m_unk_48);
    int remaining = wanted;

    if (m_unk_28 < m_unk_24) {
        int avail = m_unk_24 - m_unk_28;
        if (wanted < avail) {
            if (bits == 32) {
                std::memcpy(out, pcm + channels * m_unk_28, static_cast<unsigned int>(wanted * channels) << 2);
            } else {
                convert_floats_to_shorts(reinterpret_cast<short *>(out), pcm + channels * m_unk_28, wanted * channels);
            }
            m_unk_28 += wanted;
            m_unk_20 += wanted;
            return wanted * channels * bytes_per_sample;
        }
        if (bits == 32) {
            std::memcpy(out, pcm + channels * m_unk_28, static_cast<unsigned int>(avail * channels) << 2);
        } else {
            convert_floats_to_shorts(reinterpret_cast<short *>(out), pcm + channels * m_unk_28, avail * channels);
        }
        m_unk_28 += avail;
        m_unk_20 += avail;
        remaining = wanted - avail;
    }

    while (remaining > 0) {
        mpc_frame_info info;
        info.buffer = pcm;
        mpc_demux_decode(m_unk_2C, &info);
        m_unk_28 = 0;
        m_unk_24 = static_cast<int>(info.samples);
        int dst_frame = wanted - remaining;
        if (remaining < m_unk_24) {
            if (bits == 32) {
                std::memcpy(out + (dst_frame * channels) * 4, pcm, static_cast<unsigned int>(remaining * channels) << 2);
            } else {
                convert_floats_to_shorts(reinterpret_cast<short *>(out) + dst_frame * channels, pcm, remaining * channels);
            }
            m_unk_28 += remaining;
            m_unk_20 += remaining;
            remaining = 0;
        } else {
            if (bits == 32) {
                std::memcpy(out + (dst_frame * channels) * 4, pcm, static_cast<unsigned int>(m_unk_24 * channels) << 2);
            } else {
                convert_floats_to_shorts(reinterpret_cast<short *>(out) + dst_frame * channels, pcm, m_unk_24 * channels);
            }
            remaining -= m_unk_24;
            m_unk_28 += m_unk_24;
            m_unk_20 += m_unk_24;
        }
        if (m_unk_20 == static_cast<unsigned int>(m_trackParams.m_numSamples)) {
            if (!m_loop || mpc_demux_seek_sample(m_unk_2C, 0) != 0) {
                break;
            }
            m_unk_20 = 0;
        }
    }

    return (wanted - remaining) * channels * bytes_per_sample;
}

bool vox::DecoderMPC8Cursor::HasData()
{
    if (!m_streamCursor) return 0;
    int number = m_unk_20;
    if (static_cast<unsigned int>(m_trackParams.m_numSamples) <= number && m_loop) {
                Seek(0);
                number = m_unk_20;
            }
    return number < static_cast<unsigned int>(m_trackParams.m_numSamples);
}
