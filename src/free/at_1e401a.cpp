#include "vox/StreamCursorInterface.h"
#include "functions.h"
#include "globals.h"

int fseek(vox::StreamCursorInterface *streamCursorInterface, int value, int value2)
{
    if (!streamCursorInterface) {
        return -1;
    }
    streamCursorInterface->Seek(value, value2);
    return 0;
}

int ftell(vox::StreamCursorInterface *streamCursorInterface)
{
    if (streamCursorInterface) {
        return streamCursorInterface->Tell();
    }
    return -1;
}

int fread(void *data, unsigned long unsignedlong, unsigned long unsignedlong2, vox::StreamCursorInterface *streamCursorInterface)
{
    if (!streamCursorInterface) {
        return 0;
    }
    return static_cast<unsigned int>(streamCursorInterface->Read(static_cast<unsigned char *>(data), unsignedlong2 * unsignedlong)) / unsignedlong;
}

int fgetc(vox::StreamCursorInterface *streamCursorInterface)
{
    unsigned char number;
    if (!streamCursorInterface) {
        return -1;
    }
    streamCursorInterface->Read(&number, 1);
    return static_cast<unsigned int>(number);
}
