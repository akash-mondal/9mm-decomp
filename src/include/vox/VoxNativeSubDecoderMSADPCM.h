#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/SegmentState.h"
#include "vox/StringCompare.h"
#include "vox/VoxNativeSubDecoder.h"

namespace vox {
// size 0x1A8
struct VoxNativeSubDecoderMSADPCM : vox::VoxNativeSubDecoder {
    virtual ~VoxNativeSubDecoderMSADPCM(); // slot +0x00 0x1fadc8
    HEADER_INLINE virtual bool Seek(unsigned int); // slot +0x0C 0x1fbe0e
    virtual void Reset(); // slot +0x10 0x1fabe0
    virtual int DecodeCurrentSegmentWithOffset(void *, int); // slot +0x14 0x1fbb8a
    virtual int DecodeSegment(void *, int, vox::SegmentState *); // slot +0x18 0x1fb93c
    virtual int GetBytePositionFromSampleOffset(unsigned int); // slot +0x1C 0x1fab32
    virtual int GetDecodingBuffer(); // slot +0x20 0x1fab56
    virtual void ReleaseDecodingBuffer(int); // slot +0x24 0x1fabb0
    virtual int Seek(int, vox::SegmentState *); // slot +0x28 0x1fb83c
    virtual void SetDecodingBufferToSegmentPosition(vox::SegmentState *); // slot +0x2C 0x1fb7a2
    virtual int EmulateDecodeCurrentSegmentWithOffset(int); // slot +0x30 0x1fb268
    virtual int EmulateDecodeSegment(int, vox::SegmentState *); // slot +0x34 0x1fb0ce
    virtual void EmulateSetDecodingBufferToSegmentPosition(vox::SegmentState *); // slot +0x38 0x1faac6

    VoxNativeSubDecoderMSADPCM(vox::StreamCursorInterface *, vox::NativeChunks *, vox::States *, vox::AudioSegments *, std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > *, vox::TransitionRules *, std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *, std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > *, vox::NativePlaylistsManager *, vox::FmtExtendedInfos *); // 0x1fae84
    int EmulateDecodeBlock(vox::SegmentState *); // 0x1faa50
    void SetState(vox::NativeSubDecoderMSADPCMState *); // 0x1fac4a
    void GetState(vox::NativeSubDecoderMSADPCMState *); // 0x1facc4
    int DecodeBlock(void *, vox::SegmentState *); // 0x1fb47a

    unsigned short m_unk_8; // +0x8
    unsigned short m_unk_A; // +0xA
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
    char pad_16C[8]; // +0x16C
    glitch::core::stringw *m_unk_174; // +0x174
    int m_unk_178[3]; // +0x178
    int m_unk_184[3]; // +0x184
    int m_unk_190[6]; // +0x190
};
}
SIZE_IS(vox::VoxNativeSubDecoderMSADPCM, 0x1A8);
AT(vox::VoxNativeSubDecoderMSADPCM, m_unk_8, 0x8);
AT(vox::VoxNativeSubDecoderMSADPCM, m_unk_D8, 0xD8);
AT(vox::VoxNativeSubDecoderMSADPCM, m_unk_190, 0x190);
