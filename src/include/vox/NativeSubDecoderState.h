#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/PlaylistElement.h"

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
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    int m_unk_94; // +0x94
    int m_unk_98; // +0x98
    int m_unk_9C; // +0x9C
    int m_unk_A0; // +0xA0
    int m_unk_A4; // +0xA4
    int m_unk_A8; // +0xA8
    bool m_unk_AC; // +0xAC
    int m_unk_B0; // +0xB0
    int m_unk_B4; // +0xB4
    int m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
    int m_unk_C0; // +0xC0
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    int m_unk_E8; // +0xE8
    int m_unk_EC; // +0xEC
    bool m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    int m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    int m_unk_104; // +0x104
    int m_unk_108; // +0x108
    int m_unk_10C; // +0x10C
    int m_unk_110; // +0x110
    int m_unk_114; // +0x114
    int m_unk_118; // +0x118
    int m_unk_11C; // +0x11C
    int m_unk_120; // +0x120
    int m_unk_124; // +0x124
    int m_unk_128; // +0x128
    int m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    bool m_unk_134; // +0x134
    int m_unk_138; // +0x138
    int m_unk_13C; // +0x13C
    bool m_unk_140; // +0x140
    char pad_141[3]; // +0x141
};
}
SIZE_IS(vox::NativeSubDecoderState, 0x144); // estimated
AT(vox::NativeSubDecoderState, m_nativePlaylistsManager, 0x4);
AT(vox::NativeSubDecoderState, m_unk_BC, 0xBC);
AT(vox::NativeSubDecoderState, m_unk_140, 0x140);
