#include "glitch/ps/PSConstants.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/CZonesManager.h"
#include "game/PostEffects.h"
#include "game/SStats.h"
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

extern SStats Stats;

void C9mmSceneManager::drawAll(glitch::scene::ISceneNode *root)
{
    if (!CLevel::GetLevel()) {
        glitch::scene::CSceneManager::drawAll(root);
        return;
    }

    drawInit(m_unk_18);
    setupCamera();
    registerSceneNodes(root);

    PostEffects *postEffects = CLevel::GetLevel()->m_postEffects;
    bool drawRefraction = false;
    if (hasRefractionObjects()) {
        const PostEffects::EPostEffects effect = postEffects->m_unk_8;
        if (effect == -1) {
            postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(0));
            drawRefraction = true;
        } else if (effect == 0 || effect == 8 || effect == 1) {
            drawRefraction = true;
        }
    }

    if (Application::GetInstance()->m_unk_B7) {
        postEffects->PreDraw();
    }
    if (!postEffects->SkipDraw()) {
        renderLists(m_unk_18);
        CLevel::GetLevel()->RenderActiveCollisions();
    }

    m_unk_160 = static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(9);
    Stats.reset(&m_attributes);
    if (Application::GetInstance()->m_unk_B7) {
        postEffects->PostDraw(false);
    }
    drawAllRefraction(drawRefraction);
}

void C9mmSceneManager::drawAllRefraction(bool enabled)
{
    if (enabled && (m_unk_1B4.size() != 0 || m_unk_1C0.size() != 0)) {
        if (m_cameraSceneNode) {
            m_cameraSceneNode->onRegisterSceneNode();
            renderList(static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(0), m_unk_3C, true, false);
        }

        if (m_unk_1B4.size() != 0) {
            if (m_unk_1B4.size() > 1) {
                glitch::core::heapsort(&m_unk_1B4[0], static_cast<int>(m_unk_1B4.size()));
            }
            renderList(static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(4), m_unk_1B4, true, false);
        }

        if (m_unk_1C0.size() != 0) {
            if (m_unk_1C0.size() > 1) {
                glitch::core::heapsort(&m_unk_1C0[0], static_cast<int>(m_unk_1C0.size()));
            }
            renderList(static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(4), m_unk_1C0, true, false);
        }
    }

    m_unk_3C.resize(0);
    m_unk_1B4.resize(0);
    m_unk_1C0.resize(0);
}

void C9mmSceneManager::registerSceneNodes(glitch::scene::ISceneNode *root)
{
    if (!root) {
        root = m_name;
    }

    glitch::scene::ISceneNode *const stopParent = root->getParent();
    glitch::scene::ISceneNode::ChildList::iterator it =
        glitch::scene::ISceneNode::ChildList::s_iterator_to(*root);
    glitch::scene::ISceneNode::ChildList::iterator end = it;
    ++end;
    glitch::scene::ISceneNode *parent = stopParent;

    do {
        glitch::scene::ISceneNode *node = &(*it);
        if ((node->m_unk_108 & 1) != 0 && !isCulled(node) && node->onRegisterSceneNode()) {
            parent = node;
            it = node->m_children.begin();
            end = node->m_children.end();
        } else {
            ++it;
        }

        while (it == end) {
            if (parent == stopParent) {
                return;
            }
            glitch::scene::ISceneNode *child = parent;
            parent = child->getParent();
            it = glitch::scene::ISceneNode::ChildList::s_iterator_to(*child);
            ++it;
            end = parent->m_children.end();
        }
    } while (parent != stopParent);
}

bool C9mmSceneManager::hasRefractionObjects()
{
    return m_unk_1B4.size() != 0 || m_unk_1C0.size() != 0;
}

void C9mmSceneManager::setupCamera()
{
    m_unk_E8 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    if (!m_cameraSceneNode)
        return;

    m_cameraSceneNode->onRegisterSceneNode();
    m_unk_E8 = m_cameraSceneNode->getAbsolutePosition();

    if (CZonesManager::Singleton) {
        const glitch::scene::SViewFrustum *frustum = &m_cameraSceneNode->getViewFrustum();
        CZonesManager::GetInstance()->UpdateVisibility(frustum);
    }
}

void C9mmSceneManager::clear()
{
    m_globalRootSceneNode->removeAll();
    glitch::scene::CSceneManager::clear();
    m_name->addChild(m_globalRootSceneNode);
    m_unk_3C.clear();
}

bool C9mmSceneManager::registerNodeForRendering(
    glitch::scene::ISceneNode *node,
    const boost::intrusive_ptr<glitch::video::CMaterial> &material,
    void *userData,
    glitch::scene::E_SCENE_NODE_RENDER_PASS pass,
    const glitch::core::vector3df *pos,
    int layer)
{
    if (node && node->getRenderingLayer() == 10000) {
        switch (pass) {
        case 4:
            m_unk_1B4.push_back(
                glitch::scene::CSceneManager::SDefaultNodeEntry(node, material, userData, layer));
            break;
        case 8:
            m_unk_1C0.push_back(
                glitch::scene::CSceneManager::SDefaultNodeEntry(node, material, userData, layer));
            break;
        case 3:
            if (m_unk_1AA) {
                m_unk_1B4.push_back(
                    glitch::scene::CSceneManager::SDefaultNodeEntry(node, material, userData, layer));
            } else {
                m_unk_1C0.push_back(
                    glitch::scene::CSceneManager::SDefaultNodeEntry(node, material, userData, layer));
            }
            break;
        default:
            return glitch::scene::CSceneManager::registerNodeForRendering(
                node, material, userData, pass, pos, layer);
        }

        ++::Stats.m_unk_0;
        ++::Stats.m_unk_4;
        return true;
    }

    return glitch::scene::CSceneManager::registerNodeForRendering(
        node, material, userData, pass, pos, layer);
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

    switch (node->m_automaticCulling) {
    case 2:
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
        return !m_cameraSceneNode->getViewFrustum().intersects3(node->getTransformedBoundingBox());

    case 8:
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
        return !m_cameraSceneNode->getViewFrustum().intersects3(node->getTransformedBoundingBox());

    case 1: {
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
        return !m_cameraSceneNode->getViewFrustum().intersects3(node->getTransformedBoundingBox());
    }

    default:
        return false;
    }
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
