#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderCursorInterface.h"
#include "vox/Mutex.h"

namespace vox {
// size 0x98
struct DecoderNativeCursor : vox::DecoderCursorInterface {
    virtual ~DecoderNativeCursor(); // slot +0x00 0x1e1996
    virtual int Decode(void *, int); // slot +0x10 0x1e1590
    virtual bool HasData(); // slot +0x18 0x1e132a
    virtual void Reset(); // slot +0x1C 0x1e1918
    virtual int GetRewindLimit(); // slot +0x20 0x1e134a
    virtual void Rewind(int); // slot +0x24 0x1e142e
    virtual int Seek(unsigned int); // slot +0x28 0x1e13a0
    virtual void SetLoop(bool); // slot +0x2C 0x1e136a

    DecoderNativeCursor(vox::DecoderInterface *, vox::StreamCursorInterface *); // 0x1e276e
    int GetStateIndex(); // 0x1e152e
    void SetImplicitSegmentCues(); // 0x1e184e
    void SetInteractiveMusicState(const char *); // 0x1e1ba6
    bool ParseFile(); // 0x1e1dc6

    vox::NativeChunks *m_nativeChunks; // +0x20
    vox::DecoderInterface *m_unk_24; // +0x24
    vox::DecoderInterface *m_unk_28; // +0x28
    vox::DecoderInterface *m_unk_2C; // +0x2C
    std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *m_unk_30; // +0x30
    vox::DecoderInterface *m_unk_34; // +0x34
    vox::DecoderInterface *m_unk_38; // +0x38
    vox::NativePlaylistsManager *m_nativePlaylistsManager; // +0x3C
    vox::FmtExtendedInfos *m_fmtExtendedInfos; // +0x40
    std::list<int, vox::SAllocator<int> > m_unk_44; // +0x44
    vox::VoxNativeSubDecoder *m_voxNativeSubDecoder; // +0x4C
    int m_unk_50; // +0x50
    vox::NativeSubDecoderState *m_unk_54; // +0x54
    vox::NativeSubDecoderState *m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    vox::Mutex m_mutex; // +0x6C
};
}
SIZE_IS(vox::DecoderNativeCursor, 0x98);
AT(vox::DecoderNativeCursor, m_nativeChunks, 0x20);
AT(vox::DecoderNativeCursor, m_unk_44, 0x44);
AT(vox::DecoderNativeCursor, m_mutex, 0x6C);
