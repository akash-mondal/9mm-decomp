#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x10 (never allocated alone)
struct TrackParams {
    TrackParams() : m_numChannels(0), m_samplingRate(0), m_bitsPerSample(0), m_numSamples(0) {}

    void Reset()
    {
        m_numChannels = 0;
        m_samplingRate = 0;
        m_bitsPerSample = 0;
        m_numSamples = 0;
    }

    // size of the whole sound in bytes
    int GetDataSize() const { return (m_bitsPerSample >> 3) * m_numSamples * static_cast<unsigned int>(m_numChannels); }

    int m_numChannels; // +0x0
    int m_samplingRate; // +0x4
    int m_bitsPerSample; // +0x8
    int m_numSamples; // +0xC
};
}
SIZE_IS(vox::TrackParams, 0x10); // estimated
AT(vox::TrackParams, m_numChannels, 0x0);
AT(vox::TrackParams, m_numSamples, 0xC);
