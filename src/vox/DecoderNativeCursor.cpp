// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DecoderNativeCursor.h"
#include "functions.h"
#include "globals.h"
#include "vox/AudioSegments.h"
#include "vox/DecoderNative.h"
#include "vox/FmtExtendedInfos.h"
#include "vox/GroupInfos.h"
#include "vox/NativeSubDecoderIMAADPCMState.h"
#include "vox/NativeSubDecoderMSADPCMState.h"
#include "vox/NativeSubDecoderPCMState.h"
#include "vox/PlaylistElementInfos.h"
#include "vox/PlaylistInfos.h"
#include "vox/StreamCursorInterface.h"
#include "vox/VoxNativeSubDecoder.h"
#include "vox/VoxNativeSubDecoderIMAADPCM.h"
#include "vox/VoxNativeSubDecoderMSADPCM.h"
#include "vox/VoxNativeSubDecoderPCM.h"
#include "vox/VoxNew.h"

namespace vox {

namespace {

typedef std::basic_string<char, std::char_traits<char>, SAllocator<char> > VoxString;

// Four characters at the start of the file and of each chunk.
enum ChunkId {
    CHUNK_FILE = 0x4e786f56,              // "VoxN"
    CHUNK_FORMAT = 0x746d6641,            // "Afmt"
    CHUNK_SEGMENTS = 0x6d676553,          // "Segm"
    CHUNK_CUES = 0x73657543,              // "Cues"
    CHUNK_GROUPS = 0x73707247,            // "Grps"
    CHUNK_GROUP_ELEMENTS = 0x65707247,    // "Grpe"
    CHUNK_RULES = 0x656c7552,             // "Rule"
    CHUNK_PLAYLISTS = 0x74736c50,         // "Plst"
    CHUNK_STATES = 0x74617453,            // "Stat"
    CHUNK_TRANSITIONS = 0x6e737254,       // "Trsn"
    CHUNK_MS_ADPCM = 0x6561734d           // "Msae"
};

struct ChunkHeader {
    int m_id;
    int m_size;
};

struct CueRecord {
    CueRecord() : m_unk_0(-1), m_segment(-1), m_position(0) {}

    int m_unk_0;
    int m_segment;
    int m_position;
};

struct StateRecord {
    StateRecord() : m_playlist(-1) { m_name[0] = '\0'; }

    int m_playlist;
    char m_name[28];
};

struct TransitionRecord {
    TransitionRecord() : m_from(0), m_to(0)
    {
        m_params.m_ruleIndex = -1;
        m_params.m_resetPlaylist = 0;
    }

    int m_from;
    int m_to;
    TransitionParams m_params;
};

}

DecoderCursorInterface *DecoderNative::CreateNewCursor(StreamCursorInterface *stream)
{
    return new ((VoxMemHint)0, _VoxNewTag()) DecoderNativeCursor(this, stream);
}

DecoderNativeCursor::DecoderNativeCursor(DecoderInterface *decoder, StreamCursorInterface *stream)
    : DecoderCursorInterface(decoder, stream)
    , m_nativeChunks(NULL)
    , m_audioSegments(NULL)
    , m_states(NULL)
    , m_transitionRules(NULL)
    , m_transitions(NULL)
    , m_segmentCues(NULL)
    , m_stateIndices(NULL)
    , m_nativePlaylistsManager(NULL)
    , m_fmtExtendedInfos(NULL)
    , m_voxNativeSubDecoder(NULL)
    , m_decodeCalls(0)
    , m_olderSnapshot(NULL)
    , m_newerSnapshot(NULL)
    , m_samplesSinceOlderSnapshot(0)
    , m_samplesSinceNewerSnapshot(0)
    , m_snapshotInterval(0)
    , m_samplesSinceStateChange(0)
{
    m_nativeChunks = &static_cast<DecoderNative *>(m_decoderInterface)->m_chunks;
    if (static_cast<DecoderNative *>(m_decoderInterface)->m_needsParsing) {
        if (!ParseFile()) {
            m_trackParams.Reset();
            return;
        }
        static_cast<DecoderNative *>(m_decoderInterface)->m_needsParsing = false;
    }

    m_audioSegments = &static_cast<DecoderNative *>(m_decoderInterface)->m_audioSegments;
    m_segmentCues = &static_cast<DecoderNative *>(m_decoderInterface)->m_segmentCues;
    m_transitionRules = &static_cast<DecoderNative *>(m_decoderInterface)->m_transitionRules;
    m_transitions = &static_cast<DecoderNative *>(m_decoderInterface)->m_transitions;
    m_stateIndices = &static_cast<DecoderNative *>(m_decoderInterface)->m_stateIndices;
    m_states = &static_cast<DecoderNative *>(m_decoderInterface)->m_states;
    m_fmtExtendedInfos = static_cast<DecoderNative *>(m_decoderInterface)->m_fmtExtendedInfos;

    NativePlaylistsManager &sharedPlaylists = static_cast<DecoderNative *>(m_decoderInterface)->m_nativePlaylistsManager;
    m_nativePlaylistsManager = new ((VoxMemHint)0, _VoxNewTag()) NativePlaylistsManager(sharedPlaylists);
    if (m_nativePlaylistsManager && m_nativePlaylistsManager->IsValid()) {
        if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_PCM) {
            m_voxNativeSubDecoder = new ((VoxMemHint)0, _VoxNewTag()) VoxNativeSubDecoderPCM(stream, m_nativeChunks, m_states, m_audioSegments, m_segmentCues, m_transitionRules, m_transitions, m_stateIndices, m_nativePlaylistsManager);
            m_olderSnapshot = new ((VoxMemHint)0, _VoxNewTag()) NativeSubDecoderPCMState(m_nativePlaylistsManager);
            m_newerSnapshot = new ((VoxMemHint)0, _VoxNewTag()) NativeSubDecoderPCMState(m_nativePlaylistsManager);
        } else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_IMA_ADPCM) {
            m_voxNativeSubDecoder = new ((VoxMemHint)0, _VoxNewTag()) VoxNativeSubDecoderIMAADPCM(stream, m_nativeChunks, m_states, m_audioSegments, m_segmentCues, m_transitionRules, m_transitions, m_stateIndices, m_nativePlaylistsManager);
            m_olderSnapshot = new ((VoxMemHint)0, _VoxNewTag()) NativeSubDecoderIMAADPCMState(m_nativePlaylistsManager);
            m_newerSnapshot = new ((VoxMemHint)0, _VoxNewTag()) NativeSubDecoderIMAADPCMState(m_nativePlaylistsManager);
        } else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_MS_ADPCM) {
            m_voxNativeSubDecoder = new ((VoxMemHint)0, _VoxNewTag()) VoxNativeSubDecoderMSADPCM(stream, m_nativeChunks, m_states, m_audioSegments, m_segmentCues, m_transitionRules, m_transitions, m_stateIndices, m_nativePlaylistsManager, m_fmtExtendedInfos);
            m_olderSnapshot = new ((VoxMemHint)0, _VoxNewTag()) NativeSubDecoderMSADPCMState(m_nativePlaylistsManager);
            m_newerSnapshot = new ((VoxMemHint)0, _VoxNewTag()) NativeSubDecoderMSADPCMState(m_nativePlaylistsManager);
        }

        if (!m_voxNativeSubDecoder)
            printf("[VOX W%d] Assertion failed (%s:%d): Could not initialize Vox native subdecoder\n", 1, "DecoderNativeCursor", 0x100);
        if (m_voxNativeSubDecoder) {
            m_trackParams = m_voxNativeSubDecoder->GetTrackParams();
            if (m_olderSnapshot && m_newerSnapshot && m_olderSnapshot->m_nativePlaylistsManager && m_newerSnapshot->m_nativePlaylistsManager) {
                m_snapshotInterval = static_cast<int>(m_trackParams.m_samplingRate * m_trackParams.m_numChannels * 1000 / 500.0f);
                return;
            }
        }
    }
    m_trackParams.Reset();
}

static inline bool isNull(const TransitionRule *rule) { return !rule; }

static inline unsigned int getArraySize(ChunkHeader header) { return header.m_size - sizeof(int); }

bool DecoderNativeCursor::ParseFile()
{
    if (!m_streamCursor)
        return false;
    if (m_streamCursor->Tell() != 0)
        m_streamCursor->Seek(0, 0);

    ChunkHeader header;
    if (m_streamCursor->Read(reinterpret_cast<unsigned char *>(&header), sizeof(header)) != sizeof(header))
        return false;
    if (header.m_id != CHUNK_FILE)
        return false;
    m_nativeChunks->m_fileId = header.m_id;
    m_nativeChunks->m_headerSize = header.m_size;
    m_streamCursor->Read(reinterpret_cast<unsigned char *>(m_nativeChunks->m_header), header.m_size);

    unsigned char *data;
    int segmentCount, cueCount, groupCount, groupElementCount, ruleCount, transitionCount, stateCount, playlistCount;
    GroupInfos *groupInfos;
    PlaylistElementInfos *elementInfos;
    NativePlaylistsManager *playlists;
    int dataSize;
    int position;
    int cuePosition;
    dataSize = m_nativeChunks->m_dataOffset - 16 - m_nativeChunks->m_headerSize;
    data = static_cast<unsigned char *>(VoxAlloc(dataSize));
    if (!data)
        return false;
    m_streamCursor->Read(data, dataSize);

    groupInfos = NULL;
    elementInfos = NULL;
    playlists = NULL;
    position = 0;
    while (position < dataSize) {
        memcpy(&header, data + position, sizeof(header));
        position += static_cast<int>(sizeof(header));
        if (({ __typeof__(header.m_id) v_ = header.m_id; v_; }) == CHUNK_FORMAT) {
            m_nativeChunks->m_formatId = header.m_id;
            m_nativeChunks->m_formatSize = header.m_size;
            memcpy(&m_nativeChunks->m_format, data + position, header.m_size);
            position += header.m_size;
            m_nativeChunks->m_format.m_bitsPerSample = 16;
        } else if (header.m_id == CHUNK_SEGMENTS) {
            segmentCount = *reinterpret_cast<int *>(data + position);
            int recordSize = (header.m_size - sizeof(int)) / segmentCount;
            static_cast<DecoderNative *>(m_decoderInterface)->CreateSegmentsInfoContainers(segmentCount, recordSize);
            m_audioSegments = &static_cast<DecoderNative *>(m_decoderInterface)->m_audioSegments;
            m_segmentCues = &static_cast<DecoderNative *>(m_decoderInterface)->m_segmentCues;
            AudioSegment *segment = m_audioSegments->m_segments;
            if (!segment)
                return false;
            position += static_cast<int>(sizeof(int));
            for (int i = 0; i < segmentCount; ++i) {
                memcpy(segment, data + position, recordSize);
                position += recordSize;
                ++segment;
                cuePosition = 0;
                (*m_segmentCues)[i].push_back(cuePosition);
            }
        } else if (header.m_id == CHUNK_CUES) {
            CueRecord cue;
            cueCount = *reinterpret_cast<int *>(data + position);
            position += static_cast<int>(sizeof(int));
            int recordSize = (header.m_size - sizeof(int)) / cueCount;
            for (int i = 0; i < cueCount; ++i) {
                memcpy(&cue, data + position, recordSize);
                position += recordSize;
                cuePosition = cue.m_position;
                (*m_segmentCues)[cue.m_segment].push_back(cuePosition);
            }
        } else if (header.m_id == CHUNK_GROUPS) {
            groupCount = *reinterpret_cast<int *>(data + position);
            int recordSize = (header.m_size - sizeof(int)) / groupCount;
            groupInfos = static_cast<GroupInfos *>(VoxAlloc(recordSize));
            if (!groupInfos)
                return false;
            position += static_cast<int>(sizeof(int));
            for (int i = 0; i < groupCount; ++i) {
                memcpy(groupInfos, data + position, recordSize);
                playlists->AddGroup(groupInfos);
                if (!playlists->IsValid())
                    return false;
                position += recordSize;
            }
        } else if (header.m_id == CHUNK_GROUP_ELEMENTS) {
            groupElementCount = *reinterpret_cast<int *>(data + position);
            int recordSize = (header.m_size - sizeof(int)) / groupElementCount;
            elementInfos = static_cast<PlaylistElementInfos *>(VoxAlloc(recordSize));
            if (!elementInfos)
                return false;
            position += static_cast<int>(sizeof(int));
            for (int i = 0; i < groupElementCount; ++i) {
                memcpy(elementInfos, data + position, recordSize);
                playlists->AddPlaylistElement(elementInfos);
                if (!playlists->IsValid())
                    return false;
                position += recordSize;
            }
        } else if (header.m_id == CHUNK_RULES) {
            ruleCount = *reinterpret_cast<int *>(data + position);
            int recordSize = (header.m_size - sizeof(int)) / ruleCount;
            static_cast<DecoderNative *>(m_decoderInterface)->CreateTransitionRulesContainer(ruleCount, recordSize);
            m_transitionRules = &static_cast<DecoderNative *>(m_decoderInterface)->m_transitionRules;
            TransitionRule *rule = m_transitionRules->m_rules;
            if (isNull(rule))
                return false;
            position += static_cast<int>(sizeof(int));
            for (int i = 0; i < ruleCount; ++i) {
                memcpy(rule, data + position, recordSize);
                position += recordSize;
                ++rule;
            }
        } else if (header.m_id == CHUNK_PLAYLISTS) {
            playlistCount = *reinterpret_cast<int *>(data + position);
            position += static_cast<int>(sizeof(int));
            int recordSize = (header.m_size - sizeof(int)) / playlistCount;
            static_cast<DecoderNative *>(m_decoderInterface)->m_nativePlaylistsManager.Init(playlistCount);
            playlists = &static_cast<DecoderNative *>(m_decoderInterface)->m_nativePlaylistsManager;
            if (playlists->IsValid()) {
                PlaylistInfos infos;
                infos.m_unk_0 = 0;
                infos.m_unk_4 = 1;
                for (int i = 0; i < playlistCount; ++i) {
                    memcpy(&infos, data + position, recordSize);
                    playlists->AddPlaylist(i, &infos);
                    if (!playlists->IsValid())
                        return false;
                    position += recordSize;
                }
            }
        } else if (header.m_id == CHUNK_STATES) {
            stateCount = *reinterpret_cast<int *>(data + position);
            int recordSize = getArraySize(header) / stateCount;
            static_cast<DecoderNative *>(m_decoderInterface)->CreateStatesContainer(stateCount);
            m_states = &static_cast<DecoderNative *>(m_decoderInterface)->m_states;
            if (!m_states->m_playlists)
                return false;
            position += static_cast<int>(sizeof(int));
            m_stateIndices = &static_cast<DecoderNative *>(m_decoderInterface)->m_stateIndices;
            StateRecord state;
            VoxString name;
            for (int i = 0; i < stateCount; ++i) {
                memcpy(&state, data + position, recordSize);
                position += recordSize;
                m_states->m_playlists[i] = state.m_playlist;
                name += state.m_name;
                (*m_stateIndices)[name] = i;
                name.clear();
            }
        } else if (header.m_id == CHUNK_TRANSITIONS) {
            transitionCount = *reinterpret_cast<int *>(data + position);
            position += static_cast<int>(sizeof(int));
            int recordSize = (header.m_size - sizeof(int)) / transitionCount;
            static_cast<DecoderNative *>(m_decoderInterface)->CreateTransitionsContainer(stateCount);
            m_transitions = &static_cast<DecoderNative *>(m_decoderInterface)->m_transitions;
            TransitionRecord transition;
            for (int i = 0; i < transitionCount; ++i) {
                memcpy(&transition, data + position, recordSize);
                position += recordSize;
                (*m_transitions)[transition.m_from].push_back(transition.m_params);
            }
        } else if (header.m_id == CHUNK_MS_ADPCM) {
            static_cast<DecoderNative *>(m_decoderInterface)->m_fmtExtendedInfos = new ((VoxMemHint)0, _VoxNewTag()) FmtExtendedInfos();
            m_fmtExtendedInfos = static_cast<DecoderNative *>(m_decoderInterface)->m_fmtExtendedInfos;
            if (m_fmtExtendedInfos) {
                m_fmtExtendedInfos->m_size = header.m_size;
                m_fmtExtendedInfos->m_samplesPerBlock = *reinterpret_cast<short *>(data + position);
                position += static_cast<int>(sizeof(short));
                m_fmtExtendedInfos->m_coefficientCount = *reinterpret_cast<short *>(data + position);
                position += static_cast<int>(sizeof(short));
                for (int i = 0; i < m_fmtExtendedInfos->m_coefficientCount; ++i) {
                    m_fmtExtendedInfos->m_coefficients[i][0] = *reinterpret_cast<short *>(data + position);
                    position += static_cast<int>(sizeof(short));
                    m_fmtExtendedInfos->m_coefficients[i][1] = *reinterpret_cast<short *>(data + position);
                    position += static_cast<int>(sizeof(short));
                }
            }
        } else {
            position += header.m_size;
        }
    }

    SetImplicitSegmentCues();
    VoxFree(groupInfos);
    VoxFree(elementInfos);
    VoxFree(data);
    return true;
}

DecoderNative::~DecoderNative()
{
    if (m_audioSegments.m_segments) {
        VoxFree(m_audioSegments.m_segments);
        m_audioSegments.m_segments = NULL;
        m_audioSegments.m_count = 0;
    }
    if (m_transitionRules.m_rules) {
        VoxFree(m_transitionRules.m_rules);
        m_transitionRules.m_rules = NULL;
        m_transitionRules.m_count = 0;
    }
    if (m_states.m_playlists) {
        VoxFree(m_states.m_playlists);
        m_states.m_playlists = NULL;
        m_states.m_count = 0;
    }
    if (m_fmtExtendedInfos) {
        VoxFree(m_fmtExtendedInfos);
        m_fmtExtendedInfos = NULL;
    }
}

void DecoderNativeCursor::SetInteractiveMusicState(const char *state)
{
    typedef std::map<VoxString, int, StringCompare, SAllocator<std::pair<const VoxString, int> > > StateMap;
    m_mutex.Lock();
    VoxString name(state);
    StateMap::const_iterator found = m_stateIndices->find(name);
    if (found != m_stateIndices->end())
        m_pendingStates.push_front(found->second);
    m_mutex.Unlock();
}

DecoderInterface *DecoderNativeFactory(void *)
{
    return new ((VoxMemHint)0, _VoxNewTag()) DecoderNative();
}

void DecoderNative::CreateSegmentsInfoContainers(int count, int extraSize)
{
    m_audioSegments.m_segments = static_cast<AudioSegment *>(VoxAlloc(extraSize + sizeof(AudioSegment) * (count - 1)));
    if (m_audioSegments.m_segments) {
        m_audioSegments.m_count = count;
        m_segmentCues.reserve(count);
        m_segmentCues = std::vector<std::vector<int, SAllocator<int> >, SAllocator<std::vector<int, SAllocator<int> > > >(count);
    }
}

void DecoderNative::CreateTransitionsContainer(int count)
{
    m_transitions.reserve(count);
    m_transitions = std::vector<std::vector<TransitionParams, SAllocator<TransitionParams> >, SAllocator<std::vector<TransitionParams, SAllocator<TransitionParams> > > >(count);
}

DecoderNativeCursor::~DecoderNativeCursor()
{
    if (m_voxNativeSubDecoder) {
        m_voxNativeSubDecoder->~VoxNativeSubDecoder();
        VoxFree(m_voxNativeSubDecoder);
        m_voxNativeSubDecoder = NULL;
    }
    if (m_olderSnapshot) {
        m_olderSnapshot->~NativeSubDecoderState();
        VoxFree(m_olderSnapshot);
        m_olderSnapshot = NULL;
    }
    if (m_newerSnapshot) {
        m_newerSnapshot->~NativeSubDecoderState();
        VoxFree(m_newerSnapshot);
        m_newerSnapshot = NULL;
    }
    if (m_nativePlaylistsManager) {
        m_nativePlaylistsManager->~NativePlaylistsManager();
        VoxFree(m_nativePlaylistsManager);
        m_nativePlaylistsManager = NULL;
    }
}

void DecoderNativeCursor::Reset()
{
    if (m_voxNativeSubDecoder) {
        m_voxNativeSubDecoder->Reset();
        m_decodeCalls = 0;
        m_samplesSinceOlderSnapshot = 0;
        m_samplesSinceNewerSnapshot = 0;
        m_samplesSinceStateChange = 0;
        m_mutex.Lock();
        m_pendingStates.clear();
        m_mutex.Unlock();
    }
}

void DecoderNativeCursor::SetImplicitSegmentCues()
{
    int segmentCount = m_audioSegments->m_count;
    for (int i = 0; i < segmentCount; ++i) {
        int cueCount = (*m_segmentCues)[i].size();
        int cue;
        if (cueCount == 1) {
            cue = 0;
            (*m_segmentCues)[i].push_back(cue);
        }
        if (cueCount <= 2) {
            cue = m_audioSegments->m_segments[i].m_sampleCount - 1;
            (*m_segmentCues)[i].push_back(cue);
        }
        cue = m_audioSegments->m_segments[i].m_sampleCount - 1;
        (*m_segmentCues)[i].push_back(cue);
    }
}

DecoderNative::DecoderNative()
{
    m_needsParsing = true;
    m_fmtExtendedInfos = NULL;
}

int DecoderNativeCursor::Decode(void *buffer, int sampleCount)
{
    if (!m_voxNativeSubDecoder)
        printf("[VOX W%d] Assertion failed (%s:%d): Not Vox native subdecoder, cannot decode\n\n", 1, "Decode", 0x144);
    if (!m_voxNativeSubDecoder)
        return 0;

    if (m_decodeCalls == 1 || m_samplesSinceNewerSnapshot + sampleCount > m_snapshotInterval) {
        NativeSubDecoderState *snapshot = m_olderSnapshot;
        m_olderSnapshot = m_newerSnapshot;
        m_newerSnapshot = snapshot;
        if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_IMA_ADPCM)
            static_cast<VoxNativeSubDecoderIMAADPCM *>(m_voxNativeSubDecoder)->GetState(static_cast<NativeSubDecoderIMAADPCMState *>(snapshot));
        else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_PCM)
            static_cast<VoxNativeSubDecoderPCM *>(m_voxNativeSubDecoder)->GetState(static_cast<NativeSubDecoderPCMState *>(snapshot));
        else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_MS_ADPCM)
            static_cast<VoxNativeSubDecoderMSADPCM *>(m_voxNativeSubDecoder)->GetState(static_cast<NativeSubDecoderMSADPCMState *>(snapshot));
        m_samplesSinceOlderSnapshot = m_samplesSinceNewerSnapshot;
        m_samplesSinceNewerSnapshot = 0;
    }

    int state = GetStateIndex();
    if (state >= 0) {
        m_voxNativeSubDecoder->SetState(state);
        m_samplesSinceStateChange = 0;
    } else if (m_decodeCalls == 0) {
        m_voxNativeSubDecoder->SetState(0);
    }

    int decoded = m_voxNativeSubDecoder->Decode(buffer, sampleCount);
    if (m_decodeCalls != 0) {
        m_samplesSinceOlderSnapshot += decoded;
        m_samplesSinceNewerSnapshot += decoded;
        m_samplesSinceStateChange += decoded;
    }
    ++m_decodeCalls;
    return decoded;
}

int DecoderNativeCursor::GetStateIndex()
{
    m_mutex.Lock();
    if (m_pendingStates.size() > 0) {
        int state = m_pendingStates.back();
        m_pendingStates.pop_back();
        m_mutex.Unlock();
        return state;
    }
    m_mutex.Unlock();
    return -1;
}

void DecoderNativeCursor::Rewind(int sampleCount)
{
    if (!m_voxNativeSubDecoder)
        return;

    int samplesToDecode;
    if (m_samplesSinceNewerSnapshot >= sampleCount) {
        if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_IMA_ADPCM)
            static_cast<VoxNativeSubDecoderIMAADPCM *>(m_voxNativeSubDecoder)->SetState(static_cast<NativeSubDecoderIMAADPCMState *>(m_newerSnapshot));
        else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_PCM)
            static_cast<VoxNativeSubDecoderPCM *>(m_voxNativeSubDecoder)->SetState(static_cast<NativeSubDecoderPCMState *>(m_newerSnapshot));
        else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_MS_ADPCM)
            static_cast<VoxNativeSubDecoderMSADPCM *>(m_voxNativeSubDecoder)->SetState(static_cast<NativeSubDecoderMSADPCMState *>(m_newerSnapshot));
        samplesToDecode = m_samplesSinceNewerSnapshot - sampleCount;
    } else if (sampleCount <= m_samplesSinceOlderSnapshot) {
        if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_IMA_ADPCM)
            static_cast<VoxNativeSubDecoderIMAADPCM *>(m_voxNativeSubDecoder)->SetState(static_cast<NativeSubDecoderIMAADPCMState *>(m_olderSnapshot));
        else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_PCM)
            static_cast<VoxNativeSubDecoderPCM *>(m_voxNativeSubDecoder)->SetState(static_cast<NativeSubDecoderPCMState *>(m_olderSnapshot));
        else if (m_nativeChunks->m_format.m_formatTag == NativeFormat::FORMAT_MS_ADPCM)
            static_cast<VoxNativeSubDecoderMSADPCM *>(m_voxNativeSubDecoder)->SetState(static_cast<NativeSubDecoderMSADPCMState *>(m_olderSnapshot));
        samplesToDecode = m_samplesSinceOlderSnapshot - sampleCount;
    } else {
        printf("[VOX W%d] %s\n", 4, "Trying to rewind native decoder before oldest snapshot");
        return;
    }
    if (samplesToDecode > 0)
        m_voxNativeSubDecoder->EmulateDecode(samplesToDecode);
}

void DecoderNative::DestroyCursor(DecoderCursorInterface *cursor)
{
    if (cursor) {
        cursor->~DecoderCursorInterface();
        VoxFree(cursor);
    }
}

int DecoderNativeCursor::Seek(unsigned int position)
{
    if (!m_voxNativeSubDecoder)
        printf("[VOX W%d] Assertion failed (%s:%d): Not Vox native subdecoder, cannot Seek\n\n", 1, "Seek", 0x38a);
    if (!m_voxNativeSubDecoder)
        return -1;
    return m_voxNativeSubDecoder->Seek(position);
}

void DecoderNativeCursor::SetLoop(bool)
{
    if (!m_voxNativeSubDecoder)
        printf("[VOX W%d] Assertion failed (%s:%d): Not Vox native subdecoder, cannot SetLoop\n\n", 1, "SetLoop", 0x3c7);
}

int DecoderNativeCursor::GetRewindLimit()
{
    int limit = m_samplesSinceNewerSnapshot;
    if (limit <= m_samplesSinceStateChange)
        return m_samplesSinceStateChange >= m_samplesSinceOlderSnapshot ? m_samplesSinceOlderSnapshot : limit;
    return 0;
}

bool DecoderNativeCursor::HasData()
{
    if (m_voxNativeSubDecoder)
        return m_voxNativeSubDecoder->HasData();
    return false;
}

}
