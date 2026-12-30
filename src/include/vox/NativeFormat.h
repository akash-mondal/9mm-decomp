#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
struct NativeFormat {
    enum FormatTag { FORMAT_PCM = 1, FORMAT_MS_ADPCM = 2, FORMAT_IMA_ADPCM = 0x11 };

    NativeFormat() : m_formatTag(0), m_channels(0), m_samplingRate(0), m_blockAlign(0), m_bitsPerSample(0) {}
    void Reset()
    {
        m_formatTag = 0;
        m_channels = 0;
        m_samplingRate = 0;
        m_blockAlign = 0;
        m_bitsPerSample = 0;
    }

    short m_formatTag; // +0x0
    short m_channels; // +0x2
    int m_samplingRate; // +0x4
    short m_blockAlign; // +0x8
    short m_bitsPerSample; // +0xA
};
}
SIZE_IS(vox::NativeFormat, 0xC);
