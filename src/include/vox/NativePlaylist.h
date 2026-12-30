#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x3C
struct NativePlaylist {
    ~NativePlaylist(); // 0x1e4b7a
    NativePlaylist(vox::NativePlaylist &); // 0x1e50a2
    vox::PlaylistElement *GetPlaylistElement(); // 0x1e4692
    vox::PlaylistElement *PeekAtNextElement(); // 0x1e4816
    void Reset(); // 0x1e4918
    void SetState(vox::NativePlaylist &); // 0x1e4978
    void SetState(vox::PlaylistState *); // 0x1e4c82
    void AddPlaylistElement(vox::PlaylistElementInfos *); // 0x1e4e36
    void AddGroup(vox::GroupInfos *); // 0x1e5ac8

    bool m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    std::vector<vox::SegmentGroup *, vox::SAllocator<vox::SegmentGroup *> > m_unk_24; // +0x24
    std::vector<vox::PlaylistElement *, vox::SAllocator<vox::PlaylistElement *> > m_unk_30; // +0x30
};
}
SIZE_IS(vox::NativePlaylist, 0x3C);
AT(vox::NativePlaylist, m_unk_0, 0x0);
AT(vox::NativePlaylist, m_unk_14, 0x14);
AT(vox::NativePlaylist, m_unk_30, 0x30);
