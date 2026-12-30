#include "vox/DriverInterface.h"
#include "functions.h"
#include "globals.h"

void vox::DriverInterface::SetDynamicBusRouting(char *value)
{
}

void vox::DriverInterface::SetSFXPresetActive(int value, bool enabled, float value2)
{
}

bool vox::DriverInterface::GetOutputMode()
{
    return 1;
}

bool vox::DriverInterface::SetOutputMode(vox::VoxOutputMode value)
{
    return 0;
}

void vox::DriverInterface::SetStaticBusRouting(char *value)
{
}

void vox::DriverInterface::SetDSPParameter(int value, void *data)
{
}

void vox::DriverInterface::Update(float value)
{
}

void vox::DriverInterface::RampIn()
{
}

void vox::DriverInterface::RampOut()
{
}
