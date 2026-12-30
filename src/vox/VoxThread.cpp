#include "vox/VoxThread.h"
#include "functions.h"
#include "globals.h"

vox::VoxThread::~VoxThread()
{
    Stop();
}
