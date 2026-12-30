#include "glitch/ps/PSConstants.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CComponentPlayerBaseComponent.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CGameCamera.h"
#include "game/CBulletTime.h"
#include "game/CMemoryStream.h"
#include "glitch/core/vector2d.h"

namespace {

extern const char *hurt_direction[16];

}

extern char g_00522168[];

static inline void SetPlayerBaseComponentVtable(CPlayerBaseComponent *component)
{
    const void *vtable = g_00522168;
    __builtin_memcpy(component, &vtable, sizeof(vtable));
}

CPlayerBaseComponent::CPlayerBaseComponent(CGameObject *gameObject)
    : IComponent(gameObject),
      m_unk_2C(0),
      m_unk_30(0),
      m_unk_34(false),
      m_unk_60(0),
      m_unk_8C(0),
      m_unk_B8(0)
{
    m_gameObject = gameObject;
    m_unk_10C = -1;
    m_unk_E4.SetVisible(true);
    ResetFootsteps();
    SetPlayerBaseComponentVtable(this);
}

void CPlayerBaseComponent::StartFootsteps(int first, int second, int third)
{
    m_unk_10 = first;
    m_unk_14 = third;
    m_unk_18 = second;
}

void CPlayerBaseComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

CPlayerBaseComponent::~CPlayerBaseComponent()
{
    SetPlayerBaseComponentVtable(this);
}

void CPlayerBaseComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentPlayerBaseComponent = new CComponentPlayerBaseComponent();
        m_componentPlayerBaseComponent->Load(stream);
    } else {
        m_componentPlayerBaseComponent =
            static_cast<CComponentPlayerBaseComponent *>(m_unk_8);
    }

    if (!m_componentPlayerBaseComponent)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x4f,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerBaseComponent.cpp");

    m_unk_38 = "hurtanim1";
    m_unk_60 = 0;
    m_unk_64 = "hurtanim2";
    m_unk_8C = 0;
    m_unk_90 = "hurtanim3";
    m_unk_B8 = 0;
    m_unk_BC = "bloodscreen";
    m_unk_E4 = "hurt_direction";
}

void CPlayerBaseComponent::ReceiveDamage(const CDamage &damage)
{
    m_unk_24 = static_cast<int>(m_componentPlayerBaseComponent->m_unk_8);
    ShowHurtDirection(damage.m_gameObject);

    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    int playTime = CBulletTime::Singleton->GetPlayTime();
    if (playTime - 2000 < m_unk_30) {
        m_unk_30 = playTime;
        StartRandomHurtEffect();
    }
    m_unk_30 = playTime;
}

void CPlayerBaseComponent::ShowHurtDirection(CGameObject *target)
{
    if (!target)
        return;

    CGameCamera *camera = CLevel::GetLevel()->m_gameCamera;
    glitch::core::vector2df direction(
        target->m_unk_58.X - IComponent::m_gameObject->m_unk_58.X,
        target->m_unk_58.Y - IComponent::m_gameObject->m_unk_58.Y);

    float angle = static_cast<float>(-90.0 - direction.getAngle()) - camera->m_unk_64.Z;
    while (angle >= 360.0f)
        angle -= 360.0f;
    while (angle < 0.0f)
        angle += 360.0f;

    angle = -90.0f - angle;
    while (angle >= 360.0f)
        angle -= 360.0f;
    while (angle < 0.0f)
        angle += 360.0f;

    int directionIndex = static_cast<int>((angle + 11.25f) / 22.5f);
    directionIndex = (directionIndex + 16) % 16;

    m_unk_E4.SetVisible(true);
    m_unk_E4.GotoFrame(hurt_direction[directionIndex], true);
}

void CPlayerBaseComponent::ResetComponent()
{
    m_unk_10C = -1;
    m_unk_E4.SetVisible(true);
    ResetFootsteps();
}

void CPlayerBaseComponent::ResetFootsteps()
{
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = 0;
}

void CPlayerBaseComponent::OnEvent(int, const void *)
{
}

void CPlayerBaseComponent::Update(int)
{
}

void CPlayerBaseComponent::Init()
{
    Enable(false);
    m_unk_24 = static_cast<int>(m_componentPlayerBaseComponent->m_unk_8);
}
