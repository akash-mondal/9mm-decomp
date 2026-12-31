#include "functions.h"
#include "globals.h"
#include "vox/VoxThread.h"

void vox::readStdIO(void *data, int value, int value2, void *data2)
{
    fread(data, value, value2, static_cast<FILE *>(data2));
}

void vox::tellStdIO(void *data)
{
    ftell(static_cast<FILE *>(data));
}

void vox::closeStdIO(void *data)
{
    fclose(static_cast<FILE *>(data));
}

void *vox::funcUpdate(void *data)
{
    reinterpret_cast<vox::VoxThread *>(data)->_Update();
    return 0;
}

void vox::seekStdIO(void *data, int value, vox::VoxFileSeekOrigin voxFileSeekOrigin)
{
    unsigned int whence = 2;
    if (voxFileSeekOrigin != 2) {
        whence = voxFileSeekOrigin == 1;
    }
    fseek(static_cast<FILE *>(data), value, whence);
}
