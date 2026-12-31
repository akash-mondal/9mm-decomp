#include "glitch/ps/PSConstants.h"
#include "game/CSoundPortalComponent.h"
#include "game/CComponentSoundPortal.h"
#include "game/CContainerSoundsFront.h"
#include "game/CContainerSoundsBack.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

extern VoxSoundManager **g_00514678 __attribute__((visibility("hidden")));

void CSoundPortalComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CSoundPortalComponent::GetType() const
{
    return 0x31;
}

void CSoundPortalComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        CComponentSoundPortal *component = new CComponentSoundPortal();
        m_componentSoundPortal = component;
        component->Load(stream);
    } else {
        m_componentSoundPortal = static_cast<CComponentSoundPortal *>(m_unk_8);
    }

    if (m_componentSoundPortal == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/SoundPortalComponent.cpp");
    }
}

void CSoundPortalComponent::Update(int)
{
    int passedThrough = PlayerHasPassedThrough();

    if (!passedThrough) {
        for (std::vector<CContainerSoundsFront>::iterator sound = m_componentSoundPortal->m_unk_4.begin();
             m_componentSoundPortal->m_unk_4.end() != sound; ++sound) {
            if (!*g_00514678) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            (*g_00514678)->SetInteractiveMusicState(sound->m_unk_0.c_str(), sound->m_unk_4.c_str());
        }
        return;
    }

    if (passedThrough == 1) {
        for (std::vector<CContainerSoundsBack>::iterator sound = m_componentSoundPortal->m_unk_10.begin();
             sound != m_componentSoundPortal->m_unk_10.end(); ++sound) {
            if (!*g_00514678) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            (*g_00514678)->SetInteractiveMusicState(sound->m_unk_0.c_str(), sound->m_unk_4.c_str());
        }
    }
}

CSoundPortalComponent::~CSoundPortalComponent()
{
    if (m_componentSoundPortal != NULL && m_componentSoundPortal != m_unk_8) {
        delete m_componentSoundPortal;
        m_componentSoundPortal = NULL;
    }
}

void CSoundPortalComponent::Init()
{
    glitch::core::vector3df normal(0.0f, 0.0f, 1.0f);
    const glitch::core::quaternion rotation = m_gameObject->GetSceneNode()->getRotation();
    normal = rotation * normal;
    normal.normalize();

    CGameObject *owner = m_gameObject;
    const float normalX = normal.X;
    const float normalY = normal.Y;
    const float normalZ = normal.Z;
    const float planeDistance = -(normalX * owner->m_unk_58.X
                                + normalY * owner->m_unk_58.Y
                                + normalZ * owner->m_unk_58.Z);
    m_unk_10.Normal.X = normalX;
    m_unk_10.Normal.Y = normalY;
    m_unk_10.Normal.Z = normalZ;
    m_unk_10.D = planeDistance;
}

int CSoundPortalComponent::PlayerHasPassedThrough() const
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    const glitch::core::vector3df currentPosition = player->m_unk_58;
    const glitch::core::vector3df previousPosition = player->m_unk_C0;
    glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);

    if (m_unk_10.getIntersectionWithLimitedLine(previousPosition, currentPosition, intersection)) {
        CGameObject *object = m_gameObject;
        const float halfWidth = object->m_scale.X * 100.0f * 0.5f;
        const float halfHeight = object->m_scale.Y * 100.0f * 0.5f;
        const float objectX = object->m_unk_58.X;
        const float objectY = object->m_unk_58.Y;

        if (objectX - halfWidth < intersection.X
            && intersection.X < objectX + halfWidth
            && objectY - halfHeight < intersection.Y
            && intersection.Y < objectY + halfHeight) {
            const float distance = m_unk_10.Normal.X * previousPosition.X
                                 + m_unk_10.Normal.Y * previousPosition.Y
                                 + m_unk_10.Normal.Z * previousPosition.Z
                                 + m_unk_10.D;

            if (distance < -0.000001f)
                return 1;
            if (distance > 0.000001f)
                return 0;
        }
    }

    return 2;
}

void CSoundPortalComponent::ResetComponent()
{
}

void CSoundPortalComponent::ReInit()
{
}

CSoundPortalComponent::CSoundPortalComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    m_unk_10.Normal = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    m_unk_10.D = -0.0f;
}
