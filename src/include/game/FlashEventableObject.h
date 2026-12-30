#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct FlashEventableObject {
    enum eState { E_STATE_N1 = -1, E_STATE_0 = 0, E_STATE_1 = 1, E_STATE_2 = 2, E_STATE_3 = 3, E_STATE_4 = 4, E_STATE_5 = 5, E_STATE_8 = 8 }; // values seen in the code, names unknown
    FlashEventableObject() : m_unk_4(E_STATE_N1) {}
    HEADER_INLINE virtual bool IsFlashButtonInstance() const; // slot +0x00 0x40056
    virtual ~FlashEventableObject() {} // slot +0x04 0x40152
    virtual void Move(int, int) = 0; // slot +0x0C
    virtual bool IsPointIn(int, int) const = 0; // slot +0x10
    virtual void Update() = 0; // slot +0x14
    virtual void SetPos(int, int) = 0; // slot +0x18
    virtual glitch::core::position2d<int> GetPos() const = 0; // slot +0x1C
    HEADER_INLINE virtual void SetState(int); // slot +0x20 0x4005e
    HEADER_INLINE virtual void ResetState(); // slot +0x24 0x400a4
    HEADER_INLINE virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x400be
    virtual glitch::core::recti &GetBounds(); // slot +0x2C 0x400c4
    HEADER_INLINE virtual void SetBounds(glitch::core::recti *, int, int); // slot +0x30 0x400cc

    HEADER_INLINE void SetEnable(bool); // 0x61414
    HEADER_INLINE void SetVisible(bool); // 0x61448

    FlashEventableObject::eState m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(FlashEventableObject, 0x10); // estimated
AT(FlashEventableObject, m_unk_4, 0x4);
AT(FlashEventableObject, m_unk_C, 0xC);
