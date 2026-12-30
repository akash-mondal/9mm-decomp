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

extern char g_005281a8[];

CSoundPortalComponent::CSoundPortalComponent(CGameObject *gameObject)
{
    void *vtable = g_005281a8;
    __builtin_memcpy(this, &vtable, sizeof(vtable));
    m_gameObject = gameObject;
    m_unk_8 = NULL;
    m_unk_C = false;
    m_unk_D = true;
    m_unk_10.Normal = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    m_unk_10.D = -0.0f;
}

void CSoundPortalComponent::ReInit()
{
}

void CSoundPortalComponent::ResetComponent()
{
}

int CSoundPortalComponent::PlayerHasPassedThrough() const
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    const glitch::core::vector3df currentPosition = player->m_unk_58;
    const glitch::core::vector3df previousPosition = player->m_unk_C0;
    glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);

    if (m_unk_10.getIntersectionWithLimitedLine(previousPosition, currentPosition, intersection)) {
        const float halfWidth = m_gameObject->m_scale.X * 100.0f * 0.5f;
        const float halfHeight = m_gameObject->m_scale.Y * 100.0f * 0.5f;

        if (m_gameObject->m_unk_58.X - halfWidth < intersection.X
            && intersection.X < m_gameObject->m_unk_58.X + halfWidth
            && m_gameObject->m_unk_58.Y - halfHeight < intersection.Y
            && intersection.Y < m_gameObject->m_unk_58.Y + halfHeight) {
            const float distance = m_unk_10.Normal.X * previousPosition.X
                                 + m_unk_10.Normal.Y * previousPosition.Y
                                 + m_unk_10.Normal.Z * previousPosition.Z
                                 + m_unk_10.D;

            if (distance < -0.0001f)
                return 1;
            if (distance > 0.0001f)
                return 0;
        }
    }

    return 2;
}

void CSoundPortalComponent::Init()
{
    glitch::core::vector3df normal(0.0f, 0.0f, 1.0f);
    normal = m_gameObject->GetSceneNode()->getRotation() * normal;
    normal.normalize();

    m_unk_10.Normal = normal;
    m_unk_10.D = -(normal.X * m_gameObject->m_unk_58.X
                 + normal.Y * m_gameObject->m_unk_58.Y
                 + normal.Z * m_gameObject->m_unk_58.Z);
}

CSoundPortalComponent::~CSoundPortalComponent()
{
    void *vtable = g_005281a8;
    __builtin_memcpy(this, &vtable, sizeof(vtable));
    if (m_componentSoundPortal != NULL && m_componentSoundPortal != m_unk_8) {
        delete m_componentSoundPortal;
        m_componentSoundPortal = NULL;
    }
}

void CSoundPortalComponent::Update(int)
{
    const int passedThrough = PlayerHasPassedThrough();

    if (passedThrough == 0) {
        for (std::vector<CContainerSoundsFront>::iterator sound = m_componentSoundPortal->m_unk_4.begin();
             sound != m_componentSoundPortal->m_unk_4.end(); ++sound) {
            if (VoxSoundManager::Singleton == NULL) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->SetInteractiveMusicState(sound->m_unk_0.c_str(), sound->m_unk_4.c_str());
        }
    } else if (passedThrough == 1) {
        for (std::vector<CContainerSoundsBack>::iterator sound = m_componentSoundPortal->m_unk_10.begin();
             sound != m_componentSoundPortal->m_unk_10.end(); ++sound) {
            if (VoxSoundManager::Singleton == NULL) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->SetInteractiveMusicState(sound->m_unk_0.c_str(), sound->m_unk_4.c_str());
        }
    }
}

void CSoundPortalComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        m_componentSoundPortal = new CComponentSoundPortal();
        m_componentSoundPortal->Load(stream);
    } else {
        m_componentSoundPortal = static_cast<CComponentSoundPortal *>(m_unk_8);
    }

    if (m_componentSoundPortal == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/SoundPortalComponent.cpp");
    }
}

int CSoundPortalComponent::GetType() const
{
    return 0x31;
}

void CSoundPortalComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}
