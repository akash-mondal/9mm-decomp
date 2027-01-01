// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/SCamera.h"
#include "glitch/collada/SCollada.h"
#include "glitch/core/math.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cmath>

namespace glitch { namespace collada {

CCameraSceneNode::CCameraSceneNode(const CColladaDatabase &database, SCamera &camera)
    : scene::CCameraSceneNode(-1, core::vector3df(0.0f, 0.0f, 0.0f), core::vector3df(0.0f, 0.0f, 100.0f), false), collada::IObject(database), m_targetNode(0), m_camera(&camera)
{
    collada::IObject::m_id = m_camera->m_unk_0;

    switch (static_cast<unsigned int>(database.getCollada()->m_upAxis)) {
    case SCollada::UP_AXIS_X:
        setUpVector(core::vector3df(1.0f, 0.0f, 0.0f));
        break;
    case SCollada::UP_AXIS_Y:
        setUpVector(core::vector3df(0.0f, 1.0f, 0.0f));
        break;
    case SCollada::UP_AXIS_Z:
        setUpVector(core::vector3df(0.0f, 0.0f, 1.0f));
        break;
    }

    if (!m_camera->m_unk_4) {
        setFOV(static_cast<float>(2.0 * atan(tan(static_cast<double>(core::DEGTORAD * m_camera->m_unk_8 * 0.5f)) / m_camera->m_unk_C)));
    } else {
        m_isOrthogonal = true;
        setAspectRatio(m_camera->m_unk_C);
        setMAG(m_camera->m_unk_8 / m_camera->m_unk_C);
    }
    setNearValue(m_camera->m_unk_10);
    setFarValue(m_camera->m_unk_14);
}

CCameraSceneNode::~CCameraSceneNode()
{
    if (m_targetNode)
        m_targetNode->drop();
    m_targetNode = 0;
}

bool CCameraSceneNode::onRegisterSceneNode()
{
    if (m_targetNode) {
        m_target = m_targetNode->getAbsolutePosition();
        updateAbsolutePosition(false);
        const core::vector3df position = getAbsolutePosition();
        const core::quaternion q = m_target - position;
        m_rotation = q;
    } else {
        const core::matrix4 &transformation = getAbsoluteTransformation();
        const core::vector3df forward(0.0f, 0.0f, -100.0f);
        transformation.transformVect(m_target, forward);
    }
    return scene::CCameraSceneNode::onRegisterSceneNode();
}

char *CCameraSceneNode::getUID() const
{
    return const_cast<char *>(m_camera->m_unk_0);
}

scene::E_SCENE_NODE_TYPE CCameraSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x63656164);
}

scene::ISceneNode *CCameraSceneNode::getTargetNode() const
{
    return m_targetNode;
}

}}
