#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/collada/SMesh.h"
#include "glitch/os/Printer.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CMaterial.h"

bool glitch::video::CMaterialRendererManager::isCreatingTechnique(const char *text) const
{
    glitch::collada::SMesh *a_mesh = m_mesh;
    if (a_mesh) {
        if (!glitch::core::operator==(a_mesh->m_sharedString, 0)) {
            return 1;
        }
        if (text) {
            glitch::os::Printer::log(text, static_cast<glitch::ELOG_LEVEL>(3));
        }
    }
    return 0;
}

boost::intrusive_ptr<glitch::video::CMaterial> glitch::video::CMaterialRendererManager::getMaterialInstance(glitch::video::E_MATERIAL_TYPE e_MATERIAL_TYPE, bool enabled)
{
    unsigned short number = m_unk_2C[e_MATERIAL_TYPE];
    if (number == 0xffff) {
        number = static_cast<unsigned short>(createMaterialRenderer(static_cast<glitch::video::E_MATERIAL_TYPE>(e_MATERIAL_TYPE)));
    }
    return getMaterialInstance(number, enabled);
}
