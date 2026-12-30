#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StringCompare.h"
#include "vox/NativeFormat.h"
#include "vox/PlaylistElement.h"
#include "vox/SegmentState.h"
#include "vox/TrackParams.h"

namespace vox {
// Common part of the decoders for the segments of interactive music.
struct VoxNativeSubDecoder {
    HEADER_INLINE virtual ~VoxNativeSubDecoder() HEADER_EMPTY_BODY // slot +0x00 0x1e9cc8
    virtual bool HasData(); // slot +0x08 0x1e7f8c
    virtual int Seek(unsigned int) = 0; // slot +0x0C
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
    vox::TrackParams GetTrackParams(); // 0x1e7f50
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
    int GetNextDyingSegmentLifeState();
    bool IsExtraSegmentNeeded(vox::TransitionRule *);
    void InterpretTransitionRule(int); // 0x1e994e
    void SetState(int); // 0x1e99ea
    int EmulateDecode(int); // 0x1e9a5e
    int Decode(void *, int); // 0x1e9ba0

    static int *s_pMixingBuffer; // 0x519250
    static int s_nbMixingBufferBytes; // 0x519254

    vox::StreamCursorInterface *m_streamCursorInterface; // +0x4
    vox::NativeFormat m_format; // +0x8
    int m_dataOffset; // +0x14
    vox::AudioSegments *m_audioSegments; // +0x18
    vox::TransitionRules *m_transitionRules; // +0x1C
    vox::States *m_states; // +0x20
    std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *m_transitions; // +0x24
    std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > *m_stateNames; // +0x28
    std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > *m_segmentCues; // +0x2C
    vox::NativePlaylistsManager *m_playlistsManager; // +0x30
    int m_olderState; // +0x34
    int m_previousState; // +0x38
    int m_currentState; // +0x3C
    int m_olderPlaylist; // +0x40
    int m_previousPlaylist; // +0x44
    int m_currentPlaylist; // +0x48
    bool m_resetPlaylist; // +0x4C
    vox::PlaylistElement m_olderElement; // +0x50
    vox::PlaylistElement m_previousElement; // +0x64
    vox::PlaylistElement m_currentElement; // +0x78
    int m_previousRule; // +0x8C
    int m_currentRule; // +0x90
    int m_activeSegmentCount; // +0x94
    vox::SegmentState m_dyingSegment; // +0x98
    vox::SegmentState m_oldSegment; // +0xDC
    vox::SegmentState m_currentSegment; // +0x120
    int m_nextUpdatePosition; // +0x164
    int m_updateOffset; // +0x168
    bool m_hasData; // +0x16C
};
}
SIZE_IS(vox::VoxNativeSubDecoder, 0x170);
AT(vox::VoxNativeSubDecoder, m_olderElement, 0x50);
AT(vox::VoxNativeSubDecoder, m_dyingSegment, 0x98);
AT(vox::VoxNativeSubDecoder, m_hasData, 0x16C);
