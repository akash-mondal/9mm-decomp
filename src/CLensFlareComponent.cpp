#include "game/CLensFlareComponent.h"
#include "game/CComponentLensFlare.h"
#include "game/CContainerFlare.h"
#include "game/CMemoryStream.h"

extern char g_00521da8[];

void CLensFlareComponent::Update(int)
{
}

void CLensFlareComponent::OnEvent(int, const void *)
{
}

CLensFlareComponent::~CLensFlareComponent()
{
    *reinterpret_cast<void **>(this) = g_00521da8;
    if (m_componentLensFlare != NULL && m_componentLensFlare != m_unk_8)
        delete m_componentLensFlare;
}

CLensFlareComponent::CLensFlareComponent(CGameObject *gameObject)
{
}

void CLensFlareComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        m_componentLensFlare = new CComponentLensFlare;
        m_componentLensFlare->Load(stream);
    } else {
        m_componentLensFlare = static_cast<CComponentLensFlare *>(m_unk_8);
    }
}

int CLensFlareComponent::GetType() const
{
    return 40;
}
