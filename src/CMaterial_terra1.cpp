// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CMaterial.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SAllocator.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SShaderParameterTypeInspection.h"
#include "globals.h"
#include "functions.h"

namespace glitch { namespace video {

namespace {

unsigned short getPassBindingCount(const IShader *shader)
{
    return (shader->m_parameterLists[1].m_count - shader->m_parameterLists[1].m_automaticCount)
         + (shader->m_parameterLists[0].m_count - shader->m_parameterLists[0].m_automaticCount);
}

unsigned int hashBytes(unsigned int hash, const unsigned char *data, unsigned int length)
{
    const unsigned char *end = data + length;
    for (; data != end; ++data)
        hash = hash * 13 + *data;
    return hash;
}

} // namespace

unsigned char CMaterial::getTechnique() const
{
    const unsigned char remapSet = m_stateWithoutRenderState.m_unk_3;
    int technique = m_stateWithoutRenderState.m_unk_0;
    const CMaterialRenderer *renderer = m_unk_4.get();
    const unsigned short rendererId = renderer->m_unk_C;
    const IVideoDriver *driver = renderer->m_videoDriver;
    const unsigned char *const *remapTable = reinterpret_cast<const unsigned char *const *>(driver->m_unk_E0);
    const char *const mgr = reinterpret_cast<const char *>(driver->m_unk_DC);
    if (remapTable) {
        const int *entry = *reinterpret_cast<const int *const *>(
            *reinterpret_cast<const char *const *>(mgr + 0x18)
            + rendererId * 8 + 4);
        const int base = entry[7]; // +0x1c
        if (base != -1) {
            technique = remapTable[remapSet][base + technique];
        }
    }
    return static_cast<unsigned char>(technique);
}

void CMaterial::updateParametersHashCode(unsigned char technique) const
{
    const CMaterialRenderer *renderer = m_unk_4.get();
    const unsigned char *values = &m_unk_14;
    const SRenderPass &pass = renderer->m_unk_18[technique].m_renderPass[0];
    const IShader *shader = pass.m_shader.get();
    const unsigned short *ids = static_cast<const unsigned short *>(pass.m_unk_24);
    const unsigned short *end = ids + getPassBindingCount(shader);

    unsigned int wideHash = 0;
    unsigned int narrowHash = 0;
    const unsigned char *const identityBytes = reinterpret_cast<const unsigned char *>(&core::IdentityMatrix);

    for (; ids != end; ++ids) {
        const unsigned short id = *ids;
        if (static_cast<short>(id) < 0)
            continue;
        const SShaderParameterDef *def = renderer->getParameterDef(id);
        const unsigned int count = def->m_arraySize;
        if (def->m_type == 2) {
            wideHash = hashBytes(wideHash, values + def->m_index, count * 4);
        } else if (def->m_type == 0xb || def->m_type == 0xf) {
            continue;
        } else if (def->m_valueType == 0xb) {
            const core::matrix4 *const *slots = reinterpret_cast<const core::matrix4 *const *>(values + def->m_index);
            const core::matrix4 *const *slotEnd = slots + count;
            for (; slots != slotEnd; ++slots) {
                if (*slots)
                    narrowHash = hashBytes(narrowHash, reinterpret_cast<const unsigned char *>(*slots), 0x44);
                else
                    narrowHash = hashBytes(narrowHash, identityBytes, 0x44);
            }
        } else {
            const unsigned int size = detail::SShaderParameterTypeInspection::ValueTypeSize[def->m_valueType] * count;
            narrowHash = hashBytes(narrowHash, values + def->m_index, size);
        }
    }

    m_unk_C[technique] = (narrowHash & 0xff)
        | (m_unk_C[technique] & 0xff000f00)
        | ((wideHash & 0xfff) << 12);
}

bool CMaterial::compare(unsigned char technique, unsigned char passCount, const CMaterial &other, unsigned char otherTechnique) const
{
    const CMaterialRenderer *thisRenderer = m_unk_4.get();
    const CMaterialRenderer *otherRenderer = other.m_unk_4.get();

    for (unsigned char p = 0; p != passCount; ++p) {
        int result = 0;
        const unsigned char *thisValues = &m_unk_14;
        const unsigned char *otherValues = &other.m_unk_14;
        const SRenderPass &passA = thisRenderer->m_unk_18[technique].m_renderPass[p];
        const IShader *shaderA = passA.m_shader.get();
        const SRenderPass &passB = otherRenderer->m_unk_18[otherTechnique].m_renderPass[p];
        const IShader *shaderB = passB.m_shader.get();

        if (shaderA->m_unk_2C < shaderB->m_unk_2C)
            return true;
        if (shaderA->m_unk_2C > shaderB->m_unk_2C)
            return false;

        const unsigned short *idsA = static_cast<const unsigned short *>(passA.m_unk_24);
        const unsigned short *idsB = static_cast<const unsigned short *>(passB.m_unk_24);
        const unsigned short *endA = idsA + getPassBindingCount(shaderA);

        for (; idsA != endA; ++idsA, ++idsB) {
            const unsigned short idA = *idsA;
            if (static_cast<short>(idA) < 0)
                continue;
            const unsigned short idB = *idsB;
            if (static_cast<short>(idB) < 0)
                continue;

            const SShaderParameterDef *defA = thisRenderer->getParameterDef(idA);
            const SShaderParameterDef *defB = otherRenderer->getParameterDef(idB);
            const unsigned int count = defA->m_arraySize;

            if (defA->m_type == 2) {
                const unsigned int *wordsA = reinterpret_cast<const unsigned int *>(thisValues + defA->m_index);
                const unsigned int *wordsB = reinterpret_cast<const unsigned int *>(otherValues + defB->m_index);
                const unsigned int *wordsEnd = wordsA + count;
                for (; wordsA != wordsEnd; ++wordsA, ++wordsB) {
                    if (*wordsA < *wordsB)
                        return true;
                    if (*wordsA > *wordsB)
                        return false;
                }
            } else if (result == 0) {
                if (defA->m_valueType == 0xb) {
                    const void *const *slotsA = reinterpret_cast<const void *const *>(thisValues + defA->m_index);
                    const void *const *slotsB = reinterpret_cast<const void *const *>(otherValues + defB->m_index);
                    const void *const *slotsEnd = slotsA + count;
                    for (; slotsA != slotsEnd; ++slotsA, ++slotsB) {
                        const void *matA = *slotsA ? *slotsA : &core::IdentityMatrix;
                        const void *matB = *slotsB ? *slotsB : &core::IdentityMatrix;
                        result = memcmp(matA, matB, 0x44);
                    }
                } else {
                    const unsigned int size = detail::SShaderParameterTypeInspection::ValueTypeSize[defA->m_valueType] * count;
                    result = memcmp(thisValues + defA->m_index, otherValues + defB->m_index, size);
                }
            }
        }

        const int stateDiff = static_cast<int>(*reinterpret_cast<const unsigned char *>(&passA))
                            - static_cast<int>(*reinterpret_cast<const unsigned char *>(&passB));
        if (stateDiff < 0)
            return true;
        if (stateDiff != 0)
            return false;
        if (result < 0)
            return true;
        if (result != 0)
            return false;
    }

    return false;
}

bool CMaterial::areParametersEqual(unsigned char technique, unsigned char passCount, const CMaterial &other, unsigned char otherTechnique) const
{
    const unsigned char *thisValues = &m_unk_14;
    const bool identityFlag = core::IdentityMatrix.definitelyIdentityMatrix;
    const unsigned char *otherValues = &other.m_unk_14;

    for (unsigned char p = 0; p < passCount; ++p) {
        const CMaterialRenderer *thisRenderer = m_unk_4.get();
        const SRenderPass &passA = thisRenderer->m_unk_18[technique].m_renderPass[p];
        const unsigned short *idsA = static_cast<const unsigned short *>(passA.m_unk_24);
        const CMaterialRenderer *otherRenderer = other.m_unk_4.get();
        const SRenderPass &passB = otherRenderer->m_unk_18[otherTechnique].m_renderPass[p];
        const unsigned short *idsB = static_cast<const unsigned short *>(passB.m_unk_24);
        const unsigned short *endA = idsA + ((passA.m_shader->m_parameterLists[1].m_count - passA.m_shader->m_parameterLists[1].m_automaticCount) + (passA.m_shader->m_parameterLists[0].m_count - passA.m_shader->m_parameterLists[0].m_automaticCount));

        for (; idsA != endA; ++idsA, ++idsB) {
            const unsigned short idA = *idsA;
            if (static_cast<short>(idA) < 0)
                continue;
            const unsigned short idB = *idsB;
            if (static_cast<short>(idB) < 0)
                continue;

            const SShaderParameterDef *defA = thisRenderer->getParameterDef(idA);
            const SShaderParameterDef *defB = otherRenderer->getParameterDef(idB);
            const unsigned char valueType = defA->m_valueType;
            if (defB->m_valueType != defA->m_valueType)
                return false;

            const unsigned int count = defA->m_arraySize;
            if (valueType == 0xb) {
                const core::matrix4 *const *slotsA = reinterpret_cast<const core::matrix4 *const *>(thisValues + defA->m_index);
                const core::matrix4 *const *slotsB = reinterpret_cast<const core::matrix4 *const *>(otherValues + defB->m_index);
                const core::matrix4 *const *slotsEnd = slotsA + count;
                for (; slotsA != slotsEnd; ++slotsA, ++slotsB) {
                    const core::matrix4 *matA = *slotsA;
                    if (matA) {
                        const core::matrix4 *matB = *slotsB;
                        if (matB) {
                            if (matA->definitelyIdentityMatrix && matB->definitelyIdentityMatrix)
                                continue;
                            for (int i = 0; i < 16; ++i) {
                                if (matA->M[i] != matB->M[i])
                                    return false;
                            }
                        } else {
                            if (matA->definitelyIdentityMatrix && identityFlag)
                                continue;
                            for (int i = 0; i < 16; ++i) {
                                if (matA->M[i] != core::IdentityMatrix.M[i])
                                    return false;
                            }
                        }
                    } else if (*slotsB) {
                        const core::matrix4 *matB = *slotsB;
                        if (matB->definitelyIdentityMatrix && identityFlag)
                            continue;
                        for (int i = 0; i < 16; ++i) {
                            if (matB->M[i] != core::IdentityMatrix.M[i])
                                return false;
                        }
                    }
                }
            } else {
                const unsigned int size = detail::SShaderParameterTypeInspection::ValueTypeSize[valueType] * count;
                if (memcmp(thisValues + defA->m_index, otherValues + defB->m_index, size) != 0)
                    return false;
            }
        }
    }

    return true;
}

CMaterial::~CMaterial()
{
    reinterpret_cast<detail::IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> > *>(this)->dropParameters();
    IVideoDriver *driver = m_unk_4->m_videoDriver;
    if (driver)
        driver->onMaterialDestroyed(this);
    core::detail::SSharedStringHeapEntry::SData *data = m_data;
    if (data && --data->m_unk_0 == 0)
        core::detail::SSharedStringHeapEntry::SData::release(data);
}

void CMaterial::updateHashCode(unsigned char technique) const
{
    const unsigned char current = getTechnique();
    const CMaterialRenderer *renderer = m_unk_4.get();
    if (renderer->m_unk_18[current].m_unk_4 >= 2) {
        m_unk_C[technique] = 0xffffffff;
    } else {
        if ((m_stateWithoutRenderState.m_unk_1 >> technique) & 1) {
            updateParametersHashCode(technique);
            renderer = m_unk_4.get();
        }
        const STechnique &tech = renderer->m_unk_18[technique];
        if (tech.m_unk_4 >= 2 || tech.m_renderPass->m_unk_30) {
            const unsigned int nibble = *reinterpret_cast<const unsigned char *>(m_unk_4->m_unk_18[technique].m_renderPass) & 0xf;
            m_unk_C[technique] = (m_unk_C[technique] & 0xfffff0ff) | (nibble << 8);
        }
    }
    const_cast<CMaterial *>(this)->m_stateWithoutRenderState.m_unk_2 &= ~(1u << technique);
}

CMaterial::CMaterial(
    const boost::intrusive_ptr<CMaterialRenderer> &renderer,
    const char *name,
    const SStateWithoutRenderState &state,
    const unsigned char *values,
    const detail::material::SRenderState *renderState)
    : m_unk_0(0)
    , m_unk_4(renderer)
{
    m_stateWithoutRenderState.m_unk_0 = state.m_unk_0;
    m_stateWithoutRenderState.m_unk_1 = state.m_unk_1;
    m_stateWithoutRenderState.m_unk_2 = state.m_unk_2;
    m_stateWithoutRenderState.m_unk_3 = state.m_unk_3;
    m_unk_C = 0;
    m_data = core::detail::SSharedStringHeapEntry::SData::get(name, true);
    if (m_data)
        ++m_data->m_unk_0;

    m_unk_C = reinterpret_cast<unsigned int *>(&m_unk_14 + renderer->m_unk_14);
    init(values, renderState, false);

    for (unsigned char i = 0, count = m_unk_4->m_unk_10; i != count; ++i) {
        const unsigned short shaderId = m_unk_4->m_unk_18[i].m_renderPass->m_shader->m_unk_2C;
        reinterpret_cast<unsigned char *>(&m_unk_C[i])[3] = ((shaderId & 0xff00) >> 8) ^ shaderId;
    }
}

CMaterial *CMaterial::allocateProcessBufferHeap(
    const boost::intrusive_ptr<CMaterialRenderer> &renderer,
    const char *name,
    const SStateWithoutRenderState &state,
    const unsigned char *values,
    const detail::material::SRenderState *renderState)
{
    const size_t size = renderer->m_unk_14 + sizeof(CMaterial) + renderer->m_unk_10 * sizeof(unsigned int);
    void *raw = core::allocProcessBuffer(static_cast<int>(size));
    if (raw) {
        if (!values)
            values = renderer->m_unk_24;
        new (raw) CMaterial(renderer, name, state, values, renderState);
    }
    return static_cast<CMaterial *>(raw);
}

CMaterial *CMaterial::cloneHeap(const char *name) const
{
    const unsigned char *values = &m_unk_14;
    const unsigned int valueSize = m_unk_4->m_unk_14;
    if (!name && m_data)
        name = reinterpret_cast<const char *>(&m_data->m_unk_4);
    return allocateProcessBufferHeap(
        m_unk_4,
        name,
        m_stateWithoutRenderState,
        values,
        reinterpret_cast<const detail::material::SRenderState *>(values + valueSize));
}

boost::intrusive_ptr<CMaterial> CMaterial::allocate(
    const boost::intrusive_ptr<CMaterialRenderer> &renderer,
    const char *name,
    const SStateWithoutRenderState &state,
    const unsigned char *values,
    const detail::material::SRenderState *renderState)
{
    boost::intrusive_ptr<CMaterial> result;
    const size_t size = renderer->m_unk_14 + sizeof(CMaterial) + renderer->m_unk_10 * sizeof(unsigned int);
    void *raw = new char[size];
    if (raw) {
        if (!values)
            values = renderer->m_unk_24;
        result = new (raw) CMaterial(renderer, name, state, values, renderState);
    }
    return result;
}

boost::intrusive_ptr<CMaterial> CMaterial::allocate(
    const boost::intrusive_ptr<CMaterialRenderer> &renderer,
    const char *name,
    unsigned char)
{
    const unsigned char *values = renderer->m_unk_24;
    SStateWithoutRenderState state;
    state.m_unk_0 = 0;
    state.m_unk_3 = false;
    state.m_unk_1 = 0xff;
    state.m_unk_2 = 0xff;
    return allocate(renderer, name, state, values, 0);
}

boost::intrusive_ptr<CMaterial> CMaterial::clone(const char *name) const
{
    const unsigned char *values = &m_unk_14;
    const unsigned int valueSize = m_unk_4->m_unk_14;
    if (!name && m_data)
        name = reinterpret_cast<const char *>(&m_data->m_unk_4);
    return allocate(
        m_unk_4,
        name,
        m_stateWithoutRenderState,
        values,
        reinterpret_cast<const detail::material::SRenderState *>(values + valueSize));
}

bool SColorf::equals(const SColorf &other, float tolerance) const
{
    return core::equals(m_unk_0, other.m_unk_0, tolerance)
        && core::equals(m_unk_4, other.m_unk_4, tolerance)
        && core::equals(m_unk_8, other.m_unk_8, tolerance)
        && core::equals(m_unk_C, other.m_unk_C, tolerance);
}

}} // namespace glitch::video
