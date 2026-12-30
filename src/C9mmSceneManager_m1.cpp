#include "glitch/ps/PSConstants.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CCustomSceneNodeFactory.h"
#include "glitch/scene/CEmptySceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CMaterial.h"
#include <cfloat>

namespace glitch { namespace core {

template <typename T>
void heapsort(T *array, int size);

}}

extern int Stats[2];

bool C9mmSceneManager::registerNodeForRendering(
    glitch::scene::ISceneNode *node,
    const boost::intrusive_ptr<glitch::video::CMaterial> &material,
    void *userData,
    glitch::scene::E_SCENE_NODE_RENDER_PASS pass,
    const glitch::core::vector3df *pos,
    int layer)
{
    if (!node || node->getRenderingLayer() != 10000) {
        return glitch::scene::CSceneManager::registerNodeForRendering(
            node, material, userData, pass, pos, layer);
    }

    if (pass == 4) {
        glitch::scene::CSceneManager::SDefaultNodeEntry entry(node, material, userData, layer);
        m_unk_1B4.push_back(entry);
    } else if (pass == 8) {
        glitch::scene::CSceneManager::SDefaultNodeEntry entry(node, material, userData, layer);
        m_unk_1C0.push_back(entry);
    } else if (pass == 3) {
        glitch::scene::CSceneManager::SDefaultNodeEntry entry(node, material, userData, layer);
        if (m_unk_1AA) {
            m_unk_1B4.push_back(entry);
        } else {
            m_unk_1C0.push_back(entry);
        }
    } else {
        return glitch::scene::CSceneManager::registerNodeForRendering(
            node, material, userData, pass, pos, layer);
    }

    ++::Stats[0];
    ++::Stats[1];
    return true;
}

C9mmSceneManager::C9mmSceneManager(
    glitch::video::IVideoDriver *driver,
    boost::intrusive_ptr<glitch::io::IFileSystem> fileSystem,
    glitch::gui::ICursorControl *cursorControl,
    glitch::scene::IMeshCache *meshCache,
    glitch::gui::IGUIEnvironment *guiEnvironment)
    : glitch::scene::CSceneManager(driver, fileSystem, cursorControl, meshCache, guiEnvironment)
{
    m_globalRootSceneNode = new CGlobalRootSceneNode(0);
    m_globalRootSceneNode->setName("GlobalRoot");
    m_name->addChild(m_globalRootSceneNode);

    glitch::scene::CCustomSceneNodeFactory *factory =
        new glitch::scene::CCustomSceneNodeFactory(this, cursorControl, fileSystem);
    registerSceneNodeFactory(reinterpret_cast<glitch::scene::ISceneNodeFactory *>(factory));
    factory->drop();

    m_unk_1AB = false;
}

bool C9mmSceneManager::isCulled(const glitch::scene::ISceneNode *node)
{
    if (!m_unk_170) {
        return false;
    }

    int culling = node->m_automaticCulling;
    if (culling == 2) {
        if (m_zoneViewFrustums) {
            for (int i = static_cast<int>(m_zoneViewFrustums->size()) - 1; i >= 0; --i) {
                const glitch::core::aabbox3df &box = node->getTransformedBoundingBox();
                if ((*m_zoneViewFrustums)[i].intersects(box)) {
                    return false;
                }
            }
            return true;
        }
        if (!m_cameraSceneNode) {
            return false;
        }
        const glitch::core::aabbox3df &box = node->getTransformedBoundingBox();
        return m_cameraSceneNode->getViewFrustum().intersects3(box) == 0;
    }

    if (culling == 8) {
        if (m_zoneViewFrustums) {
            for (int i = 0; i < static_cast<int>(m_zoneViewFrustums->size()); ++i) {
                const glitch::core::aabbox3df &box = node->getTransformedBoundingBox();
                if ((*m_zoneViewFrustums)[i].intersects3(box)) {
                    return false;
                }
            }
            return true;
        }
        if (!m_cameraSceneNode) {
            return false;
        }
        const glitch::core::aabbox3df &box = node->getTransformedBoundingBox();
        return m_cameraSceneNode->getViewFrustum().intersects3(box) == 0;
    }

    if (culling == 1) {
        const glitch::core::aabbox3df &box = node->getTransformedBoundingBox();
        if (m_zoneViewFrustums) {
            for (int i = static_cast<int>(m_zoneViewFrustums->size()) - 1; i >= 0; --i) {
                const glitch::scene::SViewFrustum &frustum = (*m_zoneViewFrustums)[i];
                if (box.MinEdge.X <= frustum.m_unk_6C.MaxEdge.X &&
                    box.MinEdge.Y <= frustum.m_unk_6C.MaxEdge.Y &&
                    box.MinEdge.Z <= frustum.m_unk_6C.MaxEdge.Z &&
                    frustum.m_unk_6C.MinEdge.X <= box.MaxEdge.X &&
                    frustum.m_unk_6C.MinEdge.Y <= box.MaxEdge.Y &&
                    frustum.m_unk_6C.MinEdge.Z <= box.MaxEdge.Z) {
                    return false;
                }
            }
            return true;
        }
        if (!m_cameraSceneNode) {
            return false;
        }
        const glitch::core::aabbox3df &camBox = node->getTransformedBoundingBox();
        return m_cameraSceneNode->getViewFrustum().intersects3(camBox) == 0;
    }

    return false;
}

void C9mmSceneManager::renderLists(glitch::video::IVideoDriver *driver)
{
    if (m_unk_48.size() >= 2) {
        float maxDist = -1.0f;
        float minDist = FLT_MAX;
        glitch::scene::ISceneNode *closestNode = NULL;
        float overallMin = FLT_MAX;

        for (unsigned int i = 0; i < m_unk_48.size(); ++i) {
            if (m_unk_48[i].m_unk_0->getRenderingLayer() != 20000) {
                glitch::scene::CSceneManager::SDistanceNodeEntry &entry = m_unk_48[i];
                double dist = entry.m_unk_8;
                if (dist > static_cast<double>(maxDist)) {
                    maxDist = static_cast<float>(dist);
                }
                if (dist < static_cast<double>(minDist)) {
                    minDist = static_cast<float>(dist);
                    closestNode = entry.m_unk_0;
                }
            }
            if (m_unk_48[i].m_unk_8 < static_cast<double>(overallMin)) {
                overallMin = static_cast<float>(m_unk_48[i].m_unk_8);
            }
        }

        float negOffset = (overallMin < 0.0f) ? overallMin : 0.0f;
        bool keptClosest = false;
        maxDist += 1.0f;

        std::vector<glitch::scene::CSceneManager::SDistanceNodeEntry,
                    glitch::core::SAllocator<glitch::scene::CSceneManager::SDistanceNodeEntry> >::iterator it =
            m_unk_48.begin();
        while (it != m_unk_48.end()) {
            if (it->m_unk_0->getRenderingLayer() == 20000) {
                it->m_unk_8 += static_cast<double>(maxDist - negOffset);
                ++it;
            } else if (!keptClosest && it->m_unk_0 == closestNode) {
                keptClosest = true;
                ++it;
            } else {
                it = m_unk_48.erase(it);
            }
        }

        if (m_unk_48.size() >= 2) {
            glitch::core::heapsort(&m_unk_48[0], static_cast<int>(m_unk_48.size()));
        }
    }

    glitch::scene::CSceneManager::renderLists(driver);
}
