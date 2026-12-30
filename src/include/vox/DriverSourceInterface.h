#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct DriverSourceInterface {
    virtual ~DriverSourceInterface() {} // slot +0x00
    virtual void Play() = 0; // slot +0x08
    virtual void Stop() = 0; // slot +0x0C
    virtual void Pause() = 0; // slot +0x10
    virtual void Reset() = 0; // slot +0x14
    virtual int GetState() = 0; // slot +0x18
    virtual int GetByteOffset() = 0; // slot +0x1C
    virtual void SetByteOffset(int) = 0; // slot +0x20
    virtual bool NeedData() = 0; // slot +0x24
    virtual void UploadData(void *, int) = 0; // slot +0x28
    virtual void SetGain(float) = 0; // slot +0x2C
    virtual void SetPitch(float) = 0; // slot +0x30
    virtual float GetGain() = 0; // slot +0x34
    virtual float GetPitch() = 0; // slot +0x38
    virtual void Set3DParameter(int, void *) = 0; // slot +0x3C
    HEADER_INLINE virtual void SetDSPParameter(int, void *); // slot +0x40 0x1fa236
    virtual void Update(float) = 0; // slot +0x44
    virtual bool AllowBufferReference() = 0; // slot +0x48
    virtual void FreeDisposableData(int, int &, int &) = 0; // slot +0x4C
    virtual void PrintDebug() = 0; // slot +0x50
    virtual int GetBufferCount() = 0; // slot +0x54

    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}
SIZE_IS(vox::DriverSourceInterface, 0xC); // estimated
AT(vox::DriverSourceInterface, m_unk_4, 0x4);
AT(vox::DriverSourceInterface, m_unk_8, 0x8);
