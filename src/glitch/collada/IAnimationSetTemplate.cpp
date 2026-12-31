#include "glitch/ps/PSConstants.h"
#include "glitch/ps/PSHalf.h"
#include "glitch/collada/animation_track/TrackTemplates.h"
#include "glitch/collada/IAnimationSetTemplate.h"
#include "glitch/collada/SChannel.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace collada {
using namespace animation_track;
}
}

namespace glitch {
namespace collada {
IAnimationSetTemplate::~IAnimationSetTemplate()
{
}
}
}

namespace glitch {
namespace collada {
void IAnimationSetTemplate::setUnAdded()
{
    for (unsigned int i = 0; i < m_channels.size(); ++i) {
        m_channels[i]->m_isAdded = false;
        m_channels[i]->m_channel = 0;
    }
}
}
}

namespace glitch {
namespace collada {
void IAnimationSetTemplate::addChannels(std::vector<const SChannel *, core::SAllocator<const SChannel *> > *, std::vector<const CAnimationTrackEx *, core::SAllocator<const CAnimationTrackEx *> > *)
{
    for (unsigned int i = 0; i < m_channels.size(); ++i) {
        if (m_channels[i]->m_isAdded)
            continue;

        SChannel *channel = new SChannel;
        channel->m_unk_8 = m_channels[i]->m_type;
        channel->m_unk_4 = m_channels[i]->m_sceneNode->getUID();
        m_channels[i]->m_channel = channel;
        switch (channel->m_unk_8) {
        case 5:
            CVirtualEx<CApplyValueEx<core::quaternion, CSceneNodeQuaternionMixin<float> > >::getInstance();
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            CVirtualEx<CApplyValueEx<core::quaternion, CSceneNodeQuaternionAngleMixin<float> > >::getInstance();
            break;
        case 1:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodePositionMixin<float> > >::getInstance();
            break;
        case 2:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodePositionComponentMixin<CSceneNodePositionXEx<float>, 0, float> > >::getInstance();
            break;
        case 3:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodePositionComponentMixin<CSceneNodePositionYEx<float>, 1, float> > >::getInstance();
            break;
        case 4:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodePositionComponentMixin<CSceneNodePositionZEx<float>, 2, float> > >::getInstance();
            break;
        case 10:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodeScaleMixin<float> > >::getInstance();
            break;
        case 11:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodeScaleComponentMixin<CSceneNodeScaleXEx<float>, 0, float> > >::getInstance();
            break;
        case 12:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodeScaleComponentMixin<CSceneNodeScaleYEx<float>, 1, float> > >::getInstance();
            break;
        case 13:
            CVirtualEx<CApplyValueEx<core::vector3df, CSceneNodeScaleComponentMixin<CSceneNodeScaleZEx<float>, 2, float> > >::getInstance();
            break;
        }
        m_channels[i]->m_isAdded = true;
    }
}
}
}
