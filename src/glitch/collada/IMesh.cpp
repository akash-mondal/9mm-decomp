#include "glitch/collada/IMesh.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::IMesh::onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP e_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *videoDriver, unsigned int value)
{
    return 0x10;
}
