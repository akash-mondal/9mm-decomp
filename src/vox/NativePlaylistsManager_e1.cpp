#include "vox/NativePlaylistsManager.h"
#include "vox/NativePlaylist.h"
#include "functions.h"
#include "globals.h"

int vox::NativePlaylistsManager::PeekAtNextPlaylistElement(int value)
{
    vox::NativePlaylist *nativePlaylist = reinterpret_cast<vox::NativePlaylist **>(m_unk_C)[value];
    return reinterpret_cast<int>(nativePlaylist->PeekAtNextElement());
}

vox::NativePlaylistsManager::NativePlaylistsManager()
{
    m_isValid = 1;
    m_unk_4 = 0;
    m_nbPlaylists = 0;
    m_unk_C = 0;
}

int vox::NativePlaylistsManager::GetNbPlaylists()
{
    return m_nbPlaylists;
}

void vox::NativePlaylistsManager::Init(int value)
{
    void *data = VoxAlloc(value << 2);
    m_unk_C = data;
    if (!data) {
        m_isValid = 0;
    }
}

bool vox::NativePlaylistsManager::IsValid()
{
    return m_isValid;
}

void vox::NativePlaylistsManager::ResetPlaylist(int value)
{
    if (0 <= value) {
        reinterpret_cast<vox::NativePlaylist **>(m_unk_C)[value]->Reset();
    }
}
