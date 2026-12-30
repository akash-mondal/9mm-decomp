#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/SegmentState.h"
#include "vox/StringCompare.h"
#include "vox/VoxNativeSubDecoder.h"
#include "game/AdpcmState.h"

namespace vox {
// size 0x1C0
struct VoxNativeSubDecoderIMAADPCM : vox::VoxNativeSubDecoder {
    virtual ~VoxNativeSubDecoderIMAADPCM(); // slot +0x00 0x1e688e
    HEADER_INLINE virtual int Seek(unsigned int); // slot +0x0C 0x1e7454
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

    unsigned int m_samplesPerBlock; // +0x170
    void **m_decodingBuffers; // +0x174
    int m_decodedSamples[3]; // +0x178
    int m_decodedPosition[3]; // +0x184
    int m_bufferUsed[3]; // +0x190
    unsigned char *m_blockBuffer; // +0x19C
    AdpcmState m_adpcmStates[8]; // +0x1A0
};
}
SIZE_IS(vox::VoxNativeSubDecoderIMAADPCM, 0x1C0);
