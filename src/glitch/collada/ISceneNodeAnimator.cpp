#include "glitch/collada/ISceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CLightSceneNode.h"
#include "glitch/collada/CMorphingMesh.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/IParticleSystemSceneNode.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/animation_track/CMaterialApplicatorInfo.h"
#include "glitch/collada/detail/IColladaSceneNodeAnimatorChannelType.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ITimelineController.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"

namespace glitch {
namespace collada {

const char *const *getStringsInternal(ISceneNodeAnimator::E_INTERPOLATION_MODE *)
{
    static const char *const strings[] = { "default", "step", "linear", 0 };
    return strings;
}

namespace {

const unsigned long CHANNEL_MORPH_WEIGHT = 14;
const unsigned long CHANNEL_NONE = static_cast<unsigned long>(-1);

FORCE_INLINE bool isCompatible(unsigned long trackType, unsigned long channelType)
{
    return trackType != CHANNEL_NONE && channelType != CHANNEL_NONE
        && detail::IColladaSceneNodeAnimatorChannelType::CompatibilityTable[trackType].test(channelType);
}

}

void ISceneNodeAnimator::serializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options) const
{
}

void ISceneNodeAnimator::deserializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options)
{
}

scene::ISceneNodeAnimator *ISceneNodeAnimator::createClone()
{
    return 0;
}

int ISceneNodeAnimator::getLength() const
{
    return m_length;
}

void ISceneNodeAnimator::forceUnbindAll()
{
    int count = getTargetCount();
    for (int i = 0; i < count; ++i) {
        setTarget(i, 0, 0);
    }
    m_rootSceneNode = 0;
}

void ISceneNodeAnimator::setTarget(const char *uri, void *target)
{
    int count = getTargetCount();
    for (int i = 0; i < count; ++i) {
        if (!strcmp(getBindURI(i), uri)) {
            setTarget(i, target, 0);
            break;
        }
    }
}

void ISceneNodeAnimator::forceUnbind(const char *uri)
{
    int count = getTargetCount();
    for (int i = 0; i < count; ++i) {
        if (!strcmp(getAnimationTrack(i)->m_unk_4, uri)) {
            setTarget(i, 0, 0);
        }
    }
}

void ISceneNodeAnimator::onUnbind(scene::ISceneNode *sceneNode)
{
    forceUnbind(sceneNode->getUID());
}

bool ISceneNodeAnimator::hasCompatibleTarget(const SChannel &channel)
{
    const char *uri = channel.m_unk_4;
    if (channel.m_unk_8 == CHANNEL_MORPH_WEIGHT) {
        int weightIndex = channel.m_unk_C;
        int count = getTargetCount();
        for (int i = 0; i < count; ++i) {
            if (!strcmp(getBindURI(i), uri)) {
                if (getAnimationTrack(i)->m_unk_C == weightIndex)
                    return true;
            }
        }
    } else {
        int count = getTargetCount();
        for (int i = 0; i < count; ++i) {
            if (!strcmp(getBindURI(i), uri)) {
                const SChannel *track = getAnimationTrack(i);
                if (isCompatible(track->m_unk_8, channel.m_unk_8))
                    return true;
            }
        }
    }
    return false;
}

ISceneNodeAnimator::ISceneNodeAnimator()
    : m_unk_C(EIM_DEFAULT)
    , m_rootSceneNode(0)
    , m_length(0)
    , m_eventsManager(0)
    , m_unk_1C(&FxEchoNotHandledEvents)
    , m_playerAnimationComponent(0)
{
}

void ISceneNodeAnimator::updateTime(unsigned int time)
{
    scene::ITimelineController *controller = getTimelineCtrl();
    if (controller) {
        int lastTime = controller->m_unk_4;
        controller->update(time);
        int currentTime = controller->m_unk_4;
        if (m_eventsManager) {
            m_eventsManager->onUpdate(lastTime, currentTime, controller->m_unk_10, controller->m_unk_14);
        }
    }
}

bool ISceneNodeAnimator::setCompatibleTarget(const SChannel &channel, void *target)
{
    const char *uri = channel.m_unk_4;
    if (channel.m_unk_8 == CHANNEL_MORPH_WEIGHT) {
        int weightIndex = channel.m_unk_C;
        int count = getTargetCount();
        for (int i = 0; i < count; ++i) {
            if (!strcmp(getBindURI(i), uri)) {
                if (getAnimationTrack(i)->m_unk_C == weightIndex) {
                    setTarget(i, target, 0);
                    return true;
                }
            }
        }
    } else {
        int count = getTargetCount();
        for (int i = 0; i < count; ++i) {
            if (!strcmp(getBindURI(i), uri)) {
                const SChannel *track = getAnimationTrack(i);
                if (isCompatible(track->m_unk_8, channel.m_unk_8)) {
                    setTarget(i, target, 0);
                    return true;
                }
            }
        }
    }
    return false;
}

ISceneNodeAnimator::~ISceneNodeAnimator()
{
    if (m_eventsManager) {
        m_eventsManager->drop();
    }
}

#define BIND_PARTICLE_PARAMETER(NAME) \
    { \
        IParticleSystemSceneNode *particles = root->getParticleSystem(uri); \
        if (!particles) \
            setTarget(i, 0, 0); \
        else \
            setTarget(i, particles->getParticleSystemParameter(NAME), 0); \
    }

#define BIND_PARTICLE_PARAMETER_UNLESS(NAME, FLAG) \
    { \
        IParticleSystemSceneNode *particles = root->getParticleSystem(uri); \
        if (!particles) \
            setTarget(i, 0, 0); \
        else if (!particles->FLAG) \
            setTarget(i, particles->getParticleSystemParameter(NAME), 0); \
    }

void ISceneNodeAnimator::forceBind()
{
    CRootSceneNode *root = m_rootSceneNode;
    if (!root) {
        return;
    }
    int count = getTargetCount();
    for (int i = 0; i < count; ++i) {
        const char *uri = getBindURI(i);
        switch (getAnimationTrack(i)->m_unk_8) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 20: {
            scene::ISceneNode *node = root->getSceneNodeFromUID(uri);
            setTarget(i, node, 0);
            break;
        }
        case CHANNEL_MORPH_WEIGHT: {
            CMorphingMesh *mesh = root->getMorphingMesh(uri);
            if (!mesh) {
                setTarget(i, 0, 0);
            } else {
                const int target = getAnimationTrack(i)->m_unk_C;
                setTarget(i, &mesh->m_unk_24[target + 1].m_unk_4, 0);
            }
            break;
        }
        case 15:
            setTarget(i, root, 0);
            break;
        case 16: {
            CLightSceneNode *light = root->getLight(uri);
            if (!light) {
                setTarget(i, 0, 0);
            } else {
                setTarget(i, light->m_unk_11C.get(), 0);
            }
            break;
        }
        case 86:
        case 87:
        case 88:
        case 89:
        case 90:
        case 91: {
            boost::intrusive_ptr<video::CMaterial> material = root->getMaterial(uri, 0);
            if (!material) {
                setTarget(i, 0, 0);
            } else {
                const SChannel *channel = getAnimationTrack(i);
                animation_track::CMaterialApplicatorInfo info;
                info.m_unk_4 = channel->m_parameterName;
                info.m_unk_8 = material->m_unk_4->getParameterID(channel->m_parameterName, 0);
                setTarget(i, material.get(), &info);
            }
            break;
        }
        case 26: {
            boost::intrusive_ptr<video::CMaterial> material = root->getMaterial(uri, 0);
            if (!material) {
                setTarget(i, 0, 0);
            } else {
                setTarget(i, material.get(), 0);
            }
            break;
        }
        case 28:
            BIND_PARTICLE_PARAMETER("BirthRate");
            break;
        case 29:
            BIND_PARTICLE_PARAMETER("TargetSize");
            break;
        case 30:
            BIND_PARTICLE_PARAMETER("SizeVariation");
            break;
        case 31:
            BIND_PARTICLE_PARAMETER("Speed");
            break;
        case 32:
            BIND_PARTICLE_PARAMETER("SpeedVariation");
            break;
        case 34:
            BIND_PARTICLE_PARAMETER("DirectionVariation");
            break;
        case 35:
            BIND_PARTICLE_PARAMETER("SpinTime");
            break;
        case 36:
            BIND_PARTICLE_PARAMETER("SpinVariation");
            break;
        case 37:
            BIND_PARTICLE_PARAMETER("SpinPhase");
            break;
        case 38:
            BIND_PARTICLE_PARAMETER("SpinPhaseVariation");
            break;
        case 40:
            BIND_PARTICLE_PARAMETER("SpinAxisVariation");
            break;
        case 33:
            BIND_PARTICLE_PARAMETER("Direction");
            break;
        case 39:
            BIND_PARTICLE_PARAMETER("SpinAxis");
            break;
        case 41:
            BIND_PARTICLE_PARAMETER("AnimOffset");
            break;
        case 42:
            BIND_PARTICLE_PARAMETER("AnimOffsetVariation");
            break;
        case 43:
            BIND_PARTICLE_PARAMETER("AnimLength");
            break;
        case 44:
            BIND_PARTICLE_PARAMETER("AnimLengthVariation");
            break;
        case 45:
            BIND_PARTICLE_PARAMETER("AnimScaleMultiplier");
            break;
        case 46:
            BIND_PARTICLE_PARAMETER("AnimScaleMultiplierVariation");
            break;
        case 47:
            BIND_PARTICLE_PARAMETER("BirthRate");
            break;
        case 48:
            BIND_PARTICLE_PARAMETER("BirthRateVariation");
            break;
        case 49:
            BIND_PARTICLE_PARAMETER("Life");
            break;
        case 50:
            BIND_PARTICLE_PARAMETER("LifeVariation");
            break;
        case 51:
            BIND_PARTICLE_PARAMETER("TargetSize");
            break;
        case 52:
            BIND_PARTICLE_PARAMETER("SizeVariation");
            break;
        case 54:
            BIND_PARTICLE_PARAMETER("Speed");
            break;
        case 55:
            BIND_PARTICLE_PARAMETER("SpeedVariation");
            break;
        case 57:
            BIND_PARTICLE_PARAMETER("Direction");
            break;
        case 58:
            BIND_PARTICLE_PARAMETER("DirectionVariation");
            break;
        case 59:
            BIND_PARTICLE_PARAMETER("RadiusLength");
            break;
        case 60:
            BIND_PARTICLE_PARAMETER("Width");
            break;
        case 61:
            BIND_PARTICLE_PARAMETER("Height");
            break;
        case 62:
            BIND_PARTICLE_PARAMETER("SpinPhase");
            break;
        case 63:
            BIND_PARTICLE_PARAMETER("SpinPhaseVariation");
            break;
        case 64:
            BIND_PARTICLE_PARAMETER("SpinTime");
            break;
        case 65:
            BIND_PARTICLE_PARAMETER("SpinVariation");
            break;
        case 67:
            BIND_PARTICLE_PARAMETER("SpinPivotPoint");
            break;
        case 68:
            BIND_PARTICLE_PARAMETER("MotionRandom");
            break;
        case 69:
            BIND_PARTICLE_PARAMETER("MotionRandomVariation");
            break;
        case 53:
            BIND_PARTICLE_PARAMETER_UNLESS("SizeScale", m_unk_124);
            break;
        case 56:
            BIND_PARTICLE_PARAMETER_UNLESS("SpeedScale", m_unk_125);
            break;
        case 66:
            BIND_PARTICLE_PARAMETER_UNLESS("SpinScale", m_unk_126);
            break;
        case 70:
            BIND_PARTICLE_PARAMETER_UNLESS("MotionRandomScale", m_unk_127);
            break;
        default:
            setTarget(i, 0, 0);
            break;
        }
    }
}

void ISceneNodeAnimator::onBind(scene::ISceneNode *sceneNode)
{
    if (m_rootSceneNode != static_cast<CRootSceneNode *>(sceneNode)) {
        m_rootSceneNode = static_cast<CRootSceneNode *>(sceneNode);
        if (getTargetCount()) {
            forceBind();
        }
    }
}

}
}
