#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "game/Capsule.h"

// size about 0x38 (never allocated alone)
struct CCollisionBody {
    CCollisionBody() : m_unk_4(1.0f), m_unk_8(1.0f), m_parentSceneNode(NULL) {}
    virtual ~CCollisionBody() __attribute__((always_inline)) {} // slot +0x00
    virtual void Update(CGameObject *) = 0; // slot +0x08
    virtual bool GetType() = 0; // slot +0x0C
    virtual glitch::core::vector3df GetCenter() = 0; // slot +0x10
    virtual float GetRadius() = 0; // slot +0x14
    virtual float GetHeight() = 0; // slot +0x18
    virtual bool CheckCollisionWithRay(const Capsule &, glitch::core::vector3df &, glitch::core::vector3df &) const = 0; // slot +0x1C
    virtual bool CheckCollisionWithFrustum(const glitch::scene::SViewFrustum &, glitch::core::vector3df &) const = 0; // slot +0x20
    HEADER_INLINE virtual void SetParentNode(glitch::scene::ISceneNode *); // slot +0x24 0xe4c38
    HEADER_INLINE virtual glitch::scene::ISceneNode *GetParentSceneNode() const; // slot +0x28 0xe4c2c

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    glitch::scene::ISceneNode *m_parentSceneNode; // +0xC
    Capsule m_capsule; // +0x10
    glitch::core::vector3df m_unk_2C; // +0x2C
};
SIZE_IS(CCollisionBody, 0x38); // estimated
AT(CCollisionBody, m_unk_4, 0x4);
AT(CCollisionBody, m_capsule, 0x10);
