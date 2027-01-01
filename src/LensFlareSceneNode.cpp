#include "game/LensFlareSceneNode.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/SColor.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include <cmath>
#include <cstdio>
#include "functions.h"
#include "globals.h"


typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> >
    LensFlareMaterialParams;

LensFlareSceneNode::LensFlareSceneNode(int type)
    : glitch::scene::ISceneNode(
          type,
          glitch::core::vector3df(0.0f, 0.0f, 0.0f),
          glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f))
{
}

LensFlareSceneNode::~LensFlareSceneNode()
{
    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        if (m_unk_13C[i]) {
            m_unk_13C[i]->remove();
            m_unk_13C[i]->drop();
        }
    }
    m_unk_13C.clear();
    m_unk_148.clear();
    m_unk_154.clear();
}

void LensFlareSceneNode::AddBillboard(
    boost::intrusive_ptr<glitch::video::ITexture> texture,
    bool hasAlpha,
    float size,
    float offset)
{
    glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;

    if (m_unk_130.size() == 0) {
        const int technique = hasAlpha ? 2 : 0;
        glitch::collada::CColladaDatabase db("sof_lensflare.bdae", &glitch::collada::CColladaDatabase::DefaultFactory);
        boost::intrusive_ptr<glitch::video::CMaterialRenderer> renderer =
            db.constructEffect(driver, "sof_lensflare-fx", NULL);
        boost::intrusive_ptr<glitch::video::CMaterial> material =
            glitch::video::CMaterial::allocate(renderer, NULL, technique);
        material->setTechnique(technique);
        m_unk_130.push_back(material);
    } else {
        const unsigned char technique = hasAlpha ? 3 : 1;
        glitch::collada::CColladaDatabase db("sof_lensflare.bdae", &glitch::collada::CColladaDatabase::DefaultFactory);
        boost::intrusive_ptr<glitch::video::CMaterialRenderer> renderer =
            db.constructEffect(driver, "sof_lensflare-fx", NULL);
        boost::intrusive_ptr<glitch::video::CMaterial> material =
            glitch::video::CMaterial::allocate(renderer, NULL, technique);
        material->setTechnique(technique);
        m_unk_130.push_back(material);
    }

    const unsigned short paramId = m_unk_130.back()->m_unk_4->getParameterID(
        static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(2), 0);
    reinterpret_cast<LensFlareMaterialParams *>(m_unk_130.back().get())->setParameterCvt(paramId, 0, texture);

    m_unk_148.push_back(size);
    m_unk_154.push_back(offset);

    const float s = m_unk_148.back();
    const float scaledSize = m_unk_128 * s;
    const glitch::core::dimension2df billboardSize(scaledSize, scaledSize);
    glitch::scene::CBillboardSceneNode *billboard =
        new glitch::scene::CBillboardSceneNode(
            driver, 0, zero, billboardSize,
            glitch::video::SColor(255, 255, 255, 255),
            glitch::video::SColor(255, 255, 255, 255));
    m_unk_13C.push_back(billboard);

    m_unk_13C.back()->setMaterial(m_unk_130.back());
    m_unk_13C.back()->setRenderingLayer(m_unk_13C.size() != 1 ? -0x400 : 0x400);

    char name[32];
    sprintf(name, "flare: %d", static_cast<int>(m_unk_13C.size()));
    m_unk_13C.back()->setName(name);
    addChild(m_unk_13C.back());
}

void LensFlareSceneNode::render(void *)
{
    glitch::scene::CSceneManager *sceneManager = m_sceneManager;
    if (!sceneManager->m_cameraSceneNode) {
        return;
    }
    if (!sceneManager->m_unk_14) {
        return;
    }

    glitch::core::vector3df camPos = sceneManager->m_cameraSceneNode->getAbsolutePosition();
    glitch::core::vector3df nodePos = getAbsolutePosition();

    float dist = (camPos - nodePos).getLength();

    const glitch::core::vector3df &target = sceneManager->m_cameraSceneNode->getTarget();
    glitch::core::vector3df camDir(
        target.X - camPos.X,
        target.Y - camPos.Y,
        target.Z - camPos.Z);
    camDir.normalize();

    glitch::core::vector3df flareVec;
    const glitch::core::vector3df currentPos = getAbsolutePosition();
    flareVec = glitch::core::vector3df(
        (dist * camDir.X + camPos.X) - currentPos.X,
        (dist * camDir.Y + camPos.Y) - currentPos.Y,
        (dist * camDir.Z + camPos.Z) - currentPos.Z);
    float flareDist = sqrtf(
        flareVec.X * flareVec.X +
        flareVec.Y * flareVec.Y +
        flareVec.Z * flareVec.Z);
    flareVec.normalize();

    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        float offset = flareDist * m_unk_154[i];
        glitch::core::vector3df billPos(
            offset * flareVec.X,
            offset * flareVec.Y,
            offset * flareVec.Z);
        m_unk_13C[i]->setPosition(billPos);
    }
}

void LensFlareSceneNode::onAnimate(unsigned int timeMs)
{
    if (!m_unk_124 && m_sceneManager->m_cameraSceneNode) {
        setPosition(m_initialPos + read_again(m_sceneManager->m_cameraSceneNode)->getAbsolutePosition());
    }
    glitch::scene::ISceneNode::onAnimate(timeMs);
}

void LensFlareSceneNode::SetScale(float scale)
{
    m_unk_128 = scale;
    for (int i = 0; i < m_unk_13C.size(); ++i) {
        m_unk_13C[i]->setSize(glitch::core::dimension2df(m_unk_148[i] * m_unk_128, m_unk_148[i] * m_unk_128));
    }
}

bool LensFlareSceneNode::onRegisterSceneNode()
{
    const bool visible = (m_unk_108 & 1) != 0;
    if (visible) {
        m_sceneManager->registerNodeForRendering(
            this, m_unk_130[0], reinterpret_cast<void *>(1),
            static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(8), NULL, 0x400);
    }
    m_unk_13C[0]->setVisible(visible);
    for (int i = 1; i < m_unk_13C.size(); ++i) {
        m_unk_13C[i]->setVisible(m_unk_12C > 0);
    }
    return true;
}

void LensFlareSceneNode::SetAlpha(unsigned char alpha)
{
    m_unk_12C = alpha;
    for (int i = 1; i < m_unk_13C.size(); ++i) {
        m_unk_13C[i]->setColor(glitch::video::SColor(alpha, 255, 255, 255));
    }
}

boost::intrusive_ptr<glitch::video::CMaterial> LensFlareSceneNode::getMaterial(unsigned int i) const
{
    return m_unk_130[i];
}

const glitch::core::aabbox3df &LensFlareSceneNode::getBoundingBox() const
{
    return m_unk_13C[0]->getBoundingBox();
}

void LensFlareSceneNode::SetInitialPos(glitch::core::vector3df pos)
{
    m_initialPos = pos;
}

void LensFlareSceneNode::SetFixed(bool fixed)
{
    m_unk_124 = fixed;
    setPosition(m_initialPos);
}


glitch::scene::E_SCENE_NODE_TYPE LensFlareSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x666c766e);
}

unsigned int LensFlareSceneNode::getMaterialCount() const
{
    return (reinterpret_cast<int>(&*m_unk_130.end()) - reinterpret_cast<int>(&*m_unk_130.begin())) >> 2;
}
