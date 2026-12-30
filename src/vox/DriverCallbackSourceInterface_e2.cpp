#include "vox/DriverCallbackSourceInterface.h"
#include "functions.h"
#include "globals.h"

int vox::DriverCallbackSourceInterface::GetBufferCount()
{
    return m_bufferCount;
}

bool vox::DriverCallbackSourceInterface::AllowBufferReference()
{
    return 1;
}

vox::DriverCallbackSourceInterface::~DriverCallbackSourceInterface()
{
    vox::DriverCallbackSourceInterface::Cleanup();
}
