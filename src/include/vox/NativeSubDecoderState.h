#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/PlaylistElement.h"
#include "vox/SegmentState.h"

namespace vox {
// size about 0x144 (never allocated alone)
struct NativeSubDecoderState {
    virtual ~NativeSubDecoderState(); // slot +0x00 0x1e8d48

    NativeSubDecoderState(vox::NativePlaylistsManager *); // 0x1e8d8a

    vox::NativePlaylistsManager *m_nativePlaylistsManager; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    bool m_unk_20; // +0x20
    vox::PlaylistElement m_unk_24; // +0x24
    vox::PlaylistElement m_unk_38; // +0x38
    vox::PlaylistElement m_unk_4C; // +0x4C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    vox::SegmentState m_dyingSegment; // +0x6C
    vox::SegmentState m_oldSegment; // +0xB0
    vox::SegmentState m_currentSegment; // +0xF4
    int m_unk_138; // +0x138
    int m_unk_13C; // +0x13C
    bool m_unk_140; // +0x140
};
}
SIZE_IS(vox::NativeSubDecoderState, 0x144); // estimated
AT(vox::NativeSubDecoderState, m_nativePlaylistsManager, 0x4);
AT(vox::NativeSubDecoderState, m_unk_140, 0x140);
