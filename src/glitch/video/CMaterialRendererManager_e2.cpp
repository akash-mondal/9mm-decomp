#include "glitch/video/CMaterialRendererManager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IShader.h"
#include "glitch/video/detail/material.h"
#include "glitch/video/detail/renderpass/SRenderState.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/materialrenderermanager/SProperties.h"

void glitch::video::CMaterialRendererManager::createPinkWireFrameTechnique(const char *text)
{
    beginTechnique(text, 1);
    createPinkWireFrameRenderPass();
    endTechnique(0, 0);
}

bool glitch::video::CMaterialRendererManager::addRenderPass(const boost::intrusive_ptr<const glitch::video::IShader> &intrusive_ptr2, const glitch::video::detail::renderpass::SRenderState &renderState, const glitch::video::detail::material::SRenderState &renderState2)
{
    if (!isCreatingTechnique("Adding a renderpass outside of technique definition")) {
        return 0;
    }
    if (*reinterpret_cast<const int *>(&intrusive_ptr2)) {
        reinterpret_cast<glitch::video::CMaterialRendererManager::SCreationState *>(m_mesh)->addRenderPass(intrusive_ptr2, renderState, renderState2);
        return 1;
    }
    createPinkWireFrameRenderPass();
    return 0;
}

template<> glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::CMaterialRenderer>, unsigned short, false, glitch::video::detail::materialrenderermanager::SProperties, glitch::core::detail::sidedcollection::SValueTraits>::~SIDedCollection()
{
}
