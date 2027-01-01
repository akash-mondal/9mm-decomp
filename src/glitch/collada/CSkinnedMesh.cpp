// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include <iostream>
#include "glitch/collada/CSkinnedMesh.h"
#include "glitch/collada/SController.h"
#include "glitch/collada/SSkin.h"
#include "glitch/collada/detail/CColladaHardwareMatrixSkinTechnique.h"
#include "glitch/collada/detail/CColladaHardwareQuatSkinTechnique.h"
#include "glitch/collada/detail/CColladaHardwareTextureSkinTechnique.h"
#include "glitch/collada/detail/CColladaSoftwareSkinTechnique.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/STechnique.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace core {

template<typename T, typename M> CMatrix4<T> operator*(const CMatrix4<T> &, const M &);

}

namespace collada {
namespace {

const unsigned int ATTRIBUTE_NORMAL = 0x20000;
// only these two are different for a skinned mesh, all others come from the mesh it is made from
const unsigned int SKINNED_ATTRIBUTES = ATTRIBUTE_NORMAL | 1;

const int BATCHED = 8;
const int PROCESS_BUFFER_IS_NEW = 4;

const unsigned int OUTPUT_BUFFER_IN_USE = 1;

const int TECHNIQUE_COUNT = 4;

typedef std::vector<SSkinBuffer, core::SAllocator<SSkinBuffer> > SkinBuffers;

}

CSkinnedMesh::CSkinnedMesh(const CColladaDatabase &database, video::IVideoDriver *driver, SController &controller, CRootSceneNode *root)
    : ISkinnedMesh(database), m_skin(controller.m_skin), m_unk_20(false), m_unk_22(false), m_unk_23(false), m_node(0)
{
    m_id = controller.m_unk_4;
    instanciateMesh(driver, root);
    m_unk_3C[0].reset(new detail::CColladaHardwareTextureSkinTechnique(*m_skin, m_skinCache));
    m_unk_3C[1].reset(new detail::CColladaHardwareMatrixSkinTechnique(*m_skin, m_skinCache));
    m_unk_3C[2].reset(new detail::CColladaHardwareQuatSkinTechnique(*m_skin, m_skinCache));
    m_unk_3C[3].reset(new detail::CColladaSoftwareSkinTechnique(*m_skin, m_skinCache));
}

void CSkinnedMesh::skin(unsigned int index)
{
    reverifySkinTechnique(m_unk_4C[index]);
    if (m_unk_4C[index].m_unk_10 != m_unk_4C[index].m_unk_11) {
        setBufferFlag(index, m_unk_4C[index].m_unk_C->init(m_unk_4C[index], m_mesh->getMeshBuffer(index).get(), m_unk_4C[index].m_unk_4->m_unk_4->m_videoDriver, m_unk_20));
        m_unk_4C[index].m_unk_11 = m_unk_4C[index].m_unk_10;
    }
    m_unk_4C[index].m_unk_C->skin(m_unk_4C[index], m_mesh->getMeshBuffer(index).get());
}

template<typename T> inline bool hIsNull(T a) { return !a; }

void CSkinnedMesh::instanciateMesh(video::IVideoDriver *driver, CRootSceneNode *root)
{
    const char *name = m_skin->m_unk_70 + 1;
    boost::intrusive_ptr<IMesh> mesh = m_colladaDatabase.constructGeometry(driver, name);
    if (hIsNull(mesh)) {
        mesh = m_colladaDatabase.constructController(driver, name, root);
    }
    if (mesh) {
        m_mesh = mesh;
        m_unk_24 = m_mesh->getBoundingBox();
    }
    m_unk_4C.resize(m_mesh->getMeshBufferCount());
}

CSkinnedMesh::~CSkinnedMesh()
{
}

void CSkinnedMesh::init(video::IVideoDriver *driver, bool isStatic)
{
    m_mesh->init(driver, false);
    m_unk_20 = isStatic;
    unsigned int i = 0;
    unsigned int count = m_mesh->getMeshBufferCount();
    for (; i != count; ++i) {
        reverifySkinTechnique(m_unk_4C[i]);
        setBufferFlag(i, m_unk_4C[i].m_unk_C->init(m_unk_4C[i], m_mesh->getMeshBuffer(i).get(), driver, isStatic));
        m_unk_4C[i].m_unk_11 = m_unk_4C[i].m_unk_10;
    }
}

void CSkinnedMesh::setIsSkinningEnabled(bool isEnabled)
{
    if (!m_isSkinningEnabled && isEnabled) {
        m_skinCache.m_unk_0 |= 0xffff;
    }
    if (!(m_unk_14 & OUTPUT_BUFFER_IN_USE)) {
        for (SkinBuffers::iterator it = m_unk_4C.begin(), end = m_unk_4C.end(); it != end; ++it) {
            reverifySkinTechnique(*it);
            if (it->m_unk_C->needOutputBuffer()) {
                if (isEnabled) {
                    video::CVertexStreams *streams = it->m_meshBuffer->m_unk_8.get();
                    video::SVertexStream *stream;
                    streams->setStreamBuffer(stream = streams->getStreams(), 0, true);
                    if (streams->m_unk_4 & ATTRIBUTE_NORMAL) {
                        streams->setStreamBuffer(stream + streams->m_unk_C + 1, 0, true);
                    }
                } else {
                    it->m_meshBuffer->m_unk_8->setStreams(m_mesh->getMeshBuffer(it - m_unk_4C.begin())->m_unk_8, SKINNED_ATTRIBUTES, 0, false);
                }
            }
        }
    }
    ISkinnedMesh::setIsSkinningEnabled(isEnabled);
}

int CSkinnedMesh::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, unsigned int index)
{
    int result = m_mesh->onPrepareBufferForRendering(step, driver, index);
    m_unk_23 = step == 1 && (result & PROCESS_BUFFER_IS_NEW);
    if (m_isSkinningEnabled) {
        reverifySkinTechnique(m_unk_4C[index]);
        if (m_unk_4C[index].m_unk_10 != m_unk_4C[index].m_unk_11) {
            setBufferFlag(index, m_unk_4C[index].m_unk_C->init(m_unk_4C[index], m_mesh->getMeshBuffer(index).get(), m_unk_4C[index].m_unk_4->m_unk_4->m_videoDriver, m_unk_20));
            m_unk_4C[index].m_unk_11 = m_unk_4C[index].m_unk_10;
        }
        result = m_unk_4C[index].m_unk_C->onPrepareBufferForRendering(step, driver, m_unk_4C[index], m_mesh->getMeshBuffer(index).get());
    } else if (m_unk_4C[index].m_meshBuffer->m_unk_24->m_unk_18) {
        result = BATCHED;
    }
    return result;
}

core::matrix4 CSkinnedMesh::getTransform(const core::matrix4 &transform) const
{
    if (m_isSkinningEnabled || (m_unk_14 & OUTPUT_BUFFER_IN_USE)) {
        return core::IdentityMatrix;
    }
    return transform * m_skin->m_matrix;
}

void CSkinnedMesh::setTransform(video::IVideoDriver *driver, const core::matrix4 &transform)
{
    if (m_isSkinningEnabled || (m_unk_14 & OUTPUT_BUFFER_IN_USE)) {
        driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);
    } else {
        driver->setTransform(video::ETS_WORLD, transform * m_skin->m_matrix);
    }
}

void CSkinnedMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material,
                               const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    m_unk_4C[index].m_unk_4 = material;
    m_unk_4C[index].m_unk_8 = attributeMap;
    m_unk_4C[index].m_unk_10 = 0xff;
    m_unk_4C[index].m_unk_11 = 0xff;
    m_mesh->setMaterial(index, material, attributeMap);
}

boost::intrusive_ptr<video::CMaterial> CSkinnedMesh::getMaterial(unsigned int index) const
{
    return m_unk_4C[index].m_unk_4;
}

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CSkinnedMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    return m_unk_4C[index].m_unk_8;
}

void CSkinnedMesh::updateTechnique(unsigned int index)
{
    reverifySkinTechnique(m_unk_4C[index]);
    if (m_unk_4C[index].m_unk_10 != m_unk_4C[index].m_unk_11) {
        setBufferFlag(index, m_unk_4C[index].m_unk_C->init(m_unk_4C[index], m_mesh->getMeshBuffer(index).get(), m_unk_4C[index].m_unk_4->m_unk_4->m_videoDriver, m_unk_20));
        m_unk_4C[index].m_unk_11 = m_unk_4C[index].m_unk_10;
    }
}

void CSkinnedMesh::releaseProcessBuffer(video::IVideoDriver *driver, unsigned int index)
{
    if (m_unk_23) {
        m_mesh->releaseProcessBuffer(driver, index);
        m_unk_23 = false;
    }
    if (m_isSkinningEnabled) {
        ISkinnedMesh::releaseProcessBuffer(driver, index);
    }
}

void CSkinnedMesh::onAnimate(unsigned int time)
{
    m_mesh->onAnimate(time);
    m_skinCache.m_unk_0 |= 0xffff;
}

unsigned int CSkinnedMesh::getMeshBufferCount() const
{
    return m_mesh->getMeshBufferCount();
}

bool CSkinnedMesh::needOutputBuffer() const
{
    bool result = false;
    for (SkinBuffers::const_iterator it = m_unk_4C.begin(); it != m_unk_4C.end(); ++it) {
        reverifySkinTechnique(*it);
        result |= it->m_unk_C->needOutputBuffer();
    }
    return result;
}

void CSkinnedMesh::reverifySkinTechnique(const SSkinBuffer &buffer) const
{
    const unsigned char technique = buffer.m_unk_4->getTechnique();
    if (buffer.m_unk_10 != technique) {
        buffer.m_unk_10 = technique;
        const video::CMaterialRenderer *renderer = buffer.m_unk_4->m_unk_4.get();
        for (const boost::scoped_ptr<detail::IColladaSkinTechnique> *it = m_unk_3C, *end = m_unk_3C + TECHNIQUE_COUNT; it != end; ++it) {
            if ((*it)->checkAvailability(renderer->getTechnique(buffer.m_unk_10))) {
                buffer.m_unk_C = it->get();
                break;
            }
        }
    }
}

boost::intrusive_ptr<scene::CMeshBuffer> CSkinnedMesh::getMeshBuffer(unsigned int index) const
{
    return m_unk_4C[index].m_meshBuffer;
}

void CSkinnedMesh::attach(scene::ISceneNode *node)
{
    m_node = node;
    for (int i = 0; i != TECHNIQUE_COUNT; ++i) {
        m_unk_3C[i]->attach(node);
    }
    m_skinCache.m_unk_0 = -1;
}

boost::intrusive_ptr<scene::IMesh> CSkinnedMesh::clone() const
{
    return 0;
}

const core::aabbox3df &CSkinnedMesh::getBoundingBox() const
{
    if (m_skinCache.m_unk_0 & 8) {
        const_cast<CSkinnedMesh *>(this)->computeBoundingBox();
    }
    return m_unk_24;
}

void CSkinnedMesh::computeBoundingBox()
{
    m_unk_24 = m_unk_3C[0]->computeBoundingBox();
}

int CSkinnedMesh::getType() const
{
    return 2;
}

}
}
