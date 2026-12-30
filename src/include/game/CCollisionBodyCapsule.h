#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CCollisionBody.h"
#include "glitch/core/quaternion.h"

// size 0x58
struct CCollisionBodyCapsule : CCollisionBody {
    virtual ~CCollisionBodyCapsule(); // slot +0x00 0xe1e1a
    virtual void Update(CGameObject *); // slot +0x08 0xe2de2
    HEADER_INLINE virtual bool GetType(); // slot +0x0C 0xe4c66
    HEADER_INLINE virtual glitch::core::vector3df GetCenter(); // slot +0x10 0xe4cde
    HEADER_INLINE virtual float GetRadius(); // slot +0x14 0xe4c70
    HEADER_INLINE virtual float GetHeight(); // slot +0x18 0xe4d2c
    virtual bool CheckCollisionWithRay(const Capsule &, glitch::core::vector3df &, glitch::core::vector3df &) const; // slot +0x1C 0xe1dd6
    virtual bool CheckCollisionWithFrustum(const glitch::scene::SViewFrustum &, glitch::core::vector3df &) const; // slot +0x20 0xe1dae

    CCollisionBodyCapsule(float); // 0xe1d16
    void SetTransform(const glitch::core::vector3df &, const glitch::core::vector3df &); // 0xe319e

    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    glitch::core::quaternion m_quaternion; // +0x44
    float m_unk_54; // +0x54
};
SIZE_IS(CCollisionBodyCapsule, 0x58);
AT(CCollisionBodyCapsule, m_unk_38, 0x38);
AT(CCollisionBodyCapsule, m_unk_40, 0x40);
AT(CCollisionBodyCapsule, m_unk_54, 0x54);
