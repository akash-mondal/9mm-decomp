#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderCursorInterface.h"
#include "vox/Mutex.h"
#include "vox/StringCompare.h"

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
    vox::AudioSegments *m_audioSegments; // +0x24
    vox::States *m_states; // +0x28
    vox::TransitionRules *m_transitionRules; // +0x2C
    std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > *m_transitions; // +0x30
    std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > *m_segmentCues; // +0x34
    std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > *m_stateIndices; // +0x38
    vox::NativePlaylistsManager *m_nativePlaylistsManager; // +0x3C
    vox::FmtExtendedInfos *m_fmtExtendedInfos; // +0x40
    std::list<int, vox::SAllocator<int> > m_pendingStates; // +0x44
    vox::VoxNativeSubDecoder *m_voxNativeSubDecoder; // +0x4C
    int m_decodeCalls; // +0x50
    vox::NativeSubDecoderState *m_olderSnapshot; // +0x54
    vox::NativeSubDecoderState *m_newerSnapshot; // +0x58
    int m_samplesSinceOlderSnapshot; // +0x5C
    int m_samplesSinceNewerSnapshot; // +0x60
    int m_snapshotInterval; // +0x64
    int m_samplesSinceStateChange; // +0x68
    vox::Mutex m_mutex; // +0x6C
};
}
SIZE_IS(vox::DecoderNativeCursor, 0x98);
AT(vox::DecoderNativeCursor, m_nativeChunks, 0x20);
AT(vox::DecoderNativeCursor, m_pendingStates, 0x44);
AT(vox::DecoderNativeCursor, m_mutex, 0x6C);
