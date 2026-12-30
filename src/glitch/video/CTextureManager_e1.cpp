#include "glitch/video/CTextureManager.h"
#include "functions.h"
#include "globals.h"

int glitch::video::CTextureManager::removeUnused()
{
    clearPlaceHolders();
    return removeAll(0) & 0xffff;
}
