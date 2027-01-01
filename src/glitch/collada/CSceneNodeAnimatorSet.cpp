// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSConstants.h"
#include <iostream>
#include "glitch/collada/CSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationBlock.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CAnimationStreamingManager.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/IAnimationSetTemplate.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/SAnimationBlockSearchKey.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/SCollada.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "glitch/collada/detail/IColladaSceneNodeAnimatorChannelType.h"
#include "glitch/scene/ISceneNode.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace collada {
namespace {

const unsigned long CHANNEL_MORPH_WEIGHT = 14;
const unsigned long CHANNEL_MATERIAL_PARAMETER = 86;
const unsigned long CHANNEL_NONE = static_cast<unsigned long>(-1);

const int BINDING_CONSTANT = 1;
const int BINDING_ANIMATED = 2;

FORCE_INLINE bool isCompatible(unsigned long trackType, unsigned long channelType)
{
    return trackType != CHANNEL_NONE && channelType != CHANNEL_NONE
        && detail::IColladaSceneNodeAnimatorChannelType::CompatibilityTable[trackType].test(channelType);
}

}

SAnimationBlockSearchKey::SAnimationBlockSearchKey(const CColladaDatabase &database, int clip, int time)
    : m_colladaDatabase(database), m_animationClip(0)
{
    const SCollada *collada = database.getCollada();
    if (collada->m_animationClips.m_unk_0) {
        m_animationClip = database.getAnimationClip(clip);
    } else {
        m_animationClip = &collada->m_animationRange;
    }
    time = std::max(m_animationClip->m_unk_4, time);
    m_unk_C = time < m_animationClip->m_unk_8 ? time : m_animationClip->m_unk_8;
}

CColladaDatabase &CColladaDatabase::operator=(const CColladaDatabase &other)
{
    CColladaDatabase copy(other);
    std::swap(copy.m_resFile, m_resFile);
    std::swap(copy.m_colladaFactory, m_colladaFactory);
    return *this;
}

CSceneNodeAnimatorSet::~CSceneNodeAnimatorSet()
{
    for (int i = 0, count = m_unk_34.size(); i < count; ++i) {
        if (m_unk_34[i]) {
            delete m_unk_34[i];
            m_unk_34[i] = 0;
        }
    }
}

static inline bool hasAnimationClips(const SLibraryAnimationClips *c)
{
    return c && c->m_unk_0;
}

void CSceneNodeAnimatorSet::setCurrentAnimation(int index)
{
    m_length = m_animationSet->getAnimationLength(index);
    m_unk_4C = m_animationSet->m_animatedTrackCount * index;
    m_currentAnimation = index;
    const SLibraryAnimationClips *clips = m_animationSet->m_unk_24[index].getAnimationClipLibrary();
    if (getTimelineCtrl()) {
        if (read_again(clips->m_unk_0)) {
            CTimelineController *timeline = static_cast<CTimelineController *>(getTimelineCtrl());
            timeline->m_libraryAnimationClips = clips;
            if (hasAnimationClips(clips)) {
                timeline->setClip(0);
            } else {
                timeline->m_unk_10 = 0;
                timeline->m_unk_14 = 1;
            }
        } else {
            static_cast<CTimelineController *>(getTimelineCtrl())->setAnimationClips(0);
            getTimelineCtrl()->setRange(m_animationSet->getAnimationStart(index), m_animationSet->getAnimationEnd(index), true);
        }
        setEventsTrack(m_animationSet->m_unk_24[index].getCollada()->m_eventsTrack);
    }
}


CSceneNodeAnimatorSet::CSceneNodeAnimatorSet(const boost::intrusive_ptr<CAnimationSet> &animationSet)
    : m_animationSet(animationSet), m_unk_4C(0)
{
    init(animationSet);
}

void CSceneNodeAnimatorSet::init(const boost::intrusive_ptr<CAnimationSet> &animationSet)
{
    m_animationSet = animationSet;
    const int count = m_animationSet->m_animatedTrackCount;
    m_unk_28.reserve(count);
    m_unk_28.resize(count, 0);
    for (int i = 0; i < count; ++i) {
        m_unk_28[i] = 0;
    }
    m_unk_34.reserve(count);
    m_unk_34.resize(count, 0);
    m_unk_40.reserve(count);
    m_unk_40.resize(count, 0);
    CTimelineController *timeline = new CTimelineController;
    setTimelineCtrl(timeline);
    setCurrentAnimation(0);
    timeline->drop();
}

void CAnimationSet::compile()
{
    if (m_animationSetTemplate) {
        m_animationSetTemplate->setUnAdded();
    }
    unsigned int i;
    for (i = 0; i < m_unk_24.size(); ++i) {
        const CColladaDatabase &database = m_unk_24[i];
        for (int j = 0; j < database.getCollada()->m_animations.m_count; ++j) {
            const SAnimation *animation = database.getAnimation(j);
            if (m_animationSetTemplate) {
                if (m_animationSetTemplate->isAnimationExist(animation->m_unk_10)) {
                    addAnimation(animation);
                }
            } else {
                addAnimation(animation);
            }
        }
    }
    if (m_animationSetTemplate) {
        m_animationSetTemplate->addChannels(&m_unk_C, &m_unk_18);
    }

    {
        for (unsigned int i = 0; i < m_unk_24.size(); ++i) {
            const CColladaDatabase &database = m_unk_24[i];
            for (unsigned int j = 0; j < m_unk_C.size(); ++j) {
                void *value;
                if (!database.getBlendableAnimation(m_unk_C[j])
                    && !database.getDefaultValue(m_unk_C[j], &value)
                    && !(m_animationSetTemplate && m_animationSetTemplate->getDefaultValue(m_unk_C[j], &value))
                    && m_mismatchBehavior == EMB_0) {
                    m_unk_C.erase(m_unk_C.begin() + j);
                    m_unk_18.erase(m_unk_18.begin() + j);
                    --j;
                }
            }
        }
    }

    m_animatedTrackCount = m_unk_C.size();
    const unsigned int bindingCount = m_unk_24.size() * m_animatedTrackCount;
    m_unk_30.reserve(bindingCount);
    m_unk_30.resize(bindingCount);
    {
        unsigned int i;
        int index = 0;
        for (i = 0; i < m_unk_24.size(); ++i) {
            const CColladaDatabase &database = m_unk_24[i];
            for (unsigned int j = 0; j < m_unk_C.size(); ++j, ++index) {
                SAnimation *animation = database.getBlendableAnimation(m_unk_C[j]);
                const bool hasDefault = database.getDefaultValue(m_unk_C[j], reinterpret_cast<void **>(&m_unk_30[index].m_unk_4));
                if (!animation) {
                    m_unk_30[index].m_unk_0 = BINDING_CONSTANT;
                    if (!hasDefault && m_animationSetTemplate) {
                        m_animationSetTemplate->getDefaultValue(m_unk_C[j], reinterpret_cast<void **>(&m_unk_30[index].m_unk_4));
                    }
                } else {
                    m_unk_30[index].m_unk_0 = BINDING_ANIMATED;
                    m_unk_30[index].m_unk_8 = reinterpret_cast<int>(animation);
                }
            }
        }
    }
    CompileInternal();
}

void CAnimationSet::CompileInternal()
{
    m_unk_40.reserve(m_unk_24.size());
    m_unk_40.resize(m_unk_24.size(), 0);
    m_unk_4C.reserve(m_unk_24.size());
    m_unk_4C.resize(m_unk_24.size(), 0);
    m_unk_58.reserve(m_unk_24.size());
    m_unk_58.resize(m_unk_24.size(), 0);
    for (unsigned int i = 0; i < m_unk_24.size(); ++i) {
        m_unk_40[i] = INT_MAX;
        m_unk_4C[i] = INT_MIN;
        m_unk_40[i] = m_unk_24[i].getCollada()->m_animationRange.m_unk_4;
        m_unk_4C[i] = m_unk_24[i].getCollada()->m_animationRange.m_unk_8;
        m_unk_58[i] = m_unk_4C[i] - m_unk_40[i];
    }
}

int CAnimationSet::addAnimation(const SAnimation *animation)
{
    const SChannel *channel = animation->m_unk_10;
    unsigned int count = m_unk_C.size();
    for (unsigned int i = 0; i != count; ++i) {
        const SChannel *entry = m_unk_C[i];
        if (!isCompatible(entry->m_unk_8, channel->m_unk_8)) {
            continue;
        }
        const SChannel *existing = m_unk_C[i];
        if (strcmp(existing->m_unk_4, channel->m_unk_4)) {
            continue;
        }
        switch (channel->m_unk_8) {
        case CHANNEL_MORPH_WEIGHT:
            if (existing->m_index == channel->m_index) {
                return i;
            }
            break;
        case CHANNEL_MATERIAL_PARAMETER:
            if (!strcmp(existing->m_parameterName, channel->m_parameterName)) {
                return i;
            }
            break;
        default:
            return i;
        }
    }
    const CAnimationTrackEx *track = CColladaDatabase::getAnimationTrackEx(animation);
    if (!track) {
        return -1;
    }
    m_unk_C.push_back(channel);
    m_unk_18.push_back(track);
    return m_unk_C.size() - 1;
}

int CAnimationSet::addAnimationLibrary(const CColladaDatabase &database)
{
    m_unk_24.push_back(database);
    return m_unk_24.size() - 1;
}

void CSceneNodeAnimatorSet::applyAnimationValues(unsigned int time)
{
    if (!m_animationSet->m_animatedTrackCount && !m_eventsManager) {
        return;
    }
    ISceneNodeAnimator::updateTime(time);
    scene::ITimelineController *timeline = getTimelineCtrl();
    const int position = timeline ? timeline->m_unk_4 : time % m_length;
    const bool isInterpolated = m_unk_C != EIM_STEP;
    const bool isStreamed = m_animationSet->m_unk_24[m_currentAnimation].getCollada()->m_isStreamed != 0;
    SAnimationData *data = reinterpret_cast<SAnimationData *>(getAnimationData(position));
    SAnimationCache cache;
    cache.m_unk_D = isStreamed;
    for (int i = 0, count = m_animationSet->m_animatedTrackCount; i != count; ++i) {
        if (!isTrackEnabled(i)) {
            continue;
        }
        void *target = m_unk_28[i];
        if (!target) {
            continue;
        }
        const CAnimationSet::SBinding &binding = m_animationSet->m_unk_30[m_unk_4C + i];
        if (binding.m_unk_4) {
            m_animationSet->m_unk_18[i]->applyValue(reinterpret_cast<void *>(binding.m_unk_4), target, m_unk_34[i]);
        }
        if (binding.m_unk_0 == BINDING_ANIMATED) {
            SAnimationAccessor accessor(reinterpret_cast<SAnimation *>(binding.m_unk_8), data, &cache);
            accessor.applyValue(position, target, m_unk_34[i], m_unk_40[i], isInterpolated);
        }
    }
}

const char *CSceneNodeAnimatorSet::getBindURI(int index)
{
    return m_animationSet.get()->getChannel(index)->m_unk_4;
}

int CAnimationSet::addAnimationLibrary(const char *url)
{
    CResFile *file = CResFileManager::Inst->load(url, false, 0);
    if (!file) {
        printf("ERROR: CAnimationSet::addAnimationLibrary: Unable to add url: %s\n", url);
        return m_unk_24.size() - 1;
    }
    const bool wasEnabled = CResFileManager::Inst->m_unk_28;
    CResFileManager::Inst->m_unk_28 = false;
    int index;
    {
        const CColladaDatabase database(file, &CColladaDatabase::DefaultFactory);
        index = addAnimationLibrary(database);
    }
    CResFileManager::Inst->m_unk_28 = wasEnabled;
    return index;
}

void CSceneNodeAnimatorSet::computeAnimationValues(unsigned int time)
{
    if (!m_animationSet->m_animatedTrackCount && !m_eventsManager) {
        return;
    }
    ISceneNodeAnimator::updateTime(time);
    scene::ITimelineController *timeline = getTimelineCtrl();
    const int position = timeline ? timeline->m_unk_4 : time % m_length;
    const bool isInterpolated = m_unk_C != EIM_STEP;
    const bool isStreamed = m_animationSet->m_unk_24[m_currentAnimation].getCollada()->m_isStreamed != 0;
    SAnimationData *data = reinterpret_cast<SAnimationData *>(getAnimationData(position));
    SAnimationCache cache;
    cache.m_unk_D = isStreamed;
    for (int i = 0, count = m_animationSet->m_animatedTrackCount; i != count; ++i) {
        if (!isTrackEnabled(i)) {
            continue;
        }
        void *target = m_unk_28[i];
        if (!target) {
            continue;
        }
        const CAnimationSet::SBinding &binding = m_animationSet->m_unk_30[m_unk_4C + i];
        if (binding.m_unk_4) {
            memcpy(target, reinterpret_cast<const void *>(binding.m_unk_4), m_animationSet->m_unk_18[i]->getValueSize());
        }
        if (binding.m_unk_0 == BINDING_ANIMATED) {
            SAnimationAccessor accessor(reinterpret_cast<SAnimation *>(binding.m_unk_8), data, &cache);
            accessor.getValue(position, target, isStreamed ? m_unk_40[0] : m_unk_40[i], isInterpolated);
        }
    }
}

void CSceneNodeAnimatorSet::getAnimationValue(int track, int time, void *value)
{
    const bool isInterpolated = m_unk_C != EIM_STEP;
    const bool isStreamed = m_animationSet->m_unk_24[m_currentAnimation].getCollada()->m_isStreamed != 0;
    const CAnimationSet::SBinding &binding = m_animationSet->m_unk_30[m_unk_4C + track];
    if (binding.m_unk_4) {
        memcpy(value, reinterpret_cast<const void *>(binding.m_unk_4), m_animationSet->m_unk_18[track]->getValueSize());
    }
    if (binding.m_unk_0 == BINDING_ANIMATED) {
        SAnimationCache cache;
        SAnimationAccessor accessor(reinterpret_cast<SAnimation *>(binding.m_unk_8), reinterpret_cast<SAnimationData *>(getAnimationData(time)), &cache);
        int key;
        accessor.getValue(time, value, m_unk_40.size() ? (isStreamed ? m_unk_40[0] : m_unk_40[track]) : key, isInterpolated);
    }
}

const CAnimationTrackEx *CAnimationSet::getAnimationTrackEx(int index)
{
    return m_unk_18[index];
}

int CSceneNodeAnimatorSet::getTargetSize(int index)
{
    return m_animationSet->m_unk_18[index]->getValueSize();
}

int CSceneNodeAnimatorSet::getTargetsSize()
{
    int size = 0;
    for (int i = 0, count = m_animationSet->m_animatedTrackCount; i != count; ++i) {
        size += m_animationSet->m_unk_18[i]->getValueSize();
    }
    return size;
}

const SChannel *CAnimationSet::getChannel(unsigned int index)
{
    return m_unk_C[index];
}

void CSceneNodeAnimatorSet::setTarget(int index, void *target, const animation_track::CApplicatorInfo *applicatorInfo)
{
    m_unk_28[index] = target;
    if (m_unk_34[index]) {
        delete m_unk_34[index];
        m_unk_34[index] = 0;
    }
    if (applicatorInfo) {
        m_unk_34[index] = applicatorInfo->clone();
    }
}

const SChannel *CSceneNodeAnimatorSet::getAnimationTrack(int index)
{
    return m_animationSet.get()->getAnimationTrack(index);
}

const CAnimationTrackEx *CSceneNodeAnimatorSet::getAnimationTrackEx(int index)
{
    return m_animationSet.get()->getAnimationTrackEx(index);
}

int CSceneNodeAnimatorSet::getTargetCount()
{
    return m_animationSet->m_animatedTrackCount;
}

int CSceneNodeAnimatorSet::getAnimationData(int time)
{
    const int clip = getTimelineCtrl() ? getTimelineCtrl()->getCurrentClipIndex() : 0;
    SAnimationBlockSearchKey key(m_animationSet->m_unk_24[m_currentAnimation], clip, time);
    CAnimationStreamingManager::Instance[0]->getAnimationBlock(key, m_unk_54);
    return m_unk_54 ? reinterpret_cast<int>(m_unk_54->m_unk_14.m_unk_0->m_unk_C) : 0;
}

CAnimationSet::SBinding *CAnimationSet::getBinding(int index) const
{
    return const_cast<SBinding *>(&m_unk_30[index]);
}

const SChannel *CAnimationSet::getChannel(unsigned int index) const
{
    return m_unk_C[index];
}

void CSceneNodeAnimatorSet::getIdentityValue(int index, void *value)
{
}

void CSceneNodeAnimatorSet::animateNode(scene::ISceneNode *node, unsigned int time)
{
    applyAnimationValues(time);
}

int CSceneNodeAnimatorSet::getCurrentAnimation() const
{
    return m_currentAnimation;
}

void CAnimationSet::remAnimationLibrary(int index)
{
}

void CAnimationSet::remAnimationLibrary(CColladaDatabase &database)
{
}

CColladaDatabase *CAnimationSet::getDatabase(int index)
{
    return &m_unk_24[index];
}

unsigned long CAnimationSet::getAnimatedTrackCount() const
{
    return m_animatedTrackCount;
}

int CAnimationSet::getAnimationCount() const
{
    return m_unk_24.size();
}

const SChannel *CAnimationSet::getAnimationTrack(int index) const
{
    return getChannel(index);
}

bool CAnimationSet::remAnimation(const SAnimation *animation)
{
    return false;
}

DEFINED_IN_HEADER(CAnimationSet::~CAnimationSet()
{
    delete m_animationSetTemplate;
})

}
}
