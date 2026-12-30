#pragma once
#include "std.h"
#include "fwd.h"
#include "vox/DriverBuffer.h"
#include "vox/VoxVector3f.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DriverSourceInterface.h"
#include "vox/Mutex.h"

namespace vox {
// size 0x30
struct ListenerParameters {
    vox::VoxVector3f m_position; // +0x0
    vox::VoxVector3f m_velocity; // +0xC
    vox::VoxVector3f m_front; // +0x18
    vox::VoxVector3f m_up; // +0x24
};

// size 0x40
struct General3DParameters {
    float m_dopplerFactor; // +0x0
    float m_speedOfSound; // +0x4
    int m_distanceModel; // +0x8
    int m_enable3dSimulation; // +0xC
    vox::ListenerParameters m_listener; // +0x10
};

// size about 0xE0 (never allocated alone)
struct DriverCallbackSourceInterface : vox::DriverSourceInterface {
    virtual ~DriverCallbackSourceInterface(); // slot +0x00 0x1de28e
    virtual void Play(); // slot +0x08 0x1ddfac
    virtual void Stop(); // slot +0x0C 0x1dff3a
    virtual void Pause(); // slot +0x10 0x1ddf68
    virtual void Reset(); // slot +0x14 0x1dfec4
    virtual int GetState(); // slot +0x18 0x1df69e
    virtual int GetByteOffset(); // slot +0x1C 0x1ddd9a
    virtual void SetByteOffset(int); // slot +0x20 0x1ddd62
    virtual bool NeedData(); // slot +0x24 0x1df8d4
    virtual void UploadData(void *, int); // slot +0x28 0x1df6f2
    virtual void SetGain(float); // slot +0x2C 0x1ddefa
    virtual void SetPitch(float); // slot +0x30 0x1dde4c
    virtual float GetGain(); // slot +0x34 0x1dde0c
    virtual float GetPitch(); // slot +0x38 0x1dddcc
    virtual void Set3DParameter(int, void *); // slot +0x3C 0x1de0cc
    virtual void Update(float); // slot +0x44 0x1dd784
    HEADER_INLINE virtual bool AllowBufferReference(); // slot +0x48 0x1fa266
    virtual void FreeDisposableData(int, int &, int &); // slot +0x4C 0x1dfca8
    virtual void PrintDebug() = 0; // slot +0x50
    HEADER_INLINE virtual int GetBufferCount(); // slot +0x54 0x1fa270
    virtual void Init(); // slot +0x58 0x1df932
    virtual void Cleanup(); // slot +0x5C 0x1ddd2c
    virtual void FillBuffer(int *, int); // slot +0x60 0x1dfb18

    DriverCallbackSourceInterface(void *, void *, unsigned int); // 0x1de346
    int GetNbAvailableSamples(int); // 0x1dd7aa
    void FillBufferStereo16NoInter(int *, int); // 0x1dd82a
    static void SetDriverCallbackPeriod(float); // 0x1dda76
    static void SetDriverSampleRate(int); // 0x1dda92
    unsigned int GetWorkData(unsigned char *, int, int); // 0x1de476
    void FillBufferStereo16(int *, int); // 0x1de684
    void GetStereoPanning(int *, int *); // 0x1de932
    int GetDopplerPitch(); // 0x1deb18
    int GetDistanceGain(); // 0x1dec6c
    int GetDirectionalGain(); // 0x1deeca
    void FillBufferMono16NoInter(int *, int); // 0x1df0be
    void FillBufferMono16(int *, int); // 0x1df3a8

    static void SetGeneral3DParameters(vox::General3DParameters parameters)
    {
        s_listenerParameters = parameters.m_listener;
        s_distanceModel = parameters.m_distanceModel;
        s_dopplerFactor = parameters.m_dopplerFactor;
        s_enable3dSimulation = parameters.m_enable3dSimulation;
        if (parameters.m_dopplerFactor > 0.0f)
            s_alteredSpeedOfSound = parameters.m_speedOfSound / parameters.m_dopplerFactor;
        else
            s_alteredSpeedOfSound = parameters.m_speedOfSound;
    }

    static bool enableNeon; // 0x51924c
    static int s_distanceModel; // 0x519238
    static float s_dopplerFactor; // 0x51923c
    static int s_driverSampleRate; // 0x5986a0
    static int s_enable3dSimulation; // 0x519244
    static vox::ListenerParameters s_listenerParameters; // 0x5986c0
    static float s_alteredSpeedOfSound; // 0x519240
    static int s_driverCallbackPeriod; // 0x519248

    vox::Mutex m_mutex; // +0xC
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    bool m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_bufferCount; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    unsigned int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    std::vector<vox::DriverBuffer, vox::SAllocator<vox::DriverBuffer> > m_unk_8C; // +0x8C
    float m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    float m_unk_A0; // +0xA0
    float m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    float m_unk_AC; // +0xAC
    float m_unk_B0; // +0xB0
    float m_unk_B4; // +0xB4
    float m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
    float m_unk_C0; // +0xC0
    float m_unk_C4; // +0xC4
    float m_unk_C8; // +0xC8
    float m_unk_CC; // +0xCC
    float m_unk_D0; // +0xD0
    float m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
};
}
SIZE_IS(vox::DriverCallbackSourceInterface, 0xE0); // estimated
AT(vox::DriverCallbackSourceInterface, m_mutex, 0xC);
AT(vox::DriverCallbackSourceInterface, m_unk_84, 0x84);
AT(vox::DriverCallbackSourceInterface, m_unk_DC, 0xDC);
