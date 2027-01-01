// glitch/video/CMaterialRendererManager.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define SIDED_COLLECTION_BODIES // this file creates the collection of the renderers
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/io/CMemoryReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/CGLSLShaderManager.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CNullShaderManager.h"
#include "glitch/video/IBatchBaker.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SRenderState.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SShaderParameterTypeInspection.h"
#include "glitch/video/detail/material_renderer_manager.h"
#include "glitch/video/detail/renderpass/SRenderState.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/createUniqueName.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"
#include "glitch/core/detail/sidedcollection/SEmptyProperties.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ICodeShaderManager.h"
#include "glitch/video/IShaderCode.h"
#include "glitch/video/IShaderManager.h"
#include "glitch/video/ITexture.h"

template struct glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::CMaterialRenderer>, unsigned short, false, glitch::video::detail::materialrenderermanager::SProperties, glitch::core::detail::sidedcollection::SValueTraits>;

namespace glitch { namespace core { namespace detail {

// the "Invalid" objects of the other collections of the driver
template boost::intrusive_ptr<video::IShader> SIDedCollection<boost::intrusive_ptr<video::IShader>, unsigned short, false, video::detail::shadermanager::SShaderProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::ITexture> SIDedCollection<boost::intrusive_ptr<video::ITexture>, unsigned short, false, video::detail::texturemanager::STextureProperties, sidedcollection::SValueTraits>::Invalid;
template video::SShaderParameterDef SIDedCollection<video::SShaderParameterDef, unsigned short, false, video::detail::globalmaterialparametermanager::SPropeties, video::detail::globalmaterialparametermanager::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::IShaderCode> SIDedCollection<boost::intrusive_ptr<video::IShaderCode>, unsigned short, false, sidedcollection::SEmptyProperties, sidedcollection::SValueTraits>::Invalid;

}}}

namespace glitch {

namespace core {

inline SSharedString &SSharedString::operator=(const char *text)
{
    m_data = detail::SSharedStringHeapEntry::SData::get(text, true);
    return *this;
}

inline bool operator==(const SSharedString &a, const char *b)
{
    if (!b)
        return a.c_str() == 0;
    return strcmp(a.c_str(), b) == 0;
}

}

namespace video {

using core::SScopedEnableProcessBufferHeapExcess;

namespace {

// a texture parameter of a pass
struct SPassIdentifier {
    SPassIdentifier(unsigned char technique, unsigned char pass, unsigned char texture) : m_technique(technique), m_pass(pass), m_texture(texture), m_unused(0) {}
    bool operator<(const SPassIdentifier &other) const { return memcmp(this, &other, sizeof(*this)) < 0; }

    unsigned char m_technique;
    unsigned char m_pass;
    unsigned char m_texture;
    unsigned char m_unused;
};

// a parameter that gets the id of the texture of the same number
struct STextureParameterUser {
    STextureParameterUser(const SPassIdentifier &texture, unsigned short *id) : m_texture(texture), m_id(id) {}

    SPassIdentifier m_texture;
    unsigned short *m_id;
};

inline bool isLightComponent(int type)
{
    if (type <= ESPT_LIGHT)
        return false;
    return type <= ESPT_LIGHT_CONE_ANGLES;
}
// a light goes with each of its components
inline bool isCompatibleParameter(int type, int component)
{
    return (type == ESPT_LIGHT && isLightComponent(component)) || type == component;
}
inline bool isFogComponent(int type)
{
    if (type < ESPT_FOG_DENSITY)
        return false;
    return type <= ESPT_FOG_COLOR;
}
inline bool isLightParameter(int type) { return isLightComponent(type) || type == ESPT_LIGHT; }
inline bool isAutomaticParameter(int type) { return type >= ESPT_POINT_SIZE && type <= ESPT_TIME; }
inline bool isBindableParameter(int type) { return !isAutomaticParameter(type) && type != ESPT_TEXTURE_BIAS; }

}

const STechnique *CMaterialRendererManager::getTechnique(STemporaryID id) const
{
    return m_creationState && id.getTechnique() ? id.getTechnique() : 0;
}

bool CMaterialRendererManager::isCreatingTechnique(const char *message) const
{
    if (m_creationState) {
        if (!(m_creationState->m_sharedString == 0))
            return true;
        if (message)
            os::Printer::log(message, ELOGL_3);
    }
    return false;
}

boost::intrusive_ptr<IShader> CMaterialRendererManager::createPinkWireFrameShader()
{
    const int type = m_videoDriver->getDriverType();
    boost::intrusive_ptr<IShader> shader;
    if (type & 7) {
        // no shaders with the fixed pipeline
    } else if (type & 0x18) {
        static char vertexShader[] =
            "attribute highp   vec4 Vertex;\n"
            "uniform   mediump mat4 WorldViewProjectionMatrix;\n"
            "void main(void)\n"
            "{\n"
            "    gl_Position = WorldViewProjectionMatrix * Vertex;\n"
            "}\n";
        static char fragmentShader[] =
            "void main(void)\n"
            "{\n"
            "    gl_FragColor = vec4(0.8, 0.3, 0.5, 1.0);\n"
            "}\n";
        CGLSLShaderManager *manager = static_cast<CGLSLShaderManager *>(m_videoDriver->m_shaderManager.get());
        io::CMemoryReadFile vertexFile(vertexShader, sizeof(vertexShader) - 1, "PinkBadShaderVS.glsl", false);
        io::CMemoryReadFile fragmentFile(fragmentShader, sizeof(fragmentShader) - 1, "PinkBadShaderFS.glsl", false);
        shader = manager->createShader("Pink Bad Shader", "PinkBadShaderVS.glsl", "", "PinkBadShaderFS.glsl", "", &vertexFile, &fragmentFile);
    } else if (type & 0x60) {
    } else if (type & 0x300) {
    } else if (type == 0x800) {
    } else if (type == 0) {
        shader = static_cast<CNullShaderManager *>(m_videoDriver->m_shaderManager.get())->createShader("Pink Bad Shader");
    }
    return shader;
}

CMaterialRendererManager::CMaterialRendererManager(IVideoDriver *driver)
    : m_videoDriver(driver), m_unk_88(0), m_creationState(0), m_unk_94(0xffff)
{
    memset(m_unk_2C, -1, sizeof(m_unk_2C));
    m_unk_84 = 0;
    m_unk_80 = 0;
}

bool CMaterialRendererManager::beginMaterialRenderer(const char *name, bool exactName)
{
    m_unk_94 = 0xffff;
    if (read_again(m_creationState)) {
        os::Printer::log("Trying to create a newly material renderer while already creating one", ELOGL_3);
        return false;
    }
    char *ownName;
    if (exactName) {
        m_unk_94 = getId(name);
        if (m_unk_94 != 0xffff) {
            os::Printer::log("Material renderer name exists already", name, ELOGL_1);
            return false;
        }
        SScopedEnableProcessBufferHeapExcess excess(true);
        ownName = static_cast<char *>(core::allocProcessBuffer(strlen(name) + 1));
        strcpy(ownName, name);
    } else {
        if (!name)
            name = "MaterialRenderer";
        SScopedEnableProcessBufferHeapExcess excess(true);
        ownName = core::detail::createUniqueName(name, 1015, SHasMaterialRendererName(this));
        if (!ownName) {
            os::Printer::log("Could not generate a unique material name", ELOGL_3);
            return false;
        }
    }
    m_creationState = static_cast<SCreationState *>(core::allocProcessBuffer(sizeof(SCreationState)));
    new (m_creationState) SCreationState(ownName);
    return true;
}

CMaterialRendererManager::STemporaryID CMaterialRendererManager::getTechniqueID(const char *name) const
{
    return STemporaryID(m_creationState ? m_creationState->findTechnique(name) : 0);
}

void CMaterialRendererManager::clearCreationState()
{
    m_creationState->~SCreationState();
    core::releaseProcessBuffer(m_creationState);
    m_creationState = 0;
}

bool CMaterialRendererManager::bindParameter(const SShaderParameterDef *def, unsigned short globalID, E_SHADER_PARAMETER_TYPE type, SRenderPass &pass, unsigned short shaderParameter, E_SHADER_STAGE stage)
{
    const IShader *shader = pass.m_shader.get();
    const unsigned short count = shader->m_parameterLists[stage].m_count;
    const unsigned short paramCopy = shaderParameter;
    if (paramCopy >= count) {
        os::Printer::log("invalid shader parameter id", ELOGL_3);
        return false;
    }
    const SShaderParameterDef &shaderDef = shader->m_parameterLists[stage].m_parameters[paramCopy];
    if (shaderDef.getType() == ESPT_TEXTURE && def->getType() != ESPT_TEXTURE && def->getType() != ESPT_255) {
        os::Printer::log("texture parameter type mismatch", ELOGL_3);
        return false;
    }
    if (!isCompatibleParameter(def->getType(), type)) {
        os::Printer::log("invalid subtype", ELOGL_3);
        return false;
    }
    if (!isBindableParameter(type) || (def->getType() == ESPT_255 && !isBindableParameter(shaderDef.getType()))) {
        os::Printer::log("parameter type is not bindable", ELOGL_3);
        return false;
    }
    if (type != ESPT_255 && shaderDef.getType() != type) {
        if (guessShaderParameterType(shaderDef.m_data ? reinterpret_cast<const char *>(&shaderDef.m_data->m_unk_4) : 0) != shaderDef.m_type) {
            os::Printer::log("subtype mismatch with shader parameter type", ELOGL_3);
            return false;
        }
        boost::intrusive_ptr<IShader> ownShader = m_videoDriver->m_shaderManager->get(shader->m_unk_2C);
        SShaderParameterDef &ownDef = ownShader->m_parameterLists[stage].m_parameters[shaderParameter];
        const SShaderParameterDef newDef(reinterpret_cast<const core::SSharedString &>(ownDef.m_data), type, ownDef.m_valueType, ownDef.m_arraySize, ownDef.m_index, ownDef.m_subID);
        ownDef = newDef;
    }
    if (def->m_valueType != ESPVT_255 && !(isLightParameter(shaderDef.m_type) && def->m_valueType == ESPVT_LIGHT)
        && !(detail::SShaderParameterTypeInspection::Convertions[shaderDef.m_valueType] & (1 << def->m_valueType))) {
        os::Printer::log("parameter value type mismatch", ELOGL_3);
        return false;
    }
    if (def->m_arraySize != 0xffffffff && def->m_arraySize != shaderDef.m_arraySize) {
        os::Printer::log("parameter array size mismatch", ELOGL_3);
        return false;
    }

    unsigned short binding = 0;
    for (int i = 0; stage > i; ++i)
        binding += shader->m_parameterLists[i].m_count - shader->m_parameterLists[i].m_automaticCount;
    shaderParameter -= shader->m_parameterLists[stage].m_automaticCount;
    binding += shaderParameter;

    SCreationState::SBinding &bound = static_cast<SCreationState::SBinding *>(pass.m_unk_24)[binding];
    if (!bound.m_unk_0 && bound.m_parameter) {
        SCreationState::SParameterDef *previous = bound.m_parameter;
        --previous->m_unk_18;
        if (previous->m_unk_18 == 0)
            previous->m_subID = 0xff;
        bound.m_parameter = 0;
    }
    bound.m_unk_0 = globalID != 0xffff;
    if (bound.m_unk_0) {
        bound.m_globalID = globalID;
    } else {
        SCreationState::SParameterDef *parameter = static_cast<SCreationState::SParameterDef *>(const_cast<SShaderParameterDef *>(def));
        bound.m_parameter = parameter;
        ++parameter->m_unk_18;
        parameter->m_subID = shaderDef.m_subID;
    }
    return true;
}

bool CMaterialRendererManager::bindGlobalParameter(unsigned short globalID, E_SHADER_PARAMETER_TYPE type, STemporaryID techniqueID, unsigned char pass, unsigned short shaderParameter, E_SHADER_STAGE stage)
{
    const SShaderParameterDef &def = m_videoDriver->m_globalMaterialParameterManager->get(globalID);
    if (!def.m_data) {
        os::Printer::log("invalid global parameter", ELOGL_3);
        return false;
    }
    STechnique *technique = techniqueID.getTechnique();
    if (!technique) {
        os::Printer::log("invalid technique", ELOGL_3);
        return false;
    }
    if (pass >= technique->m_unk_4) {
        os::Printer::log("invalid pass", ELOGL_3);
        return false;
    }
    SRenderPass &renderPass = technique->m_renderPass[pass];
    if (!renderPass.m_shader) {
        os::Printer::log("no shader in render pass", ELOGL_3);
        return false;
    }
    return bindParameter(&def, globalID, type, renderPass, shaderParameter, stage);
}

bool CMaterialRendererManager::bindGlobalParameter(unsigned short globalID, STemporaryID techniqueID, unsigned char pass, unsigned short shaderParameter, E_SHADER_STAGE stage)
{
    const SShaderParameterDef &def = m_videoDriver->m_globalMaterialParameterManager->get(globalID);
    if (!def.m_data) {
        os::Printer::log("invalid global parameter", ELOGL_3);
        return false;
    }
    E_SHADER_PARAMETER_TYPE type = static_cast<E_SHADER_PARAMETER_TYPE>(def.m_type);
    if (def.m_type == ESPT_LIGHT) {
        // the part of the light that the shader wants
        if (!techniqueID.getTechnique()) {
            os::Printer::log("invalid technique", ELOGL_3);
            return false;
        }
        if (pass < techniqueID.getTechnique()->m_unk_4 && techniqueID.getTechnique()->m_renderPass[pass].m_shader) {
            const IShader::SParameterList &list = techniqueID.getTechnique()->m_renderPass[pass].m_shader->m_parameterLists[stage];
            if (shaderParameter >= list.m_count) {
                os::Printer::log("invalib global bind parameters", ELOGL_3);
                return false;
            }
            type = static_cast<E_SHADER_PARAMETER_TYPE>(list.m_parameters[shaderParameter].m_type);
        } else {
            os::Printer::log("invalib global bind parameters", ELOGL_3);
            return false;
        }
    }
    return bindGlobalParameter(globalID, type, techniqueID, pass, shaderParameter, stage);
}

bool CMaterialRendererManager::bindParameter(STemporaryID parameterID, E_SHADER_PARAMETER_TYPE type, STemporaryID techniqueID, unsigned char pass, unsigned short shaderParameter, E_SHADER_STAGE stage)
{
    if (m_creationState && parameterID.m_value && techniqueID.m_value) {
        if (pass >= techniqueID.getTechnique()->m_unk_4) {
            os::Printer::log("invalid pass", ELOGL_3);
            return false;
        }
        return bindParameter(parameterID.getParameter(), 0xffff, type, techniqueID.getTechnique()->m_renderPass[pass], shaderParameter, stage);
    }
    return false;
}

bool CMaterialRendererManager::beginTechnique(const char *name, bool exactName)
{
    if (!m_creationState) {
        os::Printer::log("Trying to create a technique with no renderer in construction", ELOGL_3);
        return false;
    }
    if (!(m_creationState->m_sharedString == 0)) {
        os::Printer::log("Trying to create a technique while already creating one", ELOGL_3);
        return false;
    }
    if (m_creationState->m_unk_25 >= 8) {
        os::Printer::logf(static_cast<ELOG_LEVEL>(5), "creating material renderer %s: can not add technique %s, maximum number of techniques reached (%d)", m_creationState->m_unk_0, name, m_creationState->m_unk_25);
        return false;
    }
    if (name && !*name) {
        if (m_creationState->m_sharedString == 0)
            os::Printer::log("Empty technique name", ELOGL_3);
        return false;
    }
    if (exactName) {
        if (m_creationState->findTechnique(name)) {
            os::Printer::log("Technique name exists already in material renderer under construction", ELOGL_3);
            return false;
        }
        m_creationState->m_sharedString = name;
        return true;
    }
    if (!name)
        name = "Technique";
    SScopedEnableProcessBufferHeapExcess excess(true);
    char *uniqueName = core::detail::createUniqueName(name, 1015, SCreationState::SHasTechniqueName(this));
    m_creationState->m_sharedString = uniqueName;
    core::releaseProcessBuffer(uniqueName);
    if (m_creationState->m_sharedString == 0) {
        os::Printer::log("Could not generate a unique technique name within material renderer under construction", ELOGL_3);
        return false;
    }
    return true;
}

void CMaterialRendererManager::removeAllBatchBaker()
{
    for (std::map<unsigned int, IBatchBaker *, std::less<unsigned int>, core::SAllocator<std::pair<const unsigned int, IBatchBaker *> > >::iterator it = BakerMap.begin(); it != BakerMap.end(); ++it)
        it->second->drop();
    BakerMap.clear();
    for (Names::const_iterator it = m_names.begin(); it != m_names.end(); ++it) {
        boost::intrusive_ptr<CMaterialRenderer> renderer = getMaterialRenderer(it->second.m_id);
        for (unsigned char i = 0; i < renderer->m_unk_10; ++i) {
            const STechnique &technique = renderer->m_unk_18[i];
            const core::SSharedString name = technique.m_unk_0;
            const unsigned char count = technique.m_unk_4;
            const SRenderPass *pass = technique.m_renderPass;
            for (unsigned char j = 0; j != count; ++j) {
                pass->m_shader->removeBatchBaker();
                ++pass;
            }
        }
    }
    m_videoDriver->removeBatchBaker();
}

boost::intrusive_ptr<CMaterial> CMaterialRendererManager::getMaterialInstance(unsigned short id, bool reset)
{
    boost::intrusive_ptr<CMaterial> material;
    if (id == 0xffff)
        return material;
    detail::materialrenderermanager::SProperties &properties = m_entries[id].m_name->second;
    material = properties.m_unk_0;
    if (material) {
        if (reset)
            material->reset(0);
        return material;
    }
    material = CMaterial::allocate(getMaterialRenderer(id), 0, 0);
    properties.m_unk_0 = material;
    return material;
}

unsigned int CMaterialRendererManager::createMaterialRenderer(E_MATERIAL_TYPE type)
{
    if (m_unk_2C[type] == 0xffff) {
        collada::CColladaDatabase database("DefaultEffects.bdae", &collada::CColladaDatabase::DefaultFactory);
        for (int i = 0; i < EMT_COUNT; ++i) {
            if (m_unk_2C[i] != 0xffff)
                continue;
            const char *name = getStringsInternal(static_cast<E_MATERIAL_TYPE *>(0))[i];
            if (strcmp("**** TODO ****", name) == 0)
                continue;
            boost::intrusive_ptr<CMaterialRenderer> renderer = database.constructEffect(m_videoDriver, getStringsInternal(static_cast<E_MATERIAL_TYPE *>(0))[i], 0);
            const CMaterialRenderer *r = renderer.get();
            const unsigned short id = r->m_unk_C;
            m_unk_2C[i] = id;
            m_entries[id].m_name->second.m_unk_8 = i;
        }
    }
    return m_unk_2C[type];
}

boost::intrusive_ptr<CMaterial> CMaterialRendererManager::createMaterialInstance(E_MATERIAL_TYPE type)
{
    boost::intrusive_ptr<CMaterial> material;
    boost::intrusive_ptr<CMaterialRenderer> renderer = getMaterialRenderer(createMaterialRenderer(type));
    if (renderer)
        material = CMaterial::allocate(renderer, 0, 0);
    return material;
}

void CMaterialRendererManager::clearUnusedInstance(unsigned short id)
{
    CMaterialRenderer *renderer = getMaterialRenderer(id).get();
    if (!renderer)
        return;
    if (renderer->m_unk_0 == 2) {
        detail::materialrenderermanager::SProperties &properties = m_entries[id].m_name->second;
        if (properties.m_unk_0 && properties.m_unk_0->m_unk_0 == 1)
        {
            const boost::intrusive_ptr<CMaterial> none;
            properties.m_unk_0 = none;
        }
    }
}

void CMaterialRendererManager::clearUnusedInstances()
{
    const Names &names = m_names;
    for (Names::const_iterator it = names.begin(); it != names.end(); ++it)
        clearUnusedInstance(it->second.m_id);
}

static inline std::list<STechnique, core::SProcessBufferAllocator<STechnique> >::iterator creationStateEnd(const CMaterialRendererManager *m)
{
    return m->m_creationState->m_unk_8.end();
}
template<typename T, typename U> inline bool isDifferentRef(const T &a, const U &b) { return a != b; }
template<typename T, typename U> inline bool isDifferent(T a, U b) { return a != b; }
template<typename T> inline bool isSet(T pointer) { return pointer ? true : false; }

CMaterialRendererManager::~CMaterialRendererManager()
{
    if (m_creationState) {
        std::list<STechnique, core::SProcessBufferAllocator<STechnique> >::iterator it = m_creationState->m_unk_8.begin();
        const std::list<STechnique, core::SProcessBufferAllocator<STechnique> >::iterator end = creationStateEnd(this);
        for (; it != end; ++it) {
            for (unsigned char i = 0, count = it->m_unk_4; i != count; ++i) {
                if (it->m_renderPass[i].m_unk_24)
                    core::releaseProcessBuffer(it->m_renderPass[i].m_unk_24);
            }
        }
        clearCreationState();
    }
    for (Names::const_iterator it = m_names.begin(), end = m_names.end(); isDifferentRef(it, end); ++it) {
        CMaterialRenderer *renderer = getMaterialRenderer(it->second.m_id).get();
        if (isSet(renderer))
            renderer->m_videoDriver = 0;
    }
}

CMaterialRendererManager::STemporaryID CMaterialRendererManager::addParameterInternal(const core::SSharedString &name, E_SHADER_PARAMETER_TYPE type, E_SHADER_PARAMETER_VALUE_TYPE valueType, unsigned int arraySize, bool reportDuplicate)
{
    STemporaryID id;
    if (m_creationState) {
        if (valueType != ESPVT_255 && (valueType >= ESPVT_SAMPLER2_D && valueType <= ESPVT_SAMPLER_RECT ? type != ESPT_TEXTURE : type == ESPT_TEXTURE)) {
            os::Printer::log("texture parameter type and value type mismatch", ELOGL_3);
        } else {
            id = STemporaryID(m_creationState->addParameter(name, type, valueType, arraySize, reportDuplicate));
        }
    }
    return id;
}

void CMaterialRendererManager::createPinkWireFrameRenderPass()
{
    boost::intrusive_ptr<IShader> shader = createPinkWireFrameShader();
    SRenderState state;
    state.m_unk_C = (state.m_unk_C & ~0x78000) | 0x28000; // lines
    addRenderPass(shader, detail::renderpass::SRenderState(state), detail::material::SRenderState());
    const unsigned short colour = shader->getParameterID(ESPT_DIFFUSE_COLOR, ESS_0, 0);
    if (colour != 0xffff)
        m_creationState->addPinkBind(addParameterInternal("invalid pink stuff", ESPT_255, ESPVT_255, 0xffffffff, true), colour);
}

bool CMaterialRendererManager::addRenderPass(const boost::intrusive_ptr<const IShader> &shader, const detail::renderpass::SRenderState &state, const detail::material::SRenderState &materialState)
{
    if (!isCreatingTechnique("Adding a renderpass outside of technique definition"))
        return false;
    if (shader) {
        m_creationState->addRenderPass(shader, state, materialState);
        return true;
    }
    createPinkWireFrameRenderPass();
    return false;
}

CMaterialRendererManager::STemporaryID CMaterialRendererManager::getParameterIDInternal(const core::SSharedString &name) const
{
    STemporaryID id;
    if (!(name == 0)) {
        SCreationState::Parameters::iterator it = m_creationState->m_unk_34.find(name);
        if (it != m_creationState->m_unk_34.end())
            id = STemporaryID(&it->second);
    }
    return id;
}

unsigned short CMaterialRendererManager::autoAddAndBindParameter(SRenderPass &pass, unsigned short shaderParameter, E_SHADER_STAGE stage, unsigned short light, unsigned short lightCount)
{
    const IShader *shader = pass.m_shader.get();
    const SShaderParameterDef &shaderDef = shader->m_parameterLists[stage].m_parameters[shaderParameter];
    E_SHADER_PARAMETER_TYPE type = shaderDef.getType();
    STemporaryID parameter;
    unsigned short globalID = 0xffff;
    if (isLightParameter(type)) {
        if (light < lightCount) {
            core::SSharedString name = getLightParameterName(reinterpret_cast<const core::SSharedString &>(shaderDef.m_data).c_str());
            if (name == 0)
                name.m_data = shaderDef.m_data;
            parameter = getParameterIDInternal(name);
            if (!parameter.getParameter()) {
                ++light;
                parameter = addParameterInternal(name, ESPT_LIGHT, ESPVT_LIGHT, 0xffffffff, false);
            }
        } else {
            unsigned char dynamicLight = shaderDef.m_subID - shader->m_unk_29;
            if (dynamicLight < lightCount) {
                os::Printer::log(reinterpret_cast<const core::SSharedString &>(shaderDef.m_data).c_str(), "binding dynamic light with ID value less than IDs of lights in material instance", ELOGL_2);
                dynamicLight = 0;
            } else {
                dynamicLight -= lightCount;
                if (dynamicLight > m_videoDriver->m_unk_14) {
                    os::Printer::log(reinterpret_cast<const core::SSharedString &>(shaderDef.m_data).c_str(), "light ID exceeds max dynamic light count", ELOGL_2);
                    dynamicLight = m_videoDriver->m_unk_14 - 1;
                }
            }
            char name[32];
            sprintf(name, "%s%u", IVideoDriver::DynamicLightParameterNamePrefix, dynamicLight);
            globalID = m_videoDriver->m_globalMaterialParameterManager->getId(name);
            parameter = STemporaryID(m_videoDriver->m_globalMaterialParameterManager->getParameterDef(globalID));
        }
    } else if (isFogComponent(type)) {
        const unsigned char fog = shaderDef.m_subID;
        switch (type) {
        case ESPT_FOG_DENSITY:
            globalID = m_videoDriver->m_unk_D2[fog] + 1;
            break;
        case ESPT_FOG_START_END:
            globalID = m_videoDriver->m_unk_D2[fog] + 2;
            break;
        case ESPT_FOG_COLOR:
            globalID = m_videoDriver->m_unk_D2[fog];
            break;
        }
        parameter = STemporaryID(m_videoDriver->m_globalMaterialParameterManager->getParameterDef(globalID));
        type = parameter.getParameter()->getType();
    } else if (type == ESPT_SCENE_AMBIENT_LIGHT) {
        globalID = m_videoDriver->m_unk_10E;
        parameter = STemporaryID(m_videoDriver->m_globalMaterialParameterManager->getParameterDef(globalID));
        type = parameter.getParameter()->getType();
    } else {
        if (type >= ESPT_LIGHT && type <= ESPT_CLIP_PLANE)
            return light;
        parameter = addParameterInternal(reinterpret_cast<const core::SSharedString &>(shaderDef.m_data), ESPT_255, ESPVT_255, 0xffffffff, false);
        type = parameter.getParameter()->getType();
    }
    if (parameter.getParameter())
        bindParameter(parameter.getParameter(), globalID, static_cast<E_SHADER_PARAMETER_TYPE>(type), pass, shaderParameter, stage);
    return light;
}

CMaterialRendererManager::STemporaryID CMaterialRendererManager::endTechnique(bool bindAll, unsigned short lightCount)
{
    STemporaryID id;
    if (!isCreatingTechnique("Ending a technique when none is begun"))
        return id;
    STechnique *technique = m_creationState->makeTechnique();
    if (!technique)
        return id;
    id = STemporaryID(technique);
    if (bindAll) {
        unsigned short light = 0;
        unsigned char count = technique->m_unk_4;
        unsigned char i = 0;
        for (; i != count; ++i) {
            SRenderPass &pass = technique->m_renderPass[i];
            const IShader *shader = pass.m_shader.get();
            if (!shader)
                continue;
            for (int stage = 0; stage != 2; ++stage) {
                for (unsigned short j = 0, parameterCount = shader->m_parameterLists[stage].m_count; j != parameterCount; ++j) {
                    if (isBindableParameter(shader->m_parameterLists[stage].m_parameters[j].m_type))
                        light = autoAddAndBindParameter(pass, j, static_cast<E_SHADER_STAGE>(stage), light, lightCount);
                }
            }
        }
    }
    if (m_creationState->m_unk_28.begin() != m_creationState->m_unk_30) {
        bool (CMaterialRendererManager::*bindFn)(STemporaryID, STemporaryID, unsigned char, unsigned short, E_SHADER_STAGE) = &CMaterialRendererManager::bindParameter;
        for (std::list<SCreationState::SPinkBind>::iterator it = m_creationState->m_unk_28.begin(), end = m_creationState->m_unk_30; it != end; ++it)
            (this->*bindFn)(it->m_unk_0, id, it->m_unk_4, it->m_unk_6, ESS_0);
        m_creationState->m_unk_30 = m_creationState->m_unk_28.begin();
    }
    return id;
}

void CMaterialRendererManager::createPinkWireFrameTechnique(const char *name)
{
    beginTechnique(name, true);
    createPinkWireFrameRenderPass();
    endTechnique(false, 0);
}

inline unsigned short getParameterCount(const IShader::SParameterList &list)
{
    return list.m_count;
}

typedef std::map<SPassIdentifier, unsigned short, std::less<const SPassIdentifier>, core::SProcessBufferAllocator<std::pair<const SPassIdentifier, unsigned short> > > TextureIDs;

inline void setTexture(TextureIDs &textures, unsigned char technique, unsigned char pass, unsigned char texture, const unsigned short *id)
{
    const SPassIdentifier identifier(technique, pass, texture);
    textures[identifier] = *id;
}

unsigned short CMaterialRendererManager::endMaterialRenderer()
{
    if (getMaterialRenderer(m_unk_94)) {
        const unsigned short existing = m_unk_94;
        m_unk_94 = 0xffff;
        return existing;
    }
    typedef std::list<STechnique, core::SProcessBufferAllocator<STechnique> > Techniques;
    if (m_creationState->m_unk_8.empty())
        createPinkWireFrameTechnique("**invalid**");
    SScopedEnableProcessBufferHeapExcess excess(true);

    // bind what is still unbound and take the open types from the shaders
    for (Techniques::iterator technique = m_creationState->m_unk_8.begin(), end = m_creationState->m_unk_8.end(); !(technique == end); ++technique) {
        for (unsigned char i = 0, passCount = technique->getPassCount(); i != passCount; ++i) {
            SRenderPass &pass = technique->m_renderPass[i];
            const IShader *shader = pass.m_shader.get();
            if (!shader)
                continue;
            unsigned short light = 0;
            SCreationState::SBinding *binding = static_cast<SCreationState::SBinding *>(pass.m_unk_24);
            for (E_SHADER_STAGE stage = static_cast<E_SHADER_STAGE>(0); stage < 2; stage = static_cast<E_SHADER_STAGE>(stage + 1)) {
                const IShader::SParameterList &list = shader->m_parameterLists[static_cast<unsigned int>(stage)];
                unsigned short count = getParameterCount(list);
                for (unsigned short j = list.m_automaticCount; j < count; ++j, ++binding) {
                    const SShaderParameterDef &shaderDef = shader->m_parameterLists[stage].m_parameters[j];
                    if (shaderDef.m_type == ESPT_TEXTURE_BIAS || binding->m_unk_0)
                        continue;
                    if (!binding->m_parameter) {
                        const int type = shaderDef.m_type;
                        const bool isFlag30 = type < ESPT_LIGHT || type > ESPT_CLIP_PLANE;
                        if (isFlag30)
                            os::Printer::log((core::stringc("unbound parameter ") + reinterpret_cast<const core::SSharedString &>(shaderDef.m_data).c_str() + " for shader " + core::stringc(shader->m_name)).c_str(), ELOGL_2);
                        autoAddAndBindParameter(pass, j, stage, light, 0);
                        if (binding->m_unk_0)
                            continue;
                    }
                    SCreationState::SParameterDef *def = binding->m_parameter;
                    if (def->m_unk_1C) {
                        const unsigned short type = shaderDef.m_type;
                        if (def->m_type == ESPT_255)
                            def->m_type = type;
                        else if (type != def->m_type)
                            os::Printer::log("parameter type deduction ambiguous", ELOGL_2);
                    }
                    const bool isLight = def->m_type == ESPT_LIGHT;
                    if (isLight)
                        ++light;
                    if (def->m_unk_1D) {
                        if (isLight)
                            def->m_valueType = ESPVT_LIGHT;
                        else {
                            const E_SHADER_PARAMETER_VALUE_TYPE valueType = shaderDef.getValueType();
                            if (def->getValueType() == ESPVT_255)
                                def->m_valueType = valueType;
                            else if (valueType != def->getValueType())
                                os::Printer::log("parameter value type deduction ambiguous", ELOGL_2);
                        }
                    }
                    if (def->m_unk_1E) {
                        const unsigned int arraySize = shaderDef.m_arraySize;
                        if (def->m_arraySize == 0xffffffff)
                            def->m_arraySize = arraySize;
                        else if (def->m_arraySize != arraySize)
                            os::Printer::logf(ELOGL_2, "finalizing renderer %s: parameter %s array size deduction ambiguous", m_creationState->m_unk_0, reinterpret_cast<const core::SSharedString &>(def->m_data).c_str());
                    }
                }
            }
        }
    }

    // number the used parameters
    unsigned short parameterCount = 0;
    for (SCreationState::SParameterDef *def = m_creationState->m_unk_4C; def; def = def->m_unk_10) {
        if (def->m_unk_18)
            def->m_unk_14 = parameterCount++;
        else
            os::Printer::logf(ELOGL_2, "finalizing renderer %s: unused parameter: %s", m_creationState->m_unk_0, reinterpret_cast<const core::SSharedString &>(def->m_data).c_str());
    }
    core::SScopedProcessArray<SShaderParameterDef *> parameters;
    int parameterSize = 0;
    if (parameterCount) {
        parameters.reset(parameterCount);
        SShaderParameterDef **parameter = parameters.get();
        for (SCreationState::SParameterDef *def = m_creationState->m_unk_4C; def; def = def->m_unk_10) {
            if (def->m_unk_18) {
                *parameter = def;
                def->m_index = parameterSize;
                ++parameter;
                parameterSize += detail::SShaderParameterTypeInspection::ValueTypeSize[def->m_valueType] * def->m_arraySize;
            }
        }
    }

    // replace the bindings by the ids of the parameters
    core::SScopedProcessArray<unsigned short> ids;
    std::map<SPassIdentifier, unsigned short, std::less<const SPassIdentifier>, core::SProcessBufferAllocator<std::pair<const SPassIdentifier, unsigned short> > > textures;
    std::list<STextureParameterUser, core::SProcessBufferAllocator<STextureParameterUser> > users;
    if (m_creationState->m_unk_54) {
        ids.reset(m_creationState->m_unk_54);
        unsigned short *id = ids.get();
        int techniqueIndex = 0;
        for (Techniques::iterator technique = m_creationState->m_unk_8.begin(), end = m_creationState->m_unk_8.end(); !(technique == end); ++technique, ++techniqueIndex) {
            for (unsigned char i = 0, passCount = technique->getPassCount(); i != passCount; ++i) {
                SRenderPass &pass = technique->m_renderPass[i];
                const IShader *shader = pass.m_shader.get();
                SCreationState::SBinding *const bindings = static_cast<SCreationState::SBinding *>(pass.m_unk_24);
                if (!bindings)
                    continue;
                pass.m_unk_24 = id;
                const SCreationState::SBinding *binding = bindings;
                for (E_SHADER_STAGE stage = static_cast<E_SHADER_STAGE>(0); stage < 2; stage = static_cast<E_SHADER_STAGE>(stage + 1)) {
                    const IShader::SParameterList &list = shader->m_parameterLists[static_cast<unsigned int>(stage)];
                    unsigned short count = getParameterCount(list);
                    for (unsigned short j = list.m_automaticCount; j < count; ++j, ++id, ++binding) {
                        if (binding->m_unk_0)
                            *id = binding->m_globalID | 0x8000;
                        else if (binding->m_parameter)
                            *id = binding->m_parameter->m_unk_14;
                        const SShaderParameterDef &shaderDef = shader->m_parameterLists[stage].m_parameters[j];
                        if (shaderDef.m_type == ESPT_TEXTURE)
                            setTexture(textures, techniqueIndex, i, shaderDef.m_subID, id);
                        else if (shaderDef.m_type == ESPT_TEXTURE_BIAS)
                            users.push_back(STextureParameterUser(SPassIdentifier(techniqueIndex, i, shaderDef.m_subID), id));
                    }
                }
                core::releaseProcessBuffer(bindings);
            }
        }
    }
    for (std::list<STextureParameterUser, core::SProcessBufferAllocator<STextureParameterUser> >::iterator it = users.begin(), end = users.end(); it != end; ++it) {
        const unsigned short texture = textures.find(it->m_texture)->second;
        *it->m_id = texture;
    }

    boost::intrusive_ptr<CMaterialRenderer> renderer = CMaterialRenderer::allocate(m_videoDriver, m_firstFree, m_creationState->m_unk_0,
        reinterpret_cast<const detail::material_renderer_manager::STechniqueList &>(m_creationState->m_unk_8), parameterCount, parameters.get(), parameterSize,
        static_cast<unsigned short>(m_creationState->m_unk_54), ids.get());
    unsigned short id = insert(renderer->m_unk_8, renderer, false);
    clearCreationState();
    const unsigned short pink = renderer->getParameterID("invalid pink stuff", 0);
    if (pink != 0xffff)
        reinterpret_cast<detail::IMaterialParameters<CMaterialRenderer, ISharedMemoryBlockHeader<CMaterialRenderer> > *>(renderer.get())->setParameterCvt(pink, 0, SColor(0xff, 0xcc, 0x4c, 0x7f));
    if (!renderer->m_unk_10) {
        os::Printer::logf(ELOGL_3, "MaterialRenderer is not valid, using pink wireframe.");
        renderer = 0;
        remove(id);
        const boost::intrusive_ptr<CMaterialRenderer> wireFrame = createPinkWireFrameMaterialRenderer(renderer->m_unk_8);
        id = wireFrame->m_unk_C;
    }
    return id;
}

boost::intrusive_ptr<CMaterialRenderer> CMaterialRendererManager::createPinkWireFrameMaterialRenderer(const char *name)
{
    if (beginMaterialRenderer(name, true))
        createPinkWireFrameTechnique("invalid");
    return getMaterialRenderer(endMaterialRenderer());
}

// access to the packed fields of the render states
inline unsigned int getBits(unsigned int bits, unsigned int mask, int shift)
{
    return (bits & mask) >> shift;
}

inline bool getFlag(unsigned int bits, unsigned int flag)
{
    return (bits & flag) != 0;
}

inline void setBits(unsigned int &bits, unsigned int mask, int shift, unsigned int value)
{
    bits = (value << shift) | (bits & ~mask);
}

inline void setFlag(unsigned int &bits, unsigned int flag, bool on)
{
    const unsigned int old = bits;
    if (on)
        bits = old | flag;
    else
        bits = old & ~flag;
}

SRenderState::SRenderState()
    : m_unk_14(0, 0, 0, 0), m_unk_18(0, 0, 0, 0), m_unk_1C(1.0f), m_unk_20(0.0f), m_unk_24(1.0f), m_unk_28(1.0f), m_unk_2C(1.0f), m_unk_30(0.0f, 1.0f), m_unk_38(1.0f),
      m_unk_3C(0), m_unk_40(0), m_unk_44(0), m_unk_48(0)
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 0;
    setBits(m_unk_0, 0xff, 0, 1);
    setBits(m_unk_0, 0xff00, 8, 1);
    setBits(m_unk_0, 0xff0000, 16, 0);
    setBits(m_unk_0, 0xff000000, 24, 0xff);
    setBits(m_unk_C, 0x7, 0, 7);
    setBits(m_unk_C, 0x7000, 12, 3);
    setBits(m_unk_C, 0x18000, 15, 0);
    setBits(m_unk_C, 0x60000, 17, 0);
    setFlag(m_unk_C, 0x400000, true);
    setFlag(m_unk_C, 0x800000, true);
    setFlag(m_unk_C, 0x1000000, true);
    setBits(m_unk_4, 0xff, 0, 0xff);
    setBits(m_unk_4, 0xff00, 8, 0);
    setBits(m_unk_4, 0xff0000, 16, 0xff);
    setBits(m_unk_4, 0xff000000, 24, 0xff);
    setBits(m_unk_8, 0xf00, 8, 0xf);
    setBits(m_unk_8, 0x7000, 12, 0);
    setBits(m_unk_8, 0x1c0000, 18, 7);
}

namespace detail { namespace renderpass {

// packs the state of the driver for a pass
SRenderState::SRenderState(const video::SRenderState &state)
    : m_unk_8(state.m_unk_14), m_unk_C(state.m_unk_28), m_unk_10(state.m_unk_2C), m_unk_1C(state.m_unk_38)
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    setFlag(m_unk_4, 0x10000, getBits(state.m_unk_C, 0x80000, 19));
    setBits(m_unk_0, 0x7000000, 24, getBits(state.m_unk_8, 0x7000, 12));
    setBits(m_unk_0, 0xff, 0, getBits(state.m_unk_0, 0xff, 0));
    setFlag(m_unk_4, 0x20000, getBits(state.m_unk_C, 0x100000, 20));
    setBits(m_unk_0, 0xc0000000, 30, getBits(state.m_unk_8, 0xc0000000, 30));
    setBits(m_unk_4, 0x40000, 18, getBits(state.m_unk_C, 0x200000, 21));
    setFlag(m_unk_4, 0x80000, getBits(state.m_unk_C, 0x400000, 22));
    setBits(m_unk_0, 0x38000000, 27, getBits(state.m_unk_C, 0x7000, 12));
    setFlag(m_unk_4, 0x100000, getBits(state.m_unk_C, 0x800000, 23));
    setBits(m_unk_4, 0x3000, 12, getBits(state.m_unk_C, 0x18000, 15));
    setBits(m_unk_4, 0xc000, 14, getBits(state.m_unk_C, 0x60000, 17));
    setFlag(m_unk_4, 0x200000, getBits(state.m_unk_C, 0x2000000, 25));
    setFlag(m_unk_4, 0x400000, getBits(state.m_unk_C, 0x4000000, 26));
    setFlag(m_unk_4, 0x800000, getBits(state.m_unk_C, 0x8000000, 27));
    setFlag(m_unk_4, 0x1000000, getBits(state.m_unk_C, 0x10000000, 28));
    setFlag(m_unk_4, 0x2000000, getBits(state.m_unk_C, 0x20000000, 29));
    setFlag(m_unk_4, 0x4000000, getBits(state.m_unk_C, 0x40000000, 30));
    setFlag(m_unk_4, 0x8000000, getBits(state.m_unk_10, 1, 0));
    setBits(m_unk_4, 7, 0, getBits(state.m_unk_8, 0x1c0000, 18));
    m_bits8 = getBits(state.m_unk_0, 0xff0000, 16);
    m_bits16 = getBits(state.m_unk_0, 0xff000000, 24);
    setBits(m_unk_4, 0x38, 3, getBits(state.m_unk_8, 0xe00000, 21));
    setBits(m_unk_4, 0x1c0, 6, getBits(state.m_unk_8, 0x7000000, 24));
    setBits(m_unk_4, 0xe00, 9, getBits(state.m_unk_8, 0x38000000, 27));
    m_unk_14 = state.m_unk_30;
}

}}

CMaterialRendererManager::SCreationState::SCreationState(char *name) : m_unk_0(name), m_unk_24(0), m_unk_25(0), m_unk_4C(0), m_unk_50(0), m_unk_54(0)
{
    m_unk_30 = m_unk_28.begin();
}

void CMaterialRendererManager::SCreationState::addPinkBind(STemporaryID parameter, unsigned short shaderParameter)
{
    const SPinkBind bind(parameter, m_unk_24 - 1, shaderParameter);
    if (m_unk_28.empty()) {
        m_unk_28.push_back(bind);
        m_unk_30 = m_unk_28.end();
    } else if (m_unk_30 == m_unk_28.end()) {
        m_unk_28.push_back(bind);
        m_unk_30 = m_unk_28.end();
    } else {
        *m_unk_30 = bind;
        ++m_unk_30;
    }
}

// the parameters of a shader stage that a material has to bind
template<typename ParameterList> inline unsigned short getBindingCount(const ParameterList &list)
{
    return list.m_count - list.m_automaticCount;
}

void CMaterialRendererManager::SCreationState::addRenderPass(const boost::intrusive_ptr<const IShader> &shader, const detail::renderpass::SRenderState &state, const detail::material::SRenderState &)
{
    unsigned int bindingSum = getBindingCount(shader->m_parameterLists[1]);
    bindingSum += getBindingCount(shader->m_parameterLists[0]);
    const unsigned short bindingCount = static_cast<unsigned short>(bindingSum);
    SBinding *bindings = 0;
    if (bindingCount)
        bindings = static_cast<SBinding *>(core::allocProcessBuffer(bindingCount * sizeof(SBinding)));
    memset(bindings, 0, bindingCount * sizeof(SBinding));
    m_unk_54 += bindingCount;

    if (m_unk_10.empty()) {
        SScopedEnableProcessBufferHeapExcess excess(true);
        m_unk_10.push_back(SRenderPass(state, shader, bindings));
        m_unk_18 = m_unk_10.begin();
    } else if (!m_unk_24) {
        m_unk_18 = m_unk_10.begin();
        m_unk_18->~SRenderPass();
        new (&*m_unk_18) SRenderPass(state, shader, bindings);
    } else if (&*m_unk_18 == &m_unk_10.back()) {
        SScopedEnableProcessBufferHeapExcess excess(true);
        m_unk_10.push_back(SRenderPass(state, shader, bindings));
        ++m_unk_18;
    } else {
        ++m_unk_18;
        m_unk_18->~SRenderPass();
        new (&*m_unk_18) SRenderPass(state, shader, bindings);
    }
    ++m_unk_24;
}

void IVideoDriver::removeBatchBaker()
{
    m_referenceCounted = 0;
    m_unk_FC = 0;
    if (m_unk_104) {
        m_unk_104->~CMaterial();
        core::releaseProcessBuffer(m_unk_104);
        m_unk_104 = 0;
        m_unk_108 = 0;
    }
}


STechnique *CMaterialRendererManager::SCreationState::findTechnique(const char *name)
{
    core::SSharedString sharedName(name, false);
    if (!(sharedName == 0)) {
        std::list<STechnique, core::SProcessBufferAllocator<STechnique> >::iterator it = m_unk_8.begin(), end = m_unk_8.end();
        for (; end != it; ++it) {
            if (sharedName.c_str() == it->m_unk_0.c_str())
                return &*it;
        }
    }
    return 0;
}

static inline bool isNullTechniqueName(const glitch::core::SSharedString &s)
{
    return s == 0;
}

STechnique *CMaterialRendererManager::SCreationState::makeTechnique()
{
    if (isNullTechniqueName(m_sharedString)) {
        os::Printer::log("Ending an inexisting technique definition", ELOGL_3);
        return 0;
    }
    SScopedEnableProcessBufferHeapExcess excess(true);
    if (!m_unk_24) {
        m_unk_24 = 0;
        m_sharedString = 0;
        return 0;
    }
    m_unk_1C.push_back(static_cast<SRenderPass *>(core::allocProcessBuffer(m_unk_10.size() * sizeof(SRenderPass))));
    SRenderPass *passes = m_unk_1C.back();
    std::list<SRenderPass, core::SProcessBufferAllocator<SRenderPass> >::iterator source = m_unk_10.begin();
    for (unsigned char i = 0; i < m_unk_24; ++i, ++source)
        new (&passes[i]) SRenderPass(*source);
    m_unk_8.push_back(STechnique(m_sharedString, m_unk_24, passes));
    ++m_unk_25;
    m_unk_18 = std::list<SRenderPass, core::SProcessBufferAllocator<SRenderPass> >::iterator();
    m_unk_24 = 0;
    m_sharedString = 0;
    return &m_unk_8.back();
}

CMaterialRendererManager::SCreationState::~SCreationState()
{
    for (std::list<STechnique, core::SProcessBufferAllocator<STechnique> >::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; it++) {
        for (unsigned char i = 0, count = it->m_unk_4; i != count; ++i)
            it->m_renderPass[i].~SRenderPass();
    }
    core::releaseProcessBuffer(m_unk_0);
    m_unk_0 = 0;
    for (std::list<SRenderPass *, core::SProcessBufferAllocator<SRenderPass *> >::iterator it = m_unk_1C.begin(), end = m_unk_1C.end(); it != end; ++it) {
        core::releaseProcessBuffer(*it);
        *it = 0;
    }
}


bool CMaterialRendererManager::bindParameter(STemporaryID parameterID, STemporaryID techniqueID, unsigned char pass, unsigned short shaderParameter, E_SHADER_STAGE stage)
{
    if (!m_creationState || !parameterID.m_value)
        return false;
    return bindParameter(parameterID, static_cast<E_SHADER_PARAMETER_TYPE>(parameterID.getParameter()->m_type), techniqueID, pass, shaderParameter, stage);
}

bool CMaterialRendererManager::remove(unsigned short id)
{
    clearUnusedInstance(id);
    return core::detail::SIDedCollection<boost::intrusive_ptr<CMaterialRenderer>, unsigned short, false, detail::materialrenderermanager::SProperties, core::detail::sidedcollection::SValueTraits>::remove(id, false);
}

CMaterialRendererManager::SCreationState::SParameterDef *CMaterialRendererManager::SCreationState::addParameter(const core::SSharedString &name, E_SHADER_PARAMETER_TYPE type, E_SHADER_PARAMETER_VALUE_TYPE valueType, unsigned int arraySize, bool reportDuplicate)
{
    if (type != ESPT_255 && isLightComponent(type)) {
        os::Printer::log("Light parameter subtypes not allowed in materials, only in shaders.", ELOGL_3);
        return 0;
    }
    if (isAutomaticParameter(type)) {
        os::Printer::log("Can not add automatic parameters to materials.", ELOGL_3);
        return 0;
    }
    if (type == ESPT_TEXTURE_BIAS) {
        os::Printer::log("Can not add automatically bound parameters to materials.", ELOGL_3);
        return 0;
    }
    SScopedEnableProcessBufferHeapExcess excess(true);
    const std::pair<Parameters::iterator, bool> result = m_unk_34.insert(Parameters::value_type(name, SParameterDef(name, type, valueType, arraySize)));
    if (result.second) {
        if (!m_unk_50) {
            m_unk_50 = &result.first->second;
            m_unk_4C = &result.first->second;
        } else {
            m_unk_50->m_unk_10 = &result.first->second;
            m_unk_50 = &result.first->second;
        }
    } else if (reportDuplicate) {
        os::Printer::log((core::stringc("Duplicate parameter name : ") + name.c_str()).c_str(), ELOGL_3);
        return 0;
    }
    return &result.first->second;
}

CMaterialRendererManager::STemporaryID CMaterialRendererManager::addParameterInternal(const char *name, E_SHADER_PARAMETER_TYPE type, E_SHADER_PARAMETER_VALUE_TYPE valueType, unsigned int arraySize, bool reportDuplicate)
{
    if (m_creationState)
        return addParameterInternal(core::SSharedString(name), type, valueType, arraySize, reportDuplicate);
    STemporaryID id;
    return id;
}

boost::intrusive_ptr<CMaterial> CMaterialRendererManager::getMaterialInstance(E_MATERIAL_TYPE type, bool reset)
{
    unsigned short id = m_unk_2C[type];
    if (id == 0xffff)
        id = static_cast<unsigned short>(createMaterialRenderer(type));
    return getMaterialInstance(id, reset);
}

}}

template<> glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager::SPropeties, glitch::video::detail::globalmaterialparametermanager::SValueTraits>::~SIDedCollection()
{
}
