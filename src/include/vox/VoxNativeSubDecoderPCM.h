#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/SegmentState.h"
#include "vox/StringCompare.h"
#include "vox/VoxNativeSubDecoder.h"

namespace vox {
// size 0x170
struct VoxNativeSubDecoderPCM : vox::VoxNativeSubDecoder {
    virtual ~VoxNativeSubDecoderPCM(); // slot +0x00 0x1e7544
    HEADER_INLINE virtual bool Seek(unsigned int); // slot +0x0C 0x1e7d9c
    virtual void Reset(); // slot +0x10 0x1e7510
    virtual int DecodeCurrentSegmentWithOffset(void *, int); // slot +0x14 0x1e7598
    virtual int DecodeSegment(void *, int, vox::SegmentState *); // slot +0x18 0x1e7b5c
    virtual int GetBytePositionFromSampleOffset(unsigned int); // slot +0x1C 0x1e745c
    HEADER_INLINE virtual int GetDecodingBuffer(); // slot +0x20 0x1e7da4
    HEADER_INLINE virtual void ReleaseDecodingBuffer(int); // slot +0x24 0x1e7dae
    virtual int Seek(int, vox::SegmentState *); // slot +0x28 0x1e746c
    HEADER_INLINE virtual void SetDecodingBufferToSegmentPosition(vox::SegmentState *); // slot +0x2C 0x1e7db4
    virtual int EmulateDecodeCurrentSegmentWithOffset(int); // slot +0x30 0x1e7964
    virtual int EmulateDecodeSegment(int, vox::SegmentState *); // slot +0x34 0x1e77aa

    VoxNativeSubDecoderPCM(vox::StreamCursorInterface *, vox::NativeChunks *, vox::States *, vox::AudioSegments *, std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > *, vox::TransitionRules *, std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *, std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > *, vox::NativePlaylistsManager *); // 0x1e7d18
    void SetState(vox::NativeSubDecoderPCMState *); // 0x1e751a
    void GetState(vox::NativeSubDecoderPCMState *); // 0x1e7524

    char pad_8[8]; // +0x8
    unsigned short m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    char pad_1C[16]; // +0x1C
    int m_unk_2C; // +0x2C
    char pad_30[240]; // +0x30
    vox::SegmentState m_segmentState; // +0x120
    char pad_164[4]; // +0x164
    int m_unk_168; // +0x168
    char pad_16C[4]; // +0x16C
};
}
SIZE_IS(vox::VoxNativeSubDecoderPCM, 0x170);
AT(vox::VoxNativeSubDecoderPCM, m_unk_10, 0x10);
AT(vox::VoxNativeSubDecoderPCM, m_unk_2C, 0x2C);
AT(vox::VoxNativeSubDecoderPCM, m_unk_168, 0x168);
