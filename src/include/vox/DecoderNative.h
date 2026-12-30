#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderInterface.h"
#include "vox/NativePlaylistsManager.h"
#include "vox/StringCompare.h"

namespace vox {
// size 0x90
struct DecoderNative : vox::DecoderInterface {
    virtual ~DecoderNative(); // slot +0x00 0x1e1c3c
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *); // slot +0x10 0x1e2be6
    virtual void DestroyCursor(vox::DecoderCursorInterface *); // slot +0x14 0x1e1406
    HEADER_INLINE virtual int GetType(); // slot +0x18 0x1e2c9c
    HEADER_INLINE virtual stb_vorbis **GetParam(); // slot +0x1C 0x1e2ca6

    DecoderNative(); // 0x1e16b8
    void CreateTransitionsContainer(int); // 0x1e1a5c
    void CreateSegmentsInfoContainers(int, int); // 0x1e1ada

    char pad_8[16]; // +0x8
    int m_unk_18; // +0x18
    char pad_1C[8]; // +0x1C
    unsigned short m_unk_24; // +0x24
    unsigned short m_unk_26; // +0x26
    int m_unk_28; // +0x28
    unsigned short m_unk_2C; // +0x2C
    unsigned short m_unk_2E; // +0x2E
    int m_unk_30; // +0x30
    glitch::core::stringw *m_unk_34; // +0x34
    vox::NativePlaylistsManager m_nativePlaylistsManager; // +0x38
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > m_unk_58; // +0x58
    std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > m_unk_64; // +0x64
    std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > m_unk_70; // +0x70
    int m_unk_88; // +0x88
    bool m_unk_8C; // +0x8C
};
}
SIZE_IS(vox::DecoderNative, 0x90);
AT(vox::DecoderNative, m_unk_18, 0x18);
AT(vox::DecoderNative, m_unk_48, 0x48);
AT(vox::DecoderNative, m_unk_8C, 0x8C);
