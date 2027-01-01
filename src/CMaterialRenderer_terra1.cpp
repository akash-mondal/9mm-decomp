// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/SSharedString.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SShaderParameterBinding.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "functions.h"
#include <algorithm>
#include <memory>
#include <boost/iterator/indirect_iterator.hpp>
#include <boost/iterator/reverse_iterator.hpp>

namespace glitch { namespace video {

namespace {

const unsigned short GlobalParameterBit = 0x8000;

typedef std::list<STechnique, core::SProcessBufferAllocator<STechnique> > TechniqueList;

unsigned short getBindingCount(const IShader *shader)
{
    unsigned short count = 0;
    for (int stage = 0; stage < 2; ++stage)
        count += shader->m_parameterLists[stage].m_count - shader->m_parameterLists[stage].m_automaticCount;
    return count;
}

bool isTexture(int type)
{
    return type == 2 || type == 0x20;
}

unsigned char countTechniques(const TechniqueList &techniques)
{
    unsigned int count = 0;
    for (TechniqueList::const_iterator it = techniques.begin(); techniques.end() != it; ++it)
        ++count;
    return count;
}

} // namespace

unsigned short CMaterialRenderer::getParameterID(E_SHADER_PARAMETER_TYPE type, unsigned short first) const
{
    unsigned int result = 0xffff;
    for (unsigned short id = first; id < static_cast<unsigned short>(m_unk_E); ++id) {
        if (m_unk_20[id].m_type == type) {
            result = id;
            break;
        }
    }
    return result;
}

unsigned short CMaterialRenderer::getParameterID(const char *name, unsigned short first) const
{
    core::SSharedString sharedName(name, false);
    if (!(sharedName == static_cast<const char *>(0))) {
        unsigned short count = m_unk_E;
        for (unsigned short i = first; i < count; ++i) {
            const int id = i;
            const boost::intrusive_ptr<core::detail::SSharedStringHeapEntry::SData> &data = m_unk_20[id].m_data;
            if (sharedName.c_str() == (data ? reinterpret_cast<const char *>(&data->m_unk_4) : 0))
                return id;
        }
    }
    return 0xffff;
}

unsigned char CMaterialRenderer::getTechniqueID(const char *name) const
{
    core::SSharedString sharedName(name, false);
    if (!(sharedName == static_cast<const char *>(0))) {
        for (unsigned char id = 0; id != m_unk_10; ++id) {
            if (sharedName.c_str() == m_unk_18[id].m_unk_0.c_str())
                return id;
        }
    }
    return 0xff;
}

void CMaterialRenderer::setRenderState(unsigned char technique, unsigned char pass, const detail::renderpass::SRenderState &state)
{
    STechnique *techniques = m_unk_18;
    if (memcmp(&techniques[technique].m_renderPass[pass], &state, sizeof(state)) != 0) {
        static_cast<detail::renderpass::SRenderState &>(techniques[technique].m_renderPass[pass]) = state;
        techniques[technique].m_renderPass[pass].m_unk_30 = true;
    }
}

unsigned short CMaterialRenderer::getBindedLightCount(unsigned char technique, unsigned char passIndex) const
{
    const SRenderPass &pass = m_unk_18[technique].m_renderPass[passIndex];
    const unsigned short *ids = static_cast<const unsigned short *>(pass.m_unk_24);
    if (!ids)
        return 0;

    std::set<unsigned short, std::less<unsigned short>, core::SProcessBufferAllocator<unsigned short> > lights;
    for (int stage = 0; stage != 2; ++stage) {
        const IShader::SParameterList &list = pass.m_shader->m_parameterLists[stage];
        unsigned short count = list.m_count - list.m_automaticCount;
        const unsigned short *current = ids;
        for (int i = 0; i != count; ++i, ++current) {
            const unsigned short id = *current;
            if (id < m_unk_E && &m_unk_20[id] && m_unk_20[id].m_type == 0x11)
                lights.insert(*current);
        }
    }
    return static_cast<unsigned short>(lights.size());
}

CMaterialRenderer::CMaterialRenderer(
    IVideoDriver *driver,
    unsigned short id,
    const char *name,
    const detail::material_renderer_manager::STechniqueList &techniques,
    unsigned short passTotal,
    unsigned short parameterCount,
    const SShaderParameterDef *const *parameters,
    unsigned int valueBufferSize,
    unsigned short bindingCount,
    const unsigned short *bindingIds)
    : m_unk_0(0)
    , m_videoDriver(driver)
    , m_unk_8(0)
    , m_unk_C(id)
    , m_unk_E(parameterCount)
    , m_unk_10(countTechniques(reinterpret_cast<const TechniqueList &>(techniques)))
    , m_unk_11(true)
    , m_unk_14(valueBufferSize)
{
    const TechniqueList &list = reinterpret_cast<const TechniqueList &>(techniques);

    // everything lies behind the renderer in one block
    m_unk_18 = reinterpret_cast<STechnique *>(this + 1);
    m_unk_20 = reinterpret_cast<SShaderParameterDef *>(m_unk_18 + m_unk_10);
    m_unk_24 = reinterpret_cast<unsigned char *>(m_unk_20 + m_unk_E);
    SRenderPass *passes = reinterpret_cast<SRenderPass *>(const_cast<unsigned char *>(m_unk_24) + m_unk_14);
    m_unk_1C = passes;

    STechnique *technique = m_unk_18;
    unsigned short *ids = 0;
    if (bindingCount)
        ids = reinterpret_cast<unsigned short *>(passes + passTotal);

    for (TechniqueList::const_iterator it = list.begin(); list.end() != it; ++it, ++technique) {
        unsigned char passCount = it->m_unk_4;
        for (unsigned char p = 0; p != passCount; ++p) {
            SRenderPass *target = &passes[p];
            const SRenderPass &source = it->m_renderPass[p];
            const unsigned short count = getBindingCount(source.m_shader.get());
            SShaderParameterBinding *records;
            unsigned short *nextIds;
            unsigned short otherCount;
            unsigned short textureCount;
            if (source.m_unk_24) {
                memcpy(ids, bindingIds, count * sizeof(unsigned short));
                records = reinterpret_cast<SShaderParameterBinding *>(ids + count);

                const unsigned short *currentId = ids;
                SShaderParameterBinding *record = records;
                for (int stage = 0; stage < 2; ++stage) {
                    const IShader::SParameterList &parameterList = source.m_shader->m_parameterLists[stage];
                    unsigned short i = parameterList.m_automaticCount;
                    unsigned short end = parameterList.m_count;
                    for (; i < end; ++i, ++record, ++currentId) {
                        const unsigned short parameterId = *currentId;
                        record->m_unk_2 = parameterId;
                        record->m_unk_0 = (stage << 15) | i;
                        if (parameterId & GlobalParameterBit)
                            driver->m_globalMaterialParameterManager->grabInternal(parameterId & ~GlobalParameterBit);
                    }
                }
                nextIds = reinterpret_cast<unsigned short *>(record);

                // order: values, then textures and lights, then the global parameters
                core::SScopedProcessArray<SShaderParameterBinding> sorted(count);
                SShaderParameterBinding *textureEnd = sorted.get();
                SShaderParameterBinding *globalBegin = sorted.get() + count;
                SShaderParameterBinding *otherEnd = records;
                for (const SShaderParameterBinding *current = records, *end = records + count; current != end; ++current) {
                    if (current->m_unk_2 & GlobalParameterBit) {
                        --globalBegin;
                        const unsigned int globalId = current->m_unk_2 & ~GlobalParameterBit;
                        globalBegin->m_unk_2 = globalId;
                        const unsigned int bits = current->m_unk_0;
                        const unsigned short stage = bits >> 15;
                        const unsigned int index = bits & 0x7fff;
                        globalBegin->m_unk_0 = (stage << 15) | index;
                    } else {
                        const unsigned short type = parameters[current->m_unk_2]->m_type;
                        if (isTexture(type) || type == 0x11)
                            *textureEnd++ = *current;
                        else
                            *otherEnd++ = *current;
                    }
                }
                otherCount = otherEnd - records;
                textureCount = textureEnd - sorted.get();
                memcpy(otherEnd, sorted.get(), textureCount * sizeof(SShaderParameterBinding));
                otherEnd += textureCount;
                std::copy(boost::make_reverse_iterator(sorted.get() + count), boost::make_reverse_iterator(globalBegin), otherEnd);
                bindingIds += count;
            } else {
                nextIds = ids;
                otherCount = 0;
                textureCount = 0;
                records = 0;
            }
            void *boundIds = 0;
            if (source.m_unk_24)
                boundIds = ids;
            new (target) SRenderPass(source, boundIds, records, otherCount, textureCount);
            ids = nextIds;
        }
        new (technique) STechnique(it->m_unk_0, it->m_unk_4, passes);
        passes += it->m_unk_4;
    }

    std::uninitialized_copy(boost::make_indirect_iterator(parameters), boost::make_indirect_iterator(parameters + parameterCount), m_unk_20);

    if (m_unk_14)
        memset(const_cast<unsigned char *>(m_unk_24), 0, m_unk_14);

    char *nameBuffer = reinterpret_cast<char *>(passes) + (bindingCount * 3 + 1) / 2 * 4;
    m_unk_8 = nameBuffer;
    strcpy(nameBuffer, name);
}

CMaterialRenderer::~CMaterialRenderer()
{
    reinterpret_cast<detail::IMaterialParameters<CMaterialRenderer, ISharedMemoryBlockHeader<CMaterialRenderer> > *>(this)->dropParameters();

    unsigned char techniqueCount = m_unk_10;
    for (unsigned char t = 0; t != techniqueCount; ++t) {
        unsigned char passCount = m_unk_18[t].m_unk_4;
        const STechnique &technique = m_unk_18[t];
        for (unsigned char p = 0; p != passCount; ++p) {
            SRenderPass &pass = technique.m_renderPass[p];
            if (m_videoDriver) {
                const unsigned short *id = static_cast<const unsigned short *>(pass.m_unk_24);
                const unsigned short count = getBindingCount(pass.m_shader.get());
                for (const unsigned short *end = id + count; id != end; ++id) {
                    if (*id & GlobalParameterBit)
                        m_videoDriver->m_globalMaterialParameterManager->dropInternal(*id & ~GlobalParameterBit);
                }
            }
            pass.~SRenderPass();
        }
    }

    std::_Destroy(m_unk_18, m_unk_18 + m_unk_10);
    std::_Destroy(m_unk_20, m_unk_20 + m_unk_E);
}

boost::intrusive_ptr<CMaterialRenderer> CMaterialRenderer::allocate(
    IVideoDriver *driver,
    unsigned short id,
    const char *name,
    const detail::material_renderer_manager::STechniqueList &techniques,
    unsigned short parameterCount,
    const SShaderParameterDef *const *parameters,
    unsigned int valueBufferSize,
    unsigned short bindingCount,
    const unsigned short *bindingIds)
{
    boost::intrusive_ptr<CMaterialRenderer> result;
    const TechniqueList &list = reinterpret_cast<const TechniqueList &>(techniques);
    const size_t nameLen = strlen(name);
    const size_t techniqueCount = list.size();

    unsigned short passTotal = 0;
    for (TechniqueList::const_iterator it = list.begin(); list.end() != it; ++it)
        passTotal += it->m_unk_4;

    const size_t totalSize = nameLen + 0x29
        + parameterCount * sizeof(SShaderParameterDef)
        + valueBufferSize
        + (((bindingCount * 3 + 1) >> 1) * 4)
        + techniqueCount * sizeof(STechnique)
        + passTotal * sizeof(SRenderPass);

    char *raw = new char[totalSize];
    if (raw) {
        boost::intrusive_ptr<CMaterialRenderer> tmp(
            new (raw) CMaterialRenderer(driver, id, name, techniques, passTotal, parameterCount, parameters, valueBufferSize, bindingCount, bindingIds),
            true);
        result.swap(tmp);
    }
    return result;
}

}} // namespace glitch::video
