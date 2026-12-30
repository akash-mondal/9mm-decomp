#include "game/CComponentDecal.h"
#include "game/CMemoryStream.h"
#include "game/CDecalComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "glitch/core/vector3d.h"

float getRand(float, float);
int getRand(int, int);

void CComponentDecal::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
}

CComponentDecal::~CComponentDecal()
{
}

void CDecalComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CDecalComponent::GetType() const
{
    return 0x1f;
}

__attribute__((flatten)) CDecalComponent::CDecalComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    m_unk_14 = 0.0f;
    m_unk_18 = 0.0f;
}

void CDecalComponent::Update(int dt)
{
    CGameObject *gameObject = m_gameObject;
    if (gameObject->m_scale.X < m_unk_14) {
        glitch::core::vector3df scaleVector;
        scaleVector.X = static_cast<float>(dt) * (m_unk_18 / 1000.0f)
                      + gameObject->m_scale.X;
        scaleVector.Y = scaleVector.X;
        scaleVector.Z = scaleVector.X;
        gameObject->SetScale(scaleVector);
    }
}

void CDecalComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        m_componentDecal = new CComponentDecal();
        m_componentDecal->Load(stream);
    } else {
        m_componentDecal = static_cast<CComponentDecal *>(m_unk_8);
    }

    CComponentDecal *localTemplate = m_componentDecal;
    if (localTemplate == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2d,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/DecalComponent.cpp");
    }

    m_unk_14 = getRand(m_componentDecal->m_unk_8, m_componentDecal->m_unk_C);
    int duration = getRand(m_componentDecal->m_unk_10, m_componentDecal->m_unk_14);
    m_unk_18 = (m_componentDecal->m_unk_4 - m_unk_14)
             / (static_cast<float>(duration) / 1000.0f);
    if (m_unk_18 < 0.0f)
        m_unk_18 = -m_unk_18;
}

CDecalComponent::~CDecalComponent()
{
    if (m_componentDecal != NULL && m_componentDecal != m_unk_8) {
        delete m_componentDecal;
        m_componentDecal = NULL;
    }
}

void CDecalComponent::SetScaleTarget(float scale)
{
    float scaleStart = getRand(m_componentDecal->m_unk_8, m_componentDecal->m_unk_C);
    m_unk_14 = scaleStart * scale;
}

void CDecalComponent::Activate()
{
    m_gameObject->Enable(true);

    float scale = m_componentDecal->m_unk_4;
    glitch::core::vector3df scaleVector(scale, scale, scale);
    m_gameObject->SetScale(scaleVector);

    if (m_gameObject->m_animationComponent != NULL) {
        if (m_gameObject->m_animationComponent->m_unk_14 != 0)
            m_gameObject->m_animationComponent->m_unk_34 = false;
        if (m_gameObject->m_animationComponent->m_unk_14 != 0)
            m_gameObject->m_animationComponent->m_unk_3C = 0;
    }
}

void CDecalComponent::Init()
{
    m_gameObject->Enable(false);
    m_gameObject->SetVisible(false);
}

void CDecalComponent::ResetComponent()
{
    Init();
}

void CDecalComponent::ReInit()
{
    Init();
}
