#include "glitch/video/CMaterialRendererManager.h"
#include "functions.h"
#include "globals.h"

int glitch::video::CMaterialRendererManager::removeUnused()
{
    clearUnusedInstances();
    return removeAll(0) & 0xffff;
}
