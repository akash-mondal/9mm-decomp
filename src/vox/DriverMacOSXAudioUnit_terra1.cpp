// 9mm decompilation
#include "vox/DriverMacOSXAudioUnit.h"
#include "functions.h"
#include <new>

namespace vox {

DriverMacOSXAudioUnit *CreateDriver()
{
    void *storage = VoxAlloc(sizeof(DriverMacOSXAudioUnit), static_cast<VoxMemHint>(0));
    return new (storage) DriverMacOSXAudioUnit();
}

}
