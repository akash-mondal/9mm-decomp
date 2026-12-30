#include "game/CMotionComponent.h"
#include "game/CComponentMotion.h"
#include "game/CGameObject.h"
#include "game/CNavPath.h"
#include "game/NPCAnimationComponent.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

static FORCE_INLINE unsigned char IsZero(int value)
{
    return value == 0;
}

void CMotionComponent::RunAimedWalkAnimation(CGameObject *target)
{
    IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(400);

    if (target) {
        float deltaZ = target->m_unk_58.Z -
            IComponent::m_gameObject->m_unk_58.Z;
        float deltaY = target->m_unk_58.Y -
            IComponent::m_gameObject->m_unk_58.Y;
        float deltaX = target->m_unk_58.X -
            IComponent::m_gameObject->m_unk_58.X;
        glitch::core::vector2df direction = {
            __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY),
            deltaZ
        };
        direction.normalize();

        float up = direction.Y > 0.0f ? direction.Y : 0.0f;
        float horizontal = direction.X;
        float down = direction.Y < 0.0f ? -direction.Y : 0.0f;
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            10, up, 400);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            11, horizontal, 400);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            12, down, 400);
    } else {
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            13, 1.0f, 400);
    }
}

void CMotionComponent::UpdateMoveIntensity(glitch::core::vector2df direction)
{
    if (direction.X != 0.0f || direction.Y != 0.0f) {
        direction.normalize();
        if (direction.Y >= 0.0f) {
            m_unk_130 = direction.Y;
            m_unk_134 = 0.0f;
            m_unk_120 = direction.X < 0.0f ? -direction.X : 0.0f;
            m_unk_124 = direction.X >= 0.0f ? direction.X : 0.0f;
            m_unk_128 = 0.0f;
            m_unk_12C = 0.0f;
        } else {
            m_unk_130 = 0.0f;
            m_unk_134 = -direction.Y;
            m_unk_120 = 0.0f;
            m_unk_124 = 0.0f;
            m_unk_128 = direction.X < 0.0f ? -direction.X : 0.0f;
            m_unk_12C = 0.0f <= direction.X ? direction.X : 0.0f;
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

bool CMotionComponent::HorizontalAim(CGameObject *target)
{
    if (!target) {
        return false;
    }

    glitch::core::vector2df direction = {
        target->m_unk_58.X - IComponent::m_gameObject->m_unk_58.X,
        target->m_unk_58.Y - IComponent::m_gameObject->m_unk_58.Y
    };
    const float aimY = IComponent::m_gameObject->m_unk_A8.Y;
    const float aimX = IComponent::m_gameObject->m_unk_A8.X;

    direction.normalize();
    float alignment = aimX * direction.X + aimY * direction.Y;

    glitch::core::vector2df origin = { 0.0f, 0.0f };
    direction.rotateBy(-IComponent::m_gameObject->m_unk_64.Z, origin);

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

bool CMotionComponent::IsMotionFinished(void *component)
{
    if (!component) {
        return true;
    }
    return IsZero(static_cast<CMotionComponent *>(component)->m_unk_24);
}

CMotionComponent::CMotionComponent(CGameObject *object) : IComponent(object)
{
    IComponent::m_gameObject = object;
    IComponent::m_unk_8 = NULL;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
}

bool CMotionComponent::IsRotationFinished(void *component)
{
    if (!component) {
        return true;
    }

    CMotionComponent *motion = static_cast<CMotionComponent *>(component);
    bool finished;
    if ((motion->m_unk_10C & 0x38) || (motion->m_unk_10C & 1)) {
        finished = false;
    } else {
        finished = (motion->m_unk_10C & 6) == 0;
    }
    return finished;
}

void CMotionComponent::RenderDebug()
{
    static const glitch::video::SColor colors[6] = {
        glitch::video::SColor(0xff, 0xff, 0xff, 0x00),
        glitch::video::SColor(0xff, 0xff, 0x00, 0xff),
        glitch::video::SColor(0xff, 0x00, 0xff, 0xff),
        glitch::video::SColor(0xff, 0xff, 0x00, 0x00),
        glitch::video::SColor(0xff, 0x00, 0xff, 0x00),
        glitch::video::SColor(0xff, 0x00, 0x00, 0xff)
    };
}

void CMotionComponent::ReInit()
{
    if (IComponent::m_gameObject->m_npcAnimationComponent) {
        m_unk_14 = IComponent::m_gameObject->m_npcAnimationComponent->
            GetAnimnationIdFromName(
            m_componentMotion->m_unk_28.c_str());
        m_unk_18 = IComponent::m_gameObject->m_npcAnimationComponent->
            GetAnimnationIdFromName(
            m_componentMotion->m_unk_30.c_str());
        m_unk_1C = IComponent::m_gameObject->m_npcAnimationComponent->
            GetAnimnationIdFromName(
            m_componentMotion->m_unk_38.c_str());
        IComponent::m_gameObject->m_npcAnimationComponent->
            SetMoveIntensities(
            &m_unk_120, &m_unk_124, &m_unk_128,
            &m_unk_12C, &m_unk_130, &m_unk_134);
        IComponent::m_gameObject->m_npcAnimationComponent->m_unk_D4.
            AddComponent(this);
    }

    m_unk_114 = false;
    m_unk_115 = false;
    m_unk_118 = -1;
}

CMotionComponent::~CMotionComponent()
{
    if (m_componentMotion &&
        m_componentMotion != static_cast<CComponentMotion *>(m_unk_8)) {
        delete m_componentMotion;
    }
    if (m_navPath) {
        delete m_navPath;
        m_navPath = NULL;
    }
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

float CMotionComponent::GetForwardJumpLen()
{
    if (0 <= m_unk_1C) {
        glitch::core::vector3df motion = { 0.0f, 0.0f, 0.0f };
        IComponent::m_gameObject->m_npcAnimationComponent->GetMotionVector(
            m_unk_1C, motion);
        m_unk_88 = __builtin_fabsf(motion.Y);
    } else {
        m_unk_88 = 0.0f;
    }
    return m_unk_88;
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
