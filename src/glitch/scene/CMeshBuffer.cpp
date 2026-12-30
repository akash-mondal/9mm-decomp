#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CDriverBinding.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CMeshBuffer::onDelete()
{
    glitch::video::CDriverBinding *driverBinding = m_unk_24;
    if (driverBinding) {
        driverBinding->onDelete();
    }
}
