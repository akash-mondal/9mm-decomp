#include "glitch/ps/PSConstants.h"

#include "glitch/collada/CSceneNodeAnimatorAdditive.h"

#include "glitch/collada/CAnimationTrackEx.h"

#include "functions.h"

#include "globals.h"



namespace glitch {
namespace collada {
void CSceneNodeAnimatorAdditive::computeAnimationValues(unsigned int time)
{
    for (unsigned int i = 0; i < m_unk_28.size(); ++i) {
        if (m_unk_34[i] != 0.0f) {
            m_unk_28[i]->computeAnimationValues(time);
        }
    }
    for (unsigned int i = 0; i < m_unk_58.size(); ++i) {
        if (m_unk_58[i]) {
            m_unk_28[0]->getAnimationTrackEx(i)->getAddedValue(m_unk_4C[i], &m_unk_34[0], m_unk_34.size(), m_unk_58[i]);
        }
    }
}
}
}

// place unknown

namespace glitch {
namespace collada {
void CSceneNodeAnimatorAdditive::applyAnimationValues(unsigned int time)
{
    for (int i = 0, count = m_unk_28.size(); i != count; ++i) {
        if (m_unk_34[i] != 0.0f) {
            m_unk_28[i]->computeAnimationValues(time);
        }
    }
    for (unsigned int i = 0; i < m_unk_58.size(); ++i) {
        if (m_unk_58[i]) {
            m_unk_28[0]->getAnimationTrackEx(i)->applyAddedValue(m_unk_4C[i], &m_unk_34[0], m_unk_34.size(), m_unk_58[i], m_unk_64[i]);
        }
    }
}
}
}
