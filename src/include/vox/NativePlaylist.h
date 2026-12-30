#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/PlaylistInfos.h"
#include "vox/PlaylistState.h"
#include "vox/SegmentGroup.h"

namespace vox {
// size 0x3C
struct NativePlaylist {
    ~NativePlaylist(); // 0x1e4b7a
    NativePlaylist(vox::PlaylistInfos *infos)
        : m_unk_0(true)
        , m_unk_4(infos->m_unk_0)
        , m_unk_8(infos->m_unk_4)
        , m_unk_C(0)
        , m_unk_10(0)
        , m_unk_18(0)
        , m_unk_1C(0)
    {
        m_unk_14 = m_unk_8;
        m_unk_20 = m_unk_8;
    }
    NativePlaylist(vox::NativePlaylist &); // 0x1e50a2
    vox::PlaylistElement *GetPlaylistElement(); // 0x1e4692
    vox::PlaylistElement *PeekAtNextElement(); // 0x1e4816
    void GetState(vox::PlaylistState *state)
    {
        state->m_unk_0 = m_unk_C;
        state->m_unk_4 = m_unk_10;
        state->m_unk_8 = m_unk_14;
        state->m_unk_C = m_unk_18;
        state->m_unk_10 = m_unk_1C;
        state->m_unk_14 = m_unk_20;
        state->m_unk_18 = &m_unk_24;
    }
    void SetToPreviousState()
    {
        m_unk_24[m_unk_18]->SetToPreviousState();
        m_unk_C = m_unk_18;
        m_unk_10 = m_unk_1C;
        m_unk_14 = m_unk_20;
    }
    bool IsValid() { return m_unk_0; }
    vox::PlaylistElement *GetCurrentElement() { return m_unk_30[m_unk_10]; }
    vox::PlaylistElement *GetPlaylistElement(int index)
    {
        if (m_unk_14 != 0 && index >= 0 && index < static_cast<int>(m_unk_30.size()))
            return m_unk_30[index];
        return 0;
    }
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
