#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handlable.h"
#include "vox/Mutex.h"
#include "vox/TrackParams.h"

namespace vox {
// size 0xA8
struct DataObj : vox::Handlable {
    HEADER_INLINE virtual ~DataObj(); // slot +0x00 0x1d6b4c

    HEADER_INLINE DataObj(long long, vox::StreamInterface *, vox::DecoderInterface *, int, vox::VoxSourceLoadingFlags, int); // 0x1d5d50
    HEADER_INLINE DataObj(long long, vox::StreamInterface *, vox::DecoderInterface *, const vox::TrackParams &, int, int); // 0x1d6998
    bool IsReady(); // 0x1cf238
    int GetGroup(); // 0x1cf270
    bool ShouldDie(); // 0x1cf2a0
    void UnregisterEmitter(long long); // 0x1cf2f8
    void RegisterEmitter(long long); // 0x1cf354
    int GetPriorityBankId() const { return m_priorityBankId; }
    vox::DecoderInterface *GetDecoder() { return m_state == 0 ? m_decoderInterface : NULL; }
    vox::StreamInterface *GetStream() { return m_state == 0 ? m_streamInterface : NULL; }
    float GetDuration(); // 0x1cfbfa
    void Update(); // 0x1d09d0

    int m_group; // +0x40
    int m_priorityBankId; // +0x44
    int m_uid; // +0x48
    vox::TrackParams m_trackParams; // +0x4C
    vox::StreamInterface *m_streamInterface; // +0x5C
    vox::DecoderInterface *m_decoderInterface; // +0x60
    std::list<long long, vox::SAllocator<long long> > m_emitterIds; // +0x64
    int m_unk_6C; // +0x6C
    bool m_updateQueued; // +0x70
    bool m_released; // +0x71
    int m_state; // +0x74
    vox::VoxSourceLoadingFlags m_loadingFlags; // +0x78
    vox::Mutex m_stateMutex; // +0x7C
};
}
SIZE_IS(vox::DataObj, 0xA8);
AT(vox::DataObj, m_emitterIds, 0x64);
AT(vox::DataObj, m_stateMutex, 0x7C);
