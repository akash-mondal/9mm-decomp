#include "vox/DriverMacOSXAudioUnitSource.h"
#include "functions.h"
#include "globals.h"
#include "vox/DriverCallbackSourceInterface.h"

void vox::DriverMacOSXAudioUnitSource::PrintDebug()
{
}

vox::DriverMacOSXAudioUnitSource::~DriverMacOSXAudioUnitSource()
{
}

vox::DriverMacOSXAudioUnitSource::DriverMacOSXAudioUnitSource(void *data, void *data2, unsigned int value)
    : vox::DriverCallbackSourceInterface(data, data2, value)
{
    vox::DriverCallbackSourceInterface::Init();
}
