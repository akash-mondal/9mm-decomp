#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Handlable.h"
#include "vox/Mutex.h"
#include "vox/VoxFader.h"
#include "vox/VoxVector3f.h"

namespace vox {
// size 0x18C
struct EmitterObj : vox::Handlable {
    virtual ~EmitterObj(); // slot +0x00 0x1d2eb6

    EmitterObj(long long, int, int, int, vox::DriverSourceInterface *, vox::DecoderCursorInterface *, vox::DataObj *); // 0x1d2eec
    void ProcessNonNativeData(float); // 0x1ce9f6
    void Update3D(); // 0x1ceadc
    void UpdateDSP(float); // 0x1ced98
    void CleanUp(); // 0x1cee1c
    void SetPlayCursor(float); // 0x1cee90
    float GetPlayCursor(); // 0x1cefca
    bool IsPlaying(); // 0x1cf034
    void Reset(); // 0x1cf084
    void SetLoop(bool); // 0x1cf0b4
    float GetPitch(); // 0x1cf0ee
    bool IsGroup(unsigned int); // 0x1cf128
    void SetGroup(int); // 0x1cf168
    int GetGroup(); // 0x1cf19e
    bool ShouldDie(); // 0x1cf1ce
    void Get3DParameterfv(int, vox::VoxVector3f &); // 0x1cf526
    void Get3DParameter3f(int, float &, float &, float &); // 0x1cf5e8
    void Get3DParameterf(int, float &); // 0x1cf6be
    void Set3DParameterfv(int, const vox::VoxVector3f &); // 0x1cf76c
    void Set3DParameter3f(int, float, float, float); // 0x1cf84e
    void Set3DParameterf(int, float); // 0x1cf956
    void Set3DParameteri(int, int); // 0x1cfa3a
    void SetDefaultParameters(); // 0x1cfac0
    void SetDSPParameter(int, void *); // 0x1cfea2
    void SetPitch(float, float); // 0x1cff3c
    void SetGain(float, float); // 0x1d0006
    void Resume(float); // 0x1d00b4
    void Pause(float); // 0x1d019c
    void Stop(float); // 0x1d036e
    void Play(float); // 0x1d053c
    void ProcessNativeData(float); // 0x1d077a
    bool LoadAsync(); // 0x1d26e2
    void Update(float); // 0x1d2a2c

    bool m_loadPending; // +0x40
    int m_bytesPerSecond; // +0x44
    int m_totalBytes; // +0x48
    int m_group; // +0x4C
    int m_priority; // +0x50
    int m_priorityBankId; // +0x54
    bool m_inPriorityBank; // +0x58
    float m_driverGain; // +0x5C
    float m_mixedGain; // +0x60
    float m_gain; // +0x64
    float m_groupGain; // +0x68
    vox::VoxFader m_gainFader; // +0x6C
    vox::VoxFader m_playFader; // +0x80
    float m_driverPitch; // +0x94
    float m_pitch; // +0x98
    vox::VoxFader m_pitchFader; // +0x9C
    bool m_decoderLoop; // +0xB0
    bool m_loop; // +0xB1
    int m_state; // +0xB4
    int m_requestedState; // +0xB8
    bool m_stateChanged; // +0xBC
    bool m_resetPending; // +0xBD
    vox::VoxVector3f m_position; // +0xC0
    vox::VoxVector3f m_direction; // +0xCC
    vox::VoxVector3f m_velocity; // +0xD8
    int m_relativeToListener; // +0xE4
    float m_maxDistance; // +0xE8
    float m_referenceDistance; // +0xEC
    float m_rolloffFactor; // +0xF0
    float m_innerConeAngle; // +0xF4
    float m_outerConeAngle; // +0xF8
    float m_outerConeGain; // +0xFC
    float m_unk_100; // +0x100
    bool m_parameterChanged[11]; // +0x104, one for each 3D parameter
    char *m_busName; // +0x110
    char *m_newBusName; // +0x114
    std::vector<unsigned char *, vox::SAllocator<unsigned char *> > m_buffers; // +0x118
    int m_currentBuffer; // +0x124
    int m_bufferCount; // +0x128
    int m_bufferSize; // +0x12C
    int m_unk_130; // +0x130
    vox::DriverSourceInterface *m_driverSource; // +0x134
    vox::DecoderCursorInterface *m_decoderCursor; // +0x138
    vox::DataObj *m_dataObj; // +0x13C
    bool m_failed; // +0x140
    bool m_unk_141; // +0x141
    vox::VoxFader m_unk_144; // +0x144
    int m_unk_158; // +0x158
    int m_unk_15C; // +0x15C
    int m_unk_160; // +0x160
    int m_decoderType; // +0x164
    bool m_musicStateChanged; // +0x168
    bool m_stopped; // +0x169
    char m_musicState[32]; // +0x16A
};
}
SIZE_IS(vox::EmitterObj, 0x18C);
AT(vox::EmitterObj, m_playFader, 0x80);
AT(vox::EmitterObj, m_referenceDistance, 0xEC);
AT(vox::EmitterObj, m_buffers, 0x118);
AT(vox::EmitterObj, m_musicState, 0x16A);
