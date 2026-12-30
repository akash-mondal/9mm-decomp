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

bool vox::DecoderCursorInterface::AllowBufferReference()
{
    return 0;
}

void vox::DecoderCursorInterface::SetLoop(bool value)
{
    m_loop = value;
}

void vox::DecoderCursorInterface::Shutdown()
{
}

void vox::DecoderCursorInterface::Init()
{
}

void vox::DecoderCursorInterface::Reset()
{
    Seek(0);
}
