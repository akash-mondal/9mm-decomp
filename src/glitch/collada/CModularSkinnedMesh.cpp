// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSConstants.h"
#include <iostream>
#include "glitch/collada/CModularSkinnedMesh.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/SInstanceController.h"
#include "glitch/collada/SInstanceModularSkin.h"
#include "glitch/os/Printer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include <stdio.h>
#include <string.h>
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace video {

SVertexStreamData &SVertexStreamData::operator=(SVertexStream &stream)
{
    *this = SVertexStreamData(static_cast<const SVertexStream &>(stream));
    return *this;
}

static inline CDriverBinding **getBinding(boost::intrusive_ptr<scene::CMeshBuffer> meshBuffer)
{
    return &meshBuffer->m_unk_24;
}

E_DRIVER_ALLOCATION_RESULT IVideoDriver::getProcessBuffer(E_PROCESS_BUFFER_TYPE type, unsigned int attributes, const boost::intrusive_ptr<scene::CMeshBuffer> &meshBuffer, bool create)
{
    return getProcessBuffer(type, meshBuffer->m_primitiveStream.m_unk_C, meshBuffer->m_primitiveStream.m_unk_10, attributes, meshBuffer->m_unk_8, getBinding(meshBuffer), create);
}

}

namespace collada {
namespace {

const unsigned int ATTRIBUTE_NORMAL = 0x20000;
// these two are written by the skinning, all others are copied once
const unsigned int SKINNED_ATTRIBUTES = ATTRIBUTE_NORMAL | 1;

const int BATCHED = 0x10;
const int PROCESS_BUFFER_IS_NEW = 4;

const unsigned int OUTPUT_BUFFER_IN_USE = 1;

const int NO_MODULE = -1;

const video::E_BUFFER_TYPE INDEX_BUFFER = static_cast<video::E_BUFFER_TYPE>(1);
const video::E_BUFFER_MAP_ACCESS WRITE = video::EBMA_4;
const video::E_BUFFER_READ_MAP_ACCESS READ = video::EBRMA_1;
const video::E_VERTEX_ATTRIBUTE_VALUE_TYPE FLOAT_VALUES = video::EVAVT_6;

const unsigned short INDICES_16_BIT = 1;

enum E_GROWTH {
    GROW_ONLY,
    GROW_EXACT,
    FIXED_SIZE
};

const int BUFFER_IS_TOO_SMALL = 2;

inline unsigned int getAttributeMask(const video::CMaterial *material)
{
    const unsigned char technique = material->getTechnique();
    return material->m_unk_4->getRenderPass(technique, 0).m_shader->m_unk_24;
}

}

CModularSkinnedMesh::SModularBuffer::SModularBuffer() : m_unk_1C(true)
{
}

CModularSkinnedMesh::CModularSkinnedMesh(const CColladaDatabase &database, SInstanceModularSkin *instance, CRootSceneNode *root, int growth, bool isStatic, video::IVideoDriver *driver)
    : ISkinnedMesh(database), m_instanceModularSkin(instance), m_unk_20(root), m_unk_3C(GROW_ONLY), m_unk_58(false), m_unk_59(true)
{
    const int count = instance->m_unk_0 + instance->m_unk_8;
    if (growth <= 0) {
        if (growth == 0) {
            m_unk_3C = GROW_EXACT;
        }
    }
    setModuleCount(count, false);
    for (int i = 0; i != count; ++i) {
        setCategoryModule(i, getModuleId(m_instanceModularSkin->m_unk_4[i].m_defaultModule), false);
    }
    updateBuffer(isStatic);
}

void CModularSkinnedMesh::setCategoryModule(int category, int module, bool isUpdated)
{
    SModule &slot = m_unk_24[category];
    if (slot.m_unk_0 == module) {
        return;
    }
    if (slot.m_referenceCounted) {
        slot.m_referenceCounted = 0;
        slot.m_unk_0 = NO_MODULE;
    }
    if (module != NO_MODULE) {
        boost::intrusive_ptr<IMesh> mesh = m_colladaDatabase.constructController(CResFileManager::Inst->m_device->m_nullDriver, m_instanceModularSkin->m_unk_4[category].m_modules[module].m_unk_4, m_unk_20, true);
        if (mesh) {
            slot.m_referenceCounted = static_cast<ISkinnedMesh *>(mesh.get());
            slot.m_unk_0 = module;
        }
    }
    if (isUpdated) {
        updateBuffer(!(static_cast<unsigned char>(m_unk_14) & 1));
    }
}

int CModularSkinnedMesh::setModuleCount(unsigned int count, bool isUpdated)
{
    const unsigned int oldCount = m_unk_24.size();
    for (unsigned int i = count; i < oldCount; ++i) {
        SModule &module = m_unk_24[i];
        module.m_referenceCounted = 0;
        module.m_unk_0 = NO_MODULE;
    }
    m_unk_24.resize(count);
    for (unsigned int i = oldCount; i < count; ++i) {
        SModule &module = m_unk_24[i];
        module.m_referenceCounted = 0;
        module.m_unk_0 = NO_MODULE;
    }
    if (isUpdated && oldCount > count) {
        return updateBuffer(!(bool)(unsigned char)(m_unk_14 & 1));
    }
    return 0;
}

int CModularSkinnedMesh::updateBuffer(bool isStatic)
{
    const unsigned int moduleCount = m_unk_24.size();
    m_unk_30.clear();
    for (unsigned int i = 0; i < moduleCount; ++i) {
        ISkinnedMesh *module = m_unk_24[i].m_referenceCounted.get();
        if (!module) {
            continue;
        }
        const boost::intrusive_ptr<video::CMaterial> material = module->getMaterial(0);
        bool isShared = false;
        if (module->needOutputBuffer()) {
            for (unsigned int j = 0, count = m_unk_30.size(); j != count; ++j) {
                if (*m_unk_30[j].m_unk_4 == *material) {
                    m_unk_30[j].m_unk_C.push_back(i);
                    isShared = true;
                    break;
                }
            }
        }
        if (!isShared) {
            m_unk_30.push_back(SModularBuffer());
            SModularBuffer &buffer = m_unk_30.back();
            buffer.m_unk_C.push_back(i);
            buffer.m_unk_4 = material;
            buffer.m_unk_1C = module->needOutputBuffer();
        }
    }

    std::vector<SModularBuffer, core::SAllocator<SModularBuffer> >::iterator buffer = m_unk_30.begin();
    std::vector<SModularBuffer, core::SAllocator<SModularBuffer> >::iterator end = m_unk_30.end();
    int result = 0;
    m_unk_58 = false;
    for (; buffer != end; ++buffer) {
        if (!buffer->m_unk_1C) {
            continue;
        }
        m_unk_58 = true;
        boost::intrusive_ptr<video::CVertexStreams> streams = video::CVertexStreams::allocate(getAttributeMask(buffer->m_unk_4.get()));
        buffer->m_unk_18 = buffer->m_unk_4->m_unk_4->m_videoDriver->createBuffer(video::EBT_0, video::EBU_4, 0, 0, true);
        unsigned short stride;
        if (isStatic) {
            stride = streams->setupStreams(buffer->m_unk_18, ~SKINNED_ATTRIBUTES);
            // the skinning reads positions and normals from the modules
            streams->setStream(streams->getStreams(), video::SVertexStreamData(0, 0, FLOAT_VALUES, 3, 0), true);
            if (streams->m_unk_4 & ATTRIBUTE_NORMAL) {
                streams->setStream(&streams->getStreams()[streams->m_unk_C + 1], video::SVertexStreamData(0, 0, FLOAT_VALUES, 3, 0), true);
            }
        }
        if (!isStatic) {
            stride = streams->setupStreams(buffer->m_unk_18, 0xffffffff);
        }

        unsigned int vertexCount = 0;
        unsigned int indexCount = 0;
        for (std::vector<unsigned int, core::SAllocator<unsigned int> >::iterator index = buffer->m_unk_C.begin(), last = buffer->m_unk_C.end(); index != last; ++index) {
            ISkinnedMesh *module = m_unk_24[*index].m_referenceCounted.get();
            if (module && module->needOutputBuffer()) {
                vertexCount += module->getVertexCount();
                indexCount += module->getMeshBuffer(0)->m_primitiveStream.m_unk_8;
            }
        }
        streams->m_data = vertexCount;
        if (!buffer->m_referenceCounted) {
            boost::intrusive_ptr<video::IBuffer> indexBuffer = buffer->m_unk_4->m_unk_4->m_videoDriver->createBuffer(INDEX_BUFFER, video::EBU_4, 0, 0, true);
            buffer->m_referenceCounted = new scene::CMeshBuffer(streams, video::CPrimitiveStream(indexBuffer, 0, indexCount, 0, vertexCount, INDICES_16_BIT, video::EPT_TRIANGLES), true);
        }

        const unsigned int vertexBytes = stride * vertexCount;
        const unsigned int indexBytes = indexCount * sizeof(unsigned short);
        switch (m_unk_3C) {
        case GROW_EXACT:
            result = buffer->reallocate(vertexBytes, indexBytes, true);
            break;
        case GROW_ONLY:
            result = buffer->reallocate(vertexBytes, indexBytes, false);
            break;
        case FIXED_SIZE:
            const unsigned int maxVertexBytes = buffer->m_unk_18->m_unk_C;
            if (vertexBytes > maxVertexBytes) {
                char message[128];
                sprintf(message, "failed to allocate buffer of size %u (max set to %u)", vertexBytes, maxVertexBytes);
                os::Printer::log("updateBuffer", message, ELOGL_3);
                result = BUFFER_IS_TOO_SMALL;
            } else if (indexBytes > buffer->m_referenceCounted->m_primitiveStream.m_buffer->m_unk_C) {
                char message[128];
                const unsigned int maxIndexBytes = buffer->m_referenceCounted->m_primitiveStream.m_buffer->m_unk_C;
                sprintf(message, "failed to allocate buffer of size %u (max set to %u)", indexBytes, maxIndexBytes);
                os::Printer::log("updateBuffer", message, ELOGL_3);
                result = BUFFER_IS_TOO_SMALL;
            }
            break;
        }
        if (result) {
            return result;
        }

        video::CPrimitiveStream::SMapBuffer<unsigned short> indices(buffer->m_referenceCounted->m_primitiveStream, WRITE);
        unsigned short *out = indices.m_unk_4;
        int firstVertex = 0;
        int firstIndex = 0;
        for (std::vector<unsigned int, core::SAllocator<unsigned int> >::iterator index = buffer->m_unk_C.begin(), last = buffer->m_unk_C.end(); index != last; ++index) {
            ISkinnedMesh *module = m_unk_24[*index].m_referenceCounted.get();
            if (!module) {
                continue;
            }
            scene::CMeshBuffer *moduleBufferPtr = module->getMeshBuffer(0).get();
            boost::intrusive_ptr<video::CVertexStreams> moduleStreams = moduleBufferPtr->m_unk_8;
            const unsigned int moduleVertexCount = moduleStreams->m_data;
            streams->copyStreams(moduleStreams, 0, moduleVertexCount, firstVertex, ~SKINNED_ATTRIBUTES);
            firstVertex += moduleVertexCount;

            const video::CPrimitiveStream &primitives = module->getMeshBuffer(0)->m_primitiveStream;
            {
                video::CPrimitiveStream::SMapBuffer<const unsigned short> source(primitives, READ);
                for (const unsigned short *it = source.m_unk_4, *sourceEnd = it + primitives.m_unk_8; it != sourceEnd; ++it, ++out) {
                    *out = firstIndex + *it;
                }
            }
            firstIndex += moduleStreams->m_data;
        }
    }
    return result;
}

void CModularSkinnedMesh::skin(unsigned int index)
{
    SModularBuffer &buffer = m_unk_30[index];
    if (!buffer.m_unk_1C) {
        for (std::vector<unsigned int, core::SAllocator<unsigned int> >::iterator it = buffer.m_unk_C.begin(), end = buffer.m_unk_C.end(); it != end; ++it) {
            ISkinnedMesh *module = m_unk_24[*it].m_referenceCounted.get();
            if (module) {
                module->skin(0);
            }
        }
        return;
    }

    video::CVertexStreams *streams = buffer.m_referenceCounted->m_unk_8.get();
    video::SVertexStream *normals = 0;
    int offset = 0;
    video::SVertexStream *positions = streams->getStreams();
    if (streams->m_unk_4 & ATTRIBUTE_NORMAL) {
        normals = &positions[static_cast<unsigned char>(streams->m_unk_C + 1)];
    }
    video::detail::SMapBufferBase<video::E_BUFFER_MAP_ACCESS, WRITE> map(*positions, WRITE);
    video::SVertexStreamData savedNormals;
    for (std::vector<unsigned int, core::SAllocator<unsigned int> >::iterator it = buffer.m_unk_C.begin(), end = buffer.m_unk_C.end(); it != end; ++it) {
        ISkinnedMesh *module = m_unk_24[*it].m_referenceCounted.get();
        if (!module) {
            continue;
        }
        module->updateTechnique(0);
        if (module->needOutputBuffer()) {
            scene::CMeshBuffer *moduleBuffer = module->getMeshBuffer(0).get();
            video::CVertexStreams *moduleStreams = moduleBuffer->m_unk_8.get();
            const int delta = offset - positions->m_unk_E * moduleBuffer->m_primitiveStream.m_unk_C;
            video::SVertexStream *modulePositions = moduleStreams->getStreams();
            video::SVertexStreamData savedPositions(*modulePositions);
            moduleStreams->setStream(modulePositions, *positions, delta, true);
            if ((moduleStreams->m_unk_4 & ATTRIBUTE_NORMAL) && normals) {
                savedNormals = modulePositions[static_cast<unsigned char>(moduleStreams->m_unk_C + 1)];
                moduleStreams->setStream(modulePositions + moduleStreams->m_unk_C + 1, *normals, delta, true);
                module->skin(0);
                offset += positions->m_unk_E * moduleStreams->m_data;
                moduleStreams->setStream(modulePositions, savedPositions, true);
                moduleStreams->setStream(modulePositions + moduleStreams->m_unk_C + 1, savedNormals, true);
            } else {
                module->skin(0);
                offset += positions->m_unk_E * moduleStreams->m_data;
                moduleStreams->setStream(modulePositions, savedPositions, true);
            }
        } else {
            module->skin(0);
        }
    }
}

CModularSkinnedMesh::~CModularSkinnedMesh()
{
}

static inline bool needsGrow(const boost::intrusive_ptr<video::IBuffer> &buf, unsigned int bytes, bool isExact)
{
    return (!buf->m_vertex && bytes) || (buf->m_unk_C != bytes && (isExact || bytes > buf->m_unk_C));
}
int CModularSkinnedMesh::SModularBuffer::reallocate(unsigned int vertexBytes, unsigned int indexBytes, bool isExact)
{
    if (needsGrow(m_unk_18, vertexBytes, isExact)) {
        m_unk_18->reset(vertexBytes, new unsigned char[vertexBytes], true);
    }
    const boost::intrusive_ptr<video::IBuffer> indexBuffer(m_referenceCounted->m_primitiveStream.m_buffer);
    if ((!indexBuffer->m_vertex && indexBytes) || indexBytes > indexBuffer->m_unk_C || (indexBytes != indexBuffer->m_unk_C && isExact)) {
        indexBuffer->reset(indexBytes, new unsigned char[indexBytes], true);
    }
    return 0;
}

int CModularSkinnedMesh::onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP step, video::IVideoDriver *driver, unsigned int index)
{
    if (m_isSkinningEnabled) {
        if (!m_unk_30[index].m_unk_1C) {
            if (step == 1) {
                skin(index);
            }
        } else {
            boost::intrusive_ptr<scene::CMeshBuffer> meshBuffer = m_unk_30[index].m_referenceCounted;
            const int result = driver->getProcessBuffer(step == 0 ? video::EPBT_1 : video::EPBT_0, getAttributeMask(m_unk_30[index].m_unk_4.get()) & SKINNED_ATTRIBUTES, meshBuffer, false);
            if (result & PROCESS_BUFFER_IS_NEW) {
                setBufferFlag(index, true);
                skin(index);
            }
            return result;
        }
    }
    return BATCHED;
}

void CModularSkinnedMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material, const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributes)
{
    m_unk_30[index].m_unk_4 = material;
    m_unk_30[index].m_unk_8 = attributes;
}

int CModularSkinnedMesh::getModuleId(const char *name) const
{
    const int count = m_instanceModularSkin->m_unk_0;
    for (int i = 0; i < count; ++i) {
        const SInstanceModularSkin::SCategory &category = m_instanceModularSkin->m_unk_4[i];
        for (int j = 0, moduleCount = category.m_moduleCount; j < moduleCount; ++j) {
            if (!strcmp(category.m_modules[j].m_unk_4->m_unk_4, name)) {
                return j;
            }
        }
    }
    return NO_MODULE;
}

void CModularSkinnedMesh::onAnimate(unsigned int time)
{
    for (std::vector<SModule, core::SAllocator<SModule> >::iterator it = m_unk_24.begin(), end = m_unk_24.end(); it != end; ++it) {
        if (it->m_referenceCounted) {
            it->m_referenceCounted->onAnimate(time);
        }
    }
    m_unk_59 = true;
}

boost::intrusive_ptr<scene::CMeshBuffer> CModularSkinnedMesh::getMeshBuffer(unsigned int index) const
{
    const SModularBuffer &buffer = m_unk_30[index];
    if (!buffer.m_unk_1C) {
        return m_unk_24[buffer.m_unk_C[0]].m_referenceCounted->getMeshBuffer(0);
    }
    return buffer.m_referenceCounted;
}

const char *CModularSkinnedMesh::getModuleName(int category, int module) const
{
    const bool isFlag2 = category >= m_instanceModularSkin->m_unk_0 || module >= m_instanceModularSkin->m_unk_4[category].m_moduleCount;
    if (isFlag2) {
        return 0;
    }
    return m_instanceModularSkin->m_unk_4[category].m_modules[module].m_unk_4->m_unk_4;
}

void CModularSkinnedMesh::setIsSkinningEnabled(bool isEnabled)
{
    if (m_unk_14 & OUTPUT_BUFFER_IN_USE) {
        for (std::vector<SModule, core::SAllocator<SModule> >::const_iterator it = m_unk_24.begin(), end = m_unk_24.end(); it != end; ++it) {
            if (it->m_referenceCounted) {
                it->m_referenceCounted->setIsSkinningEnabled(isEnabled);
            }
        }
        ISkinnedMesh::setIsSkinningEnabled(isEnabled);
    }
}

void CModularSkinnedMesh::updateTechnique(unsigned int index)
{
    SModularBuffer &buffer = m_unk_30[index];
    for (std::vector<unsigned int, core::SAllocator<unsigned int> >::iterator it = buffer.m_unk_C.begin(), end = buffer.m_unk_C.end(); it != end; ++it) {
        ISkinnedMesh *module = m_unk_24[*it].m_referenceCounted.get();
        if (module) {
            module->updateTechnique(0);
        }
    }
}

int CModularSkinnedMesh::getCategoryCount() const
{
    return m_instanceModularSkin->m_unk_0;
}

int CModularSkinnedMesh::getCategoryModuleCount(int category) const
{
    return m_instanceModularSkin->m_unk_4[category].m_moduleCount;
}

boost::intrusive_ptr<video::CMaterial> CModularSkinnedMesh::getMaterial(unsigned int index) const
{
    return m_unk_30[index].m_unk_4;
}

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CModularSkinnedMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    return m_unk_30[index].m_unk_8;
}

unsigned int CModularSkinnedMesh::getMeshBufferCount() const
{
    return m_unk_30.size();
}

const char *CModularSkinnedMesh::getCategoryName(int category) const
{
    if (category < m_instanceModularSkin->m_unk_0) {
        return m_instanceModularSkin->m_unk_4[category].m_name;
    }
    return 0;
}

boost::intrusive_ptr<scene::IMesh> CModularSkinnedMesh::clone() const
{
    return 0;
}

const core::aabbox3df &CModularSkinnedMesh::getBoundingBox() const
{
    if (m_unk_59) {
        const_cast<CModularSkinnedMesh *>(this)->computeBoundingBox();
    }
    return m_unk_40;
}

void CModularSkinnedMesh::computeBoundingBox()
{
    std::vector<SModule, core::SAllocator<SModule> >::iterator it = m_unk_24.begin();
    std::vector<SModule, core::SAllocator<SModule> >::iterator end = m_unk_24.end();
    for (; it != end; ++it) {
        if (it->m_referenceCounted) {
            m_unk_40 = it->m_referenceCounted->getBoundingBox();
            break;
        }
    }
    ++it;
    for (; it != end; ++it) {
        if (it->m_referenceCounted) {
            m_unk_40.addInternalBox(it->m_referenceCounted->getBoundingBox());
        }
    }
    m_unk_59 = false;
}

bool CModularSkinnedMesh::needOutputBuffer() const
{
    return m_unk_58;
}

int CModularSkinnedMesh::getType() const
{
    return 3;
}

int CModularSkinnedMesh::getCurrentModuleId(int category) const
{
    return m_unk_24[category].m_unk_0;
}

int IMesh::getVertexCount() const
{
    return getMeshBuffer(0)->getVertexStreams()->m_data;
}

}
}
