#include "game/CCustomSkyBoxSceneNode.h"
#include "game/SkyboxNodeEntry.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/IMeshSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/IVideoDriver.h"

void CCustomSkyBoxSceneNode::render(void *)
{
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    glitch::scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;
    if (camera == NULL || driver == NULL) {
        return;
    }

    collectSkyboxNodes(m_sceneNode);
    if (m_unk_13C.empty()) {
        return;
    }

    std::sort(m_unk_13C.begin(), m_unk_13C.end());

    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        glitch::scene::IMeshSceneNode *node =
            static_cast<glitch::scene::IMeshSceneNode *>(m_unk_13C[i].m_unk_0);
        boost::intrusive_ptr<glitch::scene::IMesh> mesh = node->getMesh();

        const glitch::core::matrix4 &absTransform = node->getAbsoluteTransformation();
        glitch::core::matrix4 worldMatrix(
            absTransform,
            static_cast<glitch::core::CMatrix4<float>::eConstructor>(1));
        worldMatrix.M[12] += camera->getAbsolutePosition().X;
        worldMatrix.definitelyIdentityMatrix = 0;
        worldMatrix.M[13] += camera->getAbsolutePosition().Y;
        worldMatrix.definitelyIdentityMatrix = 0;
        if (!m_ignoreCamZ) {
            worldMatrix.M[14] += camera->getAbsolutePosition().Z;
            worldMatrix.definitelyIdentityMatrix = 0;
        }

        driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), worldMatrix);

        unsigned int bufferCount = mesh->getMeshBufferCount();
        for (unsigned int j = 0; j < bufferCount; ++j) {
            boost::intrusive_ptr<glitch::IReferenceCounted> bufRef = mesh->getMeshBuffer(j);
            unsigned int *flags = reinterpret_cast<unsigned int *>(mesh.get()) + 5;
            if (!(*flags & (1u << (j & 31)))) {
                typedef void (*PrepareFn)(glitch::scene::IMesh *, bool,
                                          glitch::video::IVideoDriver *, unsigned int);
                PrepareFn prepare = *reinterpret_cast<PrepareFn *>(
                    *reinterpret_cast<char **>(mesh.get()) + 0x38);
                prepare(mesh.get(), true, driver, j);
            }

            boost::intrusive_ptr<glitch::video::CMaterial> material = mesh->getMaterial(j);
            boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> attrMap =
                mesh->getMaterialVertexAttributeMap(j);

            driver->setMaterial(material, attrMap);

            bool oldDepthTest = driver->getDepthTestEnable();
            driver->setDepthTestEnable(false);

            boost::intrusive_ptr<const glitch::scene::CMeshBuffer> meshBuf(
                reinterpret_cast<const glitch::scene::CMeshBuffer *>(bufRef.get()));
            driver->drawMeshBuffer(meshBuf);

            driver->setDepthTestEnable(oldDepthTest);
        }
    }

    SkyboxNodeEntry empty;
    empty.m_unk_0 = NULL;
    m_unk_13C.resize(0, empty);
}
