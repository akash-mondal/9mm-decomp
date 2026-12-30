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
    const void* vtable = g_00521728;
    __builtin_memcpy(component, &vtable, sizeof(vtable));
}

static inline VoxSoundManager* GetVoxSoundManager()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
            "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

CFootstepSoundsComponent::CFootstepSoundsComponent(CGameObject* gameObject)
    : m_componentFootStepSoundsComponent(0)
    , m_unk_EC(ECOLLISION_TYPES_19)
    , m_unk_F0(false)
    , m_unk_F1(false)
    , m_unk_F4(0)
{
    m_gameObject = gameObject;
    m_unk_8 = 0;
    m_unk_C = false;
    m_unk_D = true;
    SetFootstepVtable(this);
}

void CFootstepSoundsComponent::ReInit()
{
    m_unk_EC = ECOLLISION_TYPES_19;
    m_unk_F0 = false;
    m_unk_F1 = false;
    m_unk_F4 = 0;
}

const char* CFootstepSoundsComponent::GetRandomSoundId(ECollisionTypes collisionType) const
{
    if (static_cast<int>(collisionType) > kFootstepSoundTypeCount - 1)
        return 0;

    const std::vector<const char*>& sounds = m_unk_14[collisionType];
    int soundIndex = random(static_cast<int>(sounds.size()));
    return sounds[soundIndex];
}

void CFootstepSoundsComponent::RegisterSounds()
{
    CComponentFootStepSoundsComponent* component = m_componentFootStepSoundsComponent;
    for (size_t i = 0; i < component->m_unk_8.size(); ++i) {
        CContainerSoundsForSurfaces& soundsForSurface = component->m_unk_8[i];
        ECollisionTypes collisionType = static_cast<ECollisionTypes>(soundsForSurface.m_unk_0);

        for (size_t j = 0; j < soundsForSurface.m_unk_4.size(); ++j) {
            const glitch::core::stringc& sound = soundsForSurface.m_unk_4[j].m_unk_0;
            if (!sound.empty())
                m_unk_14[collisionType].push_back(sound.c_str());
        }
    }
}

CFootstepSoundsComponent::~CFootstepSoundsComponent()
{
    SetFootstepVtable(this);

    if (m_componentFootStepSoundsComponent != 0
        && m_componentFootStepSoundsComponent != m_unk_8) {
        delete m_componentFootStepSoundsComponent;
    }

    for (int i = 0; i < kFootstepSoundTypeCount; ++i)
        m_unk_14[i].clear();
}

void CFootstepSoundsComponent::PlayRandomSound(ECollisionTypes collisionType)
{
    const char* sound = GetRandomSoundId(collisionType);
    if (!sound)
        return;

    if (!GetVoxSoundManager()->IsPlaying(sound) && m_unk_F1)
        GetVoxSoundManager()->Play(sound, m_gameObject->m_unk_58, 0, false);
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

void CFootstepSoundsComponent::Init()
{
    for (int i = 0; i < kFootstepSoundTypeCount; ++i)
        m_unk_14[i].clear();

    RegisterSounds();
    ReInit();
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

void CFootstepSoundsComponent::ResetComponent()
{
}

void CFootstepSoundsComponent::OnEvent(int, const void*)
{
}

int CFootstepSoundsComponent::GetType() const
{
    return 0x34;
}
