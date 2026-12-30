#include "vox/SoundXMLDef.h"
#include "functions.h"
#include "globals.h"

vox::SoundXMLDef::~SoundXMLDef()
{
    if (m_unk_8) {
        VoxFree(m_unk_8);
    }
    if (m_unk_C) {
        VoxFree(m_unk_C);
    }
    unsigned int *items = reinterpret_cast<unsigned int *>(m_unk_48);
    if (items) {
        if (reinterpret_cast<void *>(*items)) {
            VoxFree(reinterpret_cast<void *>(*items));
            items = reinterpret_cast<unsigned int *>(m_unk_48);
        }
        VoxFree(items);
    }
}
