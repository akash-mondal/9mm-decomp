#include "game/CMotionComponent.h"
#include "game/CComponentMotion.h"
#include "game/CGameObject.h"
#include "game/CNavPath.h"
#include "game/NPCAnimationComponent.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

extern "C" unsigned char
    _ZGVZN16CMotionComponent11RenderDebugEvE6colors;
extern "C" unsigned char
    _ZZN16CMotionComponent11RenderDebugEvE6colors[24];
extern "C" int __cxa_guard_acquire(void *);
extern "C" void __cxa_guard_release(void *);
extern char g_00521f48[];

void CMotionComponent::PauseRotation()
{
    if (m_unk_115) {
        return;
    }

    m_unk_115 = true;
    NPCAnimationComponent *animation = static_cast<NPCAnimationComponent *>(
        IComponent::m_gameObject->GetComponent(13));
    if (animation) {
        m_unk_118 = animation->m_unk_19C;
        animation->PlayAnimation("idle", 180, false);
        animation->SetCurrentAnimationLoop(true);
    }
}

void CMotionComponent::PauseMotion()
{
    if (m_unk_114) {
        return;
    }

    m_unk_114 = true;
    NPCAnimationComponent *animation = static_cast<NPCAnimationComponent *>(
        IComponent::m_gameObject->GetComponent(13));
    if (animation) {
        m_unk_118 = animation->m_unk_19C;
        animation->PlayAnimation("idle", 180, false);
        animation->SetCurrentAnimationLoop(true);
    }
}

float CMotionComponent::GetForwardJumpLen()
{
    if (m_unk_1C >= 0) {
        glitch::core::vector3df motion = { 0.0f, 0.0f, 0.0f };
        NPCAnimationComponent *animation =
            IComponent::m_gameObject->m_npcAnimationComponent;
        animation->GetMotionVector(m_unk_1C, motion);
        m_unk_88 = __builtin_fabsf(motion.Y);
    } else {
        m_unk_88 = 0.0f;
    }
    return m_unk_88;
}

void CMotionComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentMotion = new CComponentMotion();
        m_componentMotion->Load(stream);
    } else {
        m_componentMotion = static_cast<CComponentMotion *>(m_unk_8);
    }

    if (!m_componentMotion) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 149,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/MotionComponent.cpp");
    }
}

CMotionComponent::~CMotionComponent()
{
    void *vtable = g_00521f48;
    __builtin_memcpy(this, &vtable, sizeof(vtable));
    if (m_componentMotion &&
        m_componentMotion != static_cast<CComponentMotion *>(m_unk_8)) {
        delete m_componentMotion;
    }
    if (m_navPath) {
        delete m_navPath;
        m_navPath = NULL;
    }
}

void CMotionComponent::ReInit()
{
    NPCAnimationComponent *animation =
        IComponent::m_gameObject->m_npcAnimationComponent;
    if (animation) {
        m_unk_14 = animation->GetAnimnationIdFromName(
            m_componentMotion->m_unk_28.c_str());
        m_unk_18 = animation->GetAnimnationIdFromName(
            m_componentMotion->m_unk_30.c_str());
        m_unk_1C = animation->GetAnimnationIdFromName(
            m_componentMotion->m_unk_38.c_str());
        animation->SetMoveIntensities(
            &m_unk_120, &m_unk_124, &m_unk_128,
            &m_unk_12C, &m_unk_130, &m_unk_134);
        animation->m_unk_D4.AddComponent(this);
    }

    m_unk_114 = false;
    m_unk_115 = false;
    m_unk_118 = -1;
}

void CMotionComponent::RenderDebug()
{
    if (_ZGVZN16CMotionComponent11RenderDebugEvE6colors) {
        return;
    }
    if (!__cxa_guard_acquire(
            &_ZGVZN16CMotionComponent11RenderDebugEvE6colors)) {
        return;
    }

    _ZZN16CMotionComponent11RenderDebugEvE6colors[0] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[1] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[2] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[3] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[4] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[5] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[6] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[7] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[8] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[9] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[10] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[11] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[12] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[13] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[14] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[15] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[16] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[17] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[18] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[19] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[20] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[21] = 0x00;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[22] = 0xff;
    _ZZN16CMotionComponent11RenderDebugEvE6colors[23] = 0xff;

    __cxa_guard_release(&_ZGVZN16CMotionComponent11RenderDebugEvE6colors);
}

bool CMotionComponent::IsRotationFinished(void *component)
{
    if (!component) {
        return true;
    }

    CMotionComponent *motion = static_cast<CMotionComponent *>(component);
    if ((motion->m_unk_10C & 0x38) || (motion->m_unk_10C & 1)) {
        return false;
    }
    return (motion->m_unk_10C & 6) == 0;
}

CMotionComponent::CMotionComponent(CGameObject *object)
{
    IComponent::m_gameObject = object;
    IComponent::m_unk_8 = NULL;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
}

bool CMotionComponent::IsMotionFinished(void *component)
{
    if (!component) {
        return true;
    }
    return static_cast<CMotionComponent *>(component)->m_unk_24 == 0;
}

bool CMotionComponent::HorizontalAim(CGameObject *target)
{
    if (!target) {
        return false;
    }

    CGameObject *owner = IComponent::m_gameObject;
    glitch::core::vector2df direction = {
        target->m_unk_58.X - owner->m_unk_58.X,
        target->m_unk_58.Y - owner->m_unk_58.Y
    };

    direction.normalize();
    float alignment = owner->m_unk_A8.X * direction.X +
                      owner->m_unk_A8.Y * direction.Y;

    glitch::core::vector2df origin = { 0.0f, 0.0f };
    direction.rotateBy(-owner->m_unk_64.Z, origin);

    if (0.0f < alignment) {
        m_unk_14C = direction.Y;
        if (0.0f < direction.X) {
            m_unk_150 = direction.X;
            m_unk_148 = 0.0f;
        } else {
            m_unk_148 = -direction.X;
            m_unk_150 = 0.0f;
        }
        m_unk_15C = false;
        return true;
    }
    return false;
}

void CMotionComponent::UpdateMoveIntensity(glitch::core::vector2df direction)
{
    if (direction.X != 0.0f || direction.Y != 0.0f) {
        direction.normalize();
        if (!(0.0f <= direction.Y)) {
            m_unk_130 = 0.0f;
            m_unk_134 = -direction.Y;
            m_unk_120 = 0.0f;
            m_unk_124 = 0.0f;
            m_unk_128 = direction.X < 0.0f ? -direction.X : 0.0f;
            m_unk_12C = 0.0f <= direction.X ? direction.X : 0.0f;
        } else {
            m_unk_130 = direction.Y;
            m_unk_134 = 0.0f;
            m_unk_120 = direction.X < 0.0f ? -direction.X : 0.0f;
            m_unk_124 = 0.0f <= direction.X ? direction.X : 0.0f;
            m_unk_128 = 0.0f;
            m_unk_12C = 0.0f;
        }
    } else {
        m_unk_130 = 0.0f;
        m_unk_134 = 0.0f;
        m_unk_120 = 0.0f;
        m_unk_124 = 0.0f;
        m_unk_128 = 0.0f;
        m_unk_12C = 0.0f;
    }
}

void CMotionComponent::RunAimedWalkAnimation(CGameObject *target)
{
    CGameObject *owner = IComponent::m_gameObject;
    NPCAnimationComponent *animation = owner->m_npcAnimationComponent;
    animation->StateAnimStop(400);

    if (target) {
        float deltaX = target->m_unk_58.X - owner->m_unk_58.X;
        float deltaY = target->m_unk_58.Y - owner->m_unk_58.Y;
        float deltaZ = target->m_unk_58.Z - owner->m_unk_58.Z;
        glitch::core::vector2df direction = {
            __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY),
            deltaZ
        };
        direction.normalize();

        float horizontal = direction.X;
        float up = direction.Y > 0.0f ? direction.Y : 0.0f;
        float down = direction.Y < 0.0f ? -direction.Y : 0.0f;
        animation->StateAnimStart(10, up, 400);
        animation->StateAnimStart(11, horizontal, 400);
        animation->StateAnimStart(12, down, 400);
    } else {
        animation->StateAnimStart(13, 1.0f, 400);
    }
}
