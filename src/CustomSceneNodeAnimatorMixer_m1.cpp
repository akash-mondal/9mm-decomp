#include "game/CustomSceneNodeAnimatorMixer.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "functions.h"
#include "globals.h"

DEFINED_IN_HEADER(CustomSceneNodeAnimatorMixer::~CustomSceneNodeAnimatorMixer() {})

void CustomSceneNodeAnimatorMixer::compile(
    std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > *stream)
{
    glitch::collada::CSceneNodeAnimatorBlender::compile(stream);

    unsigned int targetCount = getTargetCount();
    unsigned int weightCount = m_unk_28.size();

    m_unk_88.clear();
    m_unk_88.resize(targetCount);
    m_unk_94.resize(targetCount);

    for (int target = 0; target != targetCount; ++target) {
        m_unk_88[target].resize(weightCount, 0.0f);
        m_unk_94[target].resize(weightCount, 0.0f);
        for (unsigned int weight = 0; weight != weightCount; ++weight)
            m_unk_88[target][weight] = weight == 0 ? 1.0f : 0.0f;
    }
}

void CustomSceneNodeAnimatorMixer::computeAnimationValues(unsigned int time)
{
    if (!m_unk_4) {
        glitch::collada::CSceneNodeAnimatorBlender::computeAnimationValues(time);
        return;
    }

    for (unsigned int i = 0; i < m_unk_28.size(); ++i) {
        if (m_unk_34[i] != 0.0f)
            m_unk_28[i]->computeAnimationValues(time);
    }

    for (int i = 0; i < CustomSceneNodeAnimatorFilter::m_unk_C; ++i) {
        int trackIndex = m_unk_8[i];
        if (!m_unk_58[trackIndex])
            continue;

        float remaining = 1.0f;
        for (int weight = static_cast<int>(m_unk_28.size()) - 1;
             weight >= 0; --weight) {
            m_unk_94[trackIndex][weight] = m_unk_88[trackIndex][weight] *
                                           m_unk_34[weight] * remaining;
            remaining -= m_unk_94[trackIndex][weight];
        }
        if (remaining > 0.0f)
            m_unk_94[trackIndex][0] += remaining;

        const glitch::collada::CAnimationTrackEx *track =
            m_unk_28[0]->getAnimationTrackEx(trackIndex);
        track->getBlendedValue(m_unk_4C[trackIndex],
                               &m_unk_94[trackIndex][0],
                               static_cast<int>(m_unk_94[trackIndex].size()),
                               m_unk_58[trackIndex]);
    }
}

void CustomSceneNodeAnimatorMixer::applyAnimationValues(unsigned int time)
{
    for (unsigned int i = 0; i < m_unk_28.size(); ++i) {
        if (m_unk_34[i] != 0.0f)
            m_unk_28[i]->computeAnimationValues(time);
    }

    for (unsigned int i = 0; i < m_unk_58.size(); ++i) {
        if (!isTrackEnabled(i))
            continue;
        if (!m_unk_58[i])
            continue;

        float remaining = 1.0f;
        for (int weight = static_cast<int>(m_unk_28.size()) - 1;
             weight >= 0; --weight) {
            m_unk_94[i][weight] = m_unk_88[i][weight] *
                                  m_unk_34[weight] * remaining;
            remaining -= m_unk_94[i][weight];
        }
        if (remaining > 0.0f)
            m_unk_94[i][0] += remaining;

        const glitch::collada::CAnimationTrackEx *track =
            m_unk_28[0]->getAnimationTrackEx(i);
        track->applyBlendedValue(m_unk_4C[i],
                                 &m_unk_94[i][0],
                                 static_cast<int>(m_unk_94[i].size()),
                                 m_unk_58[i],
                                 m_unk_64[i]);
    }
}
