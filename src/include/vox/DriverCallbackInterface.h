#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DriverInterface.h"
#include "vox/Mutex.h"

namespace vox {
// size about 0x80 (never allocated alone)
struct DriverCallbackInterface : vox::DriverInterface {
    virtual ~DriverCallbackInterface(); // slot +0x00 0x1dffea
    virtual void Init(void *); // slot +0x08 0x1ddaa0
    virtual void Set3DParameter(int, void *); // slot +0x24 0x1de080
    virtual void PrintDebug() = 0; // slot +0x40
    virtual vox::DriverMacOSXAudioUnitSource *CreateDriverSource(void *, void *, int) = 0; // slot +0x44
    virtual void DestroyDriverSource(vox::DriverSourceInterface *) = 0; // slot +0x48
    virtual void FillBuffer(short *, int); // slot +0x4C 0x1ddcda

    DriverCallbackInterface(); // 0x1de2ce
    static int GetWorkBuffer(int); // 0x1ddad4
    void _FillBuffer(short *, int); // 0x1ddb1c
    void _Set3DParameter(int, void *); // 0x1ddfe2
    void SetDefaultParameter(); // 0x1df7de

    static int m_sWorkBuffer[2]; // 0x5986f0
    static int m_sMixingBuffer[2]; // 0x5986f8

    vox::Mutex m_mutex; // +0x4
    bool m_unk_30; // +0x30
    unsigned int m_unk_34; // +0x34
    std::list<vox::DriverCallbackSourceInterface *, vox::SAllocator<vox::DriverCallbackSourceInterface *> > m_unk_38; // +0x38
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
};
}
SIZE_IS(vox::DriverCallbackInterface, 0x80); // estimated
AT(vox::DriverCallbackInterface, m_mutex, 0x4);
AT(vox::DriverCallbackInterface, m_unk_58, 0x58);
AT(vox::DriverCallbackInterface, m_unk_7C, 0x7C);
