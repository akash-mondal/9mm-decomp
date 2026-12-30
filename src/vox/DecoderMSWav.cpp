#include "vox/DecoderMSWav.h"
#include "game/stb_vorbis.h"
#include "functions.h"
#include "globals.h"

stb_vorbis **vox::DecoderMSWav::GetParam()
{
    return 0;
}

int vox::DecoderMSWav::GetType()
{
    return 1;
}

vox::DecoderMSWav::~DecoderMSWav()
{
    m_unk_40 = 1;
    if (m_dataNode) {
        m_dataNode->DropNodes();
        if (m_dataNode) {
            VoxFree(m_dataNode);
        }
        m_dataNode = 0;
    }
}
