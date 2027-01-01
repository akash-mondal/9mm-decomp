// The sound engine: emitters (playing sounds), data objects (loaded sounds), the priority banks and the engine that owns them.
#include "vox/VoxEngineInternal.h"
#include "vox/DataHandle.h"
#include "vox/DataObj.h"
#include "vox/DecoderCursorInterface.h"
#include "vox/DecoderInterface.h"
#include "vox/DecoderNativeCursor.h"
#include "vox/DecoderRaw.h"
#include "vox/DriverMacOSXAudioUnit.h"
#include "vox/DriverMacOSXAudioUnitSource.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterObj.h"
#include "vox/FileSystemInterface.h"
#include "vox/FileSystemStdio.h"
#include "vox/PriorityBank.h"
#include "vox/PriorityBankElement.h"
#include "vox/PriorityBankManager.h"
#include "vox/ScopedLock.h"
#include "vox/StreamCursorInterface.h"
#include "vox/StreamInterface.h"
#include "vox/StreamMemoryBuffer.h"
#include "vox/StreamMemoryBufferParams.h"
#include "vox/VoxNativeSubDecoder.h"
#include "vox/VoxNew.h"
#include "functions.h"
#include <algorithm>
#include <cfloat>
#include <climits>
#include <cstdio>
#include <cstring>

namespace vox {

namespace {

enum EmitterState {
    EMITTER_ERROR = -1,
    EMITTER_IDLE = 0,
    EMITTER_PLAYING = 1,
    EMITTER_PAUSED = 2,
    EMITTER_STOPPED = 3
};

enum EmitterParameter {
    EMITTER_RELATIVE_TO_LISTENER,
    EMITTER_MAX_DISTANCE,
    EMITTER_REFERENCE_DISTANCE,
    EMITTER_ROLLOFF_FACTOR,
    EMITTER_INNER_CONE_ANGLE,
    EMITTER_OUTER_CONE_ANGLE,
    EMITTER_OUTER_CONE_GAIN,
    EMITTER_PARAMETER_7,
    EMITTER_POSITION,
    EMITTER_VELOCITY,
    EMITTER_DIRECTION,
    EMITTER_PARAMETER_COUNT
};

enum ListenerParameter {
    LISTENER_DOPPLER_FACTOR,
    LISTENER_SPEED_OF_SOUND,
    LISTENER_DISTANCE_MODEL,
    LISTENER_PARAMETER_3,
    LISTENER_POSITION,
    LISTENER_VELOCITY,
    LISTENER_ORIENTATION,
    LISTENER_PARAMETER_COUNT
};

enum DataState {
    DATA_ERROR = -1,
    DATA_READY = 0,
    DATA_LOADING = 3
};

enum BankBehavior {
    BANK_STEAL_OLDEST,
    BANK_STEAL_LOWEST_PRIORITY,
    BANK_STEAL_LOWEST_OR_OLDEST,
    BANK_UNLIMITED
};

const int DECODER_NATIVE = 4;
const int GROUP_COUNT = 32;
const int MAX_FACTORIES = 31;
const int TIME_STAMP_GROUPS = 16;
const float FADE_EPSILON = 0.001f;
const float MAX_UPDATE_TIME = 0.1f;

typedef std::vector<unsigned char *, SAllocator<unsigned char *> > BufferList;
typedef std::vector<PriorityBankElement, SAllocator<PriorityBankElement> > BankElements;
typedef std::list<long long, SAllocator<long long> > IdList;
typedef std::map<long long, Handlable *, HandleIdCompStruct, SAllocator<std::pair<long long, Handlable *> > > HandlableMap;

}

VoxEngineInternal *VoxEngineInternal::s_voxEngineInternal = NULL;

PriorityBankManager::~PriorityBankManager() throw()
{
    m_banks.clear();
}

DataObj::~DataObj()
{
}

DataObj::DataObj(long long id, StreamInterface *stream, DecoderInterface *decoder, const TrackParams &trackParams, int group, int priorityBankId)
    : Handlable(id), m_group(group), m_priorityBankId(priorityBankId), m_uid(-1), m_trackParams(trackParams),
      m_streamInterface(stream), m_decoderInterface(decoder), m_unk_6C(-1), m_updateQueued(false), m_released(false),
      m_state(DATA_READY)
{
}

DataObj::DataObj(long long id, StreamInterface *stream, DecoderInterface *decoder, int group, VoxSourceLoadingFlags loadingFlags, int priorityBankId)
    : Handlable(id), m_group(group), m_priorityBankId(priorityBankId), m_uid(-1),
      m_streamInterface(stream), m_decoderInterface(decoder), m_unk_6C(-1), m_updateQueued(false), m_released(false),
      m_state(DATA_LOADING), m_loadingFlags(loadingFlags)
{
}

VoxEngineInternal::~VoxEngineInternal()
{
    _ReleaseAllDatasource();
    if (m_dataObjects.m_objects.size() > 0 || m_emitters.m_objects.size() > 0 ||
        m_newDataObjects.m_objects.size() > 0 || m_newEmitters.m_objects.size() > 0) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not all data was released\n", 1, __FUNCTION__, 0x4c);
    }
    VoxNativeSubDecoder::Clean();
    if (m_priorityBankManager) {
        m_priorityBankManager->~PriorityBankManager();
        VoxFree(m_priorityBankManager);
    }
    if (m_driver) {
        m_driver->~DriverMacOSXAudioUnit();
        VoxFree(m_driver);
    }
    FileSystemInterface::DestroyInstance();
    if (m_unk_688) {
        VoxFree(m_unk_688);
    }
    s_voxEngineInternal = NULL;
}

void VoxEngineInternal::_ReleaseAllDatasource() throw()
{
    HandlableMap::iterator it = m_dataObjects.m_objects.begin();
    HandlableMap::iterator end = m_dataObjects.m_objects.end();
    for (; end != it; ++it) {
        ReleaseDatasource(static_cast<DataObj *>(it->second));
    }
    m_dataObjects.m_objects.clear();

    HandlableMap::iterator it2 = m_newDataObjects.m_objects.begin();
    HandlableMap::iterator end2 = m_newDataObjects.m_objects.end();
    for (; end2 != it2; it2++) {
        ReleaseDatasource(static_cast<DataObj *>(it2->second));
    }
    m_newDataObjects.m_objects.clear();
}

int VoxEngineInternal::GetEmitterHandles(DataHandle &dataHandle, EmitterHandle *handles, int maxHandles)
{
    int count = 0;
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (data) {
        m_emitterAccess.GetReadAccess();
        m_newEmitterAccess.GetReadAccess();
        HandlableMap::iterator it = m_emitters.m_objects.begin();
        HandlableMap::iterator end = m_emitters.m_objects.end();
        for (; it != end && count < maxHandles; ++it) {
            EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
            if (emitter->m_dataObj == data) {
                handles[count] = EmitterHandle(emitter->GetId(), &s_voxEngineInternal, emitter, m_timeStamps[emitter->m_timeStampGroup], emitter->m_timeStampGroup);
                ++count;
            }
        }
        it = m_newEmitters.m_objects.begin();
        end = m_newEmitters.m_objects.end();
        for (; it != end && count < maxHandles; it++) {
            EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
            if (emitter->m_dataObj == data) {
                handles[count] = EmitterHandle(emitter->GetId(), &s_voxEngineInternal, emitter, m_timeStamps[emitter->m_timeStampGroup], emitter->m_timeStampGroup);
                ++count;
            }
        }
        m_newEmitterAccess.ReleaseReadAccess();
        m_emitterAccess.ReleaseReadAccess();
    }
    m_dataAccess.ReleaseReadAccess();
    return count;
}

template<typename T, typename U> inline bool isLess(T a, U b) { return a < b; }

int VoxEngineInternal::GetAllEmitters(EmitterHandle *handles, int maxHandles)
{
    int count = 0;
    m_emitterAccess.GetReadAccess();
    m_newEmitterAccess.GetReadAccess();
    HandlableMap::iterator it = m_emitters.m_objects.begin();
    HandlableMap::iterator end = m_emitters.m_objects.end();
    for (; it != end && isLess(count, maxHandles); it++, ++count) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        handles[count] = EmitterHandle(emitter->GetId(), &s_voxEngineInternal, emitter, m_timeStamps[emitter->m_timeStampGroup], emitter->m_timeStampGroup);
    }
    it = m_newEmitters.m_objects.begin();
    end = m_newEmitters.m_objects.end();
    for (; it != end && isLess(count, maxHandles); it++, ++count) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        handles[count] = EmitterHandle(emitter->GetId(), &s_voxEngineInternal, emitter, m_timeStamps[emitter->m_timeStampGroup], emitter->m_timeStampGroup);
    }
    m_newEmitterAccess.ReleaseReadAccess();
    m_emitterAccess.ReleaseReadAccess();
    return count;
}

void VoxEngineInternal::StopAllEmitters(unsigned int groups, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    m_newEmitterAccess.GetReadAccess();
    HandlableMap::iterator it = m_emitters.m_objects.begin();
    HandlableMap::iterator end = m_emitters.m_objects.end();
    for (; it != end; it++) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        if (emitter->IsGroup(groups)) {
            Stop(emitter, fadeTime);
        }
    }
    it = m_newEmitters.m_objects.begin();
    end = m_newEmitters.m_objects.end();
    for (; it != end; it++) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        if (emitter->IsGroup(groups)) {
            Stop(emitter, fadeTime);
        }
    }
    m_newEmitterAccess.ReleaseReadAccess();
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::PauseAllEmitters(unsigned int groups, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    m_newEmitterAccess.GetReadAccess();
    for (HandlableMap::iterator it = m_emitters.m_objects.begin(), end = m_emitters.m_objects.end(); it != end; it++) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        const int isFlag6 = emitter->IsGroup(groups) && emitter;
        if (isFlag6) {
            emitter->Pause(fadeTime);
        }
    }
    for (HandlableMap::iterator it = m_newEmitters.m_objects.begin(), end = m_newEmitters.m_objects.end(); it != end; it++) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        if (emitter->IsGroup(groups) && emitter) {
            emitter->Pause(fadeTime);
        }
    }
    m_newEmitterAccess.ReleaseReadAccess();
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::ResumeAllEmitters(unsigned int groups, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    m_newEmitterAccess.GetReadAccess();
    for (HandlableMap::iterator it = m_emitters.m_objects.begin(), end = m_emitters.m_objects.end(); end != it; it++) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        const int isFlag6 = emitter->IsGroup(groups) && emitter;
        if (isFlag6) {
            emitter->Resume(fadeTime);
        }
    }
    for (HandlableMap::iterator it = m_newEmitters.m_objects.begin(), end = m_newEmitters.m_objects.end(); it != end; it++) {
        EmitterObj *emitter = static_cast<EmitterObj *>(it->second);
        if (emitter->IsGroup(groups) && emitter) {
            emitter->Resume(fadeTime);
        }
    }
    m_newEmitterAccess.ReleaseReadAccess();
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::UpdateEmitters(float elapsed)
{
    m_mutex.Lock();
    if (m_suspendCount > 0) {
        m_mutex.Unlock();
        return;
    }

    elapsed = elapsed < 0.0f ? 0.0f : (elapsed > MAX_UPDATE_TIME ? MAX_UPDATE_TIME : elapsed);
    Update3D();
    if (m_driver) {
        m_driver->Update(elapsed);
    }
    m_masterFader.Update(elapsed);
    float masterGain = m_masterFader.GetValue();
    for (int i = 0; i < GROUP_COUNT; ++i) {
        m_groupFaders[i].Update(elapsed);
        m_groupGains[i] = m_groupFaders[i].GetValue() * masterGain;
    }
    m_mutex.Unlock();

    m_emitterAccess.GetWriteAccess();
    m_newEmitterAccess.GetWriteAccess();
    if ((int)m_newEmitters.m_objects.size() > 0) {
        m_emitters.Merge(&m_newEmitters);
        m_newEmitters.m_objects.clear();
    }
    m_newEmitterAccess.ReleaseWriteAccess();
    m_emitterAccess.ReleaseWriteAccess();

    m_emitterAccess.GetReadAccess();
    for (HandlableMap::iterator it = m_emitters.m_objects.begin(); it != m_emitters.m_objects.end(); ++it) {
        int group = static_cast<EmitterObj *>(it->second)->GetGroup();
        static_cast<EmitterObj *>(it->second)->m_groupGain = m_groupGains[group];
        static_cast<EmitterObj *>(it->second)->Update(elapsed);
    }
    for (HandlableMap::iterator it = m_emitters.m_objects.begin(); it != m_emitters.m_objects.end(); ++it) {
        if (static_cast<EmitterObj *>(it->second)->ShouldDie()) {
            m_deadEmitters.push_back(static_cast<EmitterObj *>(it->second));
        }
    }
    if (m_priorityBankManager) {
        m_priorityBankManager->Update();
    }
    m_emitterAccess.ReleaseReadAccess();

    if (m_deadEmitters.size() > 0) {
        m_emitterAccess.GetWriteAccess();
        while (m_deadEmitters.size() > 0) {
            KillEmitter(static_cast<EmitterObj *>(m_emitters.Detach(m_deadEmitters.back()->GetId())));
            m_deadEmitters.pop_back();
        }
        m_emitterAccess.ReleaseWriteAccess();
    }
}

HandlableContainer::~HandlableContainer() throw()
{
    Clear();
}

void HandlableContainer::Clear()
{
    HandlableMap::iterator it = m_objects.begin();
    HandlableMap::iterator end = m_objects.end();
    for (; it != end; it++) {
        if (it->second) {
            it->second->~Handlable();
            VoxFree(it->second);
        }
    }
    m_objects.clear();
}

void VoxEngineInternal::UpdateSources()
{
    if (m_suspendCount > 0) {
        return;
    }

    m_dataAccess.GetWriteAccess();
    m_newDataAccess.GetWriteAccess();
    if ((int)m_newDataObjects.m_objects.size() > 0) {
        m_dataObjects.Merge(&m_newDataObjects);
        m_newDataObjects.m_objects.clear();
    }
    m_newDataAccess.ReleaseWriteAccess();
    m_dataAccess.ReleaseWriteAccess();

    m_dataToUpdateMutex.Lock();
    int count = m_dataToUpdate.size();
    m_dataToUpdateMutex.Unlock();

    for (int i = 0; i < count; ++i) {
        m_dataAccess.GetWriteAccess();
        m_dataToUpdateMutex.Lock();
        DataObj *data = m_dataToUpdate.front();
        m_dataToUpdate.pop_front();
        m_dataToUpdateMutex.Unlock();
        if (data->ShouldDie()) {
            DetachDataObject(data->GetId());
            m_dataAccess.ReleaseWriteAccess();
            ReleaseDatasource(data);
        } else {
            data->m_updateQueued = false;
            m_dataAccess.ReleaseWriteAccess();
            m_dataAccess.GetReadAccess();
            data->Update();
            m_dataAccess.ReleaseReadAccess();
        }
    }
}

void HandlableContainer::Merge(HandlableContainer *other)
{
    for (HandlableMap::iterator it = other->m_objects.begin(); it != other->m_objects.end(); ++it) {
        Attach(it->second);
    }
}

VoxEngineInternal *VoxEngineInternal::GetVoxEngineInternal()
{
    if (!s_voxEngineInternal) {
        s_voxEngineInternal = new ((VoxMemHint)0, _VoxNewTag()) VoxEngineInternal();
        if (!s_voxEngineInternal) {
            printf("[VOX W%d] Assertion failed (%s:%d): VoxEngineInternal creation failed\n\n", 1, __FUNCTION__, 0x1b);
        }
        return s_voxEngineInternal;
    }
    return s_voxEngineInternal;
}


VoxEngineInternal::VoxEngineInternal()
    : m_dopplerFactor(1.0f), m_speedOfSound(343.3f), m_distanceModel(4), m_unk_520(0), m_streamTypeCount(0), m_decoderTypeCount(0)
{
    m_deadEmitters.reserve(128);
    m_unk_44.reserve(128);

    m_masterFader = VoxFader(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < GROUP_COUNT; ++i) {
        m_groupFaders[i] = VoxFader(0.0f, 1.0f, 0.0f);
    }
    for (int i = 0; i < LISTENER_PARAMETER_COUNT; ++i) {
        m_parameterChanged[i] = false;
    }

    m_priorityBankManager = new ((VoxMemHint)0, _VoxNewTag()) PriorityBankManager(20);
    m_driver = NULL;
    memset(m_timeStamps, 0, sizeof(m_timeStamps));
    m_timeStampGroup = 0;
    m_suspendCount = 0;
    m_unk_688 = NULL;
    m_unk_68C = 0;
}

PriorityBankManager::PriorityBankManager(int bankCount)
    : m_bankCount(bankCount)
{
    m_banks.reserve(m_bankCount);
    for (int i = 0; i < m_bankCount; ++i) {
        m_banks.push_back(PriorityBank(-INT_MAX, INT_MAX, BANK_UNLIMITED));
    }
}

DataHandle VoxEngineInternal::ConvertToRawSource(DataHandle &dataHandle)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (!data) {
        m_dataAccess.ReleaseReadAccess();
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    DataHandle result;
    {
        StreamCursorInterface *streamCursor = NULL;
        StreamInterface *stream = data->GetStream();
        DecoderInterface *decoder = data->GetDecoder();
        if (stream) {
            streamCursor = stream->CreateNewCursor();
        }
        if (streamCursor) {
            DecoderCursorInterface *cursor = NULL;
            if (decoder) {
                cursor = decoder->CreateNewCursor(streamCursor);
            }
            if (cursor) {
                int size = cursor->m_trackParams.GetDataSize();
                if (size <= 0) {
                    decoder->DestroyCursor(cursor);
                    stream->DestroyCursor(streamCursor);
                    m_dataAccess.ReleaseReadAccess();
                    return DataHandle(-1, NULL, NULL, 0, 0);
                }

                int decodedSize = 0;
                void *samples = VoxAlloc(size);
                if (samples) {
                    cursor->Seek(0);
                    decodedSize = cursor->Decode(samples, size);
                    if (size != decodedSize) {
                        printf("[VOX W%d] (%s) Data size not the size expected : %d B instead of %d B\n", 4, __FUNCTION__, decodedSize, size);
                    }
                }
                TrackParams trackParams;
                trackParams = cursor->m_trackParams;
                decoder->DestroyCursor(cursor);
                stream->DestroyCursor(streamCursor);
                m_dataAccess.ReleaseReadAccess();
                if (samples) {
                    StreamMemoryBufferParams buffer;
                    buffer.m_unk_0 = reinterpret_cast<int>(samples);
                    buffer.m_unk_4 = decodedSize;
                    buffer.m_unk_8 = false;
                    buffer.m_unk_9 = true;
                    result = LoadDataSource(0, &buffer, 0, &trackParams, data->GetGroup());
                }
            } else {
                stream->DestroyCursor(streamCursor);
            }
        } else {
            m_dataAccess.ReleaseReadAccess();
        }
    }
    return result;
}

DataHandle VoxEngineInternal::LoadDataSource(int streamType, void *streamParams, int decoderType, void *decoderParams, int group)
{
    StreamInterface *stream = NULL;
    if (streamType >= 0 && streamType < m_streamTypeCount && m_streamFactories[streamType]) {
        stream = m_streamFactories[streamType](streamParams);
    }
    if (!stream) {
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    DecoderInterface *decoder = NULL;
    if (decoderType >= 0 && decoderType < m_decoderTypeCount && m_decoderFactories[decoderType]) {
        decoder = m_decoderFactories[decoderType](decoderParams);
    }
    if (!decoder) {
        stream->~StreamInterface();
        VoxFree(stream);
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    DataObj *data = NULL;
    StreamCursorInterface *streamCursor = stream->CreateNewCursor();
    if (streamCursor) {
        DecoderCursorInterface *cursor = decoder->CreateNewCursor(streamCursor);
        if (cursor) {
            TrackParams trackParams = cursor->m_trackParams;
            decoder->DestroyCursor(cursor);
            if (trackParams.m_numChannels > 0) {
                data = new ((VoxMemHint)0, _VoxNewTag()) DataObj(GetFreeDataObjectId(), stream, decoder, trackParams, group, 0);
            }
        }
        stream->DestroyCursor(streamCursor);
    }
    if (!data) {
        printf("[VOX W%d] %s\n", 2, "Could not create DataSource");
        stream->~StreamInterface();
        VoxFree(stream);
        decoder->~DecoderInterface();
        VoxFree(decoder);
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    data->m_timeStampGroup = m_timeStampGroup;
    DataHandle handle(data->GetId(), &s_voxEngineInternal, data, m_timeStamps[m_timeStampGroup], m_timeStampGroup);
    m_timeStampGroup = (m_timeStampGroup + 1) % TIME_STAMP_GROUPS;
    m_newDataAccess.GetWriteAccess();
    m_newDataObjects.Attach(data);
    m_newDataAccess.ReleaseWriteAccess();
    return handle;
}

DataHandle VoxEngineInternal::LoadDataSourceAsync(int streamType, void *streamParams, int decoderType, void *decoderParams, int group, VoxSourceLoadingFlags loadingFlags)
{
    StreamInterface *stream = NULL;
    if (streamType >= 0 && streamType < m_streamTypeCount && m_streamFactories[streamType]) {
        stream = m_streamFactories[streamType](streamParams);
    }
    if (!stream) {
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    DecoderInterface *decoder = NULL;
    if (decoderType >= 0 && decoderType < m_decoderTypeCount && m_decoderFactories[decoderType]) {
        decoder = m_decoderFactories[decoderType](decoderParams);
    }
    if (!decoder) {
        stream->~StreamInterface();
        VoxFree(stream);
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    DataObj *data = NULL;
    data = new ((VoxMemHint)0, _VoxNewTag()) DataObj(GetFreeDataObjectId(), stream, decoder, group, static_cast<VoxSourceLoadingFlags>(loadingFlags & 0xffff), 0);
    if (!data) {
        stream->~StreamInterface();
        VoxFree(stream);
        decoder->~DecoderInterface();
        VoxFree(decoder);
        return DataHandle(-1, NULL, NULL, 0, 0);
    }

    data->m_timeStampGroup = m_timeStampGroup;
    DataHandle handle(data->GetId(), &s_voxEngineInternal, data, m_timeStamps[m_timeStampGroup], m_timeStampGroup);
    m_timeStampGroup = (m_timeStampGroup + 1) % TIME_STAMP_GROUPS;
    m_newDataAccess.GetWriteAccess();
    m_newDataObjects.Attach(data);
    m_newDataAccess.ReleaseWriteAccess();
    m_dataToUpdateMutex.Lock();
    data->m_updateQueued = true;
    m_dataToUpdate.push_back(data);
    m_dataToUpdateMutex.Unlock();
    return handle;
}

EmitterHandle VoxEngineInternal::CreateEmitter(DataHandle &dataHandle, int priority, void *driverParams)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (!data) {
        printf("[VOX W%d] %s\n", 3, "Could not get a data source, cannot create emitter");
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }
    if (!data->IsReady()) {
        printf("[VOX W%d] %s\n", 3, "Data source not ready yet, cannot create emitter");
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }

    StreamInterface *stream = data->GetStream();
    DecoderInterface *decoder = data->GetDecoder();
    if (!stream || !decoder) {
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }
    StreamCursorInterface *streamCursor = stream->CreateNewCursor();
    if (!streamCursor) {
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }

    DecoderCursorInterface *cursor = decoder->CreateNewCursor(streamCursor);
    if (!cursor) {
        stream->DestroyCursor(streamCursor);
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }

    DriverSourceInterface *source = NULL;
    TrackParams trackParams = cursor->m_trackParams;
    if (trackParams.m_numChannels > 0 && m_driver) {
        source = m_driver->CreateDriverSource(&trackParams, driverParams, priority);
    }
    if (!source) {
        stream->DestroyCursor(streamCursor);
        decoder->DestroyCursor(cursor);
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }

    int bufferSize;
    if (source->AllowBufferReference() && cursor->AllowBufferReference()) {
        bufferSize = cursor->m_trackParams.m_bitsPerSample * cursor->m_trackParams.m_numSamples / 8;
    } else {
        bufferSize = cursor->m_trackParams.m_numChannels * cursor->m_trackParams.m_bitsPerSample / 8 * cursor->m_trackParams.m_samplingRate / 4;
    }
    EmitterObj *emitter = NULL;
    if (bufferSize > 0) {
        bufferSize -= bufferSize % (cursor->m_trackParams.m_numChannels * cursor->m_trackParams.m_bitsPerSample / 8);
        emitter = new ((VoxMemHint)0, _VoxNewTag()) EmitterObj(GetFreeEmitterObjectId(), priority, data->GetPriorityBankId(), bufferSize, source, cursor, data);
    }
    if (!emitter) {
        stream->DestroyCursor(streamCursor);
        decoder->DestroyCursor(cursor);
        if (m_driver) {
            m_driver->DestroyDriverSource(source);
        }
        m_dataAccess.ReleaseReadAccess();
        return EmitterHandle(-1, NULL, NULL, 0, 0);
    }

    emitter->SetGroup(data->GetGroup());
    data->RegisterEmitter(emitter->GetId());
    m_dataAccess.ReleaseReadAccess();
    emitter->m_timeStampGroup = m_timeStampGroup;
    EmitterHandle handle(emitter->GetId(), &s_voxEngineInternal, emitter, m_timeStamps[m_timeStampGroup], m_timeStampGroup);
    m_timeStampGroup = (m_timeStampGroup + 1) % TIME_STAMP_GROUPS;
    m_newEmitterAccess.GetWriteAccess();
    m_newEmitters.Attach(emitter);
    m_newEmitterAccess.ReleaseWriteAccess();
    return handle;
}

DataHandle::~DataHandle()
{
    if (m_voxEngineInternal && *m_voxEngineInternal) {
        (*m_voxEngineInternal)->DecreaseDataObjectRefCount(*this);
    }
}

DataHandle &DataHandle::operator=(const DataHandle &other)
{
    if (this != &other) {
        if (m_voxEngineInternal && *m_voxEngineInternal) {
            (*m_voxEngineInternal)->DecreaseDataObjectRefCount(*this);
        }
        m_voxEngineInternal = other.m_voxEngineInternal;
        m_id = other.m_id;
        m_unk_C = other.m_unk_C;
        m_unk_10 = other.m_unk_10;
        m_objectPointer = other.m_objectPointer;
        m_handlable = other.m_handlable;
        if (m_voxEngineInternal && *m_voxEngineInternal) {
            (*m_voxEngineInternal)->IncreaseDataObjectRefCount(*this);
        }
    }
    return *this;
}

void VoxEngineInternal::DecreaseDataObjectRefCount(DataHandle &dataHandle)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (data) {
        data->Release();
        m_dataToUpdateMutex.Lock();
        if (!data->m_updateQueued) {
            data->m_updateQueued = true;
            m_dataToUpdate.push_back(data);
        }
        m_dataToUpdateMutex.Unlock();
    }
    m_dataAccess.ReleaseReadAccess();
}

void VoxEngineInternal::KillEmitter(EmitterObj *emitter)
{
    if (!emitter) {
        return;
    }

    ++m_timeStamps[emitter->m_timeStampGroup];
    if (emitter->m_inPriorityBank) {
        m_priorityBankManager->RemoveEmitter(emitter->m_priorityBankId, emitter);
    }
    if (emitter->m_driverSource && m_driver) {
        m_driver->DestroyDriverSource(emitter->m_driverSource);
    }
    emitter->CleanUp();

    m_dataAccess.GetReadAccess();
    DataObj *data = emitter->m_dataObj;
    if (data) {
        DecoderCursorInterface *cursor = emitter->m_decoderCursor;
        if (cursor) {
            StreamCursorInterface *streamCursor = cursor->GetStreamCursor();
            if (streamCursor) {
                if (data->m_streamInterface) {
                    data->m_streamInterface->DestroyCursor(streamCursor);
                } else {
                    streamCursor->~StreamCursorInterface();
                    VoxFree(streamCursor);
                }
            }
            if (data->m_decoderInterface) {
                data->m_decoderInterface->DestroyCursor(cursor);
            } else {
                cursor->~DecoderCursorInterface();
                VoxFree(cursor);
            }
        }
        data->UnregisterEmitter(emitter->GetId());
        m_dataToUpdateMutex.Lock();
        if (!data->m_updateQueued) {
            data->m_updateQueued = true;
            m_dataToUpdate.push_back(data);
        }
        m_dataToUpdateMutex.Unlock();
    }
    m_dataAccess.ReleaseReadAccess();
    emitter->~EmitterObj();
    VoxFree(emitter);
}

EmitterObj::EmitterObj(long long id, int priority, int priorityBankId, int bufferSize, DriverSourceInterface *driverSource, DecoderCursorInterface *decoderCursor, DataObj *dataObj)
    : Handlable(id), m_loadPending(false), m_bytesPerSecond(1), m_group(0), m_priority(priority), m_priorityBankId(priorityBankId),
      m_inPriorityBank(false), m_driverGain(1.0f), m_mixedGain(1.0f), m_gain(1.0f), m_groupGain(1.0f), m_driverPitch(1.0f), m_pitch(1.0f),
      m_decoderLoop(false), m_loop(false), m_state(EMITTER_IDLE), m_requestedState(EMITTER_IDLE), m_stateChanged(false), m_resetPending(false),
      m_relativeToListener(0), m_maxDistance(5000.0f), m_referenceDistance(100.0f), m_rolloffFactor(1.0f), m_innerConeAngle(360.0f),
      m_outerConeAngle(360.0f), m_outerConeGain(0.0f), m_unk_100(FLT_MAX), m_busName(NULL), m_newBusName(NULL), m_bufferSize(bufferSize),
      m_unk_130(0), m_driverSource(driverSource), m_decoderCursor(decoderCursor), m_dataObj(dataObj), m_failed(false), m_unk_141(false),
      m_unk_158(-1), m_unk_15C(0), m_unk_160(0)
{
    for (int i = 0; i < EMITTER_PARAMETER_COUNT; ++i) {
        m_parameterChanged[i] = false;
    }
    m_currentBuffer = 0;
    m_bufferCount = 0;

    if (m_driverSource && decoderCursor) {
        m_totalBytes = m_decoderCursor->m_trackParams.GetDataSize();
        m_bytesPerSecond = m_decoderCursor->m_trackParams.m_numChannels * m_decoderCursor->m_trackParams.m_samplingRate * (m_decoderCursor->m_trackParams.m_bitsPerSample >> 3);
        if (m_driverSource->AllowBufferReference()) {
            int bufferCount = m_driverSource->GetBufferCount();
            if (m_decoderCursor->AllowBufferReference()) {
                m_bufferCount = 1;
                m_buffers = BufferList(1);
            } else {
                m_buffers.reserve(bufferCount + 1);
                for (int i = 0; i < bufferCount + 1; ++i) {
                    m_buffers.push_back(static_cast<unsigned char *>(VoxAlloc(m_bufferSize)));
                    if (!m_buffers[i]) {
                        printf("[VOX W%d] Could not allocate all emitter internal buffer (%d/%d)\n", 3, i, 4);
                        break;
                    }
                    ++m_bufferCount;
                }
            }
        } else {
            m_bufferCount = 1;
            if (m_decoderCursor->AllowBufferReference()) {
                m_buffers = BufferList(1);
            } else {
                m_buffers.push_back(static_cast<unsigned char *>(VoxAlloc(m_bufferSize)));
                if (!m_buffers[0]) {
                    printf("[VOX W%d] Could not allocate all emitter internal buffer (%d/%d)\n", 3, 0, 1);
                    m_bufferCount = 0;
                }
            }
        }
        if (m_bufferCount == 0) {
            m_failed = true;
        }
        SetDefaultParameters();
    } else {
        m_failed = true;
    }

    m_decoderType = m_dataObj->GetDecoder()->GetType();
    m_musicStateChanged = false;
    m_stopped = true;
    m_musicState[0] = '\0';
}

EmitterObj::~EmitterObj()
{
}

void EmitterObj::Update(float elapsed)
{
    m_mutex.Lock();
    int oldState = m_state;
    if (m_loadPending && oldState != EMITTER_ERROR) {
        if (!LoadAsync()) {
            m_mutex.Unlock();
            return;
        }
        m_loadPending = false;
    }

    if (m_resetPending) {
        m_resetPending = false;
        m_decoderCursor->Reset();
        m_state = m_driverSource->GetState();
        if (m_state != EMITTER_IDLE) {
            m_driverSource->Reset();
            m_mutex.Unlock();
            return;
        }
    }

    if (m_loop != m_decoderLoop) {
        m_decoderCursor->SetLoop(m_loop);
        m_decoderLoop = m_loop;
    }
    if (m_decoderCursor->m_trackParams.m_numChannels == 1) {
        Update3D();
    }
    UpdateDSP(elapsed);

    m_gainFader.Update(elapsed);
    m_playFader.Update(elapsed);
    m_mixedGain = m_groupGain * m_playFader.GetValue() * m_gainFader.GetValue();
    m_driverGain = m_driverSource->GetGain();
    if (m_driverGain != m_mixedGain) {
        m_driverSource->SetGain(m_mixedGain);
        m_driverGain = m_mixedGain;
    }

    m_pitchFader.Update(elapsed);
    m_pitch = m_pitchFader.GetValue();
    m_driverPitch = m_driverSource->GetPitch();
    if (m_driverPitch != m_pitch) {
        m_driverSource->SetPitch(m_pitch);
        m_driverPitch = m_pitch;
    }

    m_state = m_driverSource->GetState();
    if (m_state == EMITTER_STOPPED && m_requestedState != EMITTER_STOPPED && !m_decoderCursor->HasData()) {
        m_requestedState = EMITTER_STOPPED;
        m_stopped = true;
        m_resetPending = true;
    } else if (m_state == EMITTER_ERROR) {
        if (oldState != EMITTER_ERROR) {
            m_stateChanged = true;
        }
        m_mutex.Unlock();
        return;
    }

    if (m_decoderType == DECODER_NATIVE) {
        ProcessNativeData(elapsed);
    } else {
        ProcessNonNativeData(elapsed);
    }

    if (m_requestedState != m_state) {
        switch (m_requestedState) {
        case EMITTER_PLAYING:
            m_stopped = false;
            m_driverSource->Play();
            m_state = m_driverSource->GetState();
            break;
        case EMITTER_PAUSED:
            if (m_playFader.IsFinished()) {
                m_driverSource->SetGain(0.0f);
                m_driverSource->Pause();
                m_state = m_driverSource->GetState();
            }
            break;
        case EMITTER_STOPPED:
            if (m_state == EMITTER_IDLE) {
                m_requestedState = EMITTER_IDLE;
            } else if (m_playFader.IsFinished()) {
                m_driverSource->Stop();
                int state = EMITTER_STOPPED;
                int actual = m_driverSource->GetState();
                if (actual != 0)
                    state = actual;
                m_state = state;
                m_resetPending = true;
                m_stopped = true;
            }
            break;
        case EMITTER_IDLE:
            m_requestedState = m_state;
            break;
        default:
            m_state = EMITTER_ERROR;
            m_requestedState = EMITTER_ERROR;
            break;
        }
    }
    if (m_state != oldState && m_state != EMITTER_IDLE) {
        m_stateChanged = true;
    }
    m_mutex.Unlock();
}

bool EmitterObj::LoadAsync()
{
    if (m_dataObj && m_driverSource && m_dataObj->m_state == DATA_READY) {
        StreamInterface *stream = m_dataObj->m_streamInterface;
        DecoderInterface *decoder = m_dataObj->m_decoderInterface;
        if (stream && decoder) {
            StreamCursorInterface *streamCursor = stream->CreateNewCursor();
            if (!streamCursor) {
                m_state = EMITTER_ERROR;
                m_failed = true;
                return false;
            }
            DecoderCursorInterface *cursor = decoder->CreateNewCursor(streamCursor);
            if (!cursor) {
                stream->DestroyCursor(streamCursor);
                m_state = EMITTER_ERROR;
                m_failed = true;
                return false;
            }
            m_decoderCursor = cursor;
            if (m_driverSource->AllowBufferReference() && m_decoderCursor->AllowBufferReference()) {
                m_bufferSize = m_decoderCursor->m_trackParams.m_bitsPerSample * m_decoderCursor->m_trackParams.m_numSamples / 8;
            } else {
                m_bufferSize = m_decoderCursor->m_trackParams.m_numChannels * m_decoderCursor->m_trackParams.m_bitsPerSample / 8 * m_decoderCursor->m_trackParams.m_samplingRate / 4;
                m_bufferSize -= m_bufferSize % (m_decoderCursor->m_trackParams.m_numChannels * m_decoderCursor->m_trackParams.m_bitsPerSample / 8);
            }
            if (m_bufferSize <= 0) {
                decoder->DestroyCursor(m_decoderCursor);
                m_decoderCursor = NULL;
                stream->DestroyCursor(streamCursor);
                m_state = EMITTER_ERROR;
                m_failed = true;
                return false;
            }
            if (m_driverSource->AllowBufferReference()) {
                int bufferCount = m_driverSource->GetBufferCount();
                if (m_decoderCursor->AllowBufferReference()) {
                    m_bufferCount = 1;
                    m_buffers = BufferList(1);
                } else {
                    m_buffers.reserve(bufferCount + 1);
                    for (int i = 0; i < bufferCount + 1; ++i) {
                        m_buffers.push_back(static_cast<unsigned char *>(VoxAlloc(m_bufferSize)));
                        if (!m_buffers[i]) {
                            printf("[VOX W%d] Could not allocate all emitter internal buffer (%d/%d)\n", 3, i, 4);
                            break;
                        }
                        ++m_bufferCount;
                    }
                }
            } else {
                m_bufferCount = 1;
                if (m_decoderCursor->AllowBufferReference()) {
                    m_buffers = BufferList(1);
                } else {
                    m_buffers.push_back(static_cast<unsigned char *>(VoxAlloc(m_bufferSize)));
                    if (!m_buffers[0]) {
                        printf("[VOX W%d] Could not allocate all emitter internal buffer (%d/%d)\n", 3, 0, 1);
                        m_bufferCount = 0;
                    }
                }
            }
            if (m_bufferCount == 0) {
                m_failed = true;
                return false;
            }
            return true;
        }
    }
    m_failed = true;
    m_state = EMITTER_ERROR;
    return false;
}

void VoxEngineInternal::Resume(EmitterHandle &emitterHandle, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Resume(fadeTime);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::SetInteractiveMusicState(EmitterHandle &emitterHandle, const char *state)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter && emitter->m_dataObj->GetDecoder()->GetType() == DECODER_NATIVE) {
        DecoderNativeCursor *cursor = static_cast<DecoderNativeCursor *>(emitter->m_decoderCursor);
        if (cursor) {
            cursor->SetInteractiveMusicState(state);
            emitter->m_musicStateChanged = true;
            strcpy(emitter->m_musicState, state);
        }
    }
    m_emitterAccess.ReleaseReadAccess();
}

DataHandle VoxEngineInternal::GetData(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter && emitter->m_dataObj) {
        long long id = emitter->m_dataObj->GetId();
        m_emitterAccess.ReleaseReadAccess();
        return DataHandle(id, &s_voxEngineInternal, NULL, 0, 0);
    }
    m_emitterAccess.ReleaseReadAccess();
    return DataHandle(-1, NULL, NULL, 0, 0);
}

void VoxEngineInternal::ReleaseDatasource(DataObj *data)
{
    if (!data) {
        return;
    }

    ++m_timeStamps[data->m_timeStampGroup];
    while (data->m_emitterIds.size() != 0) {
        m_emitterAccess.GetWriteAccess();
        EmitterObj *emitter = DetachEmitterObject(*data->m_emitterIds.rbegin());
        m_emitterAccess.ReleaseWriteAccess();
        KillEmitter(emitter);
    }

    DecoderInterface *decoder = data->m_decoderInterface;
    if (decoder) {
        decoder->~DecoderInterface();
        VoxFree(decoder);
    }
    StreamInterface *stream = data->m_streamInterface;
    if (stream) {
        stream->~StreamInterface();
        VoxFree(stream);
    }
    data->~DataObj();
    VoxFree(data);
}

DataObj *VoxEngineInternal::DetachDataObject(long long id)
{
    DataObj *data = static_cast<DataObj *>(m_dataObjects.Detach(id));
    if (!data) {
        m_newDataAccess.GetWriteAccess();
        data = static_cast<DataObj *>(m_newDataObjects.Detach(id));
        m_newDataAccess.ReleaseWriteAccess();
    }
    return data;
}

EmitterObj *VoxEngineInternal::DetachEmitterObject(long long id)
{
    EmitterObj *emitter = static_cast<EmitterObj *>(m_emitters.Detach(id));
    if (!emitter) {
        m_newEmitterAccess.GetWriteAccess();
        emitter = static_cast<EmitterObj *>(m_newEmitters.Detach(id));
        m_newEmitterAccess.ReleaseWriteAccess();
    }
    return emitter;
}

Handlable *HandlableContainer::Detach(long long id)
{
    Handlable *object = NULL;
    HandlableMap::iterator it = m_objects.find(id);
    if (it != m_objects.end()) {
        object = it->second;
        m_objects.erase(it);
    }
    return object;
}

void VoxEngineInternal::Play(EmitterHandle &emitterHandle, bool loop, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    Play(GetEmitterObject(emitterHandle), loop, fadeTime);
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::Play(EmitterObj *emitter, bool loop, float fadeTime)
{
    if (!emitter) {
        return;
    }
    if (emitter->m_inPriorityBank) {
        m_priorityBankManager->RemoveEmitter(emitter->m_priorityBankId, emitter);
        emitter->m_inPriorityBank = false;
    }
    PriorityBankManager *priorityBankManager = m_priorityBankManager;
    if (priorityBankManager) {
        int bankId = emitter->m_priorityBankId;
        if (priorityBankManager->AddEmitter(bankId, emitter)) {
            if (emitter->IsPlaying()) {
                emitter->Reset();
            }
            emitter->Play(fadeTime);
            emitter->SetLoop(loop);
            emitter->m_inPriorityBank = true;
            return;
        }
        emitter->m_inPriorityBank = false;
        emitter->Stop(0.0f);
    }
}

bool PriorityBankManager::AddEmitter(int bankId, EmitterObj *emitter)
{
    int added = 0;
    m_mutex.Lock();
    if (emitter && bankId < m_bankCount && bankId >= 0) {
        if (emitter->m_inPriorityBank) {
            printf("[VOX W%d] Failed to add emitter to bank %d, emitter already in a bank\n", 3, bankId);
        } else if (_CanAddEmitter(bankId, emitter->m_priority)) {
            if (m_banks[bankId].m_behavior == BANK_UNLIMITED || m_banks[bankId].m_maxEmitters > (int)m_banks[bankId].m_elements.size()) {
                m_banks[bankId].m_elements.push_back(PriorityBankElement(emitter, emitter->m_priority));
                added = 1;
            } else if (m_banks[bankId].m_behavior == BANK_STEAL_OLDEST) {
                BankElements::iterator victim = m_banks[bankId].m_elements.begin();
                if (victim->m_emitter) {
                    victim->m_emitter->m_inPriorityBank = false;
                    victim->m_emitter->Stop(0.0f);
                }
                if (victim != m_banks[bankId].m_elements.end()) {
                    m_banks[bankId].m_elements.erase(victim);
                }
                m_banks[bankId].m_elements.push_back(PriorityBankElement(emitter, emitter->m_priority));
                added = 1;
            } else if (m_banks[bankId].m_behavior == BANK_STEAL_LOWEST_PRIORITY) {
                int lowestPriority = emitter->m_priority;
                BankElements::iterator end = m_banks[bankId].m_elements.end();
                BankElements::iterator victim = end;
                for (BankElements::iterator it = m_banks[bankId].m_elements.begin(); it != end; ++it) {
                    if (it->m_emitter->m_priority < lowestPriority) {
                        lowestPriority = it->m_emitter->m_priority;
                        victim = it;
                    }
                }
                if (victim != end) {
                    if (victim->m_emitter) {
                        victim->m_emitter->m_inPriorityBank = false;
                        victim->m_emitter->Stop(0.0f);
                    }
                    m_banks[bankId].m_elements.erase(victim);
                    m_banks[bankId].m_elements.push_back(PriorityBankElement(emitter, emitter->m_priority));
                    added = 1;
                }
            } else {
                int lowestPriority = emitter->m_priority;
                BankElements::iterator end = m_banks[bankId].m_elements.end();
                BankElements::iterator victim = end;
                for (BankElements::iterator it = m_banks[bankId].m_elements.begin(); it != end; ++it) {
                    if (it->m_emitter->m_priority < lowestPriority) {
                        lowestPriority = it->m_emitter->m_priority;
                        victim = it;
                    } else if (it->m_emitter->m_priority == lowestPriority && victim == end) {
                        victim = it;
                    }
                }
                if (victim != end) {
                    if (victim->m_emitter) {
                        victim->m_emitter->m_inPriorityBank = false;
                        victim->m_emitter->Stop(0.0f);
                    }
                    m_banks[bankId].m_elements.erase(victim);
                    m_banks[bankId].m_elements.push_back(PriorityBankElement(emitter, emitter->m_priority));
                    added = 1;
                }
            }
        }
    }
    m_mutex.Unlock();
    return added;
}

void VoxEngineInternal::Stop(EmitterHandle &emitterHandle, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    Stop(GetEmitterObject(emitterHandle), fadeTime);
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::Stop(EmitterObj *emitter, float fadeTime)
{
    if (emitter) {
        if (emitter->m_inPriorityBank) {
            m_priorityBankManager->RemoveEmitter(emitter->m_priorityBankId, emitter);
        }
        emitter->m_inPriorityBank = false;
        emitter->Stop(fadeTime);
    }
}

bool PriorityBankManager::RemoveEmitter(int bankId, EmitterObj *emitter)
{
    int removed = 0;
    m_mutex.Lock();
    if (bankId < m_bankCount && bankId >= 0 && emitter) {
        PriorityBank &bank = m_banks[bankId];
        for (BankElements::iterator it = bank.m_elements.begin(); it != bank.m_elements.end(); ++it) {
            if (it->m_emitter == emitter) {
                bank.m_elements.erase(it);
                removed = 1;
                break;
            }
        }
    }
    m_mutex.Unlock();
    return removed;
}

void PriorityBankManager::Update()
{
    ScopedLock lock(m_mutex);
    for (int i = 0; i < m_bankCount; ++i) {
        BankElements::iterator it = m_banks[i].m_elements.begin();
        BankElements::iterator end = m_banks[i].m_elements.end();
        while (it != end) {
            if (!it->m_emitter) {
                it = m_banks[i].m_elements.erase(it);
                end = m_banks[i].m_elements.end();
            } else if (!it->m_emitter->IsPlaying()) {
                it->m_emitter->m_inPriorityBank = false;
                it = m_banks[i].m_elements.erase(it);
                end = m_banks[i].m_elements.end();
            } else {
                ++it;
            }
        }
    }
}

void VoxEngineInternal::SetGroupGain(unsigned int groups, float gain, float fadeTime)
{
    if (gain < 0.0f) {
        printf("[VOX W%d] Trying to set groups %#x gain lower than 0, set to 0\n", 4, groups);
        gain = 0.0f;
    } else if (gain > 1.0f) {
        printf("[VOX W%d] Trying to set groups %#x gain higher than 1, set to 1\n", 4, groups);
        gain = 1.0f;
    }

    m_mutex.Lock();
    if (groups) {
        for (int i = 0; i < GROUP_COUNT; ++i) {
            if (groups & (1 << i)) {
                m_groupFaders[i] = VoxFader(m_groupFaders[i].GetValue(), gain, fadeTime + FADE_EPSILON);
            }
        }
    } else {
        printf("[VOX W%d] %s\n", 4, "No group set to set gain to");
    }
    m_mutex.Unlock();
}

void VoxEngineInternal::Resume()
{
    printf("[VOX W%d] %s\n", 2, __FUNCTION__);
    if (m_suspendCount <= 0) {
        printf("[VOX W%d] %s\n", 1, "Trying to resume a non-suspended engine");
    }
    if (m_driver) {
        m_mutex.Lock();
        if (m_suspendCount > 1) {
            --m_suspendCount;
        } else if (m_suspendCount == 1) {
            if (m_driver) {
                m_driver->Resume();
            }
            m_suspendCount = 0;
        }
        m_mutex.Unlock();
    }
}

bool VoxEngineInternal::IsSuspended()
{
    m_mutex.Lock();
    int suspendCount = m_suspendCount;
    m_mutex.Unlock();
    return suspendCount > 0;
}

void VoxEngineInternal::Initialize()
{
    if (!m_driver) {
        m_driver = CreateDriver();
        if (!m_driver) {
            printf("[VOX W%d] Assertion failed (%s:%d): Hardware driver could not be created\n", 1, __FUNCTION__, 0x5c);
        }
    }
    FileSystemInterface::GetInstance();
}

long long VoxEngineInternal::GetFreeDataObjectId()
{
    m_dataAccess.GetWriteAccess();
    long long id = m_dataObjects.m_nextId++;
    m_dataAccess.ReleaseWriteAccess();
    return id;
}

long long VoxEngineInternal::GetFreeEmitterObjectId()
{
    m_emitterAccess.GetWriteAccess();
    long long id = m_emitters.m_nextId++;
    m_emitterAccess.ReleaseWriteAccess();
    return id;
}

DataHandle::DataHandle(const DataHandle &other)
    : Handle(other)
{
    if (m_voxEngineInternal && *m_voxEngineInternal) {
        (*m_voxEngineInternal)->IncreaseDataObjectRefCount(*this);
    }
}

DataHandle::DataHandle(long long id, VoxEngineInternal **engine, Handlable *object, unsigned int timeStamp, unsigned int timeStampGroup)
    : Handle(id, engine, object, timeStamp, timeStampGroup)
{
    if (m_voxEngineInternal && *m_voxEngineInternal) {
        if (m_objectPointer) {
            m_objectPointer->Retain();
        } else {
            (*m_voxEngineInternal)->IncreaseDataObjectRefCount(*this);
        }
    }
}

void VoxEngineInternal::IncreaseDataObjectRefCount(DataHandle &dataHandle)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (data) {
        data->Retain();
    }
    m_dataAccess.ReleaseReadAccess();
}

bool VoxEngineInternal::IsReady(DataHandle &dataHandle)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    bool ready = false;
    if (data) {
        ready = data->IsReady();
    }
    m_dataAccess.ReleaseReadAccess();
    return ready;
}

float VoxEngineInternal::GetDuration(DataHandle &dataHandle)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    float duration = data ? data->GetDuration() : 0.0f;
    m_dataAccess.ReleaseReadAccess();
    return duration;
}

void VoxEngineInternal::SetPriorityBankId(DataHandle &dataHandle, int bankId)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (data) {
        data->m_priorityBankId = bankId;
    }
    m_dataAccess.ReleaseReadAccess();
}

void VoxEngineInternal::SetUid(DataHandle &dataHandle, int uid)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    if (data) {
        data->m_uid = uid;
    }
    m_dataAccess.ReleaseReadAccess();
}

int VoxEngineInternal::GetUid(DataHandle &dataHandle)
{
    m_dataAccess.GetReadAccess();
    DataObj *data = GetDataObject(dataHandle);
    int uid = -1;
    if (data) {
        uid = data->m_uid;
    }
    m_dataAccess.ReleaseReadAccess();
    return uid;
}

DataObj *VoxEngineInternal::GetDataObject(DataHandle &dataHandle)
{
    DataObj *data = NULL;
    unsigned int timeStamp;
    unsigned int timeStampGroup;
    dataHandle.GetTimeStamp(timeStamp, timeStampGroup);
    if (m_timeStamps[timeStampGroup] == (int)timeStamp) {
        data = static_cast<DataObj *>(dataHandle.GetObjectPointer());
    }
    if (!data) {
        data = static_cast<DataObj *>(m_dataObjects.Find(dataHandle.GetId()));
        if (!data) {
            m_newDataAccess.GetReadAccess();
            data = static_cast<DataObj *>(m_newDataObjects.Find(dataHandle.GetId()));
            m_newDataAccess.ReleaseReadAccess();
            if (data) {
                timeStampGroup = data->m_timeStampGroup;
                dataHandle.SetTimeStamp(m_timeStamps[timeStampGroup], timeStampGroup);
            }
        } else {
            timeStampGroup = data->m_timeStampGroup;
            dataHandle.SetTimeStamp(m_timeStamps[timeStampGroup], timeStampGroup);
        }
    }
    return data;
}

EmitterHandle::~EmitterHandle()
{
    if (m_voxEngineInternal && *m_voxEngineInternal) {
        (*m_voxEngineInternal)->DecreaseEmitterObjectRefCount(*this);
    }
}

EmitterHandle &EmitterHandle::operator=(const EmitterHandle &other)
{
    if (this != &other) {
        if (m_voxEngineInternal && *m_voxEngineInternal) {
            (*m_voxEngineInternal)->DecreaseEmitterObjectRefCount(*this);
        }
        m_voxEngineInternal = other.m_voxEngineInternal;
        m_id = other.m_id;
        m_unk_C = other.m_unk_C;
        m_unk_10 = other.m_unk_10;
        m_objectPointer = other.m_objectPointer;
        m_handlable = other.m_handlable;
        if (m_voxEngineInternal && *m_voxEngineInternal) {
            (*m_voxEngineInternal)->IncreaseEmitterObjectRefCount(*this);
        }
    }
    return *this;
}

void VoxEngineInternal::DecreaseEmitterObjectRefCount(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Release();
    }
    m_emitterAccess.ReleaseReadAccess();
}

EmitterHandle::EmitterHandle(const EmitterHandle &other)
    : Handle(other)
{
    if (m_voxEngineInternal && *m_voxEngineInternal) {
        (*m_voxEngineInternal)->IncreaseEmitterObjectRefCount(*this);
    }
}

EmitterHandle::EmitterHandle(long long id, VoxEngineInternal **engine, Handlable *object, unsigned int timeStamp, unsigned int timeStampGroup)
    : Handle(id, engine, object, timeStamp, timeStampGroup)
{
    if (m_voxEngineInternal && *m_voxEngineInternal) {
        if (m_objectPointer) {
            m_objectPointer->Retain();
        } else {
            (*m_voxEngineInternal)->IncreaseEmitterObjectRefCount(*this);
        }
    }
}

void VoxEngineInternal::IncreaseEmitterObjectRefCount(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Retain();
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::SetGain(EmitterHandle &emitterHandle, float gain, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->SetGain(gain, fadeTime);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::SetPitch(EmitterHandle &emitterHandle, float pitch, float fadeTime)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->SetPitch(pitch, fadeTime);
    }
    m_emitterAccess.ReleaseReadAccess();
}

float VoxEngineInternal::GetPitch(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    float pitch = emitter ? emitter->GetPitch() : 0.0f;
    m_emitterAccess.ReleaseReadAccess();
    return pitch;
}

bool VoxEngineInternal::IsPlaying(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    bool playing = false;
    if (emitter) {
        playing = emitter->IsPlaying();
    }
    m_emitterAccess.ReleaseReadAccess();
    return playing;
}

float VoxEngineInternal::GetPlayCursor(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    float seconds = emitter ? emitter->GetPlayCursor() : 0.0f;
    m_emitterAccess.ReleaseReadAccess();
    return seconds;
}

void VoxEngineInternal::SetPlayCursor(EmitterHandle &emitterHandle, float seconds)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->SetPlayCursor(seconds);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::SetGroup(EmitterHandle &emitterHandle, int group)
{
    if (static_cast<unsigned int>(group) >= GROUP_COUNT) {
        printf("[VOX W%d] Emitter group Id cannot be %d (needs %d~%d), set to k_nVoxGroupId_default\n", 3, group, 0, GROUP_COUNT - 1);
        group = 0;
    }
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->SetGroup(group);
    }
    m_emitterAccess.ReleaseReadAccess();
}

int VoxEngineInternal::GetGroup(EmitterHandle &emitterHandle)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    int group = 0;
    if (emitter) {
        group = emitter->GetGroup();
    }
    m_emitterAccess.ReleaseReadAccess();
    return group;
}

void VoxEngineInternal::Set3DEmitterPosition(EmitterHandle &emitterHandle, float x, float y, float z)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Set3DParameter3f(EMITTER_POSITION, x, y, z);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::Set3DEmitterParameterf(EmitterHandle &emitterHandle, int parameter, float value)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Set3DParameterf(parameter, value);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::Set3DEmitterParameteri(EmitterHandle &emitterHandle, int parameter, int value)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Set3DParameteri(parameter, value);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::Get3DEmitterPosition(EmitterHandle &emitterHandle, float &x, float &y, float &z)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->Get3DParameter3f(EMITTER_POSITION, x, y, z);
    }
    m_emitterAccess.ReleaseReadAccess();
}

void VoxEngineInternal::SetDSPEmitterParameter(EmitterHandle &emitterHandle, int parameter, void *value)
{
    m_emitterAccess.GetReadAccess();
    EmitterObj *emitter = GetEmitterObject(emitterHandle);
    if (emitter) {
        emitter->SetDSPParameter(parameter, value);
    }
    m_emitterAccess.ReleaseReadAccess();
}

EmitterObj *VoxEngineInternal::GetEmitterObject(EmitterHandle &emitterHandle)
{
    EmitterObj *emitter = NULL;
    unsigned int timeStamp;
    unsigned int timeStampGroup;
    emitterHandle.GetTimeStamp(timeStamp, timeStampGroup);
    if (m_timeStamps[timeStampGroup] == (int)timeStamp) {
        emitter = static_cast<EmitterObj *>(emitterHandle.GetObjectPointer());
    }
    if (!emitter) {
        emitter = static_cast<EmitterObj *>(m_emitters.Find(emitterHandle.GetId()));
        if (!emitter) {
            m_newEmitterAccess.GetReadAccess();
            emitter = static_cast<EmitterObj *>(m_newEmitters.Find(emitterHandle.GetId()));
            m_newEmitterAccess.ReleaseReadAccess();
            if (emitter) {
                timeStampGroup = emitter->m_timeStampGroup;
                emitterHandle.SetTimeStamp(m_timeStamps[timeStampGroup], timeStampGroup);
            }
        } else {
            timeStampGroup = emitter->m_timeStampGroup;
            emitterHandle.SetTimeStamp(m_timeStamps[timeStampGroup], timeStampGroup);
        }
    }
    return emitter;
}

void DataObj::Update()
{
    void *fileBuffer;
    void *pcmBuffer;
    int fileSize;
    StreamCursorInterface *pcmStream;
    DecoderCursorInterface *pcmDecoder;
    if (m_state == DATA_READY) {
        return;
    }

    ScopedLock lock(m_mutex);
    if (m_state == DATA_LOADING) {
        switch ((unsigned int)m_loadingFlags) {
        case 0: {
            StreamCursorInterface *streamCursor = m_streamInterface->CreateNewCursor();
            if (streamCursor) {
                DecoderCursorInterface *cursor = m_decoderInterface->CreateNewCursor(streamCursor);
                if (cursor) {
                    m_trackParams = cursor->m_trackParams;
                    m_decoderInterface->DestroyCursor(cursor);
                }
                m_streamInterface->DestroyCursor(streamCursor);
            }
            if (m_trackParams.m_numChannels > 0) {
                m_state = DATA_READY;
            } else {
                printf("[VOX W%d] %s\n", 2, "Unable to load data source");
                m_state = DATA_ERROR;
            }
            break;
        }
        case VOX_SOURCE_LOADING_FLAGS_1: {
            if (!m_streamInterface || !m_decoderInterface) {
                m_state = DATA_ERROR;
                break;
            }
            fileSize = m_streamInterface->Size();
            if (fileSize <= 0) {
                m_state = DATA_ERROR;
                break;
            }
            fileBuffer = VoxAlloc(fileSize);
            if (!fileBuffer) {
                m_state = DATA_ERROR;
                break;
            }
            StreamCursorInterface *streamCursor = m_streamInterface->CreateNewCursor();
            if (!streamCursor) {
                m_state = DATA_ERROR;
                break;
            }
            int readSize = streamCursor->Read(static_cast<unsigned char *>(fileBuffer), fileSize);
            m_streamInterface->DestroyCursor(streamCursor);
            if (fileSize != readSize) {
                VoxFree(fileBuffer);
                m_state = DATA_ERROR;
                break;
            }
            StreamMemoryBufferParams params;
            params.m_unk_0 = reinterpret_cast<int>(fileBuffer);
            params.m_unk_4 = fileSize;
            params.m_unk_8 = false;
            params.m_unk_9 = true;
            StreamMemoryBuffer *stream = new ((VoxMemHint)0, _VoxNewTag()) StreamMemoryBuffer(&params);
            if (!stream) {
                m_state = DATA_ERROR;
                break;
            }
            if (m_streamInterface) {
                m_streamInterface->~StreamInterface();
                VoxFree(m_streamInterface);
            }
            m_streamInterface = stream;
            streamCursor = stream->CreateNewCursor();
            if (!streamCursor) {
                m_state = DATA_ERROR;
                break;
            }
            DecoderCursorInterface *cursor = m_decoderInterface->CreateNewCursor(streamCursor);
            if (!cursor) {
                m_streamInterface->DestroyCursor(streamCursor);
                m_state = DATA_ERROR;
                break;
            }
            m_trackParams = cursor->m_trackParams;
            m_decoderInterface->DestroyCursor(cursor);
            m_streamInterface->DestroyCursor(streamCursor);
            m_state = DATA_READY;
            break;
        }
        case VOX_SOURCE_LOADING_FLAGS_2: {
            if (!m_streamInterface || !m_decoderInterface) {
                m_state = DATA_ERROR;
                break;
            }
            pcmStream = m_streamInterface->CreateNewCursor();
            if (!pcmStream) {
                m_state = DATA_ERROR;
                break;
            }
            pcmDecoder = m_decoderInterface->CreateNewCursor(pcmStream);
            if (!pcmDecoder) {
                m_streamInterface->DestroyCursor(pcmStream);
                m_state = DATA_ERROR;
                break;
            }
            m_trackParams = pcmDecoder->m_trackParams;
            int size = pcmDecoder->m_trackParams.GetDataSize();
            pcmBuffer = NULL;
            if (size > 0) {
                pcmBuffer = VoxAlloc(size);
            }
            if (!pcmBuffer) {
                m_streamInterface->DestroyCursor(pcmStream);
                m_decoderInterface->DestroyCursor(pcmDecoder);
                m_state = DATA_ERROR;
                break;
            }
            int decodedSize = pcmDecoder->Decode(pcmBuffer, size);
            m_streamInterface->DestroyCursor(pcmStream);
            m_decoderInterface->DestroyCursor(pcmDecoder);
            if (decodedSize <= 0) {
                VoxFree(pcmBuffer);
                m_state = DATA_ERROR;
                break;
            }
            StreamMemoryBufferParams params;
            params.m_unk_0 = reinterpret_cast<int>(pcmBuffer);
            params.m_unk_4 = size;
            params.m_unk_8 = false;
            params.m_unk_9 = true;
            StreamMemoryBuffer *stream = new ((VoxMemHint)0, _VoxNewTag()) StreamMemoryBuffer(&params);
            if (!stream) {
                m_state = DATA_ERROR;
                break;
            }
            if (m_streamInterface) {
                m_streamInterface->~StreamInterface();
                VoxFree(m_streamInterface);
            }
            m_streamInterface = stream;
            DecoderRaw *decoder = new ((VoxMemHint)0, _VoxNewTag()) DecoderRaw(&m_trackParams);
            if (!decoder) {
                m_state = DATA_ERROR;
                break;
            }
            if (m_decoderInterface) {
                m_decoderInterface->~DecoderInterface();
                VoxFree(m_decoderInterface);
            }
            m_decoderInterface = decoder;
            m_state = DATA_READY;
            break;
        }
        default:
            m_state = DATA_READY;
            break;
        }
    }
}

void EmitterObj::ProcessNativeData(float elapsed)
{
    if (m_musicStateChanged) {
        bool skipRest = false;
        if (m_stopped) {
            m_decoderCursor->Reset();
            static_cast<DecoderNativeCursor *>(m_decoderCursor)->SetInteractiveMusicState(m_musicState);
            m_driverSource->Reset();
            m_currentBuffer = 0;
            m_unk_130 = 0;
        } else {
            int freedSamples = 0;
            int freedBuffers = 0;
            int rewindLimit = m_decoderCursor->GetRewindLimit();
            m_driverSource->FreeDisposableData(rewindLimit, freedBuffers, freedSamples);
            if (freedSamples > 0) {
                int current = m_currentBuffer;
                if (current < freedBuffers) {
                    current += m_bufferCount;
                }
                m_currentBuffer = current - freedBuffers;
                m_decoderCursor->Rewind(freedSamples);
                if (m_buffers[m_currentBuffer]) {
                    if (m_driverSource->NeedData()) {
                        int size = m_decoderCursor->Decode(m_buffers[m_currentBuffer], m_bufferSize);
                        if (size > 0) {
                            m_driverSource->UploadData(m_buffers[m_currentBuffer], size);
                            m_unk_130 = 0;
                            ++m_currentBuffer;
                            m_currentBuffer %= m_bufferCount;
                        }
                    }
                }
                skipRest = true;
            }
        }
        m_musicStateChanged = false;
        if (skipRest) {
            return;
        }
    }

    if (m_driverSource->NeedData() && m_decoderCursor->HasData()) {
        if (m_buffers[m_currentBuffer]) {
            int size = m_decoderCursor->DecodeRef(reinterpret_cast<void *&>(m_buffers[m_currentBuffer]), m_bufferSize);
            if (size > 0) {
                m_driverSource->UploadData(m_buffers[m_currentBuffer], size);
                ++m_currentBuffer;
                m_currentBuffer %= m_bufferCount;
            }
        } else {
            m_requestedState = EMITTER_ERROR;
        }
    }
}

void VoxEngineInternal::SetMasterGain(float gain, float fadeTime)
{
    if (gain < 0.0f) {
        printf("[VOX W%d] %s\n", 4, "Trying to set master gain lower than 0, set to 0");
        gain = 0.0f;
    } else if (gain > 1.0f) {
        printf("[VOX W%d] %s\n", 4, "Trying to set master gain higher than 1, set to 1");
        gain = 1.0f;
    }

    m_mutex.Lock();
    m_masterFader = VoxFader(m_masterFader.GetValue(), gain, fadeTime + FADE_EPSILON);
    m_mutex.Unlock();
}

void EmitterObj::Play(float fadeTime)
{
    m_mutex.Lock();
    if (m_requestedState != EMITTER_PAUSED) {
        m_playFader = VoxFader(0.0f, 1.0f, fadeTime);
    } else {
        m_playFader = VoxFader(m_playFader.GetValue(), 1.0f, fadeTime);
    }
    m_requestedState = EMITTER_PLAYING;
    m_mutex.Unlock();
}

void EmitterObj::Stop(float fadeTime)
{
    m_mutex.Lock();
    if (m_state != EMITTER_PLAYING) {
        m_requestedState = EMITTER_STOPPED;
        m_playFader = VoxFader();
    } else if (m_requestedState != EMITTER_STOPPED) {
        m_requestedState = EMITTER_STOPPED;
        m_playFader = VoxFader(m_playFader.GetValue(), 0.0f, fadeTime);
    } else if (m_playFader.GetRemainingTime() > fadeTime) {
        m_playFader = VoxFader(m_playFader.GetValue(), 0.0f, fadeTime);
    }
    m_mutex.Unlock();
}

void EmitterObj::Pause(float fadeTime)
{
    m_mutex.Lock();
    if (m_requestedState == EMITTER_STOPPED || m_requestedState == EMITTER_PAUSED) {
        if (m_playFader.GetRemainingTime() > fadeTime) {
            m_playFader = VoxFader(m_playFader.GetValue(), 0.0f, fadeTime);
        }
    } else if (m_requestedState == EMITTER_PLAYING) {
        m_requestedState = EMITTER_PAUSED;
        if (m_state == EMITTER_PLAYING) {
            m_playFader = VoxFader(m_playFader.GetValue(), 0.0f, fadeTime);
        } else {
            m_playFader = VoxFader();
        }
    }
    m_mutex.Unlock();
}

void EmitterObj::Resume(float fadeTime)
{
    m_mutex.Lock();
    if (m_requestedState == EMITTER_PAUSED || (m_state == EMITTER_PAUSED && m_requestedState != EMITTER_STOPPED)) {
        m_requestedState = EMITTER_PLAYING;
        m_playFader = VoxFader(m_playFader.GetValue(), 1.0f, fadeTime);
    }
    m_mutex.Unlock();
}

void EmitterObj::SetGain(float gain, float fadeTime)
{
    m_mutex.Lock();
    m_gain = gain;
    m_gainFader = VoxFader(m_gainFader.GetValue(), gain, fadeTime);
    m_mutex.Unlock();
}

void EmitterObj::SetPitch(float pitch, float fadeTime)
{
    m_mutex.Lock();
    m_pitch = pitch;
    m_pitchFader = VoxFader(m_pitchFader.GetValue(), pitch, fadeTime);
    m_mutex.Unlock();
}

void EmitterObj::SetDSPParameter(int parameter, void *value)
{
    m_mutex.Lock();
    if (parameter == 0) {
        int length = strlen(static_cast<char *>(value));
        if (length > 0) {
            VoxFree(m_newBusName);
            m_newBusName = static_cast<char *>(VoxAlloc(length + 1));
            if (m_newBusName) {
                strcpy(m_newBusName, static_cast<char *>(value));
            }
        }
    } else {
        printf("[VOX W%d] Emitter dsp parameter %d doesn't exist\n", 4, parameter);
    }
    m_mutex.Unlock();
}

bool VoxEngineInternal::SetPriorityBank(int bankId, int minPriority, int maxEmitters, PriorityBankBehavior behavior)
{
    if (m_priorityBankManager) {
        return m_priorityBankManager->SetPriorityBank(bankId, minPriority, maxEmitters, behavior);
    }
    return false;
}

bool PriorityBankManager::SetPriorityBank(int bankId, int minPriority, int maxEmitters, PriorityBankBehavior behavior)
{
    int defined = 0;
    m_mutex.Lock();
    if (bankId < m_bankCount && bankId >= 0) {
        m_banks[bankId].m_minPriority = minPriority;
        m_banks[bankId].m_maxEmitters = maxEmitters;
        m_banks[bankId].m_behavior = behavior;
        m_banks[bankId].m_elements.reserve(maxEmitters);
        defined = 1;
    } else if (bankId < 0) {
        printf("[VOX W%d] %s : Invalid priority bank id : %d\n", 2, __FUNCTION__, bankId);
    } else {
        printf("[VOX W%d] %s : Priority bank %d not defined\n", 2, __FUNCTION__, bankId);
    }
    m_mutex.Unlock();
    return defined;
}

void VoxEngineInternal::Suspend()
{
    printf("[VOX W%d] %s\n", 2, __FUNCTION__);
    if (m_driver) {
        m_mutex.Lock();
        if (m_suspendCount == 0 && m_driver) {
            m_driver->Suspend();
        }
        ++m_suspendCount;
        m_mutex.Unlock();
    }
}

int VoxEngineInternal::RegisterStreamType(StreamInterface *(*factory)(void *))
{
    if (m_streamTypeCount >= MAX_FACTORIES) {
        printf("[VOX W%d] %s\n", 2, "Maximum stream type reached, cannot add new stream type");
        return -1;
    }
    int type = m_streamTypeCount++;
    m_streamFactories[type] = factory;
    return type;
}

int VoxEngineInternal::RegisterDecoderType(DecoderInterface *(*factory)(void *))
{
    if (m_decoderTypeCount >= MAX_FACTORIES) {
        printf("[VOX W%d] %s\n", 2, "Maximum decoder type reached, cannot add new decoder type");
        return -1;
    }
    int type = m_decoderTypeCount++;
    m_decoderFactories[type] = factory;
    return type;
}

float DataObj::GetDuration()
{
    if (!IsReady()) {
        printf("[VOX W%d] Current data source state doesn't allow %s calls\n", 4, __FUNCTION__);
        return 0.0f;
    }
    m_mutex.Lock();
    float duration = static_cast<float>(static_cast<unsigned int>(m_trackParams.m_numSamples)) / m_trackParams.m_samplingRate;
    m_mutex.Unlock();
    return duration;
}

void EmitterObj::SetDefaultParameters()
{
    Set3DParameteri(EMITTER_RELATIVE_TO_LISTENER, 0);
    Set3DParameterf(EMITTER_MAX_DISTANCE, 5000.0f);
    Set3DParameterf(EMITTER_REFERENCE_DISTANCE, 100.0f);
    Set3DParameterf(EMITTER_ROLLOFF_FACTOR, 1.0f);
    Set3DParameterf(EMITTER_INNER_CONE_ANGLE, 360.0f);
    Set3DParameterf(EMITTER_OUTER_CONE_ANGLE, 360.0f);
    Set3DParameterf(EMITTER_OUTER_CONE_GAIN, 0.0f);
    m_position.x = m_position.y = m_position.z = 0.0f;
    Set3DParameterfv(EMITTER_POSITION, m_position);
    m_velocity.x = m_velocity.y = m_velocity.z = 0.0f;
    Set3DParameterfv(EMITTER_VELOCITY, m_velocity);
    m_direction.x = m_direction.y = m_direction.z = 0.0f;
    Set3DParameterfv(EMITTER_DIRECTION, m_direction);
}

void EmitterObj::Set3DParameteri(int parameter, int value)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_RELATIVE_TO_LISTENER:
        m_relativeToListener = value;
        m_parameterChanged[EMITTER_RELATIVE_TO_LISTENER] = true;
        break;
    case EMITTER_MAX_DISTANCE:
    case EMITTER_REFERENCE_DISTANCE:
    case EMITTER_ROLLOFF_FACTOR:
    case EMITTER_INNER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_GAIN:
    case EMITTER_PARAMETER_7:
    case EMITTER_POSITION:
    case EMITTER_VELOCITY:
    case EMITTER_DIRECTION:
        printf("[VOX W%d] Emitter parameter %d doesn't take an int as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void EmitterObj::Set3DParameterf(int parameter, float value)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_MAX_DISTANCE:
        m_maxDistance = value;
        m_parameterChanged[EMITTER_MAX_DISTANCE] = true;
        break;
    case EMITTER_REFERENCE_DISTANCE:
        m_referenceDistance = value;
        m_parameterChanged[EMITTER_REFERENCE_DISTANCE] = true;
        break;
    case EMITTER_ROLLOFF_FACTOR:
        m_rolloffFactor = value;
        m_parameterChanged[EMITTER_ROLLOFF_FACTOR] = true;
        break;
    case EMITTER_INNER_CONE_ANGLE:
        m_innerConeAngle = value;
        m_parameterChanged[EMITTER_INNER_CONE_ANGLE] = true;
        break;
    case EMITTER_OUTER_CONE_ANGLE:
        m_outerConeAngle = value;
        m_parameterChanged[EMITTER_OUTER_CONE_ANGLE] = true;
        break;
    case EMITTER_OUTER_CONE_GAIN:
        m_outerConeGain = value;
        m_parameterChanged[EMITTER_OUTER_CONE_GAIN] = true;
        break;
    case EMITTER_PARAMETER_7:
        m_unk_100 = value;
        m_parameterChanged[EMITTER_PARAMETER_7] = true;
        break;
    case EMITTER_RELATIVE_TO_LISTENER:
    case EMITTER_POSITION:
    case EMITTER_VELOCITY:
    case EMITTER_DIRECTION:
        printf("[VOX W%d] Emitter parameter %d doesn't take an f32 as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void EmitterObj::Set3DParameter3f(int parameter, float x, float y, float z)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_POSITION:
        m_position.x = x;
        m_position.y = y;
        m_position.z = z;
        m_parameterChanged[EMITTER_POSITION] = true;
        break;
    case EMITTER_VELOCITY:
        m_velocity.x = x;
        m_velocity.y = y;
        m_velocity.z = z;
        m_parameterChanged[EMITTER_VELOCITY] = true;
        break;
    case EMITTER_DIRECTION:
        m_direction.x = x;
        m_direction.y = y;
        m_direction.z = z;
        m_parameterChanged[EMITTER_DIRECTION] = true;
        break;
    case EMITTER_RELATIVE_TO_LISTENER:
    case EMITTER_MAX_DISTANCE:
    case EMITTER_REFERENCE_DISTANCE:
    case EMITTER_ROLLOFF_FACTOR:
    case EMITTER_INNER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_GAIN:
    case EMITTER_PARAMETER_7:
        printf("[VOX W%d] Emitter parameter %d doesn't take 3 floats as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void EmitterObj::Set3DParameterfv(int parameter, const VoxVector3f &value)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_POSITION:
        m_position = value;
        m_parameterChanged[EMITTER_POSITION] = true;
        break;
    case EMITTER_VELOCITY:
        m_velocity = value;
        m_parameterChanged[EMITTER_VELOCITY] = true;
        break;
    case EMITTER_DIRECTION:
        m_direction = value;
        m_parameterChanged[EMITTER_DIRECTION] = true;
        break;
    case EMITTER_RELATIVE_TO_LISTENER:
    case EMITTER_MAX_DISTANCE:
    case EMITTER_REFERENCE_DISTANCE:
    case EMITTER_ROLLOFF_FACTOR:
    case EMITTER_INNER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_GAIN:
    case EMITTER_PARAMETER_7:
        printf("[VOX W%d] Emitter parameter %d doesn't take a VoxVector3f as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void EmitterObj::Get3DParameterf(int parameter, float &value)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_MAX_DISTANCE:
        value = m_maxDistance;
        break;
    case EMITTER_REFERENCE_DISTANCE:
        value = m_referenceDistance;
        break;
    case EMITTER_ROLLOFF_FACTOR:
        value = m_rolloffFactor;
        break;
    case EMITTER_INNER_CONE_ANGLE:
        value = m_innerConeAngle;
        break;
    case EMITTER_OUTER_CONE_ANGLE:
        value = m_outerConeAngle;
        break;
    case EMITTER_OUTER_CONE_GAIN:
        value = m_outerConeGain;
        break;
    case EMITTER_PARAMETER_7:
        value = m_unk_100;
        break;
    case EMITTER_RELATIVE_TO_LISTENER:
    case EMITTER_POSITION:
    case EMITTER_VELOCITY:
    case EMITTER_DIRECTION:
        printf("[VOX W%d] Emitter parameter %d doesn't take an f32 as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void EmitterObj::Get3DParameter3f(int parameter, float &x, float &y, float &z)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_POSITION:
        x = m_position.x;
        y = m_position.y;
        z = m_position.z;
        break;
    case EMITTER_VELOCITY:
        x = m_velocity.x;
        y = m_velocity.y;
        z = m_velocity.z;
        break;
    case EMITTER_DIRECTION:
        x = m_direction.x;
        y = m_direction.y;
        z = m_direction.z;
        break;
    case EMITTER_RELATIVE_TO_LISTENER:
    case EMITTER_MAX_DISTANCE:
    case EMITTER_REFERENCE_DISTANCE:
    case EMITTER_ROLLOFF_FACTOR:
    case EMITTER_INNER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_GAIN:
    case EMITTER_PARAMETER_7:
        printf("[VOX W%d] Emitter parameter %d doesn't take 3 floats as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void EmitterObj::Get3DParameterfv(int parameter, VoxVector3f &value)
{
    m_mutex.Lock();
    switch (parameter) {
    case EMITTER_POSITION:
        value = m_position;
        break;
    case EMITTER_VELOCITY:
        value = m_velocity;
        break;
    case EMITTER_DIRECTION:
        value = m_direction;
        break;
    case EMITTER_RELATIVE_TO_LISTENER:
    case EMITTER_MAX_DISTANCE:
    case EMITTER_REFERENCE_DISTANCE:
    case EMITTER_ROLLOFF_FACTOR:
    case EMITTER_INNER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_ANGLE:
    case EMITTER_OUTER_CONE_GAIN:
    case EMITTER_PARAMETER_7:
        printf("[VOX W%d] Emitter parameter %d doesn't take a VoxVector3f as value\n", 4, parameter);
        break;
    default:
        printf("[VOX W%d] Emitter parameter %d doesn't exist\n", 4, parameter);
        break;
    }
    m_mutex.Unlock();
}

void VoxEngineInternal::Set3DListenerPosition(float x, float y, float z)
{
    m_mutex.Lock();
    m_listenerPosition.x = x;
    m_listenerPosition.y = y;
    m_listenerPosition.z = z;
    m_parameterChanged[LISTENER_POSITION] = true;
    m_mutex.Unlock();
}

void VoxEngineInternal::Set3DListenerOrientation(float frontX, float frontY, float frontZ, float upX, float upY, float upZ)
{
    m_mutex.Lock();
    m_listenerFront.x = frontX;
    m_listenerFront.y = frontY;
    m_listenerFront.z = frontZ;
    m_listenerUp.x = upX;
    m_listenerUp.y = upY;
    m_listenerUp.z = upZ;
    m_parameterChanged[LISTENER_ORIENTATION] = true;
    m_mutex.Unlock();
}

void Handlable::Retain()
{
    m_mutex.Lock();
    ++m_refCount;
    m_mutex.Unlock();
}

void Handlable::Release()
{
    m_mutex.Lock();
    if (m_refCount > 0) {
        --m_refCount;
    }
    m_mutex.Unlock();
}

void DataObj::RegisterEmitter(long long id)
{
    m_mutex.Lock();
    m_emitterIds.push_back(id);
    m_mutex.Unlock();
}

void DataObj::UnregisterEmitter(long long id)
{
    m_mutex.Lock();
    IdList::iterator it = m_emitterIds.begin();
    IdList::iterator end = m_emitterIds.end();
    for (; it != end; it++) {
        if (*it == id) {
            m_emitterIds.erase(it);
            break;
        }
    }
    m_mutex.Unlock();
}

bool DataObj::ShouldDie()
{
    m_mutex.Lock();
    bool dead = (m_emitterIds.size() == 0 && m_refCount == 0) || m_released || m_state == DATA_ERROR;
    m_mutex.Unlock();
    return dead;
}

int DataObj::GetGroup()
{
    m_mutex.Lock();
    int group = m_group;
    m_mutex.Unlock();
    return group;
}

bool DataObj::IsReady()
{
    m_stateMutex.Lock();
    bool ready = m_state == DATA_READY;
    m_stateMutex.Unlock();
    return ready;
}

bool EmitterObj::ShouldDie()
{
    m_mutex.Lock();
    bool dead = (((m_state == EMITTER_STOPPED && m_requestedState == EMITTER_STOPPED) || (m_state == EMITTER_IDLE && m_requestedState == EMITTER_IDLE)) && m_refCount == 0)
        || m_failed || m_state == EMITTER_ERROR;
    m_mutex.Unlock();
    return dead;
}

int EmitterObj::GetGroup()
{
    m_mutex.Lock();
    int group = m_group;
    m_mutex.Unlock();
    return group;
}

void EmitterObj::SetGroup(int group)
{
    m_mutex.Lock();
    m_group = group;
    m_mutex.Unlock();
}

bool EmitterObj::IsGroup(unsigned int groups)
{
    m_mutex.Lock();
    bool isGroup = ((1 << m_group) & groups) != 0;
    m_mutex.Unlock();
    return isGroup;
}

float EmitterObj::GetPitch()
{
    m_mutex.Lock();
    float pitch = m_pitch;
    m_mutex.Unlock();
    return pitch;
}

void EmitterObj::SetLoop(bool loop)
{
    m_mutex.Lock();
    m_loop = loop;
    m_mutex.Unlock();
}

void EmitterObj::Reset()
{
    m_mutex.Lock();
    m_resetPending = true;
    m_mutex.Unlock();
}

bool EmitterObj::IsPlaying()
{
    m_mutex.Lock();
    bool playing = m_state == EMITTER_PLAYING || m_requestedState == EMITTER_PLAYING;
    m_mutex.Unlock();
    return playing;
}

float EmitterObj::GetPlayCursor()
{
    float seconds = 0.0f;
    m_mutex.Lock();
    if (m_totalBytes > 0) {
        seconds = static_cast<float>(m_driverSource->GetByteOffset() % m_totalBytes) / m_bytesPerSecond;
    }
    m_mutex.Unlock();
    return seconds;
}

void EmitterObj::SetPlayCursor(float seconds)
{
    m_mutex.Lock();
    if (m_driverSource && m_decoderCursor && m_decoderCursor->m_trackParams.m_numSamples > 0 && m_dataObj->GetDecoder()->GetType() != DECODER_NATIVE) {
        if (seconds < 0.0f) {
            seconds = 0.0f;
        }
        float position = seconds * m_decoderCursor->m_trackParams.m_samplingRate;
        unsigned int sample = static_cast<unsigned int>(position);
        m_driverSource->Reset();
        m_driverSource->SetByteOffset((m_decoderCursor->m_trackParams.m_bitsPerSample >> 3) * m_decoderCursor->m_trackParams.m_numChannels * sample);
        m_decoderCursor->Seek(sample);
        if (m_requestedState == EMITTER_PAUSED) {
            m_requestedState = EMITTER_STOPPED;
        }
    }
    m_mutex.Unlock();
}

void EmitterObj::CleanUp()
{
    if (m_decoderCursor && !m_decoderCursor->AllowBufferReference()) {
        for (int i = 0; i < m_bufferCount; ++i) {
            if (m_buffers[i]) {
                VoxFree(m_buffers[i]);
            }
        }
    }
    if (m_busName) {
        VoxFree(m_busName);
    }
    if (m_newBusName) {
        VoxFree(m_newBusName);
    }
}

void EmitterObj::UpdateDSP(float elapsed)
{
    if (m_newBusName) {
        VoxFree(m_busName);
        m_busName = m_newBusName;
        m_newBusName = NULL;
        if (m_driverSource) {
            m_driverSource->SetDSPParameter(0, m_busName);
        }
    }
    if (m_driverSource) {
        m_driverSource->Update(elapsed);
    }
}

Handlable *HandlableContainer::Find(long long id)
{
    HandlableMap::iterator it = m_objects.find(id);
    if (it != m_objects.end()) {
        return it->second;
    }
    return NULL;
}

bool PriorityBankManager::_CanAddEmitter(int bankId, int priority)
{
    if (bankId >= m_bankCount || bankId < 0) {
        return false;
    }
    PriorityBank &bank = m_banks[bankId];
    if (bank.m_minPriority > priority) {
        return false;
    }
    if (bank.m_maxEmitters > (int)bank.m_elements.size()) {
        return true;
    }
    int count = bank.m_elements.size();
    switch (bank.m_behavior) {
    case BANK_STEAL_OLDEST:
        return true;
    case BANK_STEAL_LOWEST_PRIORITY:
        for (int i = 0; i < count; ++i) {
            if (bank.m_elements[i].m_priority < priority) {
                return true;
            }
        }
        break;
    case BANK_STEAL_LOWEST_OR_OLDEST:
        for (int i = 0; i < count; ++i) {
            if (bank.m_elements[i].m_priority <= priority) {
                return true;
            }
        }
        break;
    }
    return false;
}

void EmitterObj::Update3D()
{
    if (m_parameterChanged[EMITTER_RELATIVE_TO_LISTENER]) {
        m_driverSource->Set3DParameter(EMITTER_RELATIVE_TO_LISTENER, &m_relativeToListener);
        m_parameterChanged[EMITTER_RELATIVE_TO_LISTENER] = false;
    }
    if (m_parameterChanged[EMITTER_MAX_DISTANCE]) {
        m_driverSource->Set3DParameter(EMITTER_MAX_DISTANCE, &m_maxDistance);
        m_parameterChanged[EMITTER_MAX_DISTANCE] = false;
    }
    if (m_parameterChanged[EMITTER_REFERENCE_DISTANCE]) {
        m_driverSource->Set3DParameter(EMITTER_REFERENCE_DISTANCE, &m_referenceDistance);
        m_parameterChanged[EMITTER_REFERENCE_DISTANCE] = false;
    }
    if (m_parameterChanged[EMITTER_ROLLOFF_FACTOR]) {
        m_driverSource->Set3DParameter(EMITTER_ROLLOFF_FACTOR, &m_rolloffFactor);
        m_parameterChanged[EMITTER_ROLLOFF_FACTOR] = false;
    }
    if (m_parameterChanged[EMITTER_INNER_CONE_ANGLE]) {
        m_driverSource->Set3DParameter(EMITTER_INNER_CONE_ANGLE, &m_innerConeAngle);
        m_parameterChanged[EMITTER_INNER_CONE_ANGLE] = false;
    }
    if (m_parameterChanged[EMITTER_OUTER_CONE_ANGLE]) {
        m_driverSource->Set3DParameter(EMITTER_OUTER_CONE_ANGLE, &m_outerConeAngle);
        m_parameterChanged[EMITTER_OUTER_CONE_ANGLE] = false;
    }
    if (m_parameterChanged[EMITTER_OUTER_CONE_GAIN]) {
        m_driverSource->Set3DParameter(EMITTER_OUTER_CONE_GAIN, &m_outerConeGain);
        m_parameterChanged[EMITTER_OUTER_CONE_GAIN] = false;
    }
    if (m_parameterChanged[EMITTER_POSITION]) {
        m_driverSource->Set3DParameter(EMITTER_POSITION, &m_position);
        m_parameterChanged[EMITTER_POSITION] = false;
    }
    if (m_parameterChanged[EMITTER_VELOCITY]) {
        m_driverSource->Set3DParameter(EMITTER_VELOCITY, &m_velocity);
        m_parameterChanged[EMITTER_VELOCITY] = false;
    }
    if (m_parameterChanged[EMITTER_DIRECTION]) {
        m_driverSource->Set3DParameter(EMITTER_DIRECTION, &m_direction);
        m_parameterChanged[EMITTER_DIRECTION] = false;
    }
}

void EmitterObj::ProcessNonNativeData(float elapsed)
{
    if (m_driverSource->NeedData() && m_decoderCursor->HasData()) {
        if (m_buffers[m_currentBuffer] || m_decoderCursor->AllowBufferReference()) {
            int size = m_decoderCursor->DecodeRef(reinterpret_cast<void *&>(m_buffers[m_currentBuffer]), m_bufferSize);
            if (size > 0) {
                m_driverSource->UploadData(m_buffers[m_currentBuffer], size);
                ++m_currentBuffer;
                m_currentBuffer %= m_bufferCount;
            }
        } else {
            m_requestedState = EMITTER_ERROR;
        }
    }
}

void VoxEngineInternal::Update3D()
{
    if (!m_driver) {
        return;
    }
    if (m_parameterChanged[LISTENER_DOPPLER_FACTOR]) {
        m_driver->Set3DParameter(LISTENER_DOPPLER_FACTOR, &m_dopplerFactor);
        m_parameterChanged[LISTENER_DOPPLER_FACTOR] = false;
    }
    if (m_parameterChanged[LISTENER_SPEED_OF_SOUND]) {
        m_driver->Set3DParameter(LISTENER_SPEED_OF_SOUND, &m_speedOfSound);
        m_parameterChanged[LISTENER_SPEED_OF_SOUND] = false;
    }
    if (m_parameterChanged[LISTENER_DISTANCE_MODEL]) {
        m_driver->Set3DParameter(LISTENER_DISTANCE_MODEL, &m_distanceModel);
        m_parameterChanged[LISTENER_DISTANCE_MODEL] = false;
    }
    if (m_parameterChanged[LISTENER_PARAMETER_3]) {
        m_driver->Set3DParameter(LISTENER_PARAMETER_3, &m_unk_520);
        m_parameterChanged[LISTENER_PARAMETER_3] = false;
    }
    if (m_parameterChanged[LISTENER_POSITION]) {
        m_driver->Set3DParameter(LISTENER_POSITION, &m_listenerPosition);
        m_parameterChanged[LISTENER_POSITION] = false;
    }
    if (m_parameterChanged[LISTENER_VELOCITY]) {
        m_driver->Set3DParameter(LISTENER_VELOCITY, &m_listenerVelocity);
        m_parameterChanged[LISTENER_VELOCITY] = false;
    }
    if (m_parameterChanged[LISTENER_ORIENTATION]) {
        float orientation[6] = {
            m_listenerFront.x, m_listenerFront.y, m_listenerFront.z,
            m_listenerUp.x, m_listenerUp.y, m_listenerUp.z
        };
        m_driver->Set3DParameter(LISTENER_ORIENTATION, orientation);
        m_parameterChanged[LISTENER_ORIENTATION] = false;
    }
}

}
