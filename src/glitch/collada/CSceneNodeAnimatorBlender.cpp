// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/ISceneNodeAnimator.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

template<typename T> inline bool hIsSet(T a) { return a ? true : false; }

namespace glitch { namespace collada {

CSceneNodeAnimatorBlender::~CSceneNodeAnimatorBlender()
{
    for (unsigned int i = 0; i < m_unk_28.size(); ++i)
        m_unk_28[i]->drop();
}

void CSceneNodeAnimatorBlender::compile(std::vector<unsigned char, core::SAllocator<unsigned char> > *values)
{
    int size = 0;
    const int targetsSize = getTargetsSize();
    const int animatorCount = m_unk_28.size();
    const int targetCount = getTargetCount();
    if (!values) {
        values = &m_unk_40;
        values->resize(animatorCount * targetsSize);
    }
    m_unk_34.resize(animatorCount);
    for (int i = 0, count = m_unk_34.size(); i != count; ++i)
        m_unk_34[i] = 0.0f;
    m_unk_4C.resize(targetCount);
    int offset;

    ISceneNodeAnimator *first = m_unk_28[0];
    if (hIsSet(values->size()))
        memset(&(*values)[0], 0, values->size());
    offset = 0;
    for (int i = 0; i < targetCount; ++i, offset += animatorCount * size) {
        size = getTargetSize(i);
        m_unk_4C[i] = &(*values)[offset];
        char *value = static_cast<char *>(m_unk_4C[i]);
        first->setTarget(i, value, 0);
        value += size;
        const SChannel *channel = first->getAnimationTrack(i);
        for (unsigned int k = 1, count = m_unk_28.size(); k < count; ++k) {
            m_unk_28[k]->setCompatibleTarget(*channel, value);
            value += size;
        }
    }
    m_unk_58.resize(targetCount);
    m_unk_64.resize(targetCount);
    m_unk_24 = false;
    if (hIsSet(m_unk_28.size()))
        forceBind();
}

void CSceneNodeAnimatorBlender::computeAnimationValues(unsigned int time)
{
    for (unsigned int i = 0; i < m_unk_28.size(); ++i) {
        if (m_unk_34[i] != 0.0f)
            m_unk_28[i]->computeAnimationValues(time);
    }
    normalizeWeights();
    for (unsigned int i = 0; i < m_unk_58.size(); ++i) {
        if (isTrackEnabled(i) && m_unk_58[i])
            m_unk_28[0]->getAnimationTrackEx(i)->getBlendedValue(m_unk_4C[i], &m_unk_34[0], m_unk_34.size(), m_unk_58[i]);
    }
}

void CSceneNodeAnimatorBlender::applyAnimationValues(unsigned int time)
{
    for (int i = 0, count = m_unk_28.size(); i != count; ++i) {
        if (m_unk_34[i] != 0.0f)
            m_unk_28[i]->computeAnimationValues(time);
    }
    normalizeWeights();
    for (unsigned int i = 0; i < m_unk_58.size(); ++i) {
        if (isTrackEnabled(i) && m_unk_58[i])
            m_unk_28[0]->getAnimationTrackEx(i)->applyBlendedValue(m_unk_4C[i], &m_unk_34[0], m_unk_34.size(), m_unk_58[i], m_unk_64[i]);
    }
}

void CSceneNodeAnimatorBlender::setTarget(int index, void *target, const animation_track::CApplicatorInfo *applicatorInfo)
{
    m_unk_58[index] = target;
    if (m_unk_64[index]) {
        delete m_unk_64[index];
        m_unk_64[index] = 0;
    }
    if (applicatorInfo)
        m_unk_64[index] = applicatorInfo->clone();
}

const SChannel *CSceneNodeAnimatorBlender::getAnimationTrack(int index)
{
    return m_unk_28[0]->getAnimationTrack(index);
}

const CAnimationTrackEx *CSceneNodeAnimatorBlender::getAnimationTrackEx(int index)
{
    return m_unk_28[0]->getAnimationTrackEx(index);
}

const char *CSceneNodeAnimatorBlender::getBindURI(int index)
{
    return m_unk_28[0]->getBindURI(index);
}

int CSceneNodeAnimatorBlender::getTargetCount()
{
    return m_unk_28[0]->getTargetCount();
}

int CSceneNodeAnimatorBlender::getTargetSize(int index)
{
    return m_unk_28[0]->getTargetSize(index);
}

int CSceneNodeAnimatorBlender::getTargetsSize()
{
    return m_unk_28[0]->getTargetsSize();
}

int CSceneNodeAnimatorBlender::getLength() const
{
    return m_unk_28[0]->getLength();
}

void CSceneNodeAnimatorBlender::animateNode(scene::ISceneNode *node, unsigned int time)
{
    applyAnimationValues(time);
}

void CSceneNodeAnimatorBlender::getAnimationValue(int index, int time, void *value)
{
}

}}
