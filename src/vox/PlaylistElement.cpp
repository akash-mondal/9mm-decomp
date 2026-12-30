#include "vox/PlaylistElement.h"
#include "functions.h"
#include "globals.h"

void vox::PlaylistElement::Reset()
{
    m_unk_0 = -1;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 1;
}

vox::PlaylistElement::PlaylistElement()
{
    m_unk_0 = -1;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 1;
}
