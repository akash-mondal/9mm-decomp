#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/SegmentState.h"
#include "vox/StringCompare.h"
#include "vox/VoxNativeSubDecoder.h"

namespace vox {
// size 0x1C0
struct VoxNativeSubDecoderIMAADPCM : vox::VoxNativeSubDecoder {
    virtual ~VoxNativeSubDecoderIMAADPCM(); // slot +0x00 0x1e688e
    HEADER_INLINE virtual bool Seek(unsigned int); // slot +0x0C 0x1e7454
    virtual void Reset(); // slot +0x10 0x1e6684
    virtual int DecodeCurrentSegmentWithOffset(void *, int); // slot +0x14 0x1e6bd6
    virtual int DecodeSegment(void *, int, vox::SegmentState *); // slot +0x18 0x1e71e0
    virtual int GetBytePositionFromSampleOffset(unsigned int); // slot +0x1C 0x1e645e
    virtual int GetDecodingBuffer(); // slot +0x20 0x1e647a
    virtual void ReleaseDecodingBuffer(int); // slot +0x24 0x1e64d4
    virtual int Seek(int, vox::SegmentState *); // slot +0x28 0x1e6588
    virtual void SetDecodingBufferToSegmentPosition(vox::SegmentState *); // slot +0x2C 0x1e6504
    virtual int EmulateDecodeCurrentSegmentWithOffset(int); // slot +0x30 0x1e6ff4
    virtual int EmulateDecodeSegment(int, vox::SegmentState *); // slot +0x34 0x1e6e5a
    virtual void EmulateSetDecodingBufferToSegmentPosition(vox::SegmentState *); // slot +0x38 0x1e63f8

    VoxNativeSubDecoderIMAADPCM(vox::StreamCursorInterface *, vox::NativeChunks *, vox::States *, vox::AudioSegments *, std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > *, vox::TransitionRules *, std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *, std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > *, vox::NativePlaylistsManager *); // 0x1e696c
    int DecodeBlock(void *, vox::SegmentState *); // 0x1e61ae
    int EmulateDecodeBlock(vox::SegmentState *); // 0x1e6380
    void SetState(vox::NativeSubDecoderIMAADPCMState *); // 0x1e66ee
    void GetState(vox::NativeSubDecoderIMAADPCMState *); // 0x1e6768

    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    short m_unk_10; // +0x10
    unsigned short m_unk_12; // +0x12
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    char pad_1C[16]; // +0x1C
    int m_unk_2C; // +0x2C
    char pad_30[140]; // +0x30
    int m_unk_BC; // +0xBC
    char pad_C0[24]; // +0xC0
    bool m_unk_D8; // +0xD8
    char pad_D9[39]; // +0xD9
    int m_unk_100; // +0x100
    char pad_104[24]; // +0x104
    bool m_unk_11C; // +0x11C
    vox::SegmentState m_segmentState; // +0x120
    char pad_164[4]; // +0x164
    int m_unk_168; // +0x168
    char pad_16C[4]; // +0x16C
    unsigned int m_unk_170; // +0x170
    glitch::core::stringw *m_unk_174; // +0x174
    int m_unk_178[3]; // +0x178
    int m_unk_184[3]; // +0x184
    int m_unk_190[4]; // +0x190
    int m_unk_1A0[8]; // +0x1A0
};
}
SIZE_IS(vox::VoxNativeSubDecoderIMAADPCM, 0x1C0);
AT(vox::VoxNativeSubDecoderIMAADPCM, m_unk_8, 0x8);
AT(vox::VoxNativeSubDecoderIMAADPCM, m_unk_100, 0x100);
AT(vox::VoxNativeSubDecoderIMAADPCM, m_unk_1A0, 0x1A0);
