#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CCollisionBody.h"

// size 0x38
struct CCollisionBodySphere : CCollisionBody {
    virtual ~CCollisionBodySphere(); // slot +0x00 0xe1e3e
    virtual void Update(CGameObject *); // slot +0x08 0xe3080
    virtual bool GetType(); // slot +0x0C 0xe4c46
    virtual glitch::core::vector3df GetCenter(); // slot +0x10 0xe4cc0
    virtual float GetRadius(); // slot +0x14 0xe4c4e
    virtual float GetHeight(); // slot +0x18 0xe4c5a
    virtual bool CheckCollisionWithRay(const Capsule &, glitch::core::vector3df &, glitch::core::vector3df &) const; // slot +0x1C 0xe1e74
    virtual bool CheckCollisionWithFrustum(const glitch::scene::SViewFrustum &, glitch::core::vector3df &) const; // slot +0x20 0xe1e4c

    CCollisionBodySphere(float); // 0xe1cd2
};
SIZE_IS(CCollisionBodySphere, 0x38);
