#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x18
struct VoxEngine {
    virtual ~VoxEngine(); // slot +0x00 0x1d8544
    virtual void Initialize(); // slot +0x08 0x1d87aa
    virtual void Shutdown(); // slot +0x0C 0x1d84aa
    virtual void SuspendEngine(); // slot +0x10 0x1d72e4
    virtual void ResumeEngine(); // slot +0x14 0x1d72fe
    virtual bool IsEngineSuspended(); // slot +0x18 0x1d7318

    VoxEngine(); // 0x1d85b4
    void UpdateSourcesThreaded(); // 0x1d733a
    void SetGroupGain(unsigned int, float, float); // 0x1d7386
    void SetMasterGain(float, float); // 0x1d73fe
    void SetInteractiveMusicState(vox::EmitterHandle &, const char *); // 0x1d7468
    void SetDSPEmitterParameter(vox::EmitterHandle &, int, void *); // 0x1d74ce
    void Set3DListenerOrientation(float, float, float, float, float, float); // 0x1d7542
    void Set3DListenerPosition(float, float, float); // 0x1d75f2
    void Get3DEmitterPosition(vox::EmitterHandle &, float &, float &, float &); // 0x1d7666
    void Set3DEmitterParameteri(vox::EmitterHandle &, int, int); // 0x1d76e6
    void Set3DEmitterParameterf(vox::EmitterHandle &, int, float); // 0x1d775a
    void Set3DEmitterPosition(vox::EmitterHandle &, float, float, float); // 0x1d77ce
    bool IsPlaying(vox::EmitterHandle &); // 0x1d784e
    void SetPlayCursor(vox::EmitterHandle &, float); // 0x1d78a2
    float GetPlayCursor(vox::EmitterHandle &); // 0x1d7908
    int GetGroup(vox::EmitterHandle &); // 0x1d7960
    void SetGroup(vox::EmitterHandle &, int); // 0x1d79b8
    void ResumeAllEmitters(unsigned int, float); // 0x1d7a1e
    void PauseAllEmitters(unsigned int, float); // 0x1d7a84
    void StopAllEmitters(unsigned int, float); // 0x1d7aea
    int GetAllEmitters(vox::EmitterHandle *, int); // 0x1d7b50
    void Resume(vox::EmitterHandle &, float); // 0x1d7b6a
    void Stop(vox::EmitterHandle &, float); // 0x1d7bd0
    void Play(vox::EmitterHandle &, bool, float); // 0x1d7c36
    float GetPitch(vox::EmitterHandle &); // 0x1d7cb0
    void SetPitch(vox::EmitterHandle &, float, float); // 0x1d7d08
    void SetGain(vox::EmitterHandle &, float, float); // 0x1d7d7c
    vox::DataHandle GetData(vox::EmitterHandle &); // 0x1d7df0
    vox::EmitterHandle CreateEmitter(vox::DataHandle &, int, void *); // 0x1d7e8a
    float GetDuration(vox::DataHandle &); // 0x1d7f32
    bool IsReady(vox::DataHandle &); // 0x1d7f8a
    int GetEmitterHandles(vox::DataHandle &, vox::EmitterHandle *, int); // 0x1d7fde
    int GetUid(vox::DataHandle &); // 0x1d8054
    void SetUid(vox::DataHandle &, int); // 0x1d80b0
    void SetPriorityBankId(vox::DataHandle &, int); // 0x1d8116
    vox::DataHandle ConvertToRawSource(vox::DataHandle &); // 0x1d817c
    vox::DataHandle LoadDataSourceAsync(int, void *, int, void *, int, vox::VoxSourceLoadingFlags); // 0x1d8216
    vox::DataHandle LoadDataSource(int, void *, int, void *, int); // 0x1d82d2
    bool SetPriorityBank(int, int, int, vox::PriorityBankBehavior); // 0x1d8388
    int RegisterDecoderType(vox::DecoderInterface *(*)(void *)); // 0x1d83f2
    int RegisterStreamType(vox::StreamInterface *(*)(void *)); // 0x1d844e
    void UpdateEmittersThreaded(); // 0x1d86e6
    void UpdateThreaded(); // 0x1d8780
    static void UpdateThreaded(void *, void *); // 0x1d87a0
    static vox::VoxEngine *GetVoxEngine(); // 0x1d890a

    static vox::VoxEngineInternal *m_internal; // 0x519230
    static vox::VoxEngine *s_voxEngine; // 0x51922c

    vox::VoxThread *m_voxThread; // +0x4
    double m_unk_8; // +0x8
    vox::Mutex *m_mutex; // +0x10
    bool m_unk_14; // +0x14
};
}
SIZE_IS(vox::VoxEngine, 0x18);
AT(vox::VoxEngine, m_voxThread, 0x4);
AT(vox::VoxEngine, m_unk_14, 0x14);
