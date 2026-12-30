#include "vox/DecoderCursorInterface.h"
#include "functions.h"
#include "globals.h"
#include "vox/StreamCursorInterface.h"

void vox::DecoderCursorInterface::Rewind(int value)
{
}

int vox::DecoderCursorInterface::GetRewindLimit()
{
    return 0;
}

vox::StreamCursorInterface *vox::DecoderCursorInterface::GetStreamCursor()
{
    return m_streamCursor;
}
