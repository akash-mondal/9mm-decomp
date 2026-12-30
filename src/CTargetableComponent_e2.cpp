#include "game/CTargetableComponent.h"
#include "game/CEffectComponent.h"
#include "game/CGameSettings.h"
#include "game/CComponentTargetable.h"
#include "game/CFpsParticleSizeAffector.h"

void CTargetableComponent::ModifyEffectForLargerBlood(CEffectComponent *effect, int type)
{
    if (type == 3) {
        if (!m_unk_4C) {
            effect->AddAffector(m_unk_44);
            m_unk_4C = true;
        }
    } else {
        if (m_unk_4C) {
            effect->RemoveAffector(m_unk_44);
            m_unk_4C = false;
        }

        if (!(0 != CGameSettings::Singleton))
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");

        if (CGameSettings::Singleton->m_unk_C && !m_unk_4D) {
            effect->AddAffector(m_unk_48);
            m_unk_4D = true;
            return;
        }
    }

    if (!(0 != CGameSettings::Singleton))
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");

    if (!CGameSettings::Singleton->m_unk_C && m_unk_4D) {
        effect->RemoveAffector(m_unk_48);
        m_unk_4D = false;
    }
}

void CTargetableComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentTargetable = new CComponentTargetable();
        m_componentTargetable->Load(stream);
    } else {
        m_componentTargetable = static_cast<CComponentTargetable *>(IComponent::m_unk_8);
    }

    if (!m_componentTargetable) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x7c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/TargetableComponent.cpp");
    }

    m_unk_44 = new CFpsParticleSizeAffector(300.0f, 300.0f, 0, 0.0f, 1.0f);
    m_unk_48 = new CFpsParticleSizeAffector(200.0f, 200.0f, 0, 0.0f, 1.0f);
}
