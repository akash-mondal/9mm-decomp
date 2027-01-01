// Mesh scene node, after Irrlicht 1.5 (zlib licence, Copyright (C) 2002-2008 Nikolaus Gebhardt), altered.
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CMeshSceneNode.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CMeshCache.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

using namespace glitch;

static inline scene::CMeshCache *GetMeshCache(const scene::CSceneManager *sceneManager)
{
    return sceneManager->m_meshCache;
}

static const scene::E_SCENE_NODE_RENDER_PASS PASS_SOLID = scene::ESNRP_4;
static const scene::E_SCENE_NODE_RENDER_PASS PASS_SHADOW = scene::ESNRP_7;
static const scene::E_SCENE_NODE_RENDER_PASS PASS_TRANSPARENT = scene::ESNRP_8;

scene::CMeshSceneNode::CMeshSceneNode(const boost::intrusive_ptr<scene::IMesh> &mesh, int id, const core::vector3df &position,
                                      const core::quaternion &rotation, const core::vector3df &scale)
    : IMeshSceneNode(id, position, rotation, scale)
    , m_unk_11C(0)
{
    m_mesh = mesh;
    setAutomaticCulling(static_cast<scene::E_CULLING_TYPE>(2));
}

scene::CMeshSceneNode::~CMeshSceneNode()
{
}

bool scene::CMeshSceneNode::onRegisterSceneNode()
{
    if (m_mesh) {
        int transparentCount = 0;
        m_unk_11C = 0;
        int solidCount = 0;
        for (unsigned int i = 0; i < m_mesh->getMeshBufferCount(); ++i) {
            if (m_mesh->getMaterial(i)->getBlendEnable())
                ++transparentCount;
            else
                ++solidCount;
            if (solidCount && transparentCount)
                break;
        }
        if (solidCount)
            m_sceneManager->registerNodeForRendering(this, 0, 0, PASS_SOLID, 0, 0x7fffffff);
        if (transparentCount)
            m_sceneManager->registerNodeForRendering(this, 0, 0, PASS_TRANSPARENT, 0, 0x7fffffff);
        if (m_unk_108 & 0x800)
            m_sceneManager->registerNodeForRendering(this, 0, 0, PASS_SHADOW, 0, 0x7fffffff);
    }
    return true;
}

void scene::CMeshSceneNode::render(void *data)
{
    video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!m_mesh || !driver)
        return;

    const bool isTransparentPass = m_sceneManager->m_unk_160 == PASS_TRANSPARENT;
    ++m_unk_11C;
    driver->setTransform(static_cast<video::E_TRANSFORMATION_STATE>(1), m_absoluteTransformation);

    for (unsigned int i = 0; i < m_mesh->getMeshBufferCount(); ++i) {
        const boost::intrusive_ptr<scene::CMeshBuffer> &meshBuffer = m_mesh->getMeshBuffer(i);
        if (meshBuffer) {
            const boost::intrusive_ptr<video::CMaterial> material = m_mesh->getMaterial(i);
            const bool isTransparent = material->getBlendEnable();
            if (m_sceneManager->m_unk_1AA || isTransparentPass == isTransparent) {
                driver->setMaterial(material, m_mesh->getMaterialVertexAttributeMap(i));
                driver->drawMeshBuffer(meshBuffer);
            }
        }
    }
}

const core::aabbox3df &scene::CMeshSceneNode::getBoundingBox() const
{
    return m_mesh->getBoundingBox();
}

boost::intrusive_ptr<video::CMaterial> scene::CMeshSceneNode::getMaterial(unsigned int index) const
{
    if (m_mesh && index < m_mesh->getMeshBufferCount())
        return m_mesh->getMaterial(index);
    return 0;
}

unsigned int scene::CMeshSceneNode::getMaterialCount() const
{
    return m_mesh ? m_mesh->getMeshBufferCount() : 0;
}

void scene::CMeshSceneNode::setMesh(const boost::intrusive_ptr<scene::IMesh> &mesh)
{
    m_mesh = mesh;
}

void scene::CMeshSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    IMeshSceneNode::serializeAttributes(out, options);
    out->addString("Mesh", GetMeshCache(m_sceneManager)->getMeshFilename(m_mesh));
}

void scene::CMeshSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    core::stringc oldMeshName = GetMeshCache(m_sceneManager)->getMeshFilename(m_mesh);
    core::stringc newMeshName = in->getString("Mesh");

    if (newMeshName != "" && oldMeshName != newMeshName) {
        boost::intrusive_ptr<scene::IMesh> newMesh;
        boost::intrusive_ptr<scene::IAnimatedMesh> newAnimatedMesh = m_sceneManager->getMesh(newMeshName.c_str());
        if (newAnimatedMesh)
            newMesh = newAnimatedMesh->getMesh(0);
        if (newMesh)
            setMesh(newMesh);
    }

    IMeshSceneNode::deserializeAttributes(in, options);
}

scene::ISceneNode *scene::CMeshSceneNode::clone()
{
    scene::CMeshSceneNode *node = new scene::CMeshSceneNode(m_mesh->clone(), m_id, m_position, m_rotation, m_scale);
    node->cloneMembers(this);
    return node;
}

DEFINED_IN_HEADER(scene::E_SCENE_NODE_TYPE scene::CMeshSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x6873656d);
})

DEFINED_IN_HEADER(boost::intrusive_ptr<scene::IMesh> scene::CMeshSceneNode::getMesh() const
{
    return m_mesh;
})

boost::intrusive_ptr<glitch::scene::IMesh> glitch::scene::CMeshSceneNode::getMesh() const
{
    glitch::scene::IMesh *a_mesh = m_mesh.get();
    return a_mesh;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CMeshSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6873656d);
}
