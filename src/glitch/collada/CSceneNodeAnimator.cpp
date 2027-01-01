// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/collada/CAnimationStreamingManager.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/SAnimationBlockSearchKey.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/SCollada.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace io {

template<typename M0>
typename boost::disable_if<boost::is_integral<M0>, void>::type
IAttributes::addEnum(const char *attributeName, M0 enumValue, bool readOnly)
{
    const char *const *names = collada::getStringsInternal(static_cast<M0 *>(0));
    addEnum(attributeName, static_cast<int>(enumValue), names, readOnly);
}

}}

namespace glitch { namespace collada {

const CAnimationTrackEx *CSceneNodeAnimator::getAnimationTrackEx(int index)
{
    return m_unk_44[index].m_unk_0->m_trackEx;
}

CSceneNodeAnimator::~CSceneNodeAnimator()
{
    removeAnimationTracks();
}

CSceneNodeAnimator::CSceneNodeAnimator(const CColladaDatabase &database, SLibraryAnimationClips &clips)
    : collada::IObject(database), m_blendOutWeight(1.0f), m_unk_34(database.getCollada()->m_isStreamed != 0), m_libraryAnimationClips(&clips)
{
    CTimelineController *timeline = new CTimelineController();
    if (clips.m_unk_0) {
        const SLibraryAnimationClips *lib = m_libraryAnimationClips;
        timeline->m_libraryAnimationClips = lib;
        const bool hasClip = lib != 0 && lib->m_unk_0 != 0;
        if (hasClip)
            timeline->setClip(0);
        else {
            timeline->m_unk_10 = 0;
            timeline->m_unk_14 = 1;
        }
    } else
        timeline->setRange(database.getCollada()->m_animationRange.m_unk_4, database.getCollada()->m_animationRange.m_unk_8, true);
    m_unk_38 = database.getCollada()->m_animationRange.m_unk_4;
    m_unk_3C = database.getCollada()->m_animationRange.m_unk_8;
    m_length = m_unk_3C - m_unk_38;
    setTimelineCtrl(timeline);
    timeline->drop();
}

template<typename T> inline bool hIsSet(T a) { return a ? true : false; }

void CSceneNodeAnimator::computeAnimationValues(unsigned int time)
{
    if (!m_unk_44.size() && !m_unk_50)
        return;
    ISceneNodeAnimator::updateTime(time);
    scene::ITimelineController *timeline = getTimelineCtrl();
    const int position = hIsSet(timeline) ? timeline->m_unk_4 : time % m_length + m_unk_38;
    const bool isInterpolated = m_unk_C != EIM_STEP;
    SAnimationData *data = reinterpret_cast<SAnimationData *>(getAnimationData(position));
    SAnimationCache cache(m_unk_34);
    for (int i = 0, count = m_unk_44.size(); i != count; ++i) {
        SBinding &binding = m_unk_44[i];
        void *target = binding.m_unk_4;
        if (target) {
            const SAnimationAccessor accessor(binding.m_unk_0, data, &cache);
            accessor.getValue(position, target, m_unk_34 ? m_unk_44[0].m_unk_C : binding.m_unk_C, isInterpolated);
        }
    }
}

void CSceneNodeAnimator::removeAnimationTrack(SAnimation *animation)
{
    for (unsigned int i = 0, count = m_unk_44.size(); i != count; ++i) {
        if (m_unk_44[i].m_unk_0 == animation) {
            if (m_unk_44[i].m_unk_8) {
                delete m_unk_44[i].m_unk_8;
                m_unk_44[i].m_unk_8 = 0;
            }
            m_unk_44.erase(m_unk_44.begin() + i);
            return;
        }
    }
}

void CSceneNodeAnimator::updateTime(unsigned int time)
{
    if (m_unk_44.size() || m_unk_50)
        ISceneNodeAnimator::updateTime(time);
}

template<typename T> inline bool hIsSetRef(const T &a) { return a ? true : false; }

void CSceneNodeAnimator::applyAnimationValues(unsigned int time)
{
    if (!m_unk_44.size() && !m_unk_50)
        return;
    ISceneNodeAnimator::updateTime(time);
    scene::ITimelineController *timeline = getTimelineCtrl();
    const int position = hIsSetRef(timeline) ? timeline->m_unk_4 : time % m_length + m_unk_38;
    const bool isInterpolated = m_unk_C != EIM_STEP;
    SAnimationData *data = reinterpret_cast<SAnimationData *>(getAnimationData(position));
    SAnimationCache cache(m_unk_34);
    for (unsigned int i = 0; i < (int)m_unk_44.size(); ++i) {
        void *target = m_unk_44[i].m_unk_4;
        if (target) {
            const SAnimationAccessor accessor(m_unk_44[i].m_unk_0, data, &cache);
            accessor.applyValue(position, target, m_unk_44[i].m_unk_8, m_unk_34 ? m_unk_44[0].m_unk_C : m_unk_44[i].m_unk_C, isInterpolated);
        }
    }
}

int CSceneNodeAnimator::getTargetCount()
{
    return m_unk_44.size();
}

int CSceneNodeAnimator::getTargetsSize()
{
    int size = 0;
    for (int i = 0, count = m_unk_44.size(); i != count; ++i)
        size += getAnimationTrackEx(i)->getValueSize();
    return size;
}

void CSceneNodeAnimator::getAnimationValue(int index, int time, void *value)
{
    SBinding &binding = m_unk_44[index];
    SAnimationCache cache;
    const SAnimationAccessor accessor(binding.m_unk_0, reinterpret_cast<SAnimationData *>(getAnimationData(time)), &cache);
    accessor.getValue(time, value, binding.m_unk_C, m_unk_C != EIM_STEP);
}

void CSceneNodeAnimator::setTarget(int index, void *target, const animation_track::CApplicatorInfo *applicatorInfo)
{
    m_unk_44[index].m_unk_4 = target;
    if (m_unk_44[index].m_unk_8) {
        delete m_unk_44[index].m_unk_8;
        m_unk_44[index].m_unk_8 = 0;
    }
    if (applicatorInfo)
        m_unk_44[index].m_unk_8 = applicatorInfo->clone();
}

const char *CSceneNodeAnimator::getBindURI(int index)
{
    return m_unk_44[index].m_unk_0->m_unk_10->m_unk_4;
}

int CSceneNodeAnimator::getAnimationData(int time)
{
    const int clip = getTimelineCtrl() ? getTimelineCtrl()->getCurrentClipIndex() : 0;
    SAnimationBlockSearchKey key(m_colladaDatabase, clip, time);
    CAnimationStreamingManager::Instance[0]->getAnimationBlock(key, m_unk_54);
    return m_unk_54 ? reinterpret_cast<int>(m_unk_54->m_unk_14.m_unk_0->m_unk_C) : 0;
}

void CSceneNodeAnimator::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    out->addFloat("BlendOutWeight", m_blendOutWeight);
    out->addFloat("Start", m_unk_38 / 1000.0f, true);
    out->addFloat("End", m_unk_3C / 1000.0f, true);
    out->addFloat("Length", m_length / 1000.0f, true);
    out->addEnum("Interpolation Type", m_unk_C, false);
    out->addString("Binded to", m_rootSceneNode->getUID(), true);
    out->addString("Source", m_colladaDatabase.m_resFile ? m_colladaDatabase.m_resFile->m_unk_C.c_str() : 0, true);
}

void CSceneNodeAnimator::addAnimationTrack(SAnimation *animation)
{
    SBinding binding;
    binding.m_unk_8 = 0;
    binding.m_unk_C = 0;
    binding.m_unk_0 = animation;
    binding.m_unk_4 = 0;
    m_unk_44.push_back(binding);
}

const SChannel *CSceneNodeAnimator::getAnimationTrack(int index)
{
    return m_unk_44[index].m_unk_0->m_unk_10;
}

void CSceneNodeAnimator::removeAnimationTracks()
{
    for (int i = 0, count = m_unk_44.size(); i != count; ++i) {
        if (m_unk_44[i].m_unk_8) {
            delete m_unk_44[i].m_unk_8;
            m_unk_44[i].m_unk_8 = 0;
        }
    }
}

scene::ISceneNodeAnimator *CSceneNodeAnimator::createClone()
{
    return 0;
}

void CSceneNodeAnimator::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
}

void CSceneNodeAnimator::animateNode(scene::ISceneNode *node, unsigned int time)
{
    applyAnimationValues(time);
}

int CSceneNodeAnimator::getTargetSize(int index)
{
    return getAnimationTrackEx(index)->getValueSize();
}

}}
