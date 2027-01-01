// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/scene/IShadowVolumeSceneNode.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/core/math.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"

namespace glitch { namespace scene {

int IShadowVolumeSceneNode::MaterialCount = 0;
unsigned char IShadowVolumeSceneNode::TechniqueZPass[2] = { 0xff, 0xff };
unsigned char IShadowVolumeSceneNode::TechniqueZFail[2] = { 0xff, 0xff };
unsigned char IShadowVolumeSceneNode::TechniqueDraw = 0xff;
boost::intrusive_ptr<video::CMaterial> IShadowVolumeSceneNode::Material(0);

static inline void setStencilMask(video::SRenderPass *pass, const unsigned char &mask)
{
    const unsigned int old = pass->m_unk_0;
    pass->m_unk_0 = (old & ~0xff00u) | (mask << 8);
    if (mask != ((old >> 8) & 0xff))
        pass->m_unk_30 = true;
}

IShadowVolumeSceneNode::IShadowVolumeSceneNode(int id)
    : ISceneNode(id, core::vector3df(0.0f, 0.0f, 0.0f), core::quaternion(), core::vector3df(1.0f, 1.0f, 1.0f)), m_unk_118(false)
{
}

IShadowVolumeSceneNode::~IShadowVolumeSceneNode()
{
}

static inline void setStencilMaskV(video::SRenderPass *pass, unsigned char mask)
{
    const unsigned int word = pass->m_unk_0;
    pass->m_unk_0 = (static_cast<unsigned int>(mask) << 8) | (word & 0xFFFF00FFu);
    if (mask != static_cast<unsigned char>((word & 0xFF00u) >> 8)) pass->m_unk_30 = true;
}
void IShadowVolumeSceneNode::setupMaterials(video::IVideoDriver *driver)
{
    if (!Material) {
        collada::CColladaDatabase database("ShadowVolume.bdae", &collada::CColladaDatabase::DefaultFactory);
        boost::intrusive_ptr<video::CMaterialRenderer> renderer = database.constructEffect(driver, "ShadowVolume", 0);
        Material = video::CMaterial::allocate(renderer, 0, 0);

        const unsigned char stencilBits = driver->m_unk_10D;
        if (stencilBits != 8 && stencilBits != 0) {
            unsigned char mask = (1 << (stencilBits - 1)) - 1;
            unsigned char count = renderer->getTechniqueCount();
            for (unsigned char i = 0; i != count; ++i) {
                setStencilMaskV(renderer->m_unk_18[i].m_renderPass, mask);
            }
        }

        TechniqueZPass[0] = renderer->getTechniqueID("DepthPassFirstPass");
        TechniqueZPass[1] = renderer->getTechniqueID("DepthPassSecondPass");
        TechniqueZFail[0] = renderer->getTechniqueID("DepthFailFirstPass");
        TechniqueZFail[1] = renderer->getTechniqueID("DepthFailSecondPass");
        TechniqueDraw = renderer->getTechniqueID("DrawShadowZone");
    }
    ++MaterialCount;
}

void IShadowVolumeSceneNode::unSetupMaterials()
{
    if (--MaterialCount == 0) {
        Material = 0;
    }
}

}}
