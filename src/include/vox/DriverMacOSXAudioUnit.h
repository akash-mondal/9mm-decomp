#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DriverCallbackInterface.h"

namespace vox {
// size 0xA4
struct DriverMacOSXAudioUnit : vox::DriverCallbackInterface {
    virtual ~DriverMacOSXAudioUnit() throw(); // slot +0x00 0x1fa00a
    virtual void Init(void *); // slot +0x08 0x1f9ef6
    virtual void Shutdown(); // slot +0x0C 0x1f9a44
    virtual void Suspend(); // slot +0x10 0x1f99c4
    virtual void Resume(); // slot +0x14 0x1f98dc
    HEADER_INLINE virtual void RampOut(); // slot +0x18 0x1fa27c
    HEADER_INLINE virtual void RampIn(); // slot +0x1C 0x1fa28c
    virtual void Update(float); // slot +0x20 0x1f9dae
    virtual void PrintDebug(); // slot +0x40 0x1f972a
    virtual vox::DriverMacOSXAudioUnitSource *CreateDriverSource(void *, void *, int); // slot +0x44 0x1fa17c
    virtual void DestroyDriverSource(vox::DriverSourceInterface *); // slot +0x48 0x1f987e
    virtual void FillBuffer(short *, int); // slot +0x4C 0x1f977c

    DriverMacOSXAudioUnit(); // 0x1fa066
    static bool playbackCallback(void *, unsigned long *, const AudioTimeStamp *, unsigned long, unsigned long, AudioBufferList *); // 0x1f9730
    void _InitializeAudioUnit(); // 0x1f9b2c

    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    unsigned short m_unk_8C; // +0x8C
    unsigned short m_unk_8E; // +0x8E
    int m_unk_90; // +0x90
    bool m_unk_94; // +0x94
    bool m_unk_95; // +0x95
    bool m_unk_96; // +0x96
    int m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    bool m_unk_A0; // +0xA0
    bool m_unk_A1; // +0xA1
};
}
SIZE_IS(vox::DriverMacOSXAudioUnit, 0xA4);
AT(vox::DriverMacOSXAudioUnit, m_unk_80, 0x80);
AT(vox::DriverMacOSXAudioUnit, m_unk_94, 0x94);
AT(vox::DriverMacOSXAudioUnit, m_unk_A1, 0xA1);
