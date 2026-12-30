#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/collada/SMesh.h"
#include "glitch/os/Printer.h"
#include "functions.h"
#include "globals.h"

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
