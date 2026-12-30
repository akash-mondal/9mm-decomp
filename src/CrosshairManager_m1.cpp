#include "game/CrosshairManager.h"

CrosshairManager::CrosshairManager()
    : m_unk_0(), m_unk_C(ECROSSHAIR_TYPE_0), m_unk_10(true), m_unk_14(),
      m_unk_3C(), m_unk_64(), m_unk_8C()
{
    {
        HitIndicator indicator("pointer_multi1", false);
        indicator.m_flashCharacter = "pointer_multi1";
        m_unk_0.push_back(indicator);
    }
}
