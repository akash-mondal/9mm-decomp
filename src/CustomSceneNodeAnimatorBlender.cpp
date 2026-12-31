#include "game/CustomSceneNodeAnimatorBlender.h"
#include "glitch/collada/CAnimationTrackEx.h"

typedef std::vector<float, glitch::core::SAllocator<float, glitch::memory::EMH_0> > WeightVector;
extern template void WeightVector::resize(WeightVector::size_type, float);
extern template void WeightVector::_M_fill_insert(
    WeightVector::iterator, WeightVector::size_type, const float &);
typedef void (WeightVector::*WeightResize)(WeightVector::size_type, float);
WeightResize g_weightResize = &WeightVector::resize;

DEFINED_IN_HEADER(CustomSceneNodeAnimatorBlender::~CustomSceneNodeAnimatorBlender() {})

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE CustomSceneNodeAnimatorBlender::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(0xc);
}

void CustomSceneNodeAnimatorBlender::applyAnimationValues(unsigned int time)
{
    unsigned int count = static_cast<unsigned int>(
        (reinterpret_cast<int>(m_unk_28.end().base()) -
         reinterpret_cast<int>(m_unk_28.begin().base())) >> 2);
    for (unsigned int i = 0; i < count; ++i)
    {
        if (m_unk_34[i] != 0.0f)
            m_unk_28[i]->computeAnimationValues(time);
    }

    if (!m_additiveAnimator)
        normalizeWeights();

    int targetCount = CustomSceneNodeAnimatorFilter::m_unk_4
        ? CustomSceneNodeAnimatorFilter::m_unk_C
        : getTargetCount();

    for (int i = 0; i < targetCount; ++i)
    {
        int targetIndex = CustomSceneNodeAnimatorFilter::m_unk_4
            ? m_unk_8[i]
            : i;
        if (!m_unk_58[targetIndex])
            continue;

        const glitch::collada::CAnimationTrackEx *track =
            m_unk_28[0]->getAnimationTrackEx(targetIndex);
        if (m_additiveAnimator)
        {
            track->applyAddedValue(m_unk_4C[targetIndex],
                &m_unk_34[0], m_unk_34.size(), m_unk_58[targetIndex],
                m_unk_64[targetIndex]);
        }
        else
        {
            track->applyBlendedValue(m_unk_4C[targetIndex],
                &m_unk_34[0], m_unk_34.size(), m_unk_58[targetIndex],
                m_unk_64[targetIndex]);
        }
    }
}

void CustomSceneNodeAnimatorBlender::computeAnimationValues(unsigned int time)
{
    unsigned int count = static_cast<unsigned int>(
        (reinterpret_cast<int>(m_unk_28.end().base()) -
         reinterpret_cast<int>(m_unk_28.begin().base())) >> 2);
    for (unsigned int i = 0; i < count; ++i)
    {
        if (m_unk_34[i] != 0.0f)
            m_unk_28[i]->computeAnimationValues(time);
    }

    if (!m_additiveAnimator)
        normalizeWeights();

    int targetCount = CustomSceneNodeAnimatorFilter::m_unk_4
        ? CustomSceneNodeAnimatorFilter::m_unk_C
        : getTargetCount();

    for (int i = 0; i < targetCount; ++i)
    {
        int targetIndex = CustomSceneNodeAnimatorFilter::m_unk_4
            ? m_unk_8[i]
            : i;
        if (!m_unk_58[targetIndex])
            continue;

        const glitch::collada::CAnimationTrackEx *track =
            m_unk_28[0]->getAnimationTrackEx(targetIndex);
        if (m_additiveAnimator)
        {
            track->getAddedValue(m_unk_4C[targetIndex],
                &m_unk_34[0], m_unk_34.size(), m_unk_58[targetIndex]);
        }
        else
        {
            track->getBlendedValue(m_unk_4C[targetIndex],
                &m_unk_34[0], m_unk_34.size(), m_unk_58[targetIndex]);
        }
    }
}

void CustomSceneNodeAnimatorBlender::fakeCompile()
{
    unsigned int size = static_cast<unsigned int>(
        (reinterpret_cast<int>(m_unk_28.end().base()) -
         reinterpret_cast<int>(m_unk_28.begin().base())) >> 2);
    (m_unk_34.*g_weightResize)(size, 0.0f);
    int count = static_cast<int>(
        (reinterpret_cast<int>(m_unk_34.end().base()) -
         reinterpret_cast<int>(m_unk_34.begin().base())) >> 2);
    for (int i = 0; i != count; ++i)
        m_unk_34[i] = 0.0f;
}

CustomSceneNodeAnimatorBlender::CustomSceneNodeAnimatorBlender()
{
    CustomSceneNodeAnimatorFilter::m_unk_4 = false;
    CustomSceneNodeAnimatorFilter::m_unk_8 = 0;
    CustomSceneNodeAnimatorFilter::m_unk_C = 0;
    m_additiveAnimator = false;
}

void CustomSceneNodeAnimatorBlender::setAdditiveAnimator(bool additive)
{
    m_additiveAnimator = additive;
}

void glitch::collada::CSceneNodeAnimatorBlender::normalizeWeights()
{
    unsigned int count = m_unk_34.size();
    float sum = 0.0f;
    for (unsigned int i = 0; i != count; ++i)
        sum += m_unk_34[i];
    if (sum != 0.0f)
    {
        for (unsigned int i = 0; i < count; ++i)
            m_unk_34[i] /= sum;
    }
    else if (count != 0)
    {
        m_unk_34[0] = 1.0f;
    }
}
