#include "glitch/ps/PSConstants.h"
#include "game/PostEffects.h"
#include "game/CLevel.h"
#include "game/MpManager.h"
#include "functions.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IMultipleRenderTarget.h"
#include "glitch/video/IRenderBuffer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include <cstdio>
extern int g_ScreenW;
extern int g_ScreenH;

namespace glitch { namespace video {

inline void intrusive_ptr_add_ref(CMaterial *material)
{
    ++material->m_unk_0;
}

}}

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;
typedef glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> SMapBuffer;
#define PARAMETERS(material) reinterpret_cast<CMaterialParameters *>((material).get())
#define SOURCE_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Glitch/PostEffects.cpp"

enum
{
    EFFECT_COUNT = 15,
    EFFECT_RADIAL_BLUR = 8,
    EFFECT_SHOCK_WAVE = 9,
    EFFECT_COPY = 14,

    DRIVER_OPTION_KEEP_SIZE = 0x10,
    TEXTURE_WRAP_CLAMP = 1
};

struct SQuadVertex
{
    glitch::core::vector3df Pos;
    glitch::core::vector2df TCoords;
};

static inline bool GetOption(const glitch::video::IVideoDriver *driver, unsigned int option)
{
    return (driver->m_unk_60 & option) != 0;
}

int PostEffects::nTargetCounter;
glitch::core::dimension2di PostEffects::k_dstSize;
glitch::core::dimension2di PostEffects::k_srcSize;

FORCE_INLINE void SetWrapU(glitch::video::ITexture *texture, unsigned int mode)
{
    if (((texture->m_unk_24 >> 12) & 7) != mode) {
        texture->m_unk_24 = (texture->m_unk_24 & ~0x7000u) | (mode << 12);
        texture->m_unk_2C |= 4;
    }
}

FORCE_INLINE void SetWrapV(glitch::video::ITexture *texture, unsigned int mode)
{
    if (((texture->m_unk_24 >> 15) & 7) != mode) {
        texture->m_unk_24 = (texture->m_unk_24 & ~0x38000u) | (mode << 15);
        texture->m_unk_2C |= 8;
    }
}

static inline float ChannelToFloat(unsigned char channel)
{
    return channel / 255.0f;
}

HEADER_INLINE PostEffects::EffectParamFlash::EffectParamFlash()
    : m_unk_10(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
{
}

HEADER_INLINE PostEffects::EffectParamBloomHD::EffectParamBloomHD()
    : m_unk_10(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
    , m_unk_20(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
    , m_unk_30(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
{
}

HEADER_INLINE PostEffects::EffectParamBloom::EffectParamBloom()
    : m_unk_10(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
    , m_unk_20(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
    , m_unk_30(ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0), ChannelToFloat(0))
{
}

HEADER_INLINE float PostEffects::EffectParamBulletTime::GetDownScaleFactor()
{
    return 0.75f;
}

HEADER_INLINE float PostEffects::EffectParamBrightness::GetDownScaleFactor()
{
    return 0.75f;
}

HEADER_INLINE float PostEffects::EffectParamDesaturate::GetDownScaleFactor()
{
    return 0.75f;
}

HEADER_INLINE float PostEffects::EffectParam::GetDownScaleFactor()
{
    return 1.0f;
}

HEADER_INLINE bool PostEffects::EffectParam::NeedsSceneRedraw()
{
    return true;
}

HEADER_INLINE bool PostEffects::EffectParam::NeedsBufferRefresh()
{
    return true;
}

HEADER_INLINE void PostEffects::EffectParam::Activate()
{
}

void PostEffects::EffectParamDepthOfField::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_10 = m_material->m_unk_4->getParameterID("scale", 0);
    m_unk_8 = 0.004f;

    m_unk_12 = m_material->m_unk_4->getParameterID("focus", 0);
    m_unk_C = 1.4f;
}

void PostEffects::EffectParamShockWave::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_22 = m_material->m_unk_4->getParameterID("timeFactor", 0);
    m_unk_10 = 0.0f;

    m_unk_24 = m_material->m_unk_4->getParameterID("shockParams", 0);
    m_unk_14.set(10.0f, 0.8f, 0.1f);

    m_unk_20 = m_material->m_unk_4->getParameterID("center", 0);
}

void PostEffects::EffectParamRadialBlur::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_14 = m_material->m_unk_4->getParameterID("radiusSQ", 0);
    m_unk_10 = 1.0f;

    m_unk_16 = m_material->m_unk_4->getParameterID("center", 0);
}

void PostEffects::EffectParamBloom::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_40 = m_material->m_unk_4->getParameterID("blurOffsetX", 0);
    m_unk_8 = 0.008f;

    m_unk_42 = m_material->m_unk_4->getParameterID("blurOffsetY", 0);
    m_unk_C = 0.01f;

    m_unk_44 = m_material->m_unk_4->getParameterID("threshold", 0);
    m_unk_10 = glitch::core::vector4d<float>(0.6f, 0.5f, 0.4f, 0.0f);

    m_unk_46 = m_material->m_unk_4->getParameterID("bloomFactor", 0);
    m_unk_20 = glitch::core::vector4d<float>(0.5f, 0.5f, 0.5f, 1.0f);

    m_unk_48 = m_material->m_unk_4->getParameterID("origFactor", 0);
    m_unk_30 = glitch::core::vector4d<float>(1.0f, 1.0f, 1.0f, 1.0f);
}

void PostEffects::EffectParamBloomHD::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_40 = m_material->m_unk_4->getParameterID("blurOffsetX", 0);
    m_unk_8 = 0.004f;

    m_unk_42 = m_material->m_unk_4->getParameterID("blurOffsetY", 0);
    m_unk_C = 0.005f;

    m_unk_44 = m_material->m_unk_4->getParameterID("threshold", 0);
    m_unk_10 = glitch::core::vector4d<float>(0.6f, 0.5f, 0.4f, 0.0f);

    m_unk_46 = m_material->m_unk_4->getParameterID("bloomFactor", 0);
    m_unk_20 = glitch::core::vector4d<float>(0.5f, 0.5f, 0.5f, 1.0f);

    m_unk_48 = m_material->m_unk_4->getParameterID("origFactor", 0);
    m_unk_30 = glitch::core::vector4d<float>(1.0f, 1.0f, 1.0f, 1.0f);
}

void PostEffects::EffectParamFlash::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_26 = m_material->m_unk_4->getParameterID("threshold", 0);
    m_unk_10 = glitch::core::vector4d<float>(0.0f, 0.0f, 0.0f, 0.0f);

    m_unk_22 = m_material->m_unk_4->getParameterID("blurOffsetX", 0);
    m_unk_8 = 0.004f;

    m_unk_24 = m_material->m_unk_4->getParameterID("blurOffsetY", 0);
    m_unk_C = 0.005f;
}

void PostEffects::EffectParamPhoto::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_10 = m_material->m_unk_4->getParameterID("offsetX", 0);
    m_unk_8 = 0.004f;

    m_unk_12 = m_material->m_unk_4->getParameterID("offsetY", 0);
    m_unk_C = 0.005f;
}

void PostEffects::EffectParamFilter::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_3C = m_material->m_unk_4->getParameterID("offsetX", 0);
    m_unk_8 = 0.008f;

    m_unk_3E = m_material->m_unk_4->getParameterID("offsetY", 0);
    m_unk_C = 0.01f;
    m_unk_10 = 1.0f;

    m_unk_40 = m_material->m_unk_4->getParameterID("offset", 0);
    m_unk_14 = 0.0f;

    m_unk_42 = m_material->m_unk_4->getParameterID("weight0", 0);
    m_unk_18.set(0.0f, 0.0f, 0.0f);

    m_unk_44 = m_material->m_unk_4->getParameterID("weight1", 0);
    m_unk_24.set(0.0f, 1.0f, 0.0f);

    m_unk_46 = m_material->m_unk_4->getParameterID("weight2", 0);
    m_unk_30.set(0.0f, 0.0f, 0.0f);
}

void PostEffects::EffectParamDesaturate::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_E = m_material->m_unk_4->getParameterID("desaturate", 0);
    m_unk_8 = 0.5f;
}

void PostEffects::EffectParamNull::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);
}

void PostEffects::EffectParamBulletTime::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_12 = m_material->m_unk_4->getParameterID("glowFactor", 0);
    m_unk_8 = 0.1f;

    m_unk_14 = m_material->m_unk_4->getParameterID("blurOffsetX", 0);
    m_unk_C = 0.004f;
}

void PostEffects::EffectParamLens::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_18 = m_material->m_unk_4->getParameterID("scale", 0);
    m_unk_8 = -0.25f;

    m_unk_1A = m_material->m_unk_4->getParameterID("uvScale", 0);
    m_unk_C = 1.0f;

    m_unk_1C = m_material->m_unk_4->getParameterID("offsetX", 0);
    m_unk_10 = 0.03125f;

    m_unk_1E = m_material->m_unk_4->getParameterID("offsetY", 0);
    m_unk_14 = 0.1875f;
}

void PostEffects::EffectParamKillCam::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_10 = m_material->m_unk_4->getParameterID("desaturate", 0);
    m_unk_C = 0.5f;
}

void PostEffects::PostDraw(bool isFirstPass)
{
    if (m_unk_8 == EPOST_EFFECTS_N1)
        return;

    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    EffectParam *effect = m_unk_C[m_unk_8];
    if (!effect)
        printf("assert %s failed(%d) %s\n", "param", 0x319, SOURCE_FILE);
    if (effect->NeedsBufferRefresh())
        driver->popRenderTarget();
    if (m_unk_8 != EPOST_EFFECTS_N1 && isFirstPass)
        PreDraw_2();

    SetWrapU(m_unk_50.get(), TEXTURE_WRAP_CLAMP);
    SetWrapV(m_unk_50.get(), TEXTURE_WRAP_CLAMP);
    driver->beginScene2D();
    const glitch::core::recti viewport(0, 0, static_cast<int>(g_ScreenW * GetDeviceScaleFactor()), static_cast<int>(g_ScreenH * GetDeviceScaleFactor()));
    driver->setViewport(viewport);

    if (m_unk_8 != EPOST_EFFECTS_N1) {
        effect->Apply();
        driver->setMaterial(effect->m_material, NULL);
    } else {
        boost::intrusive_ptr<glitch::video::CMaterial> material = driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(11), true);
        const unsigned short textureId = material->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(2), 0);
        PARAMETERS(material)->setParameter(textureId, 0, m_unk_50);
        driver->setMaterial(material, NULL);
    }

    const bool depthMask = driver->getDepthMask();
    driver->setDepthMask(false);
    driver->draw(m_unk_60, glitch::video::CPrimitiveStream(0, 4, 0, 4, 0xff, 4), NULL);
    driver->setDepthMask(depthMask);
    driver->endScene2D();

    if (m_unk_8 != EPOST_EFFECTS_N1 && isFirstPass) {
        m_sceneManager->m_unk_14->setViewport(CLevel::GetLevel()->GetDownScaleViewport());
        SetWrapU(m_unk_50.get(), TEXTURE_WRAP_CLAMP);
        SetWrapV(m_unk_50.get(), TEXTURE_WRAP_CLAMP);
    }
}

PostEffects::PostEffects(glitch::scene::CSceneManager *sceneManager)
    : m_sceneManager(sceneManager)
    , m_unk_8(EPOST_EFFECTS_N1)
{
    for (int i = 0; i < EFFECT_COUNT; ++i)
        m_unk_C[i] = NULL;

    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    k_srcSize = driver->getScreenSize();
    k_dstSize = glitch::core::dimension2di(g_ScreenW, g_ScreenH);
    const glitch::core::dimension2di textureSize(k_srcSize.Width, k_srcSize.Height - 1);

    const bool keepsSize = GetOption(driver, DRIVER_OPTION_KEEP_SIZE);
    driver->setOption(DRIVER_OPTION_KEEP_SIZE, true);
    m_unk_50 = driver->m_textureManager->addTexture(textureSize, "MRTColorTarget", static_cast<glitch::video::E_PIXEL_FORMAT>(5), true);
    SetWrapU(m_unk_50.get(), 0);
    SetWrapV(m_unk_50.get(), 0);
    m_unk_58 = driver->createRenderBuffer(textureSize, static_cast<glitch::video::E_PIXEL_FORMAT>(0x1e));
    m_unk_48 = driver->createMultipleRenderTarget();
    glitch::video::IMultipleRenderTarget *sceneTarget = static_cast<glitch::video::IMultipleRenderTarget *>(m_unk_48.get());
    const boost::intrusive_ptr<glitch::video::ITexture> &sceneTexture = m_unk_50;
    sceneTarget->addTarget(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(0), sceneTexture, static_cast<glitch::video::E_TEXTURE_CUBE_MAP_FACE>(0), 0);
    sceneTarget->addTarget(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(1), m_unk_58);

    m_unk_54 = driver->m_textureManager->addTexture(textureSize, "MRTColorTarget_2", static_cast<glitch::video::E_PIXEL_FORMAT>(5), true);
    SetWrapU(m_unk_54.get(), TEXTURE_WRAP_CLAMP);
    SetWrapV(m_unk_54.get(), TEXTURE_WRAP_CLAMP);
    m_unk_4C = driver->createMultipleRenderTarget();
    glitch::video::IMultipleRenderTarget *copyTarget = static_cast<glitch::video::IMultipleRenderTarget *>(m_unk_4C.get());
    const boost::intrusive_ptr<glitch::video::ITexture> &copyTexture = m_unk_54;
    copyTarget->addTarget(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(0), copyTexture, static_cast<glitch::video::E_TEXTURE_CUBE_MAP_FACE>(0), 0);
    copyTarget->addTarget(static_cast<glitch::video::IRenderTarget::E_ATTACHMENT_TYPE>(1), m_unk_58);

    m_unk_78.UpperLeftCorner.X = 0;
    m_unk_78.UpperLeftCorner.Y = 0;
    m_unk_78.LowerRightCorner.X = k_srcSize.Width;
    m_unk_78.LowerRightCorner.Y = k_srcSize.Height;
    m_unk_68.UpperLeftCorner.X = 0;
    m_unk_68.UpperLeftCorner.Y = 0;
    m_unk_68.LowerRightCorner.X = k_dstSize.Width;
    m_unk_68.LowerRightCorner.Y = k_dstSize.Height;

    m_unk_60 = glitch::video::CVertexStreams::allocate(1, 0);
    {
        boost::intrusive_ptr<glitch::video::IBuffer> buffer = driver->createBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(0), static_cast<glitch::video::E_BUFFER_USAGE>(0), 0, NULL, true);
        m_unk_60->setStream(&m_unk_60->getStreams()[0], glitch::video::SVertexStreamData(buffer, 0, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 3, sizeof(SQuadVertex)), false);
        m_unk_60->setStream(&m_unk_60->getStreams()[1], glitch::video::SVertexStreamData(buffer, sizeof(glitch::core::vector3df), static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 2, sizeof(SQuadVertex)), false);
        m_unk_60->m_data = 4;
        buffer->reset(4 * sizeof(SQuadVertex), new char[4 * sizeof(SQuadVertex)], true);
        SMapBuffer vertexMap(buffer, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
        SQuadVertex *vertices = reinterpret_cast<SQuadVertex *>(vertexMap.m_vertex);
        const float scaleX = 1.0f / k_srcSize.Width;
        const float scaleY = 1.0f / k_srcSize.Height;
        const float bottomV = m_unk_78.LowerRightCorner.Y * scaleY;
        const float rightU = m_unk_78.LowerRightCorner.X * scaleX;
        const float topV = m_unk_78.UpperLeftCorner.Y * scaleY;
        const float leftU = m_unk_78.UpperLeftCorner.X * scaleX;
        const float bottom = static_cast<float>(m_unk_68.LowerRightCorner.Y);
        const float right = static_cast<float>(m_unk_68.LowerRightCorner.X);
        const float top = static_cast<float>(m_unk_68.UpperLeftCorner.Y);
        const float left = static_cast<float>(m_unk_68.UpperLeftCorner.X);
        vertices[0].Pos.set(right, bottom, 0.0f);
        vertices[0].TCoords.set(rightU, bottomV);
        vertices[1].Pos.set(right, top, 0.0f);
        vertices[1].TCoords.set(rightU, topV);
        vertices[3].Pos.set(left, top, 0.0f);
        vertices[3].TCoords.set(leftU, topV);
        vertices[2].Pos.set(left, bottom, 0.0f);
        vertices[2].TCoords.set(leftU, bottomV);
        m_unk_88.set(0.0f, 0.0f);
        for (int i = 0; i < 4; ++i)
            m_unk_88 += vertices[i].TCoords * 0.25f;
        vertexMap.reset(NULL, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    }

    m_unk_64 = glitch::video::CVertexStreams::allocate(1, 0);
    {
        boost::intrusive_ptr<glitch::video::IBuffer> buffer = driver->createBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(0), static_cast<glitch::video::E_BUFFER_USAGE>(0), 0, NULL, true);
        m_unk_64->setStream(&m_unk_64->getStreams()[0], glitch::video::SVertexStreamData(buffer, 0, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 3, sizeof(SQuadVertex)), false);
        m_unk_64->setStream(&m_unk_64->getStreams()[1], glitch::video::SVertexStreamData(buffer, sizeof(glitch::core::vector3df), static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 2, sizeof(SQuadVertex)), false);
        m_unk_64->m_data = 4;
        buffer->reset(4 * sizeof(SQuadVertex), new char[4 * sizeof(SQuadVertex)], true);
        SMapBuffer vertexMap(buffer, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
        SQuadVertex *vertices = reinterpret_cast<SQuadVertex *>(vertexMap.m_vertex);
        const float scaleX = 1.0f / k_srcSize.Width;
        const float scaleY = 1.0f / k_srcSize.Height;
        const float bottomV = m_unk_78.LowerRightCorner.Y * scaleY;
        const float rightU = m_unk_78.LowerRightCorner.X * scaleX;
        const float topV = m_unk_78.UpperLeftCorner.Y * scaleY;
        const float leftU = m_unk_78.UpperLeftCorner.X * scaleX;
        const float bottom = static_cast<float>(m_unk_68.LowerRightCorner.Y);
        const float right = static_cast<float>(m_unk_68.LowerRightCorner.X);
        const float top = static_cast<float>(m_unk_68.UpperLeftCorner.Y);
        const float left = static_cast<float>(m_unk_68.UpperLeftCorner.X);
        vertices[0].Pos.set(right, bottom, 0.0f);
        vertices[0].TCoords.set(rightU, bottomV);
        vertices[1].Pos.set(right, top, 0.0f);
        vertices[1].TCoords.set(rightU, topV);
        vertices[3].Pos.set(left, top, 0.0f);
        vertices[3].TCoords.set(leftU, topV);
        vertices[2].Pos.set(left, bottom, 0.0f);
        vertices[2].TCoords.set(leftU, bottomV);
        vertexMap.reset(NULL, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    }

    {
        glitch::collada::CColladaDatabase database("sof_post_effects.bdae", &glitch::collada::CColladaDatabase::DefaultFactory);

        m_unk_C[0] = new EffectParamNull;
        m_unk_C[0]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Null", NULL), NULL, 0));
        PARAMETERS(m_unk_C[0]->m_material)->setParameter(m_unk_C[0]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[1] = new EffectParamPhoto;
        m_unk_C[1]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Photo", NULL), NULL, 0));
        PARAMETERS(m_unk_C[1]->m_material)->setParameter(m_unk_C[1]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[2] = new EffectParamBloom;
        m_unk_C[2]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Bloom", NULL), NULL, 0));
        PARAMETERS(m_unk_C[2]->m_material)->setParameter(m_unk_C[2]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[3] = new EffectParamBloomHD;
        m_unk_C[3]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "BloomHD", NULL), NULL, 0));
        PARAMETERS(m_unk_C[3]->m_material)->setParameter(m_unk_C[3]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[4] = new EffectParamFilter;
        m_unk_C[4]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Filter", NULL), NULL, 0));
        PARAMETERS(m_unk_C[4]->m_material)->setParameter(m_unk_C[4]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[5] = new EffectParamFlash;
        m_unk_C[5]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Flash", NULL), NULL, 0));
        PARAMETERS(m_unk_C[5]->m_material)->setParameter(m_unk_C[5]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[6] = new EffectParamLens;
        m_unk_C[6]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Lens", NULL), NULL, 0));
        PARAMETERS(m_unk_C[6]->m_material)->setParameter(m_unk_C[6]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[7] = new EffectParamDepthOfField;
        m_unk_C[7]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "DepthOfField", NULL), NULL, 0));
        PARAMETERS(m_unk_C[7]->m_material)->setParameter(m_unk_C[7]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[8] = new EffectParamRadialBlur;
        m_unk_C[8]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "RadialBlur", NULL), NULL, 0));
        PARAMETERS(m_unk_C[8]->m_material)->setParameter(m_unk_C[8]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[9] = new EffectParamShockWave;
        m_unk_C[9]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "ShockWave", NULL), NULL, 0));
        PARAMETERS(m_unk_C[9]->m_material)->setParameter(m_unk_C[9]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[10] = new EffectParamDesaturate;
        m_unk_C[10]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Desaturate", NULL), NULL, 0));
        PARAMETERS(m_unk_C[10]->m_material)->setParameter(m_unk_C[10]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[11] = new EffectParamBrightness;
        m_unk_C[11]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Brightness", NULL), NULL, 0));
        PARAMETERS(m_unk_C[11]->m_material)->setParameter(m_unk_C[11]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[12] = new EffectParamBulletTime;
        m_unk_C[12]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "BulletTime", NULL), NULL, 0));
        PARAMETERS(m_unk_C[12]->m_material)->setParameter(m_unk_C[12]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[13] = new EffectParamKillCam;
        m_unk_C[13]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Desaturate", NULL), NULL, 0));
        PARAMETERS(m_unk_C[13]->m_material)->setParameter(m_unk_C[13]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_50);

        m_unk_C[EFFECT_COPY] = new EffectParamNull;
        m_unk_C[EFFECT_COPY]->Init(glitch::video::CMaterial::allocate(database.constructEffect(driver, "Null", NULL), NULL, 0));
        PARAMETERS(m_unk_C[EFFECT_COPY]->m_material)->setParameter(m_unk_C[EFFECT_COPY]->m_material->m_unk_4->getParameterID("texture0", 0), 0, m_unk_54);
        m_unk_C[EFFECT_COPY]->Apply();

        static_cast<EffectParamRadialBlur *>(m_unk_C[EFFECT_RADIAL_BLUR])->m_unk_8 = m_unk_88;
        static_cast<EffectParamShockWave *>(m_unk_C[EFFECT_SHOCK_WAVE])->m_unk_8 = m_unk_88;
    }
    driver->setOption(DRIVER_OPTION_KEEP_SIZE, keepsSize);
}

PostEffects::~PostEffects()
{
    for (int i = 0; i < EFFECT_COUNT; ++i)
        delete m_unk_C[i];

    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    driver->m_textureManager->removeTexture(m_unk_50);
    driver->m_textureManager->removeTexture(m_unk_54);
    m_unk_58 = NULL;
}

void PostEffects::EffectParamBrightness::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    EffectParam::Init(material);

    m_unk_E = m_material->m_unk_4->getParameterID("brightness", 0);
    m_unk_8 = 1.0f;
}

void PostEffects::EffectParam::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    m_material = material;
}

void PostEffects::PreDraw()
{
    const glitch::core::dimension2di screen(static_cast<int>(g_ScreenW * GetDeviceScaleFactor()), static_cast<int>(g_ScreenH * GetDeviceScaleFactor()));
    const glitch::core::dimension2di viewport(static_cast<int>(g_ScreenW * GetDeviceScaleFactor() * CLevel::GetLevel()->GetDownScale()),
        static_cast<int>(g_ScreenH * GetDeviceScaleFactor() * CLevel::GetLevel()->GetDownScale()));
    OnResize(viewport, screen);

    if (m_unk_8 != EPOST_EFFECTS_N1) {
        EffectParam *effect = m_unk_C[m_unk_8];
        if (!effect)
            printf("assert %s failed(%d) %s\n", "param", 0x2e2, SOURCE_FILE);
        if (effect->NeedsBufferRefresh()) {
            m_sceneManager->m_unk_14->pushRenderTarget(m_unk_48);
            m_sceneManager->m_unk_14->setViewport(CLevel::GetLevel()->GetDownScaleViewport());
            m_sceneManager->m_unk_14->setClearColor(glitch::video::SColor(0xff, 0, 0, 0xff));
            m_sceneManager->m_unk_14->clearBuffers(2);
        }
    } else {
        m_sceneManager->m_unk_14->setViewport(CLevel::GetLevel()->GetDownScaleViewport());
    }
}

void PostEffects::OnResize(const glitch::core::dimension2di &size, const glitch::core::dimension2di &)
{
    m_unk_90 = size;

    boost::intrusive_ptr<glitch::video::IBuffer> buffer = m_unk_60->getStreams()[0].m_unk_0;
    SMapBuffer vertexMap(buffer, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    SQuadVertex *vertices = reinterpret_cast<SQuadVertex *>(vertexMap.m_vertex);
    const float height = static_cast<float>(m_unk_90.Height);
    const float width = static_cast<float>(m_unk_90.Width);
    vertices[0].Pos.set(width, height, 0.0f);
    vertices[1].Pos.set(width, 0.0f, 0.0f);
    vertices[3].Pos.set(0.0f, 0.0f, 0.0f);
    vertices[2].Pos.set(0.0f, height, 0.0f);
}

void PostEffects::EffectParamLens::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_18, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_1A, 0, m_unk_C);
    PARAMETERS(m_material)->setParameter(m_unk_1C, 0, m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_1E, 0, m_unk_14);
}

void PostEffects::EffectParamDepthOfField::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_10, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_12, 0, m_unk_C);
}

void PostEffects::EffectParamRadialBlur::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_14, 0, m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_16, 0, m_unk_8);
}

void PostEffects::EffectParamShockWave::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_22, 0, m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_24, 0, m_unk_14);
    PARAMETERS(m_material)->setParameter(m_unk_20, 0, m_unk_8);
}

void PostEffects::EffectParamBrightness::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_E, 0, m_unk_8);
    m_unk_C = true;
}

void PostEffects::EffectParamPhoto::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_10, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_12, 0, m_unk_C);
}

void PostEffects::EffectParamBloom::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_40, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_42, 0, m_unk_C);
    PARAMETERS(m_material)->setParameter(m_unk_44, 0, m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_46, 0, m_unk_20);
    PARAMETERS(m_material)->setParameter(m_unk_48, 0, m_unk_30);
}

void PostEffects::EffectParamBloomHD::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_40, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_42, 0, m_unk_C);
    PARAMETERS(m_material)->setParameter(m_unk_44, 0, m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_46, 0, m_unk_20);
    PARAMETERS(m_material)->setParameter(m_unk_48, 0, m_unk_30);
}

void PostEffects::EffectParamFilter::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_3C, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_3E, 0, m_unk_C);
    PARAMETERS(m_material)->setParameter(m_unk_40, 0, m_unk_14);
    PARAMETERS(m_material)->setParameter(m_unk_42, 0, m_unk_18 * m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_44, 0, m_unk_24 * m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_46, 0, m_unk_30 * m_unk_10);
}

void PostEffects::EffectParamFlash::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_26, 0, m_unk_10);
    PARAMETERS(m_material)->setParameter(m_unk_22, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_24, 0, m_unk_C);
    m_unk_20 = true;
}

void PostEffects::EffectParamBulletTime::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_12, 0, m_unk_8);
    PARAMETERS(m_material)->setParameter(m_unk_14, 0, m_unk_C);
    m_unk_10 = true;
}

void PostEffects::EffectParamKillCam::Apply()
{
    PARAMETERS(m_material)->setParameter(m_unk_10, 0, m_unk_C);
    ++m_unk_8;
}

bool PostEffects::SkipDraw()
{
    if (m_unk_8 == EPOST_EFFECTS_N1 || !m_unk_C[m_unk_8])
        return false;
    return !m_unk_C[m_unk_8]->NeedsSceneRedraw();
}

void PostEffects::EffectParamFlash::Activate()
{
    m_unk_20 = false;
}

void PostEffects::EffectParamDesaturate::Activate()
{
    m_unk_C = false;
}

void PostEffects::EffectParamBrightness::Activate()
{
    m_unk_C = false;
}

void PostEffects::EffectParamBulletTime::Activate()
{
    m_unk_10 = false;
}

void PostEffects::EffectParamKillCam::Activate()
{
    m_unk_8 = 0;
}

void PostEffects::EffectParamNull::Apply()
{
}

void PostEffects::ActivateEffect(PostEffects::EPostEffects effect)
{
    if (static_cast<unsigned int>(effect) >= EFFECT_COUNT)
        printf("assert %s failed(%d) %s\n", "0 <= effect && effect < k_numEffects", 0x37b, SOURCE_FILE);
    m_unk_8 = effect;
    m_unk_C[effect]->Activate();
    const float downScale = (!IsHighGraphicsDevice() && !CLevel::GetLevel()->s_bHideInterface && MpManager::GetInstance()->IsMultiplayerGame() && Is1024x768Res())
        ? m_unk_C[m_unk_8]->GetDownScaleFactor()
        : 1.0f;
    CLevel::GetLevel()->SetDownScale(downScale);
}

void PostEffects::PreDraw_2()
{
    if (m_unk_8 == EPOST_EFFECTS_N1 || !m_unk_C[m_unk_8])
        printf("assert %s failed(%d) %s\n", "param", 0x2f9, SOURCE_FILE);
    const glitch::core::recti viewport(0, 0, k_srcSize.Width, k_srcSize.Height);
    m_sceneManager->m_unk_14->pushRenderTarget(m_unk_4C);
    m_sceneManager->m_unk_14->setViewport(viewport);
    m_sceneManager->m_unk_14->setClearColor(glitch::video::SColor(0xff, 0xff, 0, 0xff));
    m_sceneManager->m_unk_14->clearBuffers(1);
}

void PostEffects::DesactivateEffect()
{
    m_unk_8 = EPOST_EFFECTS_N1;
    CLevel::GetLevel()->SetDownScale(1.0f);
}

bool PostEffects::EffectParamKillCam::NeedsSceneRedraw()
{
    return m_unk_8 <= 1;
}

bool PostEffects::EffectParamKillCam::NeedsBufferRefresh()
{
    return m_unk_8 <= 1;
}

void PostEffects::EffectParamDesaturate::Apply()
{
}

bool PostEffects::EffectParamFlash::NeedsBufferRefresh()
{
    return !m_unk_20;
}

void PostEffects::EffectParam::Apply()
{
}
