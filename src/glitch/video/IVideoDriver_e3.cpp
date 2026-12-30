#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

void glitch::video::IVideoDriver::flush()
{
    drawPendingBatch();
}
