#include "glitch/ps/PSConstants.h"
#include "game/CFootstepSoundsComponent.h"
#include "game/CMemoryStream.h"
#include "game/CComponentFootStepSoundsComponent.h"
#include "game/CContainerSoundsForSurfaces.h"
#include "game/CContainerSurfaceSoundList.h"
#include "game/CGameObject.h"
#include "game/VoxSoundManager.h"
extern int random(int);
extern char g_00521728[];
static const int kFootstepSoundTypeCount = 18;

static inline void SetFootstepVtable(CFootstepSoundsComponent* component)
{
    *reinterpret_cast<const void**>(component) = g_00521728;
}

const char* CFootstepSoundsComponent::GetRandomSoundId(ECollisionTypes collisionType) const
{
    if (static_cast<int>(collisionType) > kFootstepSoundTypeCount - 1)
        return 0;

    const std::vector<const char*>& sounds = m_unk_14[collisionType];
    int soundIndex = random(static_cast<int>(sounds.size()));
    return sounds[soundIndex];
}

int CFootstepSoundsComponent::GetType() const
{
    return 0x34;
}

void CFootstepSoundsComponent::OnEvent(int, const void*)
{
}

void CFootstepSoundsComponent::ResetComponent()
{
}

void CFootstepSoundsComponent::Load(CMemoryStream* stream)
{
    if (stream) {
        m_componentFootStepSoundsComponent = new CComponentFootStepSoundsComponent();
        m_componentFootStepSoundsComponent->Load(stream);
    } else {
        m_componentFootStepSoundsComponent = static_cast<CComponentFootStepSoundsComponent*>(m_unk_8);
    }

    if (!m_componentFootStepSoundsComponent) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2f,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/FootstepSoundsComponent.cpp");
    }
}

void CFootstepSoundsComponent::Init()
{
    for (int i = 0; i < kFootstepSoundTypeCount; ++i)
        m_unk_14[i].clear();

    RegisterSounds();
    ReInit();
}

void CFootstepSoundsComponent::Update(int deltaTime)
{
    if (m_unk_F0 && !m_unk_F1) {
        m_unk_F4 += deltaTime;
        if (m_unk_F4 >= m_componentFootStepSoundsComponent->m_unk_4) {
            m_unk_F1 = true;
            m_unk_F4 = 0;
            PlayRandomSound(m_unk_EC);
            m_unk_F1 = false;
        }
    }

    m_unk_F0 = false;
}

void CFootstepSoundsComponent::PlayRandomSound(ECollisionTypes collisionType)
{
    const char* sound = GetRandomSoundId(collisionType);
    if (!sound)
        return;

    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
            "../../src/IO/Audio/VoxSoundManager.h");
    }

    if (!VoxSoundManager::Singleton->IsPlaying(sound) && m_unk_F1) {
        CGameObject* gameObject = m_gameObject;
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(sound, gameObject->m_unk_58, 0, false);
    }
}

CFootstepSoundsComponent::~CFootstepSoundsComponent()
{
    if (m_componentFootStepSoundsComponent == 0
        || m_componentFootStepSoundsComponent == m_unk_8) {
    } else {
        delete m_componentFootStepSoundsComponent;
    }

    m_unk_14[0].clear();
    for (int i = 0; i != kFootstepSoundTypeCount; ++i) {
        m_unk_14[i].clear();
    }
}

void CFootstepSoundsComponent::RegisterSounds()
{
    for (unsigned int i = 0; i < m_componentFootStepSoundsComponent->m_unk_8.size(); ++i) {
        ECollisionTypes collisionType =
            static_cast<ECollisionTypes>(m_componentFootStepSoundsComponent->m_unk_8[i].m_unk_0);

        for (unsigned int j = 0;
             j < m_componentFootStepSoundsComponent->m_unk_8[i].m_unk_4.size(); ++j) {
            const glitch::core::stringc& sound =
                m_componentFootStepSoundsComponent->m_unk_8[i].m_unk_4[j].m_unk_0;
            if (!sound.empty())
                m_unk_14[collisionType].push_back(sound.c_str());
        }
    }
}

void CFootstepSoundsComponent::ReInit()
{
    m_unk_EC = ECOLLISION_TYPES_19;
    m_unk_F0 = false;
    m_unk_F1 = false;
    m_unk_F4 = 0;
}

CFootstepSoundsComponent::CFootstepSoundsComponent(CGameObject* gameObject)
    : IComponent(gameObject)
    , m_componentFootStepSoundsComponent(0)
    , m_unk_EC(ECOLLISION_TYPES_19)
    , m_unk_F0(false)
    , m_unk_F1(false)
    , m_unk_F4(0)
{
}
