#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// Playback state of one segment of an interactive music file.
struct SegmentState {
    enum Role { ROLE_NONE = 0, ROLE_CURRENT = 1, ROLE_OLD = 2, ROLE_DYING = 3 };
    enum State { STATE_STOPPING = 1, STATE_STOPPED = 2, STATE_LOOPING = 3, STATE_ENDING = 4 };

    SegmentState()
        : m_segmentIndex(-1),
          m_role(ROLE_NONE),
          m_bytePosition(0),
          m_samplePosition(0),
          m_loopStart(0),
          m_loopEnd(0),
          m_loopCount(1),
          m_loopsLeft(1),
          m_playToEnd(0),
          m_state(STATE_STOPPED),
          m_fadeDelay(0),
          m_fadeLength(0),
          m_fadeSamplesLeft(0),
          m_gainStep(0),
          m_gain(0),
          m_decodingBuffer(-1),
          m_needsSeek(false)
    {
    }

    int m_segmentIndex; // +0x0
    int m_role; // +0x4
    int m_bytePosition; // +0x8
    int m_samplePosition; // +0xC
    int m_loopStart; // +0x10
    unsigned int m_loopEnd; // +0x14
    unsigned int m_loopCount; // +0x18
    unsigned int m_loopsLeft; // +0x1C
    int m_playToEnd; // +0x20
    int m_state; // +0x24
    int m_fadeDelay; // +0x28
    int m_fadeLength; // +0x2C
    int m_fadeSamplesLeft; // +0x30
    int m_gainStep; // +0x34
    int m_gain; // +0x38
    int m_decodingBuffer; // +0x3C
    bool m_needsSeek; // +0x40
};
}
SIZE_IS(vox::SegmentState, 0x44);
AT(vox::SegmentState, m_playToEnd, 0x20);
AT(vox::SegmentState, m_needsSeek, 0x40);
