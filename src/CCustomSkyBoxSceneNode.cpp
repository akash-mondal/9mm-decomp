#include "glitch/ps/PSConstants.h"
#include "game/CCustomSkyBoxSceneNode.h"
#include "game/SkyboxNodeEntry.h"
#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/collada/IMesh.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/IMeshSceneNode.h"
#include "glitch/scene/ITimelineController.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/IVideoDriver.h"
#include <algorithm>

glitch::collada::CSceneNodeAnimator *ConstructColladaAnimator(const char *fileName);
glitch::scene::ISceneNode *ConstructColladaScene(const char *fileName);

inline bool SkyboxNodeEntry::operator<(const SkyboxNodeEntry &other) const
{
    return m_unk_0->getRenderingLayer() < other.m_unk_0->getRenderingLayer();
}

typedef boost::intrusive::list_impl<
    boost::intrusive::listopt<
        boost::intrusive::detail::base_hook_traits<
            glitch::scene::ISceneNode,
            boost::intrusive::list_node_traits<void *>,
            (boost::intrusive::link_mode_type)1,
            glitch::scene::ISceneNode,
            1>,
        unsigned long,
        true> >
    SceneNodeList;

glitch::scene::E_SCENE_NODE_TYPE CCustomSkyBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f796b73);
}

CCustomSkyBoxSceneNode::~CCustomSkyBoxSceneNode()
{
    m_unk_13C.clear();
    if (m_sceneNode) {
        m_sceneNode->remove();
        m_sceneNode->drop();
        m_sceneNode = 0;
    }
}

bool CCustomSkyBoxSceneNode::onRegisterSceneNode()
{
    if (m_unk_108 & 1) {
        m_sceneManager->registerNodeForRendering(this, NULL, reinterpret_cast<void *>(1),
            glitch::scene::ESNRP_2, 0, 0x7fffffff);
    }
    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

void CCustomSkyBoxSceneNode::collectSkyboxNodes(glitch::scene::ISceneNode *node)
{
    if (!node)
        return;

    if (node->getType() == 0x6d656164) {
        SkyboxNodeEntry entry;
        entry.m_unk_0 = node;
        m_unk_13C.push_back(entry);
    }

    for (SceneNodeList::iterator child = node->m_children.begin();
         child != node->m_children.end(); ++child)
        collectSkyboxNodes(&*child);
}

bool CCustomSkyBoxSceneNode::clone(glitch::scene::ISceneNode *,
                                   glitch::scene::CSceneManager *)
{
    return 0;
}

void CCustomSkyBoxSceneNode::onAnimate(unsigned int time)
{
    if (m_sceneNode)
        m_sceneNode->onAnimate(time);
}

const glitch::core::aabbox3df &CCustomSkyBoxSceneNode::getBoundingBox() const
{
    return m_sceneNode->getBoundingBox();
}

void CCustomSkyBoxSceneNode::setIgnoreCamZ(bool ignore)
{
    m_ignoreCamZ = ignore;
}

static inline bool HasFlag(int flags, int flag)
{
    return (flags & flag) != 0;
}

void CCustomSkyBoxSceneNode::render(void *)
{
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    glitch::scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;
    if (!camera || !driver)
        return;

    collectSkyboxNodes(m_sceneNode);
    if (m_unk_13C.size() == 0)
        return;
    std::sort(m_unk_13C.begin(), m_unk_13C.end());

    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        glitch::scene::IMeshSceneNode *node = static_cast<glitch::scene::IMeshSceneNode *>(m_unk_13C[i].m_unk_0);
        glitch::collada::IMesh *mesh = static_cast<glitch::collada::IMesh *>(node->getMesh().get());

        glitch::core::matrix4 transform(node->getAbsoluteTransformation(), glitch::core::matrix4::E_CONSTRUCTOR_1);
        transform[12] += camera->getAbsolutePosition().X;
        transform[13] += camera->getAbsolutePosition().Y;
        if (!m_ignoreCamZ)
            transform[14] += camera->getAbsolutePosition().Z;
        driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), transform);

        for (unsigned int j = 0; j < mesh->getMeshBufferCount(); ++j) {
            boost::intrusive_ptr<glitch::scene::CMeshBuffer> buffer = mesh->getMeshBuffer(j);
            if (!HasFlag(mesh->m_unk_14, 1 << (j & 31)))
                mesh->onPrepareBufferForRendering(static_cast<glitch::collada::E_PREPARE_BUFFER_STEP>(1), driver, j);

            boost::intrusive_ptr<glitch::video::CMaterial> material = mesh->getMaterial(j);
            boost::intrusive_ptr<const glitch::video::CMaterialVertexAttributeMap> attributeMap = mesh->getMaterialVertexAttributeMap(j);
            driver->setMaterial(material, attributeMap);

            const bool depthTest = driver->getDepthTestEnable();
            driver->setDepthTestEnable(false);
            driver->drawMeshBuffer(buffer);
            driver->setDepthTestEnable(depthTest);
        }
    }
    m_unk_13C.resize(0);
}

CCustomSkyBoxSceneNode::CCustomSkyBoxSceneNode(const char *fileName, int id)
    : glitch::scene::ISceneNode(id, glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f))
    , m_sceneNode(0)
    , m_ignoreCamZ(false)
{
    setAutomaticCulling(static_cast<glitch::scene::E_CULLING_TYPE>(0));
    m_boundingBox.MaxEdge.set(0.0f, 0.0f, 0.0f);
    m_boundingBox.MinEdge.set(0.0f, 0.0f, 0.0f);

    m_sceneNode = ConstructColladaScene(fileName);
    glitch::collada::CSceneNodeAnimator *animator = ConstructColladaAnimator(fileName);
    if (animator) {
        glitch::scene::ITimelineController *timeline = animator->getTimelineCtrl();
        if (timeline)
            timeline->setLoop(true);
        m_sceneNode->removeAnimators();
        m_sceneNode->addAnimator(animator);
        animator->drop();
    }
    m_unk_13C.resize(0);
}

DEFINED_IN_HEADER(glitch::io::IAttributeExchangingObject::~IAttributeExchangingObject()
{
})
