// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CMeshSceneNode.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace collada {

namespace {
enum { PASS_SOLID = 4, PASS_SHADOW_CASTER = 7, PASS_TRANSPARENT = 8 };
enum { STEP_REGISTER, STEP_RENDER };
enum { PREPARED_NOTHING_TO_DRAW = 5, PREPARED_DRAW = 4, PREPARED_BATCH = 0x10, RELEASE_AFTER_DRAWING = 4 };
enum { FLAG_VISIBLE = 1, FLAG_CASTS_SHADOW = 0x800 };
const int LAST_IN_ORDER = 0x7fffffff;
}

CMeshSceneNode::CMeshSceneNode(const boost::intrusive_ptr<IMesh> &mesh, SNode *node, int id, const core::vector3df &position, const core::quaternion &rotation, const core::vector3df &scale)
    : IMeshSceneNode(id, position, rotation, scale), m_node(node), m_mesh(mesh)
{
    setAutomaticCulling(scene::E_CULLING_TYPE(2));
}

CMeshSceneNode::~CMeshSceneNode()
{
}

int CMeshSceneNode::getRenderVertexCount(void *data) const
{
    const scene::CMeshBuffer *meshBuffer = m_mesh->getMeshBuffer(reinterpret_cast<unsigned int>(data) - 1).get();
    return meshBuffer->getVertexStreams()->m_data;
}

void CMeshSceneNode::render(void *data)
{
    video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!m_mesh || !driver)
        return;

    m_mesh->setTransform(driver, m_absoluteTransformation);
    if (!data)
        return;

    const unsigned int index = reinterpret_cast<unsigned int>(data) - 1;
    boost::intrusive_ptr<scene::CMeshBuffer> meshBuffer = m_mesh->getMeshBuffer(index);
    if (!meshBuffer)
        return;

    const int bufferBit = 1 << (index & 0x1f);
    int prepared = PREPARED_BATCH;
    if (!(m_mesh->m_unk_14 & bufferBit))
        prepared = m_mesh->onPrepareBufferForRendering(static_cast<E_PREPARE_BUFFER_STEP>(STEP_RENDER), driver, index);
    const boost::intrusive_ptr<video::CMaterial> material = m_mesh->getMaterial(index);
    boost::intrusive_ptr<const video::CMaterialVertexAttributeMap> attributeMap = m_mesh->getMaterialVertexAttributeMap(index);
    driver->setMaterial(material, attributeMap);
    driver->drawMeshBuffer(meshBuffer);
    if (prepared & RELEASE_AFTER_DRAWING)
        m_mesh->releaseProcessBuffer(driver, index);
}

bool CMeshSceneNode::onRegisterSceneNode()
{
    if (m_mesh) {
        video::IVideoDriver *driver = m_sceneManager->m_unk_14;
        if (driver) {
            for (int i = 0, count = m_mesh->getMeshBufferCount(); i != count; ++i) {
                if (!m_mesh->getMeshBuffer(i).get())
                    continue;
                const boost::intrusive_ptr<video::CMaterial> material = m_mesh->getMaterial(i);
                const int prepared = m_mesh->onPrepareBufferForRendering(static_cast<E_PREPARE_BUFFER_STEP>(STEP_REGISTER), driver, i);
                if (prepared == PREPARED_DRAW || prepared == PREPARED_BATCH) {
                    m_sceneManager->registerNodeForRendering(this, material, reinterpret_cast<void *>(i + 1),
                                                             static_cast<scene::E_SCENE_NODE_RENDER_PASS>(material->getBlendEnable() ? PASS_TRANSPARENT : PASS_SOLID), 0, LAST_IN_ORDER);
                    if (m_unk_108 & FLAG_CASTS_SHADOW)
                        m_sceneManager->registerNodeForRendering(this, material, reinterpret_cast<void *>(i + 1), static_cast<scene::E_SCENE_NODE_RENDER_PASS>(PASS_SHADOW_CASTER), 0, LAST_IN_ORDER);
                } else if (prepared == PREPARED_NOTHING_TO_DRAW) {
                    m_mesh->getBoundingBox();
                }
            }
        }
    }
    return true;
}

char *CMeshSceneNode::getUID() const
{
    if (m_node)
        return const_cast<char *>(m_node->m_unk_0);
    return const_cast<char *>(m_mesh->m_id);
}

void CMeshSceneNode::onAnimate(unsigned int time)
{
    if (m_unk_108 & FLAG_VISIBLE) {
        scene::ISceneNode::onAnimate(time);
        m_mesh->onAnimate(time);
    }
}

boost::intrusive_ptr<video::CMaterial> CMeshSceneNode::getMaterial(unsigned int index) const
{
    return m_mesh->getMaterial(index);
}

unsigned int CMeshSceneNode::getMaterialCount() const
{
    return m_mesh->getMeshBufferCount();
}

boost::intrusive_ptr<scene::IMesh> CMeshSceneNode::getMesh() const
{
    return m_mesh.get();
}

const core::aabbox3df &CMeshSceneNode::getBoundingBox() const
{
    return m_mesh->getBoundingBox();
}

void CMeshSceneNode::setMesh(const boost::intrusive_ptr<scene::IMesh> &mesh)
{
}

scene::E_SCENE_NODE_TYPE CMeshSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x6d656164);
}

}}
