#include "game/CCustomSkyBoxSceneNode.h"
#include "game/SkyboxNodeEntry.h"
#include "glitch/scene/CSceneManager.h"

extern "C" void __cxa_pure_virtual()
{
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

void CCustomSkyBoxSceneNode::setIgnoreCamZ(bool ignore)
{
    m_ignoreCamZ = ignore;
}

const glitch::core::aabbox3df &CCustomSkyBoxSceneNode::getBoundingBox() const
{
    return m_sceneNode->getBoundingBox();
}

void CCustomSkyBoxSceneNode::onAnimate(unsigned int time)
{
    if (m_sceneNode)
        m_sceneNode->onAnimate(time);
}

bool CCustomSkyBoxSceneNode::clone(glitch::scene::ISceneNode *,
                                   glitch::scene::CSceneManager *)
{
    return 0;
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

bool CCustomSkyBoxSceneNode::onRegisterSceneNode()
{
    if (m_unk_108 & 1) {
        glitch::scene::CSceneManager *sceneManager = m_sceneManager;
        boost::intrusive_ptr<glitch::video::CMaterial> material;
        sceneManager->registerNodeForRendering(
            this, material, reinterpret_cast<void *>(1),
            glitch::scene::ESNRP_2, 0, 0x7fffffff);
    }

    return glitch::scene::ISceneNode::onRegisterSceneNode();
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

glitch::scene::E_SCENE_NODE_TYPE CCustomSkyBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f796b73);
}
