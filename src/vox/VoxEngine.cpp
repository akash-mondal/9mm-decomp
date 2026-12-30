#include "vox/VoxEngine.h"
#include "vox/VoxEngineInternal.h"
#include "vox/VoxThread.h"
#include "vox/Mutex.h"
#include "vox/DataHandle.h"
#include "vox/EmitterHandle.h"
#include "functions.h"
#include <algorithm>
#include <mach/mach_time.h>
#include "game/TiXmlHandle.h"
#include "game/TiXmlElement.h"
#include "game/TiXmlNode.h"
#include "globals.h"

extern "C" void VoxFree_c(void *ptr)
{
    VoxFree(ptr);
}

extern "C" int VoxAlloc_c(unsigned long size, const char *file, const char *func, int line)
{
    return VoxAlloc(size, file, func, line);
}

double _GetTime()
{
    static mach_timebase_info_data_t info;
    static double tickPeriodInSeconds;
    static bool isFirstTime = true;
    if (isFirstTime) {
        mach_timebase_info(&info);
        tickPeriodInSeconds = (static_cast<double>(info.numer) / static_cast<double>(info.denom)) * 1e-9;
        isFirstTime = false;
    }
    return static_cast<double>(mach_absolute_time()) * tickPeriodInSeconds;
}

namespace vox {

struct _VoxNewTag {};

}

inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxNewTag)
{
    return VoxAlloc(size, hint);
}

namespace vox {

VoxEngine *VoxEngine::s_voxEngine = NULL;
VoxEngineInternal *VoxEngine::m_internal = NULL;

#define VOX_ASSERT_INTERNAL(line) \
    do { \
        if (!m_internal) { \
            printf("[VOX W%d] Assertion failed (%s:%d): VoxInternal doesn't exist\n\n", 1, __FUNCTION__, line); \
        } \
    } while (0)

#define VOX_FWD_RET(line, call, defret) \
    VOX_ASSERT_INTERNAL(line); \
    if (m_internal) { \
        return m_internal->call; \
    } \
    return defret

#define VOX_FWD_VOID(line, call) \
    VOX_ASSERT_INTERNAL(line); \
    if (m_internal) { \
        m_internal->call; \
    }

VoxEngine *VoxEngine::GetVoxEngine()
{
    if (!s_voxEngine) {
        s_voxEngine = new ((VoxMemHint)0, _VoxNewTag()) VoxEngine();
        if (!s_voxEngine) {
            printf("[VOX W%d] Assertion failed (%s:%d): VoxEngine creation failed\n\n", 1, __FUNCTION__, 129);
        }
    }
    return s_voxEngine;
}

void VoxEngine::Initialize()
{
    if (!m_internal) {
        printf("[VOX W%d] Assertion failed (%s:%d): VoxInternal doesn't exist\n\n", 1, __FUNCTION__, 185);
        if (!m_internal) return;
    }
    if (m_unk_14) {
        printf("[VOX W%d] Assertion failed (%s:%d): Vox already initialized\n\n", 1, __FUNCTION__, 190);
        if (m_unk_14) return;
    }
    m_unk_14 = true;
    m_internal->Initialize();
    RegisterStreamType(StreamMemoryBufferFactory);
    RegisterStreamType(StreamCFileFactory);
    RegisterDecoderType(DecoderRawFactory);
    RegisterDecoderType(DecoderMSWavFactory);
    RegisterDecoderType(DecoderStbVorbisFactory);
    RegisterDecoderType(DecoderMPC8Factory);
    RegisterDecoderType(DecoderNativeFactory);
    RegisterDecoderType(NULL);
    m_voxThread = new ((VoxMemHint)0, _VoxNewTag()) VoxThread(UpdateThreaded, this, NULL, "VoxEngine::Update");
    m_unk_8 = _GetTime();
}

void VoxEngine::UpdateThreaded(void *data, void *data2)
{
    static_cast<VoxEngine *>(data)->UpdateThreaded();
}

void VoxEngine::UpdateThreaded()
{
    UpdateSourcesThreaded();
    UpdateEmittersThreaded();
}

void VoxEngine::UpdateEmittersThreaded()
{
    VOX_ASSERT_INTERNAL(1160);
    if (m_internal) {
        double now = _GetTime();
        double dt = now - m_unk_8;
        double clamped = std::max(dt, 0.0);
        m_unk_8 = now;
        m_internal->UpdateEmitters(static_cast<float>(clamped));
    }
}

VoxEngine::VoxEngine()
{
    m_unk_14 = false;
    m_voxThread = NULL;
    m_unk_8 = 0.0;
    m_mutex = new ((VoxMemHint)0, _VoxNewTag()) Mutex();
    m_internal = VoxEngineInternal::GetVoxEngineInternal();
}

VoxEngine::~VoxEngine()
{
    Shutdown();
    if (m_internal) {
        m_internal->~VoxEngineInternal();
        VoxFree(m_internal);
    }
    m_internal = NULL;
    if (m_mutex) {
        m_mutex->~Mutex();
        VoxFree(m_mutex);
    }
}

void VoxEngine::Shutdown()
{
    if (m_voxThread) {
        m_voxThread->~VoxThread();
        VoxFree(m_voxThread);
        m_voxThread = NULL;
    }
}

int VoxEngine::RegisterStreamType(StreamInterface *(*factory)(void *))
{
    VOX_FWD_RET(259, RegisterStreamType(factory), -1);
}

int VoxEngine::RegisterDecoderType(DecoderInterface *(*factory)(void *))
{
    VOX_FWD_RET(268, RegisterDecoderType(factory), -1);
}

bool VoxEngine::SetPriorityBank(int bankId, int maxPlaybacks, int threshold, PriorityBankBehavior behavior)
{
    VOX_FWD_RET(278, SetPriorityBank(bankId, maxPlaybacks, threshold, behavior), false);
}

DataHandle VoxEngine::LoadDataSource(int streamType, void *streamParams, int decoderType, void *decoderParams, int group)
{
    VOX_FWD_RET(356, LoadDataSource(streamType, streamParams, decoderType, decoderParams, group), DataHandle(-1, NULL, NULL, 0, 0));
}

DataHandle VoxEngine::LoadDataSourceAsync(int streamType, void *streamParams, int decoderType, void *decoderParams, int group, VoxSourceLoadingFlags flags)
{
    VOX_FWD_RET(366, LoadDataSourceAsync(streamType, streamParams, decoderType, decoderParams, group, flags), DataHandle(-1, NULL, NULL, 0, 0));
}

DataHandle VoxEngine::ConvertToRawSource(DataHandle &handle)
{
    VOX_FWD_RET(376, ConvertToRawSource(handle), DataHandle(-1, NULL, NULL, 0, 0));
}

void VoxEngine::SetPriorityBankId(DataHandle &handle, int bankId)
{
    VOX_FWD_VOID(414, SetPriorityBankId(handle, bankId));
}

void VoxEngine::SetUid(DataHandle &handle, int uid)
{
    VOX_FWD_VOID(422, SetUid(handle, uid));
}

int VoxEngine::GetUid(DataHandle &handle)
{
    VOX_FWD_RET(430, GetUid(handle), -1);
}

int VoxEngine::GetEmitterHandles(DataHandle &handle, EmitterHandle *outHandles, int maxCount)
{
    VOX_FWD_RET(455, GetEmitterHandles(handle, outHandles, maxCount), 0);
}

bool VoxEngine::IsReady(DataHandle &handle)
{
    VOX_FWD_RET(476, IsReady(handle), false);
}

float VoxEngine::GetDuration(DataHandle &handle)
{
    VOX_FWD_RET(496, GetDuration(handle), 0.0f);
}

EmitterHandle VoxEngine::CreateEmitter(DataHandle &handle, int group, void *userData)
{
    VOX_FWD_RET(506, CreateEmitter(handle, group, userData), EmitterHandle(-1, NULL, NULL, 0, 0));
}

DataHandle VoxEngine::GetData(EmitterHandle &handle)
{
    VOX_FWD_RET(552, GetData(handle), DataHandle(-1, NULL, NULL, 0, 0));
}

void VoxEngine::SetGain(EmitterHandle &handle, float gain, float fadeTime)
{
    VOX_FWD_VOID(570, SetGain(handle, gain, fadeTime));
}

void VoxEngine::SetPitch(EmitterHandle &handle, float pitch, float fadeTime)
{
    VOX_FWD_VOID(595, SetPitch(handle, pitch, fadeTime));
}

float VoxEngine::GetPitch(EmitterHandle &handle)
{
    VOX_FWD_RET(603, GetPitch(handle), 0.0f);
}

void VoxEngine::Play(EmitterHandle &handle, bool loop, float fadeTime)
{
    VOX_FWD_VOID(629, Play(handle, loop, fadeTime));
}

void VoxEngine::Stop(EmitterHandle &handle, float fadeTime)
{
    VOX_FWD_VOID(636, Stop(handle, fadeTime));
}

void VoxEngine::Resume(EmitterHandle &handle, float fadeTime)
{
    VOX_FWD_VOID(650, Resume(handle, fadeTime));
}

int VoxEngine::GetAllEmitters(EmitterHandle *outHandles, int maxCount)
{
    if (m_internal) {
        return m_internal->GetAllEmitters(outHandles, maxCount);
    }
    return 0;
}

void VoxEngine::StopAllEmitters(unsigned int groupMask, float fadeTime)
{
    VOX_FWD_VOID(674, StopAllEmitters(groupMask, fadeTime));
}

void VoxEngine::PauseAllEmitters(unsigned int groupMask, float fadeTime)
{
    VOX_FWD_VOID(681, PauseAllEmitters(groupMask, fadeTime));
}

void VoxEngine::ResumeAllEmitters(unsigned int groupMask, float fadeTime)
{
    VOX_FWD_VOID(688, ResumeAllEmitters(groupMask, fadeTime));
}

void VoxEngine::SetGroup(EmitterHandle &handle, int group)
{
    VOX_FWD_VOID(696, SetGroup(handle, group));
}

int VoxEngine::GetGroup(EmitterHandle &handle)
{
    VOX_FWD_RET(704, GetGroup(handle), 0);
}

float VoxEngine::GetPlayCursor(EmitterHandle &handle)
{
    VOX_FWD_RET(714, GetPlayCursor(handle), 0.0f);
}

void VoxEngine::SetPlayCursor(EmitterHandle &handle, float cursor)
{
    VOX_FWD_VOID(724, SetPlayCursor(handle, cursor));
}

bool VoxEngine::IsPlaying(EmitterHandle &handle)
{
    VOX_FWD_RET(762, IsPlaying(handle), false);
}

void VoxEngine::Set3DEmitterPosition(EmitterHandle &handle, float x, float y, float z)
{
    VOX_FWD_VOID(828, Set3DEmitterPosition(handle, x, y, z));
}

void VoxEngine::Set3DEmitterParameterf(EmitterHandle &handle, int param, float val)
{
    VOX_FWD_VOID(860, Set3DEmitterParameterf(handle, param, val));
}

void VoxEngine::Set3DEmitterParameteri(EmitterHandle &handle, int param, int val)
{
    VOX_FWD_VOID(868, Set3DEmitterParameteri(handle, param, val));
}

void VoxEngine::Get3DEmitterPosition(EmitterHandle &handle, float &x, float &y, float &z)
{
    VOX_FWD_VOID(876, Get3DEmitterPosition(handle, x, y, z));
}

void VoxEngine::Set3DListenerPosition(float x, float y, float z)
{
    VOX_FWD_VOID(924, Set3DListenerPosition(x, y, z));
}

void VoxEngine::Set3DListenerOrientation(float fx, float fy, float fz, float ux, float uy, float uz)
{
    VOX_FWD_VOID(940, Set3DListenerOrientation(fx, fy, fz, ux, uy, uz));
}

void VoxEngine::SetDSPEmitterParameter(EmitterHandle &handle, int param, void *value)
{
    VOX_FWD_VOID(1052, SetDSPEmitterParameter(handle, param, value));
}

void VoxEngine::SetInteractiveMusicState(EmitterHandle &handle, const char *state)
{
    VOX_FWD_VOID(1060, SetInteractiveMusicState(handle, state));
}

void VoxEngine::SetMasterGain(float gain, float fadeTime)
{
    VOX_FWD_VOID(792, SetMasterGain(gain, fadeTime));
}

void VoxEngine::SetGroupGain(unsigned int group, float gain, float fadeTime)
{
    VOX_FWD_VOID(810, SetGroupGain(group, gain, fadeTime));
}

void VoxEngine::UpdateSourcesThreaded()
{
    VOX_FWD_VOID(1148, UpdateSources());
}

bool VoxEngine::IsEngineSuspended()
{
    if (m_internal) {
        return m_internal->IsSuspended();
    }
    return true;
}

void VoxEngine::ResumeEngine()
{
    if (m_internal) {
        m_internal->Resume();
    }
}

void VoxEngine::SuspendEngine()
{
    if (m_internal) {
        m_internal->Suspend();
    }
}

}

TiXmlElement *TiXmlHandle::ToElement() const
{
    TiXmlNode *tiXmlNode = m_unk_0;
    if (tiXmlNode) {
        if (tiXmlNode->ToElement()) {
            return m_unk_0->ToElement();
        }
    }
    return 0;
}
