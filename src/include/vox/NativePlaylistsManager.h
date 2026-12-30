#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x10
struct NativePlaylistsManager {
    NativePlaylistsManager(); // 0x1e4a32
    ~NativePlaylistsManager(); // 0x1e4c1a
    NativePlaylistsManager(vox::NativePlaylistsManager &); // 0x1e5256
    int GetNbPlaylists(); // 0x1e4a52
    bool IsValid(); // 0x1e4a5e
    vox::PlaylistElement *PeekAtNextPlaylistElement(int); // 0x1e4a6a
    void ResetPlaylist(int); // 0x1e4a82
    void SetState(vox::NativePlaylistsManager &); // 0x1e4aa0
    void Init(int); // 0x1e4b52
    void AddPlaylistElement(vox::PlaylistElementInfos *); // 0x1e5366
    void TransposePlaylistParameters(int, int); // 0x1e55fe
    void AddPlaylist(int, vox::PlaylistInfos *); // 0x1e5a1a
    void AddGroup(vox::GroupInfos *); // 0x1e5bc0
    vox::PlaylistElement *GetPlaylistElement(int, int, int); // 0x1e5bfc
    void SetPlaylistToPreviousState(int); // 0x1e5c70

    bool m_isValid; // +0x0
    int m_unk_4; // +0x4
    int m_nbPlaylists; // +0x8
    vox::NativePlaylist **m_unk_C; // +0xC
};
}
SIZE_IS(vox::NativePlaylistsManager, 0x10);
AT(vox::NativePlaylistsManager, m_isValid, 0x0);
AT(vox::NativePlaylistsManager, m_unk_C, 0xC);
