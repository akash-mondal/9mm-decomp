#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/AccessController.h"
#include "vox/HandlableContainer.h"
#include "vox/Mutex.h"

namespace vox {
struct VoxEngineGroup {
    float m_unk_0;
    float m_unk_4;
    float m_unk_8;
    float m_unk_C;
    bool m_unk_10;
    char pad_11[3];

    ~VoxEngineGroup() throw() {}
};
// size 0x690
struct VoxEngineInternal {
    virtual ~VoxEngineInternal(); // slot +0x00 0x1d573c
    virtual void Initialize(); // slot +0x08 0x1d1a8a
    virtual void Suspend(); // slot +0x0C 0x1cfd20
    virtual void Resume(); // slot +0x10 0x1d1b16
    virtual bool IsSuspended(); // slot +0x14 0x1d1adc
    virtual void UpdateSources(); // slot +0x18 0x1d4936
    virtual void UpdateEmitters(float); // slot +0x1C 0x1d4b40
    virtual void KillEmitter(vox::EmitterObj *); // slot +0x20 0x1d337a
    virtual void SetGroupGain(unsigned int, float, float); // slot +0x24 0x1d1bd4
    virtual void SetMasterGain(float, float); // slot +0x28 0x1d064c

    VoxEngineInternal(); // 0x1d43f2
    void Update3D(); // 0x1ce85a
    void Set3DListenerOrientation(float, float, float, float, float, float); // 0x1cf400
    void Set3DListenerPosition(float, float, float); // 0x1cf4b6
    int RegisterDecoderType(vox::DecoderInterface *(*)(void *)); // 0x1cfc84
    int RegisterStreamType(vox::StreamInterface *(*)(void *)); // 0x1cfcd2
    bool SetPriorityBank(int, int, int, vox::PriorityBankBehavior); // 0x1cfe64
    vox::Handlable *GetEmitterObject(vox::EmitterHandle &); // 0x1d0dce
    void SetDSPEmitterParameter(vox::EmitterHandle &, int, void *); // 0x1d0eac
    void Get3DEmitterPosition(vox::EmitterHandle &, float &, float &, float &); // 0x1d0f14
    void Set3DEmitterParameteri(vox::EmitterHandle &, int, int); // 0x1d0f90
    void Set3DEmitterParameterf(vox::EmitterHandle &, int, float); // 0x1d0ff8
    void Set3DEmitterPosition(vox::EmitterHandle &, float, float, float); // 0x1d1068
    int GetGroup(vox::EmitterHandle &); // 0x1d10fc
    void SetGroup(vox::EmitterHandle &, int); // 0x1d114a
    void SetPlayCursor(vox::EmitterHandle &, float); // 0x1d11d4
    float GetPlayCursor(vox::EmitterHandle &); // 0x1d1236
    bool IsPlaying(vox::EmitterHandle &); // 0x1d128e
    float GetPitch(vox::EmitterHandle &); // 0x1d12de
    void SetPitch(vox::EmitterHandle &, float, float); // 0x1d1336
    void SetGain(vox::EmitterHandle &, float, float); // 0x1d13ae
    void IncreaseEmitterObjectRefCount(vox::EmitterHandle &); // 0x1d1426
    void DecreaseEmitterObjectRefCount(vox::EmitterHandle &); // 0x1d1536
    vox::DataObj *GetDataObject(vox::DataHandle &); // 0x1d1664
    int GetUid(vox::DataHandle &); // 0x1d173e
    void SetUid(vox::DataHandle &, int); // 0x1d1786
    void SetPriorityBankId(vox::DataHandle &, int); // 0x1d17d4
    float GetDuration(vox::DataHandle &); // 0x1d1822
    bool IsReady(vox::DataHandle &); // 0x1d1878
    void IncreaseDataObjectRefCount(vox::DataHandle &); // 0x1d18c4
    int GetFreeEmitterObjectId(); // 0x1d19da
    int GetFreeDataObjectId(); // 0x1d1a3a
    void Stop(vox::EmitterObj *, float); // 0x1d1e70
    void Stop(vox::EmitterHandle &, float); // 0x1d1ec6
    void Play(vox::EmitterObj *, bool, float); // 0x1d2158
    void Play(vox::EmitterHandle &, bool, float); // 0x1d222e
    vox::EmitterObj *DetachEmitterObject(long long); // 0x1d2314
    vox::EmitterObj *DetachDataObject(long long); // 0x1d2390
    void ReleaseDatasource(vox::DataObj *); // 0x1d2406
    vox::DataHandle GetData(vox::EmitterHandle &); // 0x1d24e2
    void SetInteractiveMusicState(vox::EmitterHandle &, const char *); // 0x1d25aa
    void Resume(vox::EmitterHandle &, float); // 0x1d264c
    void DecreaseDataObjectRefCount(vox::DataHandle &); // 0x1d34ea
    vox::EmitterHandle CreateEmitter(vox::DataHandle &, int, void *); // 0x1d3654
    vox::DataHandle LoadDataSourceAsync(int, void *, int, void *, int, vox::VoxSourceLoadingFlags); // 0x1d3ad0
    vox::DataHandle LoadDataSource(int, void *, int, void *, int); // 0x1d3d52
    vox::DataHandle ConvertToRawSource(vox::DataHandle &); // 0x1d4004
    static vox::VoxEngineInternal *GetVoxEngineInternal(); // 0x1d487c
    void ResumeAllEmitters(unsigned int, float); // 0x1d4e92
    void PauseAllEmitters(unsigned int, float); // 0x1d4f90
    void StopAllEmitters(unsigned int, float); // 0x1d508e
    int GetAllEmitters(vox::EmitterHandle *, int); // 0x1d5184
    bool GetEmitterHandles(vox::DataHandle &, vox::EmitterHandle *, int); // 0x1d52fe
    void _ReleaseAllDatasource() throw(); // 0x1d54d0

    static vox::VoxEngineInternal *s_voxEngineInternal; // 0x519228

    vox::HandlableContainer m_unk_4; // +0x4
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    vox::HandlableContainer m_unk_24; // +0x24
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    std::vector<vox::DataObj *, vox::SAllocator<vox::DataObj *> > m_unk_44; // +0x44
    vox::AccessController m_unk_50; // +0x50
    vox::AccessController m_unk_84; // +0x84
    std::list<vox::DataObj *, vox::SAllocator<vox::DataObj *> > m_unk_B8; // +0xB8
    vox::Mutex m_unk_C0; // +0xC0
    vox::HandlableContainer m_unk_EC; // +0xEC
    int m_unk_104; // +0x104
    int m_unk_108; // +0x108
    vox::HandlableContainer m_unk_10C; // +0x10C
    int m_unk_124; // +0x124
    int m_unk_128; // +0x128
    std::vector<vox::EmitterObj *, vox::SAllocator<vox::EmitterObj *> > m_unk_12C; // +0x12C
    vox::AccessController m_unk_138; // +0x138
    vox::AccessController m_unk_16C; // +0x16C
    vox::PriorityBankManager *m_priorityBankManager; // +0x1A0
    float m_unk_1A4; // +0x1A4
    float m_unk_1A8; // +0x1A8
    float m_unk_1AC; // +0x1AC
    float m_unk_1B0; // +0x1B0
    bool m_unk_1B4; // +0x1B4
    vox::VoxEngineGroup m_unk_1B8[32]; // +0x1B8
    float m_unk_438[32]; // +0x438
    vox::Mutex m_unk_4B8; // +0x4B8
    float m_unk_4E4; // +0x4E4
    float m_unk_4E8; // +0x4E8
    float m_unk_4EC; // +0x4EC
    int m_unk_4F0; // +0x4F0
    int m_unk_4F4; // +0x4F4
    int m_unk_4F8; // +0x4F8
    float m_unk_4FC; // +0x4FC
    float m_unk_500; // +0x500
    float m_unk_504; // +0x504
    float m_unk_508; // +0x508
    float m_unk_50C; // +0x50C
    float m_unk_510; // +0x510
    float m_unk_514; // +0x514
    float m_unk_518; // +0x518
    int m_unk_51C; // +0x51C
    int m_unk_520; // +0x520
    bool m_unk_524; // +0x524
    bool m_unk_525; // +0x525
    bool m_unk_526; // +0x526
    bool m_unk_527; // +0x527
    bool m_unk_528; // +0x528
    bool m_unk_529; // +0x529
    bool m_unk_52A; // +0x52A
    std::list<long long, vox::SAllocator<long long> > m_unk_52C; // +0x52C
    int m_unk_534[32]; // +0x534
    int m_unk_5B4; // +0x5B4
    int m_unk_5B8[32]; // +0x5B8
    int m_unk_638; // +0x638
    vox::DriverMacOSXAudioUnit *m_driverMacOSXAudioUnit; // +0x63C
    int m_unk_640[16]; // +0x640
    unsigned int m_unk_680; // +0x680
    int m_unk_684; // +0x684
    void *m_unk_688; // +0x688
    int m_unk_68C; // +0x68C
};
}
SIZE_IS(vox::VoxEngineInternal, 0x690);
AT(vox::VoxEngineInternal, m_unk_4, 0x4);
AT(vox::VoxEngineInternal, m_unk_4E8, 0x4E8);
AT(vox::VoxEngineInternal, m_unk_68C, 0x68C);
