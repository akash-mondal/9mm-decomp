#include "glitch/ps/PSConstants.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/line3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/IMeshSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include <cstdio>
#include <cstring>

extern glitch::scene::CSceneManager *g_sceneManager;
extern glitch::IDevice *g_device;

unsigned int g_nRandomSeed;
gameswf::hash<gameswf::tu_stringi, gameswf::tu_string, gameswf::stringi_hash_functor<gameswf::tu_stringi> > s_config;

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > MaterialParameters;
typedef glitch::scene::ISceneNode::ChildList::const_iterator ConstChildIterator;
typedef glitch::scene::ISceneNode::ChildList::iterator ChildIterator;

static const unsigned short INVALID_PARAMETER = 0xffff;

static inline MaterialParameters *GetParameters(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    return reinterpret_cast<MaterialParameters *>(material.get());
}

int getRand()
{
    g_nRandomSeed = g_nRandomSeed * 1664525 + 1013904223;
    return g_nRandomSeed >> 16;
}

const glitch::scene::ISceneNode *GetColladaNodeFromVisualScene(const char *name, const glitch::scene::ISceneNode *node)
{
    const glitch::scene::ISceneNode *found = node;
    if (strcmp(node->getName(), name) == 0)
        return found;
    for (ConstChildIterator it = node->getChildren().begin(); !(it == node->getChildren().end()); ++it) {
        found = GetColladaNodeFromVisualScene(name, &*it);
        if (found)
            return found;
    }
    return 0;
}

const glitch::scene::ISceneNode *GetColladaCameraFromVisualScene(const glitch::scene::ISceneNode *node, const char *name)
{
    const glitch::scene::ISceneNode *found = node;
    if (node->getType() == 0x63656164) {
        if (!name || strcmp(node->getUID(), name) == 0)
            return found;
    }
    for (ConstChildIterator it = node->getChildren().begin(); it != node->getChildren().end(); ++it) {
        found = GetColladaCameraFromVisualScene(&*it, name);
        if (found)
            return found;
    }
    return 0;
}

int random(int range)
{
    if (range <= 0)
        return 0;
    return getRand() % range;
}

int random(int low, int high)
{
    const int range = high - low;
    if (range <= 0)
        return 0;
    return getRand() % range + low;
}

float getRand(float low, float high)
{
    return low + (high - low) * (getRand() * (1.0f / 65535.0f));
}

int getRand(int low, int high)
{
    getRand();
    return getRand() % (high - low + 1) + low;
}

gameswf::tu_string GetConfigValue(const char *name, const char *defaultValue)
{
    gameswf::tu_string value(defaultValue);
    s_config.get(name, &value);
    return value;
}

void DebugRenderTriangle(const glitch::core::triangle3df &tri, const glitch::video::SColor &color)
{
    glitch::video::IVideoDriver *driver = g_sceneManager->m_unk_14;
    bool oldDepthTest = driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> mat =
        driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(2), true);
    const int paramId = mat->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);

    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), glitch::core::matrix4());
    GetParameters(mat)->setParameterCvt(paramId, 0, color);
    driver->setMaterial(mat, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    driver->setDepthTestEnable(false);
    driver->draw3DLine(tri.pointA, tri.pointB, glitch::video::SColor(255, 255, 255, 255));
    driver->draw3DLine(tri.pointB, tri.pointC, glitch::video::SColor(255, 255, 255, 255));
    driver->draw3DLine(tri.pointC, tri.pointA, glitch::video::SColor(255, 255, 255, 255));
    driver->setDepthTestEnable(oldDepthTest);
}

void SetRimlightIntensity(glitch::scene::ISceneNode *node, float intensity)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        glitch::scene::IMesh *mesh = static_cast<glitch::scene::IMeshSceneNode *>(node)->getMesh().get();
        int count = static_cast<int>(mesh->getMeshBufferCount());
        for (int i = 0; i < count; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> mat = mesh->getMaterial(i);
            int paramId = mat->m_unk_4->getParameterID("RimLightIntensity", 0);
            if (paramId != INVALID_PARAMETER) {
                float val = 0.0f;
                GetParameters(mat)->getParameter(paramId, &val, 0);
                val = intensity;
                GetParameters(mat)->setParameter(paramId, 0, val);
            }
        }
    }

    for (ChildIterator it = node->m_children.begin();
         it != node->m_children.end(); ++it) {
        SetRimlightIntensity(&(*it), intensity);
    }
}

void ScaleRimlightIntensity(glitch::scene::ISceneNode *node, float scale)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        glitch::scene::IMesh *mesh = static_cast<glitch::scene::IMeshSceneNode *>(node)->getMesh().get();
        int count = static_cast<int>(mesh->getMeshBufferCount());
        for (int i = 0; i < count; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> mat = mesh->getMaterial(i);
            int paramId = mat->m_unk_4->getParameterID("RimLightIntensity", 0);
            if (paramId != INVALID_PARAMETER) {
                float val = 0.0f;
                GetParameters(mat)->getParameter(paramId, &val, 0);
                val *= scale;
                GetParameters(mat)->setParameter(paramId, 0, val);
            }
        }
    }

    for (ChildIterator it = node->m_children.begin();
         it != node->m_children.end(); ++it) {
        ScaleRimlightIntensity(&(*it), scale);
    }
}

void DebugRenderLine(const glitch::core::line3df &line, const glitch::video::SColor &color, bool depthTest)
{
    glitch::video::IVideoDriver *driver = g_sceneManager->m_unk_14;
    bool oldDepthTest = driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> mat =
        driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(2), true);
    const int paramId = mat->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);

    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), glitch::core::matrix4());
    GetParameters(mat)->setParameterCvt(paramId, 0, color);
    driver->setMaterial(mat, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    if (!depthTest) {
        driver->setDepthTestEnable(false);
    }
    driver->draw3DLine(line.start, line.end, glitch::video::SColor(255, 255, 255, 255));
    driver->setDepthTestEnable(oldDepthTest);
}

void SetRimlightTexture(glitch::scene::ISceneNode *node, const char *textureName)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        glitch::scene::IMesh *mesh = static_cast<glitch::scene::IMeshSceneNode *>(node)->getMesh().get();
        int count = static_cast<int>(mesh->getMeshBufferCount());
        for (int i = 0; i < count; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> mat = mesh->getMaterial(i);
            const unsigned short paramId = mat->m_unk_4->getParameterID("RimMap", 0);
            if (paramId != INVALID_PARAMETER) {
                char path[64];
                std::sprintf(path, "./textures/%s.tga", textureName);
                boost::intrusive_ptr<glitch::video::ITexture> tex =
                    g_device->m_nullDriver->m_textureManager->getTexture(path, 0).get();
                GetParameters(mat)->setParameter(paramId, 0, tex);
            }
        }
    }

    for (ChildIterator it = node->m_children.begin();
         it != node->m_children.end(); ++it) {
        SetRimlightTexture(&(*it), textureName);
    }
}

void DebugRenderTriangle2(const glitch::core::triangle3df &tri, const glitch::video::SColor &color)
{
    glitch::video::IVideoDriver *driver = g_sceneManager->m_unk_14;

    boost::intrusive_ptr<glitch::video::CMaterial> mat =
        driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(2), true);
    const int paramId = mat->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);

    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), glitch::core::matrix4());
    GetParameters(mat)->setParameterCvt(paramId, 0, color);
    driver->setMaterial(mat, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));
    driver->draw3DTriangle(tri, glitch::video::SColor(255, 255, 255, 255));
}
