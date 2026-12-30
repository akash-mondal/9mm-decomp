#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

void PostEffects::EffectParamBloomHD::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_40, 0, m_unk_8);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_42, 0, m_unk_C);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_44, 0, m_unk_10);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_46, 0, m_unk_20);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_48, 0, m_unk_30);
}

PostEffects::EffectParamBloomHD::EffectParamBloomHD()
{
    m_unk_10.X = 0.0f;
    m_unk_10.Y = 0.0f;
    m_unk_10.Z = 0.0f;
    m_unk_10.W = 0.0f;
    m_unk_20.X = 0.0f;
    m_unk_20.Y = 0.0f;
    m_unk_20.Z = 0.0f;
    m_unk_20.W = 0.0f;
    m_unk_30.X = 0.0f;
    m_unk_30.Y = 0.0f;
    m_unk_30.Z = 0.0f;
    m_unk_30.W = 0.0f;
}
