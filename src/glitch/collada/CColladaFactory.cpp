#include "glitch/ps/PSConstants.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CBillboardSceneNode.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CCoronasSceneNode.h"
#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "glitch/collada/CLightSceneNode.h"
#include "glitch/collada/CMesh.h"
#include "glitch/collada/CMeshSceneNode.h"
#include "glitch/collada/CModularSkinnedMesh.h"
#include "glitch/collada/CModularSkinnedMeshSceneNode.h"
#include "glitch/collada/CMorphingMesh.h"
#include "glitch/collada/CParticleSystemSceneNode.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/CSceneNode.h"
#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/collada/CSkinnedMesh.h"
#include "glitch/collada/CSkinnedMeshSceneNode.h"
#include "glitch/collada/SBufferConfig.h"
#include "glitch/collada/SCamera.h"
#include "glitch/collada/SCoronas.h"
#include "glitch/collada/SEffect.h"
#include "glitch/collada/SEffectList.h"
#include "glitch/collada/SEmitter.h"
#include "glitch/collada/SForce.h"
#include "glitch/collada/SGNPSEmitter.h"
#include "glitch/collada/SGeometry.h"
#include "glitch/collada/SImage.h"
#include "glitch/collada/SInstanceMaterial.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/collada/SLight.h"
#include "glitch/collada/SMaterial.h"
#include "glitch/collada/SNewParam.h"
#include "glitch/collada/SNode.h"
#include "glitch/collada/SProfileGLES2Traits.h"
#include "glitch/collada/SProfileNullTraits.h"
#include "glitch/collada/particle_system/CDeflectorForceSceneNode.h"
#include "glitch/collada/particle_system/CGravityForceSceneNode.h"
#include "glitch/collada/particle_system/CWindForceSceneNode.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Printer.h"
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/PDeflector.h"
#include "glitch/ps/PForceProxy.h"
#include "glitch/ps/PGravity.h"
#include "glitch/ps/PWind.h"
#include "glitch/ps/SParticle.h"
#include "glitch/ps/particle_templates.h"
#include "glitch/res/String.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/CGLSLShaderManager.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CNullShaderManager.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/SShaderParameterTypeInspection.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/material.h"
#include "glitch/video/detail/renderpass/SRenderState.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace ps {

template<typename T0> void IParticleContext<T0>::lockAxis(unsigned int axis, core::vector3df direction)
{
    m_unk_4[axis] = true;
    core::vector3df locked = direction;
    m_unk_8[axis] = locked.normalize() * 0.5f;
}

template<typename T0> template<typename M0> int IParticleSystem<T0>::bindForce(typename M0::parameters_type &parameters)
{
    return this->addPForce(new PForceProxy<T0, M0>(parameters));
}

template<typename M0> void PGravity::apply(typename IParticleContext<M0>::ParticleItt it, typename IParticleContext<M0>::ParticleItt end, IParticleContext<M0> *context)
{
    core::vector3df direction(0.0f, 0.0f, 0.0f);
    core::matrix4 &matrix = *m_parameters->m_matrix;
    const float strength = 1000.0f * m_parameters->m_strength;
    const float decay = m_parameters->m_decay;
    const int type = m_parameters->m_type;
    const float time = context->m_unk_50;

    for (; it != end; ++it) {
        float force = strength;
        if (type == 0) {
            direction.X = matrix[8];
            direction.Y = matrix[9];
            direction.Z = matrix[10];
            direction.normalize();
            if (decay > 0.0f)
                force = strength * exp(-decay * __builtin_fabsf((it->m_position - matrix.getTranslation()).dotProduct(direction)));
        } else {
            direction = matrix.getTranslation() - it->m_position;
            const float distance = direction.getLength();
            if (distance != 0.0f)
                direction /= distance;
            if (decay > 0.0f)
                force = strength * exp(-decay * distance);
        }
        direction *= force * time;
        it->m_velocity += direction;
    }
}

template<typename M0> void PWind::apply(typename IParticleContext<M0>::ParticleItt it, typename IParticleContext<M0>::ParticleItt end, IParticleContext<M0> *context)
{
    core::vector3df wind(0.0f, 0.0f, 0.0f);
    core::matrix4 &matrix = *m_parameters->m_matrix;
    const float strength = 1000.0f * m_parameters->m_strength;
    const float decay = m_parameters->m_decay;
    const float turbulence = m_parameters->m_turbulence;
    const int type = m_parameters->m_type;
    const float time = context->m_unk_50;
    const float frequency = m_parameters->m_frequency;

    for (; it != end; ++it) {
        float force = strength;
        if (type == 0) {
            wind.X = matrix[8];
            wind.Y = matrix[9];
            wind.Z = matrix[10];
            wind.normalize();
            if (decay > 0.0f)
                force = strength * exp(-decay * __builtin_fabsf((it->m_position - matrix.getTranslation()).dotProduct(wind)));
        } else {
            wind = matrix.getTranslation() - it->m_position;
            const float distance = wind.getLength();
            if (distance != 0.0f)
                wind /= distance;
            if (decay > 0.0f)
                force = strength * exp(-decay * distance);
        }
        wind *= force * time;

        if (turbulence > 0.0f) {
            const int x = rand();
            const int y = rand();
            const int z = rand();
            wind.X += x / (float)RAND_MAX * (time * frequency) * turbulence;
            wind.Y += y / (float)RAND_MAX * (time * frequency) * turbulence;
            wind.Z += z / (float)RAND_MAX * (time * frequency) * turbulence;
        }
        it->m_position += wind * time;
    }
}

inline core::vector3df getColumn(const core::matrix4 &matrix, int column)
{
    return core::vector3df(matrix[column * 4], matrix[column * 4 + 1], matrix[column * 4 + 2]);
}

inline core::vector3df getFirstColumn(core::matrix4 &matrix)
{
    return core::vector3df(matrix[0], matrix[1], matrix[2]);
}

template<typename M0> void PDeflector::apply(typename IParticleContext<M0>::ParticleItt it, typename IParticleContext<M0>::ParticleItt end, IParticleContext<M0> *context)
{
    core::matrix4 &matrix = *m_parameters->m_matrix;
    const float bounce = m_parameters->m_bounce;
    const float bounceVariation = m_parameters->m_variation;
    const float chaos = m_parameters->m_chaos;
    const float friction = m_parameters->m_friction;
    const float inheritVelocity = m_parameters->m_inheritVelocity;

    const core::vector3df center = matrix.getTranslation();
    const core::vector3df lengthAxis = -getColumn(matrix, 1);
    const core::vector3df widthAxis = getFirstColumn(matrix);
    core::vector3df normal(matrix[8], matrix[9], matrix[10]);
    normal.normalize();
    const float halfLength = lengthAxis.getLength() * m_parameters->m_length * 0.5f;
    const float halfWidth = widthAxis.getLength() * m_parameters->m_width * 0.5f;

    const core::vector3df oldCenter = m_previousMatrix.getTranslation();
    const core::vector3df oldLengthAxis = -getColumn(m_previousMatrix, 1);
    const core::vector3df oldWidthAxis = getFirstColumn(m_previousMatrix);

    const float time = context->m_unk_50;
    const float variation = bounce * bounceVariation;
    core::vector3df velocity(0.0f, 0.0f, 0.0f);

    float bounceOffset;
    for (; it != end; ++it) {
        velocity = it->m_velocity;
        const core::vector3df step = velocity * time;
        const float speed = step.dotProduct(normal);
        if (speed == 0.0f)
            continue;

        // where does the particle go through the plane?
        const float hitTime = (center - it->m_position).dotProduct(normal) / speed;
        if (hitTime <= 0.0f || hitTime > 1.0f)
            continue;
        core::vector3df position = it->m_position + step * hitTime - center;
        float v = lengthAxis.dotProduct(position) / halfLength;
        if (v > 1.0f || v < -1.0f)
            continue;
        float u = widthAxis.dotProduct(position) / halfWidth;
        if (u > 1.0f || u < -1.0f)
            continue;

        PSRandom *random = context->getPRand();
        bounceOffset = 0.0f;
        if (variation != 0.0f)
            bounceOffset = variation * randomFloat(random) + variation * -0.5f;

        float normalSpeed = -normal.dotProduct(velocity);
        const core::vector3df tangent = velocity + normal * normalSpeed;
        normalSpeed = (bounceOffset + bounce) * normalSpeed;
        const float slowDown = GetFrictionCoefficient(friction, normalSpeed, tangent.getLength(), (1.0f - hitTime) * time);
        velocity.X = normal.X * normalSpeed + tangent.X * slowDown;
        velocity.Y = normal.Y * normalSpeed + tangent.Y * slowDown;
        velocity.Z = normal.Z * normalSpeed + tangent.Z * slowDown;

        if (chaos > 0.0f) {
            const float chaosAngle = chaos * 180.0f;
            velocity.rotateXYBy(randomFloat(random) * chaosAngle + chaosAngle * -0.5f);
            velocity.rotateYZBy(randomFloat(random) * chaosAngle + chaosAngle * -0.5f);
            velocity.rotateXZBy(randomFloat(random) * chaosAngle + chaosAngle * -0.5f);
            const float inward = normal.dotProduct(velocity);
            if (inward < 0.0f)
                velocity = velocity + normal * (-2.0f * inward);
        }

        position += center;
        if (inheritVelocity > 0.0f) {
            u *= halfWidth;
            v *= halfLength;
            velocity += (position - (oldCenter + oldLengthAxis * v + oldWidthAxis * u)) * inheritVelocity;
        }

        it->m_position = position + normal * 0.3f;
        it->m_velocity = velocity;
    }
    m_previousMatrix = matrix;
}

}}

namespace glitch { namespace collada {

namespace {

scene::ISceneNode *getExternalLightSceneNodeDefault(const char *url)
{
    const char *anchor = strchr(url, '#');
    if (anchor)
        url = anchor + 1;
    scene::ISceneNode *node = CResFileManager::Inst->m_device->m_unk_1C->getSceneNodeFromUID(url, 0);
    scene::ISceneNode *light = 0;
    if (node && node->getType() == scene::ESNT_LIGHT)
        light = node;
    return light;
}

inline const char *getName(const core::detail::SSharedStringHeapEntry::SData *data)
{
    return data ? reinterpret_cast<const char *>(&data->m_unk_4) : 0;
}

inline const char *getMaterialName(const video::CMaterialRenderer &renderer) { return renderer.m_unk_8; }
inline const char *getMaterialName(const video::CMaterial &material) { return reinterpret_cast<const core::SSharedString &>(material.m_data).c_str(); }

// the values stand behind the object, IMaterialParameters works on them
template<typename T0> inline video::detail::IMaterialParameters<T0, ISharedMemoryBlockHeader<T0> > *getParameters(const boost::intrusive_ptr<T0> &material)
{
    return reinterpret_cast<video::detail::IMaterialParameters<T0, ISharedMemoryBlockHeader<T0> > *>(material.get());
}

const char *const ParameterTypeNames[] = {
    "int", "int2", "int3", "int4", "float", "float2", "float3", "float4", "float2x2", "float3x3", "float4x4",
    "sampler2D", "sampler3D", "samplerCube", "samplerRect", "color", "colorf", "light", "surface", "url", "technique"
};

const video::E_SHADER_PARAMETER_VALUE_TYPE ParameterValueTypes[] = {
    video::ESPVT_INT, video::ESPVT_INT2, video::ESPVT_INT3, video::ESPVT_INT3, video::ESPVT_FLOAT, video::ESPVT_FLOAT2, video::ESPVT_FLOAT3, video::ESPVT_FLOAT4,
    video::ESPVT_FLOAT2X2, video::ESPVT_FLOAT3X3, video::ESPVT_FLOAT4X4, video::ESPVT_SAMPLER2_D, video::ESPVT_SAMPLER3_D, video::ESPVT_SAMPLER_CUBE, video::ESPVT_SAMPLER_RECT,
    video::ESPVT_COLOR, video::ESPVT_COLORF, video::ESPVT_LIGHT, video::ESPVT_255, video::ESPVT_255, video::ESPVT_255
};

// can a parameter of the shader take a value of the type in the file?
inline bool isParameterTypeValidSourceFor(video::E_SHADER_PARAMETER_VALUE_TYPE type, int source)
{
    static const unsigned int cvt[] = {
        0x0, 0x1f, 0xe, 0xc, 0x8, 0xf1, 0xe0, 0xc0, 0x18080, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x180cc, 0x180cc, 0xa0000
    };
    return (cvt[type] & (1 << source)) != 0;
}

// distance between two elements of an array in the file
inline int getParameterSize(int type)
{
    typedef video::detail::SShaderParameterTypeInspection Inspection;
    const int valueType = type + 1;
    return Inspection::ValueTypeSize[Inspection::ValueTypeBaseType[valueType]] * Inspection::ValueTypeArraySize[valueType];
}

template<video::E_SHADER_PARAMETER_VALUE_TYPE Type, typename T0> inline void setTextures(const T0 &material, unsigned short id, void *data)
{
    SImage *const *const *images = static_cast<SImage *const *const *>(data);
    const unsigned int count = material->getParameterDef(id)->m_arraySize;
    for (unsigned int i = 0; i != count; ++i) {
        const SImage *image = *images[i];
        if (image) {
            const boost::intrusive_ptr<video::ITexture> texture(image->m_texture);
            getParameters(material)->setParameter(id, i, texture);
        }
    }
}

template<typename T0, typename T1> bool setMaterialParameter(const T0 &material, unsigned short id, T1 &param, CRootSceneNode *root)
{
    const video::SShaderParameterDef *def = material->getParameterDef(id);
    const unsigned int count = def->m_arraySize;
    if (*param.m_dimensions < count) {
        os::Printer::logf(ELOGL_3, "Not enough elements in parameter array \"%s/%s\"", getMaterialName(*material), getName(def->m_data.get()));
        return false;
    }

    const video::E_SHADER_PARAMETER_VALUE_TYPE type = def->getValueType();
    if (!isParameterTypeValidSourceFor(type, param.m_type)) {
        const char *source = ParameterTypeNames[param.m_type];
        const char *wanted = type == video::ESPVT_255 ? "unknown" : video::getStringsInternal(static_cast<video::E_SHADER_PARAMETER_VALUE_TYPE *>(0))[type];
        os::Printer::logf(ELOGL_3, "parameter type mismatch when setting \"%s/%s\": want %s, got %s", getMaterialName(*material), getName(def->m_data.get()), wanted, source);
        return false;
    }

    switch (type) {
    case video::ESPVT_FLOAT2X2:
    case video::ESPVT_FLOAT3X3:
        break;
    case video::ESPVT_SAMPLER2_D:
        setTextures<video::ESPVT_SAMPLER2_D>(material, id, param.m_data);
        break;
    case video::ESPVT_SAMPLER3_D:
        setTextures<video::ESPVT_SAMPLER3_D>(material, id, param.m_data);
        break;
    case video::ESPVT_SAMPLER_CUBE:
        setTextures<video::ESPVT_SAMPLER_CUBE>(material, id, param.m_data);
        break;
    case video::ESPVT_SAMPLER_RECT:
        setTextures<video::ESPVT_SAMPLER_RECT>(material, id, param.m_data);
        break;
    case video::ESPVT_FLOAT4X4: {
        core::matrix4 matrix(core::matrix4::EM4CONST_IDENTITY);
        const unsigned int matrixCount = def->m_arraySize;
        const int size = getParameterSize(param.m_type);
        int offset = 0;
        for (unsigned int i = 0; i != matrixCount; ++i, offset += size) {
            const float *source = reinterpret_cast<const float *>(static_cast<const char *>(param.m_data) + offset);
            matrix.setM(source);
            if (!matrix.isIdentity())
                getParameters(material)->setParameter(id, i, matrix);
        }
        break;
    }
    case video::ESPVT_LIGHT:
        for (unsigned int i = 0; i != count; ++i) {
            const char *address;
            if (param.m_type == EPT_LIGHT)
                address = static_cast<const res::String *>(param.m_data)[i].m_unk_0;
            else
                address = static_cast<const res::String *>(param.m_data)[i].m_unk_0;
            res::String url;
            url.m_unk_0 = address;
            const int length = strlen(address);
            if (length == 0 || (address[0] == '#' && address[1] == 0))
                break;
            if (root)
                root->addURLToResolve(material, id, i, url);
        }
        break;
    default:
        getParameters(material)->setParameterCvt(id, ParameterValueTypes[param.m_type], param.m_data, getParameterSize(param.m_type));
        break;
    }
    return true;
}

}

template<typename T0> inline void construct(T0 *objects, int count)
{
    for (T0 *object = objects; object != objects + count; ++object)
        new (object) T0();
}

template<typename T0> boost::intrusive_ptr<video::CMaterialRenderer> createMaterialRendererForProfile(const CColladaDatabase &database, video::IVideoDriver *driver, const char *name, const SEffectList &effects, CRootSceneNode *root)
{
    typedef typename T0::SRenderStates SRenderStates;
    typedef video::CMaterialRendererManager::STemporaryID STemporaryID;
    typedef std::list<SEffectList::SEntry, core::SProcessBufferAllocator<SEffectList::SEntry> >::const_iterator EffectIterator;

    if (effects.m_unk_0.empty())
        return 0;

    video::CMaterialRendererManager *manager = driver->m_unk_B4;
    core::SScopedEnableProcessBufferHeapExcess heapExcess(true);

    unsigned int maxParameterCount = 0;
    unsigned int maxTechniqueCount = 0;
    for (EffectIterator it = effects.m_unk_0.begin(); it != effects.m_unk_0.end(); ++it) {
        const SProfile<SRenderStates> &profile = T0::getProfile(*it->m_effect);
        const unsigned int parameterCount = profile.m_parameterCount;
        if (maxParameterCount < parameterCount)
            maxParameterCount = parameterCount;
        const unsigned int techniqueCount = profile.m_techniqueCount;
        if (maxTechniqueCount < techniqueCount)
            maxTechniqueCount = techniqueCount;
    }
    core::SScopedProcessArray<STemporaryID> parameterIds;
    if (maxParameterCount)
        parameterIds.reset(maxParameterCount);
    core::SScopedProcessArray<STemporaryID> techniqueIds;
    if (maxTechniqueCount)
        techniqueIds.reset(maxTechniqueCount);

    const bool isNew = manager->beginMaterialRenderer(name, true);
    if (isNew) {
        bool isFirst = true;
        for (EffectIterator it = effects.m_unk_0.begin(); it != effects.m_unk_0.end(); ++it) {
            const SProfile<SRenderStates> &profile = T0::getProfile(*it->m_effect);
            const bool hasParameters = profile.m_parameterCount > 0;
            bool hasBinds = false;

            construct(techniqueIds.get(), profile.m_techniqueCount);
            const int techniqueCount = profile.m_techniqueCount;
            for (int i = 0; i < techniqueCount; ++i) {
                const STechnique<SRenderStates> &technique = profile.m_techniques[i];
                if (!isFirst)
                    techniqueIds[i] = manager->getTechniqueID(technique.m_name);
                if (!techniqueIds[i].m_value && manager->beginTechnique(technique.m_name, true)) {
                    const int passCount = technique.m_passCount;
                    for (int j = 0; j < passCount; ++j) {
                        SPass<SRenderStates> &pass = technique.m_passes[j];
                        boost::intrusive_ptr<video::IShader> shader = T0::createShader(driver->m_shaderManager.get(), pass);
                        manager->addRenderPass(shader, video::detail::renderpass::SRenderState(pass.m_renderState), video::detail::material::SRenderState());
                        if (pass.m_bindCount > 0)
                            hasBinds = true;
                    }
                    techniqueIds[i] = manager->endTechnique(!hasParameters, 0);
                }
            }

            if (hasParameters || hasBinds) {
                construct(parameterIds.get(), profile.m_parameterCount);
                const int parameterCount = profile.m_parameterCount;
                for (int i = 0; i < parameterCount; ++i) {
                    const SNewParam &param = profile.m_parameters[i];
                    if (param.m_dimensionCount > 1)
                        os::Printer::logf(ELOGL_2, "%s/%s: multidimensional parameters not supported yet", name, param.m_name);
                    if (!isFirst)
                        parameterIds[i] = manager->getParameterID(param.m_name);
                    if (!parameterIds[i].m_value)
                        parameterIds[i] = manager->addParameterInternal(param.m_name, static_cast<video::E_SHADER_PARAMETER_TYPE>(param.m_shaderParameterType), video::ESPVT_255, *param.m_dimensions, true);
                }

                const int boundTechniqueCount = profile.m_techniqueCount;
                for (int i = 0; i < boundTechniqueCount; ++i) {
                    if (!techniqueIds[i].m_value)
                        continue;
                    const video::STechnique *created = manager->getTechnique(techniqueIds[i]);
                    const STechnique<SRenderStates> &technique = profile.m_techniques[i];
                    const int passCount = technique.m_passCount;
                    for (int j = 0; j < passCount; ++j) {
                        const SPass<SRenderStates> &pass = technique.m_passes[j];
                        const int bindCount = pass.m_bindCount;
                        const unsigned char passIndex = j;
                        for (int k = 0; k < bindCount; ++k) {
                            const video::IShader *shader = created->m_renderPass[passIndex].m_shader.get();
                            const typename SRenderStates::SBind &bind = pass.m_binds[k];
                            const video::E_SHADER_STAGE stage = static_cast<video::E_SHADER_STAGE>(bind.m_stage);
                            const unsigned short id = T0::getParameterID(*shader, bind);
                            if (id == 0xffff) {
                                os::Printer::logf(ELOGL_2, "%s/%s: invalid bind symbol: %s", name, technique.m_name, T0::getSymbol(bind));
                            } else if (bind.m_source == EBS_GLOBAL) {
                                unsigned short globalId = driver->m_globalMaterialParameterManager->getId(bind.m_globalName);
                                if (globalId == 0xffff) {
                                    const video::SShaderParameterDef &def = shader->m_parameterLists[stage].m_parameters[id];
                                    const int defType = def.m_type;
                                    video::E_SHADER_PARAMETER_TYPE type = static_cast<video::E_SHADER_PARAMETER_TYPE>(defType);
                                    video::E_SHADER_PARAMETER_VALUE_TYPE valueType;
                                    unsigned int subId;
                                    unsigned int arraySize;
                                    if ((defType > video::ESPT_LIGHT && defType <= video::ESPT_LIGHT_CONE_ANGLES) || def.m_type == video::ESPT_LIGHT) {
                                        subId = def.m_subID;
                                        arraySize = def.m_arraySize;
                                        valueType = video::ESPVT_LIGHT;
                                        type = video::ESPT_LIGHT;
                                    } else {
                                        subId = def.m_subID;
                                        arraySize = def.m_arraySize;
                                        valueType = def.getValueType();
                                    }
                                    globalId = driver->m_globalMaterialParameterManager->addParameter(bind.m_globalName, type, valueType, arraySize, subId);
                                }
                                manager->bindGlobalParameter(globalId, techniqueIds[i], passIndex, id, stage);
                            } else if (profile.m_parameters[bind.m_parameterIndex].m_type == EPT_LIGHT) {
                                manager->bindParameter(parameterIds[bind.m_parameterIndex], static_cast<video::E_SHADER_PARAMETER_TYPE>(shader->m_parameterLists[stage].m_parameters[id].m_type), techniqueIds[i], passIndex, id, stage);
                            } else {
                                manager->bindParameter(parameterIds[bind.m_parameterIndex], techniqueIds[i], passIndex, id, stage);
                            }
                        }
                    }
                }
            }
            isFirst = false;
        }
    }

    boost::intrusive_ptr<video::CMaterialRenderer> renderer = manager->get(manager->endMaterialRenderer());
    if (isNew && renderer) {
        const unsigned short parameterCount = renderer->getParameterCount();
        unsigned short id = 0;
        for (EffectIterator it = effects.m_unk_0.begin(); it != effects.m_unk_0.end(); ++it) {
            const SProfile<SRenderStates> &profile = T0::getProfile(*it->m_effect);
            const int newParameterCount = profile.m_parameterCount;
            int i = 0;
            for (; id < parameterCount; ++id) {
                const video::SShaderParameterDef *def = renderer->getParameterDef(id);
                while (i < newParameterCount && strcmp(profile.m_parameters[i].m_name, getName(def->m_data.get())) != 0)
                    ++i;
                if (i >= newParameterCount)
                    break;
                setMaterialParameter(renderer, id, profile.m_parameters[i], root);
            }
        }
    } else if (!renderer) {
        os::Printer::logf(ELOGL_3, "failed to create material renderer %s", name);
    }
    return renderer;
}

}}

namespace glitch { namespace collada { namespace particle_system {

const core::aabbox3df &CForceSceneNode::getBoundingBox() const
{
    static const core::aabbox3df empty(-1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f);
    return empty;
}

}}}

namespace glitch { namespace scene {

DEFINED_IN_HEADER(CMeshBuffer::CMeshBuffer(unsigned int streams, const video::CPrimitiveStream &primitives, bool value)
    : IReferenceCounted(0), m_unk_8(video::CVertexStreams::allocate(streams)), m_primitiveStream(primitives), m_unk_24(0), m_unk_28(value)
{
})

}

namespace video {

CMaterialRendererManager::STemporaryID CMaterialRendererManager::getParameterID(const char *name) const
{
    return getParameterIDInternal(core::SSharedString(name, false));
}

}}

namespace glitch { namespace collada { namespace particle_system {

CWindForceSceneNode::~CWindForceSceneNode()
{
}

CGravityForceSceneNode::~CGravityForceSceneNode()
{
}

CDeflectorForceSceneNode::~CDeflectorForceSceneNode()
{
}

CForceSceneNode::~CForceSceneNode()
{
}

}}}

namespace glitch { namespace collada {

boost::intrusive_ptr<video::IShader> SProfileGLES2Traits::createShader(video::IShaderManager *manager, SPass<SRenderStatesProgrammable> &pass)
{
    core::stringc name;
    name.append(pass.m_vertexShader);
    name.append(pass.m_vertexOptions);
    name.append(pass.m_fragmentShader);
    name.append(pass.m_fragmentOptions);
    return static_cast<video::CGLSLShaderManager *>(manager)->createShader(name.c_str(), pass.m_vertexShader, pass.m_vertexOptions, pass.m_fragmentShader, pass.m_fragmentOptions, 0, 0);
}

}}

namespace glitch { namespace collada { namespace particle_system {

void CDeflectorForceSceneNode::bind(CParticleSystemSceneNode *system)
{
    system->m_unk_160->bindForce<ps::PDeflector>(m_parameters);
}

void CGravityForceSceneNode::bind(CParticleSystemSceneNode *system)
{
    system->m_unk_160->bindForce<ps::PGravity>(m_parameters);
}

void CWindForceSceneNode::bind(CParticleSystemSceneNode *system)
{
    system->m_unk_160->bindForce<ps::PWind>(m_parameters);
}

void CGravityForceSceneNode::bind(CGlitchNewParticleSystemSceneNode *system)
{
    system->m_unk_160->bindForce<ps::PGravity>(m_parameters);
}

void CWindForceSceneNode::bind(CGlitchNewParticleSystemSceneNode *system)
{
    system->m_unk_160->bindForce<ps::PWind>(m_parameters);
}

}}}

namespace glitch { namespace collada {

boost::intrusive_ptr<video::IShader> SProfileNullTraits::createShader(video::IShaderManager *manager, SPass<SRenderStatesGLES> &pass)
{
    static int shaderName = 0;
    char name[8];
    snprintf(name, sizeof(name) - 1, "%d", shaderName++);
    return static_cast<video::CNullShaderManager *>(manager)->createShader(name);
}

SEffectList::SEffectList(const CColladaDatabase &database, SEffect *effect)
{
    m_unk_0.push_back(SEntry(database, effect));
}

CBillboardSceneNode::CBillboardSceneNode(const CColladaDatabase &database, SNode *node)
    : CSceneNode(database, node)
{
}

}}

namespace glitch { namespace collada { namespace particle_system {

CDeflectorForceSceneNode::CDeflectorForceSceneNode(const CColladaDatabase &database, const SForce &force)
    : CForceSceneNode(database, force)
{
    m_parameters.m_matrix = &m_absoluteTransformation;
    m_parameters.m_bounce = m_force->m_deflector->m_bounce;
    m_parameters.m_variation = m_force->m_deflector->m_variation;
    m_parameters.m_chaos = m_force->m_deflector->m_chaos;
    m_parameters.m_friction = m_force->m_deflector->m_friction;
    m_parameters.m_inheritVelocity = m_force->m_deflector->m_inheritVelocity;
    m_parameters.m_width = m_force->m_deflector->m_width;
    m_parameters.m_length = m_force->m_deflector->m_length;
}

CGravityForceSceneNode::CGravityForceSceneNode(const CColladaDatabase &database, const SForce &force)
    : CForceSceneNode(database, force)
{
    m_parameters.m_matrix = &m_absoluteTransformation;
    m_parameters.m_strength = m_force->m_gravity->m_strength;
    m_parameters.m_decay = m_force->m_gravity->m_decay;
    m_parameters.m_type = m_force->m_gravity->m_type;
}

CWindForceSceneNode::CWindForceSceneNode(const CColladaDatabase &database, const SForce &force)
    : CForceSceneNode(database, force)
{
    m_parameters.m_matrix = &m_absoluteTransformation;
    m_parameters.m_strength = m_force->m_wind->m_strength;
    m_parameters.m_decay = m_force->m_wind->m_decay;
    m_parameters.m_turbulence = m_force->m_wind->m_turbulence;
    m_parameters.m_frequency = m_force->m_wind->m_frequency;
    m_parameters.m_scale = m_force->m_wind->m_scale;
    m_parameters.m_type = m_force->m_wind->m_type;
}

CForceSceneNode::CForceSceneNode(const CColladaDatabase &database, const SForce &force)
    : ISceneNode(-1, core::vector3df(0, 0, 0), core::quaternion(0, 0, 0, 1), core::vector3df(1, 1, 1)), collada::IObject(database), m_force(&force)
{
}

void CDeflectorForceSceneNode::bind(CGlitchNewParticleSystemSceneNode *system)
{
    system->m_unk_160->bindForce<ps::PDeflector>(m_parameters);
}

}}}

namespace glitch { namespace ps {

PDeflector::PDeflector(Parameters &parameters)
    : m_parameters(&parameters), m_previousMatrix(core::matrix4::EM4CONST_IDENTITY)
{
    m_previousMatrix = *m_parameters->m_matrix;
}

float PDeflector::GetFrictionCoefficient(float friction, float normalSpeed, float tangentSpeed, float time)
{
    // the angle of the impact decides how strong the friction is
    const float STEEP = 0.07f;
    const float FLAT = 0.035f;

    if (friction == 0.0f)
        return 1.0f;
    if (friction == 1.0f)
        return 0.0f;
    if (normalSpeed >= tangentSpeed * STEEP)
        return 1.0f - friction;
    if (tangentSpeed * FLAT > normalSpeed)
        return exp(time * log(1.0f - friction));
    const float blend = normalSpeed / tangentSpeed / FLAT - 1.0f;
    return (1.0f - friction) * blend + (1.0f - blend) * exp(time * log(1.0f - friction));
}

}}

namespace glitch { namespace collada { namespace particle_system {

void CDeflectorForceSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    ISceneNode::deserializeAttributes(in, options);
    m_parameters.m_bounce = in->getFloat("bounce");
    m_parameters.m_variation = in->getFloat("variation");
    m_parameters.m_chaos = in->getFloat("chaos");
    m_parameters.m_friction = in->getFloat("friction");
    m_parameters.m_inheritVelocity = in->getFloat("inheritVelocity");
    m_parameters.m_width = in->getFloat("width");
    m_parameters.m_length = in->getFloat("length");
}

void CGravityForceSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    ISceneNode::deserializeAttributes(in, options);
    m_parameters.m_decay = in->getFloat("decay");
    m_parameters.m_strength = in->getFloat("strength");
}

void CWindForceSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    ISceneNode::deserializeAttributes(in, options);
    m_parameters.m_strength = in->getFloat("strength");
    m_parameters.m_decay = in->getFloat("decay");
    m_parameters.m_turbulence = in->getFloat("turbulence");
    m_parameters.m_frequency = in->getFloat("frequency");
    m_parameters.m_scale = in->getFloat("scale");
}

void CDeflectorForceSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    ISceneNode::serializeAttributes(out, options);
    out->addFloat("bounce", m_parameters.m_bounce);
    out->addFloat("variation", m_parameters.m_variation);
    out->addFloat("chaos", m_parameters.m_chaos);
    out->addFloat("friction", m_parameters.m_friction);
    out->addFloat("inheritVelocity", m_parameters.m_inheritVelocity);
    out->addFloat("width", m_parameters.m_width);
    out->addFloat("length", m_parameters.m_length);
}

void CGravityForceSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    ISceneNode::serializeAttributes(out, options);
    out->addFloat("decay", m_parameters.m_decay);
    out->addFloat("strength", m_parameters.m_strength);
    out->addInt("type", m_parameters.m_type);
}

void CWindForceSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    ISceneNode::serializeAttributes(out, options);
    out->addFloat("strength", m_parameters.m_strength);
    out->addFloat("decay", m_parameters.m_decay);
    out->addFloat("turbulence", m_parameters.m_turbulence);
    out->addFloat("frequency", m_parameters.m_frequency);
    out->addFloat("scale", m_parameters.m_scale);
}

void CForceSceneNode::render(void *data)
{
}

scene::E_SCENE_NODE_TYPE CForceSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x66656164); // 'daef'
}

void CForceSceneNode::bind(CGlitchNewParticleSystemSceneNode *system)
{
}

void CForceSceneNode::bind(CParticleSystemSceneNode *system)
{
}

}}}

namespace glitch { namespace collada {

CParticleSystemSceneNode *CColladaFactory::createParticleSystem(const CColladaDatabase &database, video::IVideoDriver *driver, SEmitter *emitter, res::vector<res::String> *forces, CRootSceneNode *root)
{
    enum { INSTANCE_BUILTIN = 0, INSTANCE_GEOMETRY = 2 };
    enum { SHAPE_CUBE = 1, SHAPE_CROSS = 2, SHAPE_BILLBOARD = 3, SHAPE_SPRITE = 4, SHAPE_SPHERE = 7 };
    enum { AXES_LOCKED = 1, AXES_UP = 2, AXES_CAMERA = 3 };
    enum { LOCK_SIDE = 2, LOCK_UP = 4 };
    const unsigned int STREAMS = 0x60003; // position, texture coordinates, normal and colour

    CParticleSystemSceneNode *node = new CParticleSystemSceneNode(database, *emitter, forces, root);
    switch (emitter->m_unk_50) {
    case INSTANCE_BUILTIN:
        switch (emitter->m_shape->m_type) {
        case SHAPE_BILLBOARD:
        case SHAPE_SPRITE: {
            node->initParticleSystem(driver, true);
            const SEmitter::SShape &shape = *emitter->m_shape;
            const unsigned int flags = shape.m_axisFlags;
            const int mode = shape.m_axisMode;
            if (flags) {
                switch (mode) {
                case AXES_LOCKED:
                    if (flags & LOCK_SIDE)
                        node->m_unk_160->lockAxis(0, shape.m_side);
                    if (flags & LOCK_UP) {
                        node->m_unk_160->lockAxis(1, emitter->m_shape->m_up);
                    }
                    break;
                case AXES_UP:
                    node->m_unk_160->lockAxis(1, shape.m_up);
                    break;
                case AXES_CAMERA:
                    node->m_unk_160->faceCamera();
                    break;
                }
            }
            break;
        }
        case SHAPE_CUBE: {
            boost::intrusive_ptr<scene::IMesh> mesh = scene::createCubeMesh(STREAMS, driver, 1.0f);
            boost::intrusive_ptr<scene::CMeshBuffer> buffer = mesh->getMeshBuffer(0);
            node->initParticleSystem(driver, false);
            node->setParticleMesh(buffer);
            break;
        }
        case SHAPE_CROSS: {
            // three quads through the centre, each with both sides
            static unsigned short indices[36] = {
                0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7, 8, 9, 10, 8, 10, 11,
                12, 13, 14, 12, 14, 15, 16, 17, 18, 16, 18, 19, 20, 21, 22, 20, 22, 23
            };
            const int VERTEX_COUNT = 24;
            boost::intrusive_ptr<scene::CMeshBuffer> buffer = new scene::CMeshBuffer(STREAMS,
                video::CPrimitiveStream(driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), video::EBU_4, sizeof(indices), indices, false), 0, 36, 0, VERTEX_COUNT, 1, 6), false);
            video::CVertexStreams *streams = buffer->m_unk_8.get();
            boost::intrusive_ptr<video::IBuffer> vertices = driver->createBuffer(video::EBT_0, video::EBU_4, 0, 0, true);
            const unsigned short stride = streams->setupStreams(vertices, 0xffffffff);
            const unsigned int size = stride * VERTEX_COUNT;
            vertices->reset(size, new char[size], true);
            {
                video::SVertexStream &positionStream = streams->getStreams()[0];
                video::SVertexStream &texCoordStream = streams->getStreams()[1];
                // mapped with the others, but nobody writes texture coordinates
                video::SVertexStream::SMappedStream texCoords(&texCoordStream, texCoordStream.map(video::EBMA_4));
                video::SVertexStream::SMapBuffer<core::vector3df> positions(positionStream, video::EBMA_4);
                positions[0].set(-0.5f, -0.5f, 0.0f);
                positions[1].set(-0.5f, 0.5f, 0.0f);
                positions[2].set(0.5f, 0.5f, 0.0f);
                positions[3].set(0.5f, -0.5f, 0.0f);
                positions[4].set(-0.5f, -0.5f, 0.0f);
                positions[5].set(-0.5f, 0.5f, 0.0f);
                positions[6].set(0.5f, 0.5f, 0.0f);
                positions[7].set(0.5f, -0.5f, 0.0f);
                positions[8].set(-0.5f, 0.0f, -0.5f);
                positions[9].set(-0.5f, 0.0f, 0.5f);
                positions[10].set(0.5f, 0.0f, 0.5f);
                positions[11].set(0.5f, 0.0f, -0.5f);
                positions[12].set(-0.5f, 0.0f, -0.5f);
                positions[13].set(-0.5f, 0.0f, 0.5f);
                positions[14].set(0.5f, 0.0f, 0.5f);
                positions[15].set(0.5f, 0.0f, -0.5f);
                positions[16].set(0.0f, -0.5f, -0.5f);
                positions[17].set(0.0f, -0.5f, 0.5f);
                positions[18].set(0.0f, 0.5f, 0.5f);
                positions[19].set(0.0f, 0.5f, -0.5f);
                positions[20].set(0.0f, -0.5f, -0.5f);
                positions[21].set(0.0f, -0.5f, 0.5f);
                positions[22].set(0.0f, 0.5f, 0.5f);
                positions[23].set(0.0f, 0.5f, -0.5f);
                video::SVertexStream::SMapBuffer<core::vector3df> normals(streams->getStreams()[2], video::EBMA_4);
                normals[0].set(0.0f, 0.0f, 1.0f);
                normals[1].set(0.0f, 0.0f, 1.0f);
                normals[2].set(0.0f, 0.0f, 1.0f);
                normals[3].set(0.0f, 0.0f, 1.0f);
                normals[4].set(0.0f, 0.0f, -1.0f);
                normals[5].set(0.0f, 0.0f, -1.0f);
                normals[6].set(0.0f, 0.0f, -1.0f);
                normals[7].set(0.0f, 0.0f, -1.0f);
                normals[8].set(0.0f, 1.0f, 0.0f);
                normals[9].set(0.0f, 1.0f, 0.0f);
                normals[10].set(0.0f, 1.0f, 0.0f);
                normals[11].set(0.0f, 1.0f, 0.0f);
                normals[12].set(0.0f, -1.0f, 0.0f);
                normals[13].set(0.0f, -1.0f, 0.0f);
                normals[14].set(0.0f, -1.0f, 0.0f);
                normals[15].set(0.0f, -1.0f, 0.0f);
                normals[16].set(1.0f, 0.0f, 0.0f);
                normals[17].set(1.0f, 0.0f, 0.0f);
                normals[18].set(1.0f, 0.0f, 0.0f);
                normals[19].set(1.0f, 0.0f, 0.0f);
                normals[20].set(-1.0f, 0.0f, 0.0f);
                normals[21].set(-1.0f, 0.0f, 0.0f);
                normals[22].set(-1.0f, 0.0f, 0.0f);
                normals[23].set(-1.0f, 0.0f, 0.0f);
                streams->m_data = VERTEX_COUNT;
                node->initParticleSystem(driver, false);
                node->setParticleMesh(buffer);
            }
            break;
        }
        case SHAPE_SPHERE: {
            boost::intrusive_ptr<scene::IMesh> mesh = scene::createSphereMesh(STREAMS, driver, 1.0f, 15, 15);
            boost::intrusive_ptr<scene::CMeshBuffer> buffer = mesh->getMeshBuffer(0);
            node->initParticleSystem(driver, false);
            node->setParticleMesh(buffer);
            break;
        }
        }
        break;
    case INSTANCE_GEOMETRY: {
        boost::intrusive_ptr<scene::IMesh> mesh = database.constructGeometry(driver, emitter->m_shape->m_geometryNode[1] + 1);
        boost::intrusive_ptr<scene::CMeshBuffer> buffer = mesh->getMeshBuffer(0);
        node->initParticleSystem(driver, false);
        node->setParticleMesh(buffer);
        break;
    }
    }
    return node;
}

boost::intrusive_ptr<video::CMaterial> CColladaFactory::createMaterial(const CColladaDatabase &database, video::IVideoDriver *driver, SMaterial *material, CRootSceneNode *root)
{
    boost::intrusive_ptr<video::CMaterial> result = root ? root->hasMaterial(material->m_unk_0) : boost::intrusive_ptr<video::CMaterial>();
    if (result)
        return result;

    // the address of the effect starts with '#'
    boost::intrusive_ptr<video::CMaterialRenderer> renderer = createMaterialRenderer(database, driver, material->m_effect, material->m_unk_C + 1, material->m_unk_8, root);
    if (renderer)
        result = collada::createMaterial(database, driver, renderer, *material, root);
    return result;
}

boost::intrusive_ptr<video::CMaterial> createMaterial(const CColladaDatabase &database, video::IVideoDriver *driver, const boost::intrusive_ptr<video::CMaterialRenderer> &renderer, SMaterial &description, CRootSceneNode *root)
{
    boost::intrusive_ptr<video::CMaterial> material;
    if (!renderer)
        return material;

    material = video::CMaterial::allocate(renderer, description.m_unk_0, 0);
    const int parameterCount = description.m_parameterCount;
    for (int i = 0; i < parameterCount; ++i) {
        SSetParam &param = description.m_parameters[i];
        const unsigned short id = renderer->getParameterID(param.m_name, 0);
        if (id != 0xffff) {
            setMaterialParameter(material, id, param, root);
        } else if (param.m_type == EPT_TECHNIQUE) {
            const unsigned char technique = renderer->getTechniqueID(static_cast<const res::String *>(param.m_data)[1].m_unk_0);
            if (technique != 0xff)
                material->m_stateWithoutRenderState.m_unk_0 = technique;
        }
    }
    return material;
}

boost::intrusive_ptr<video::CMaterialRenderer> CColladaFactory::createMaterialRenderer(const CColladaDatabase &database, video::IVideoDriver *driver, SEffect *effect, const char *materialName, const char *effectName, CRootSceneNode *root)
{
    if (!effect) {
        os::Printer::logf(ELOGL_3, "Effect could not be loaded, using pink wireframe.");
        return driver->m_unk_B4->createPinkWireFrameMaterialRenderer("Material PinkWireFrame");
    }

    const core::stringc name = getEffectName(database, materialName, effectName);
    const unsigned short id = driver->m_unk_B4->getId(name.c_str());
    if (id != 0xffff)
        return driver->m_unk_B4->get(id);

    SEffectList effects(database, effect);
    getAdditionalEffects(database, effect, effects);
    return collada::createMaterialRenderer(database, driver, name.c_str(), effects, root);
}

boost::intrusive_ptr<video::CMaterialRenderer> createMaterialRenderer(const CColladaDatabase &database, video::IVideoDriver *driver, const char *name, const SEffectList &effects, CRootSceneNode *root)
{
    boost::intrusive_ptr<video::CMaterialRenderer> renderer;
    const unsigned int driverType = driver->getDriverType();
    if (driverType & 7) {
    } else if (driverType & 0x18) {
        renderer = createMaterialRendererForProfile<SProfileGLES2Traits>(database, driver, name, effects, root);
    } else if (driverType & 0x60) {
    } else if (driverType & 0x300) {
    } else if (driverType == 0x800) {
    } else if (driverType == 0) {
        renderer = createMaterialRendererForProfile<SProfileNullTraits>(database, driver, name, effects, root);
    }
    return renderer;
}

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CColladaFactory::createMaterialVertexAttributeMap(const CColladaDatabase &database, SInstanceMaterial *instance, const boost::intrusive_ptr<IMesh> &mesh, const boost::intrusive_ptr<video::CMaterial> &material, unsigned int meshBuffer, bool isForced)
{
    enum { PROFILE_CG, PROFILE_COMMON, PROFILE_GLES2, PROFILE_GLSL };

    boost::intrusive_ptr<video::CMaterialVertexAttributeMap> map = instance->m_unk_34;
    if (!instance->m_unk_34 || isForced) {
        boost::intrusive_ptr<video::CMaterialRenderer> renderer = material->m_unk_4;
        const unsigned int driverType = renderer->m_videoDriver->getDriverType();
        const SInstanceMaterial::SProfileBinding *binding = 0;
        if (driverType & 7)
            binding = &instance->m_profileBindings[PROFILE_COMMON];
        else if (driverType & 0x18)
            binding = &instance->m_profileBindings[PROFILE_GLES2];
        else if (driverType & 0x60)
            binding = &instance->m_profileBindings[PROFILE_CG];
        else if (driverType & 0x300)
            binding = &instance->m_profileBindings[PROFILE_GLSL];
        else
            return 0;

        map = video::CMaterialVertexAttributeMap::allocate(renderer);
        if (!instance->m_unk_34) {
            instance->m_unk_34 = map;
            database.linkInstanceMaterial(instance);
        }

        const boost::intrusive_ptr<const video::CVertexStreams> streams = mesh->getMeshBuffer(meshBuffer)->m_unk_8;
        const int techniqueCount = binding->m_techniqueCount;
        for (int i = 0; i < techniqueCount; ++i) {
            const unsigned char technique = renderer->getTechniqueID(binding->m_techniques[i].m_name);
            if (technique == 0xff)
                continue;
            const int passCount = binding->m_techniques[i].m_passCount;
            for (int pass = 0; pass < passCount; ++pass) {
                boost::intrusive_ptr<video::CVertexAttributeMap> attributes = new video::CVertexAttributeMap(streams);
                const SInstanceMaterial::SPassBinding &passBinding = binding->m_techniques[i].m_passes[pass];
                attributes->set(streams, passBinding.m_attributeCount, passBinding.m_attributes, false);
                map->set(technique, pass, attributes);
            }
        }

        // passes without a binding take the streams as they are
        boost::intrusive_ptr<video::CVertexAttributeMap> defaultAttributes;
        const unsigned int rendererTechniqueCount = renderer->m_unk_10;
        for (unsigned int technique = 0; technique != rendererTechniqueCount; ++technique) {
            const unsigned int passCount = renderer->m_unk_18[technique].m_unk_4;
            for (unsigned int pass = 0; pass != passCount; ++pass) {
                if (!map->get(technique, pass)) {
                    if (!defaultAttributes)
                        defaultAttributes = new video::CVertexAttributeMap(streams);
                    map->set(technique, pass, defaultAttributes);
                }
            }
        }
    }
    return map;
}

SBufferConfig CColladaFactory::getIndexBufferConfig(const CColladaDatabase &database, SGeometry *geometry)
{
    return SBufferConfig(video::EBU_4, false, false);
}

CSkinnedMeshSceneNode *CColladaFactory::createSkinNode(const CColladaDatabase &database, const boost::intrusive_ptr<IMesh> &mesh, void *data)
{
    return new CSkinnedMeshSceneNode(mesh, 0, -1, core::vector3df(0, 0, 0), core::quaternion(0, 0, 0, 1), core::vector3df(1, 1, 1));
}

CModularSkinnedMeshSceneNode *CColladaFactory::createModularSkinNode(const CColladaDatabase &database, const boost::intrusive_ptr<IMesh> &mesh, void *data)
{
    return new CModularSkinnedMeshSceneNode(mesh, 0, -1, core::vector3df(0, 0, 0), core::quaternion(0, 0, 0, 1), core::vector3df(1, 1, 1));
}

CGlitchNewParticleSystemSceneNode *CColladaFactory::createGlitchNewParticleSystem(const CColladaDatabase &database, video::IVideoDriver *driver, SGNPSEmitter *emitter, res::vector<res::String> *forces, CRootSceneNode *root)
{
    CGlitchNewParticleSystemSceneNode *node = new CGlitchNewParticleSystemSceneNode(database, *emitter, forces, root);
    switch (emitter->m_unk_28) {
    case 0:
        node->initParticleSystem(driver, true);
        if (emitter->m_billboard->m_enabled) {
            if (emitter->m_billboard->m_mode == 0) {
                node->m_unk_160->faceCamera();
            } else if (emitter->m_billboard->m_mode == 1) {
                node->m_unk_160->lockAxis(1, emitter->m_billboard->m_up);
            } else if (emitter->m_billboard->m_mode == 2) {
                if (emitter->m_billboard->m_lockSide) {
                    node->m_unk_160->lockAxis(0, emitter->m_billboard->m_side);
                }
                if (emitter->m_billboard->m_lockUp) {
                    node->m_unk_160->lockAxis(1, emitter->m_billboard->m_up);
                }
                if (emitter->m_billboard->m_unk_2)
                    node->m_unk_160->m_unk_21 = true;
                else
                    node->m_unk_160->m_unk_21 = false;
            }
        }
        break;
    case 1:
        node->initParticleSystem(driver, false);
        break;
    }
    return node;
}

CMeshSceneNode *CColladaFactory::createMeshNode(const CColladaDatabase &database, const boost::intrusive_ptr<IMesh> &mesh, void *data)
{
    return new CMeshSceneNode(mesh, 0, -1, core::vector3df(0, 0, 0), core::quaternion(0, 0, 0, 1), core::vector3df(1, 1, 1));
}

CSceneNodeAnimator *CColladaFactory::createAnimator(const CColladaDatabase &database, SLibraryAnimationClips *clips)
{
    return new CSceneNodeAnimator(database, *clips);
}

CLightSceneNode *CColladaFactory::createLight(const CColladaDatabase &database, SLight *light)
{
    return new CLightSceneNode(database, *light);
}

core::stringc CColladaFactory::getEffectName(const CColladaDatabase &database, const char *material, const char *effect)
{
    return material;
}

boost::intrusive_ptr<CMesh> CColladaFactory::createGeometry(const CColladaDatabase &database, video::IVideoDriver *driver, SGeometry *geometry)
{
    const SBufferConfig vertexConfig = getVertexBufferConfig(database, geometry);
    const SBufferConfig indexConfig = getIndexBufferConfig(database, geometry);
    const bool isShared = isSharingMeshBuffers(database, geometry);
    return new CMesh(database, driver, *geometry, vertexConfig, indexConfig, isShared);
}

boost::intrusive_ptr<CMorphingMesh> CColladaFactory::createMorph(const CColladaDatabase &database, video::IVideoDriver *driver, SController *controller, CRootSceneNode *root)
{
    return new CMorphingMesh(database, driver, *controller, root);
}

CBillboardSceneNode *CColladaFactory::createBillboard(const CColladaDatabase &database, SNode *node)
{
    return new CBillboardSceneNode(database, node);
}

CSceneNode *CColladaFactory::createNode(const CColladaDatabase &database, SNode *node)
{
    return new CSceneNode(database, node);
}

CCameraSceneNode *CColladaFactory::createCameraNode(const CColladaDatabase &database, SCamera *camera)
{
    return new CCameraSceneNode(database, *camera);
}

CRootSceneNode *CColladaFactory::createScene(const CColladaDatabase &database)
{
    return new CRootSceneNode(database);
}

boost::intrusive_ptr<CSkinnedMesh> CColladaFactory::createSkin(const CColladaDatabase &database, video::IVideoDriver *driver, SController *controller, CRootSceneNode *root)
{
    return new CSkinnedMesh(database, driver, *controller, root);
}

boost::intrusive_ptr<CModularSkinnedMesh> CColladaFactory::createModularSkin(const CColladaDatabase &database, SInstanceModularSkin *skin, CRootSceneNode *root)
{
    return new CModularSkinnedMesh(database, skin, root, -1, true, 0);
}

CCoronasSceneNode *CColladaFactory::createCoronas(const CColladaDatabase &database, video::IVideoDriver *driver, SCoronas *coronas, CRootSceneNode *root)
{
    return new CCoronasSceneNode(database, driver, *coronas, root);
}

particle_system::CDeflectorForceSceneNode *CColladaFactory::createParticleSystemDeflectorForce(const CColladaDatabase &database, SForce *force)
{
    return new particle_system::CDeflectorForceSceneNode(database, *force);
}

particle_system::CGravityForceSceneNode *CColladaFactory::createParticleSystemGravityForce(const CColladaDatabase &database, SForce *force)
{
    return new particle_system::CGravityForceSceneNode(database, *force);
}

particle_system::CWindForceSceneNode *CColladaFactory::createParticleSystemWindForce(const CColladaDatabase &database, SForce *force)
{
    return new particle_system::CWindForceSceneNode(database, *force);
}

CColladaFactory::~CColladaFactory()
{
}

CLightSceneNode *CColladaFactory::getExternalLightSceneNode(const CColladaDatabase &database, const boost::intrusive_ptr<const video::CMaterial> &material, unsigned short parameter, unsigned int index, const char *url)
{
    return static_cast<CLightSceneNode *>(getExternalLightSceneNodeDefault(url));
}

CLightSceneNode *CColladaFactory::getExternalLightSceneNode(const CColladaDatabase &database, const boost::intrusive_ptr<const video::CMaterialRenderer> &renderer, unsigned short parameter, unsigned int index, const char *url)
{
    return static_cast<CLightSceneNode *>(getExternalLightSceneNodeDefault(url));
}

bool CColladaFactory::isSharingMeshBuffers(const CColladaDatabase &database, SGeometry *geometry)
{
    return true;
}

SBufferConfig CColladaFactory::getVertexBufferConfig(const CColladaDatabase &database, SGeometry *geometry)
{
    return SBufferConfig(video::EBU_4, false, false);
}

void CColladaFactory::getAdditionalEffects(const CColladaDatabase &database, SEffect *effect, SEffectList &effects)
{
}

bool CColladaFactory::createMaterialRenderer(const CColladaDatabase &database, video::IVideoDriver *driver, SEffect *effect, CRootSceneNode *root)
{
    return false;
}

}}
