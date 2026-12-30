#include "glitch/ps/PSConstants.h"
#include "game/CLensFlareComponent.h"
#include "game/CComponentLensFlare.h"
#include "game/CContainerFlare.h"
#include "game/CMemoryStream.h"

void CLensFlareComponent::Update(int)
{
}

void CLensFlareComponent::OnEvent(int, const void *)
{
}

CLensFlareComponent::~CLensFlareComponent()
{
    if (m_componentLensFlare != NULL && m_componentLensFlare != m_unk_8)
        delete m_componentLensFlare;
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

CLensFlareComponent::CLensFlareComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}
