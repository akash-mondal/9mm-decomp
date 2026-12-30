#include "vox/VoxUtils.h"
#include "vox/DataHandle.h"
#include "vox/VoxEngine.h"
#include "functions.h"
#include "globals.h"

vox::DataHandle vox::VoxUtils::LoadDataSourceFromFile(const char *text, int value, int value2)
{
    return vox::VoxEngine::GetVoxEngine()->LoadDataSource(1, text, value, 0, value2);
}

vox::DataHandle vox::VoxUtils::LoadDataSourceFromFileAsRAW(const char *text, int value, int value2)
{
    vox::VoxEngine *object = vox::VoxEngine::GetVoxEngine();
    vox::DataHandle dataHandle = LoadDataSourceFromFile(text, value, value2);
    return object->ConvertToRawSource(dataHandle);
}
