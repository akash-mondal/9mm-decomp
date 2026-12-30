#pragma once
#include "std.h"
#include "fwd.h"
#include "vox/DriverCallbackSourceInterface.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DriverInterface.h"
#include "vox/Mutex.h"

namespace vox {
struct WorkBuffer {
    WorkBuffer() : m_size(0), m_data(0) {}

    int m_size; // +0x0
    void *m_data; // +0x4
};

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
    static vox::WorkBuffer *GetWorkBuffer(int); // 0x1ddad4
    void _FillBuffer(short *, int); // 0x1ddb1c
    void _Set3DParameter(int, void *); // 0x1ddfe2
    void SetDefaultParameter(); // 0x1df7de

    static vox::WorkBuffer m_sWorkBuffer; // 0x5986f0
    static vox::WorkBuffer m_sMixingBuffer; // 0x5986f8

    vox::Mutex m_mutex; // +0x4
    bool m_unk_30; // +0x30
    unsigned int m_unk_34; // +0x34
    std::list<vox::DriverCallbackSourceInterface *, vox::SAllocator<vox::DriverCallbackSourceInterface *> > m_unk_38; // +0x38
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    vox::ListenerParameters m_unk_50; // +0x50
};
}
SIZE_IS(vox::DriverCallbackInterface, 0x80); // estimated
AT(vox::DriverCallbackInterface, m_mutex, 0x4);
