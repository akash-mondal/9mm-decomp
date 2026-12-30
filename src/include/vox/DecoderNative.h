#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderInterface.h"
#include "vox/NativePlaylistsManager.h"
#include "vox/StringCompare.h"
#include "vox/AudioSegments.h"
#include "vox/FmtExtendedInfos.h"
#include "vox/NativeChunks.h"
#include "vox/States.h"
#include "vox/TransitionParams.h"
#include "vox/TransitionRules.h"

void *VoxAlloc(unsigned long);

namespace vox {
// size 0x90
struct DecoderNative : vox::DecoderInterface {
    virtual ~DecoderNative(); // slot +0x00 0x1e1c3c
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *); // slot +0x10 0x1e2be6
    virtual void DestroyCursor(vox::DecoderCursorInterface *); // slot +0x14 0x1e1406
    HEADER_INLINE virtual int GetType(); // slot +0x18 0x1e2c9c
    HEADER_INLINE virtual stb_vorbis **GetParam(); // slot +0x1C 0x1e2ca6

    DecoderNative(); // 0x1e16b8
    void CreateTransitionRulesContainer(int count, int extraSize)
    {
        m_transitionRules.m_rules = static_cast<vox::TransitionRule *>(VoxAlloc(extraSize + sizeof(vox::TransitionRule) * (count - 1)));
        if (m_transitionRules.m_rules)
            m_transitionRules.m_count = count;
    }
    void CreateStatesContainer(int count)
    {
        m_states.m_playlists = static_cast<int *>(VoxAlloc(count * sizeof(int)));
        if (m_states.m_playlists)
            m_states.m_count = count;
    }
    void CreateTransitionsContainer(int); // 0x1e1a5c
    void CreateSegmentsInfoContainers(int, int); // 0x1e1ada

    vox::NativeChunks m_chunks; // +0x4
    vox::AudioSegments m_audioSegments; // +0x30
    vox::NativePlaylistsManager m_nativePlaylistsManager; // +0x38
    vox::States m_states; // +0x48
    vox::TransitionRules m_transitionRules; // +0x50
    std::vector<std::vector<int, vox::SAllocator<int> >, vox::SAllocator<std::vector<int, vox::SAllocator<int> > > > m_segmentCues; // +0x58
    std::vector<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> >, vox::SAllocator<std::vector<vox::TransitionParams, vox::SAllocator<vox::TransitionParams> > > > m_transitions; // +0x64
    std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::StringCompare, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > m_stateIndices; // +0x70
    vox::FmtExtendedInfos *m_fmtExtendedInfos; // +0x88
    bool m_needsParsing; // +0x8C
};
}
SIZE_IS(vox::DecoderNative, 0x90);
AT(vox::DecoderNative, m_audioSegments, 0x30);
AT(vox::DecoderNative, m_states, 0x48);
AT(vox::DecoderNative, m_needsParsing, 0x8C);
