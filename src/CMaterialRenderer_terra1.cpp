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

namespace glitch { namespace video {

namespace {

typedef std::list<STechnique, core::SProcessBufferAllocator<STechnique> > TechniqueList;

unsigned short getBindingCount(const IShader *shader)
{
    return (shader->m_parameterLists[1].m_count - shader->m_parameterLists[1].m_automaticCount)
         + (shader->m_parameterLists[0].m_count - shader->m_parameterLists[0].m_automaticCount);
}

} // namespace

unsigned short CMaterialRenderer::getParameterID(E_SHADER_PARAMETER_TYPE type, unsigned short first) const
{
    unsigned int result = 0xffff;
    for (unsigned short id = first; id < m_unk_E; ++id) {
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
        for (unsigned short id = first; id < m_unk_E; ++id) {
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
        for (unsigned char id = 0; id < m_unk_10; ++id) {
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
    for (int stage = 0; stage < 2; ++stage) {
        const IShader::SParameterList &list = pass.m_shader->m_parameterLists[stage];
        const unsigned short count = list.m_count - list.m_automaticCount;
        const unsigned short *current = ids;
        for (unsigned short i = 0; i < count; ++i, ++current) {
            const unsigned short id = *current;
            if (id < m_unk_E && &m_unk_20[id] && m_unk_20[id].m_type == 0x11)
                lights.insert(id);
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
    , m_unk_10(0)
    , m_unk_11(true)
    , m_unk_14(valueBufferSize)
    , m_unk_18(0)
    , m_unk_1C(0)
    , m_unk_20(0)
    , m_unk_24(0)
{
    const TechniqueList &list = reinterpret_cast<const TechniqueList &>(techniques);
    unsigned char techniqueCount = 0;
    for (TechniqueList::const_iterator it = list.begin(); it != list.end(); ++it)
        ++techniqueCount;

    m_unk_10 = techniqueCount;
    STechnique *techOut = reinterpret_cast<STechnique *>(this + 1);
    m_unk_18 = techOut;
    SShaderParameterDef *paramOut = reinterpret_cast<SShaderParameterDef *>(techOut + techniqueCount);
    m_unk_20 = paramOut;
    unsigned char *valuesOut = reinterpret_cast<unsigned char *>(paramOut + m_unk_E);
    m_unk_24 = valuesOut;
    SRenderPass *passOut = reinterpret_cast<SRenderPass *>(valuesOut + m_unk_14);
    m_unk_1C = passOut;

    unsigned short *idCursor = 0;
    if (bindingCount)
        idCursor = reinterpret_cast<unsigned short *>(passOut + passTotal);

    const unsigned short *srcIds = bindingIds;
    for (TechniqueList::const_iterator it = list.begin(); it != list.end(); ++it) {
        const STechnique &srcTech = *it;
        SRenderPass *techPassStart = passOut;
        for (unsigned char p = 0; p < srcTech.m_unk_4; ++p) {
            const SRenderPass &srcPass = srcTech.m_renderPass[p];
            unsigned short *myIds = 0;
            SShaderParameterBinding *records = 0;
            unsigned short otherCount = 0;
            unsigned short frontCount = 0;
            if (srcPass.m_unk_24) {
                const unsigned short count = getBindingCount(srcPass.m_shader.get());
                myIds = idCursor;
                records = reinterpret_cast<SShaderParameterBinding *>(idCursor + count);
                memcpy(myIds, srcIds, count * sizeof(unsigned short));

                const unsigned short *idRead = myIds;
                SShaderParameterBinding *recWrite = records;
                for (int stage = 0; stage < 2; ++stage) {
                    const IShader::SParameterList &plist = srcPass.m_shader->m_parameterLists[stage];
                    const unsigned short stageBit = static_cast<unsigned short>(stage << 15);
                    for (unsigned short idx = plist.m_automaticCount; idx < plist.m_count; ++idx) {
                        const unsigned short matId = *idRead++;
                        recWrite->m_unk_0 = stageBit | idx;
                        recWrite->m_unk_2 = matId;
                        if (matId & 0x8000)
                            driver->m_globalMaterialParameterManager->grabInternal(matId & 0x7fff);
                        ++recWrite;
                    }
                }

                idCursor = reinterpret_cast<unsigned short *>(recWrite);

                core::SScopedProcessArray<SShaderParameterBinding> scratch(count);
                SShaderParameterBinding *frontWrite = scratch.get();
                SShaderParameterBinding *backWrite = scratch.get() + count;
                SShaderParameterBinding *otherWrite = records;
                for (SShaderParameterBinding *cur = records; cur != records + count; ++cur) {
                    if (cur->m_unk_2 & 0x8000) {
                        --backWrite;
                        backWrite->m_unk_0 = cur->m_unk_0;
                        backWrite->m_unk_2 = cur->m_unk_2 & 0x7fff;
                    } else {
                        const unsigned short ptype = parameters[cur->m_unk_2]->m_type;
                        if (ptype == 2 || ptype == 0x20 || ptype == 0x11) {
                            *frontWrite++ = *cur;
                        } else {
                            *otherWrite++ = *cur;
                        }
                    }
                }
                otherCount = static_cast<unsigned short>(otherWrite - records);
                frontCount = static_cast<unsigned short>(frontWrite - scratch.get());
                memcpy(otherWrite, scratch.get(), frontCount * sizeof(SShaderParameterBinding));

                SShaderParameterBinding *backRead = scratch.get() + count;
                int backCount = static_cast<int>(backRead - backWrite);
                SShaderParameterBinding *backDest = otherWrite + frontCount;
                while (backCount > 0) {
                    *backDest++ = *--backRead;
                    --backCount;
                }
                srcIds += count;
            }
            if (passOut) {
                new (passOut) SRenderPass(srcPass.getRenderState(), srcPass.m_shader, myIds);
                passOut->m_buffer = records;
                passOut->m_unk_2C = otherCount;
                passOut->m_unk_2E = frontCount;
                passOut->m_unk_30 = true;
            }
            ++passOut;
        }
        if (techOut)
            new (techOut) STechnique(srcTech.m_unk_0, srcTech.m_unk_4, techPassStart);
        ++techOut;
    }

    SShaderParameterDef *defOut = m_unk_20;
    for (unsigned short i = 0; i < parameterCount; ++i) {
        if (defOut)
            new (defOut) SShaderParameterDef(*parameters[i]);
        ++defOut;
    }

    if (m_unk_14)
        memset(const_cast<unsigned char *>(m_unk_24), 0, m_unk_14);

    char *nameOut = reinterpret_cast<char *>(passOut) + (((bindingCount * 3 + 1) >> 1) * 4);
    m_unk_8 = nameOut;
    strcpy(nameOut, name);
}

CMaterialRenderer::~CMaterialRenderer()
{
    reinterpret_cast<detail::IMaterialParameters<CMaterialRenderer, ISharedMemoryBlockHeader<CMaterialRenderer> > *>(this)->dropParameters();

    for (unsigned char t = 0; t < m_unk_10; ++t) {
        const STechnique &tech = m_unk_18[t];
        for (unsigned char p = 0; p < tech.m_unk_4; ++p) {
            SRenderPass &pass = tech.m_renderPass[p];
            if (m_videoDriver) {
                const unsigned short *ids = static_cast<const unsigned short *>(pass.m_unk_24);
                const unsigned short count = getBindingCount(pass.m_shader.get());
                for (unsigned short i = 0; i < count; ++i) {
                    if (ids[i] & 0x8000)
                        m_videoDriver->m_globalMaterialParameterManager->dropInternal(ids[i] & 0x7fff);
                }
            }
            if (pass.m_shader)
                pass.m_shader->drop();
        }
    }

    for (unsigned char t = 0; t < m_unk_10; ++t)
        m_unk_18[t].~STechnique();

    for (unsigned short i = 0; i < m_unk_E; ++i)
        m_unk_20[i].~SShaderParameterDef();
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
        result = boost::intrusive_ptr<CMaterialRenderer>(
            new (raw) CMaterialRenderer(driver, id, name, techniques, passTotal, parameterCount, parameters, valueBufferSize, bindingCount, bindingIds),
            true);
    }
    return result;
}

}} // namespace glitch::video
