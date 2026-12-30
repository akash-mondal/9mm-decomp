#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StringCompare.h"

namespace vox {
// size about 0x8 (never allocated alone)
struct VoxNativeSubDecoder {
    HEADER_INLINE virtual ~VoxNativeSubDecoder() HEADER_EMPTY_BODY // slot +0x00 0x1e9cc8
    virtual bool HasData(); // slot +0x08 0x1e7f8c
    virtual bool Seek(unsigned int) = 0; // slot +0x0C
    virtual void Reset(); // slot +0x10 0x1e870c
    virtual int DecodeCurrentSegmentWithOffset(void *, int) = 0; // slot +0x14
    virtual int DecodeSegment(void *, int, vox::SegmentState *) = 0; // slot +0x18
    virtual int GetBytePositionFromSampleOffset(unsigned int) = 0; // slot +0x1C
    virtual int GetDecodingBuffer() = 0; // slot +0x20
    virtual void ReleaseDecodingBuffer(int) = 0; // slot +0x24
    virtual int Seek(int, vox::SegmentState *) = 0; // slot +0x28
    virtual void SetDecodingBufferToSegmentPosition(vox::SegmentState *) = 0; // slot +0x2C
    virtual int EmulateDecodeCurrentSegmentWithOffset(int) = 0; // slot +0x30
    virtual int EmulateDecodeSegment(int, vox::SegmentState *) = 0; // slot +0x34

    VoxNativeSubDecoder(vox::StreamCursorInterface *, vox::NativeChunks *, vox::States *, vox::AudioSegments *, std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > *, vox::TransitionRules *, std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *, std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > *, vox::NativePlaylistsManager *); // 0x1e8a0a
    void EmulateMixSegmentInBuffer(int, vox::SegmentState *); // 0x1e7dba
    int EmulateMixMultipleSegments(int); // 0x1e7e96
    UnknownRet GetTrackParams(); // 0x1e7f50
    void MixSegmentInBuffer(short *, int, vox::SegmentState *); // 0x1e7f9c
    void StopSegment(vox::SegmentState *); // 0x1e8168
    void SwapOldAndCurrentSegments(); // 0x1e8228
    void UpdateDyingSegmentState(vox::TransitionRule *); // 0x1e831c
    static void Clean() throw(); // 0x1e843a
    void SetState(vox::NativeSubDecoderState *); // 0x1e8468
    void GetState(vox::NativeSubDecoderState *); // 0x1e85ba
    int MixMultipleSegments(short *, int); // 0x1e8826
    void UpdateCurrentSegmentState(vox::TransitionRule *, bool); // 0x1e8fd2
    void UpdateOldSegmentState(vox::TransitionRule *); // 0x1e92d6
    void ApplyTransitionRule(vox::TransitionRule *); // 0x1e9546
    void UpdateSegmentsStates(); // 0x1e96fa
    void InterpretTransitionRule(int); // 0x1e994e
    void SetState(int); // 0x1e99ea
    int EmulateDecode(int); // 0x1e9a5e
    int Decode(void *, int); // 0x1e9ba0

    static glitch::core::stringw *s_pMixingBuffer; // 0x519250
    static int s_nbMixingBufferBytes; // 0x519254

    vox::StreamCursorInterface *m_streamCursorInterface; // +0x4
};
}
SIZE_IS(vox::VoxNativeSubDecoder, 0x8); // estimated
AT(vox::VoxNativeSubDecoder, m_streamCursorInterface, 0x4);
