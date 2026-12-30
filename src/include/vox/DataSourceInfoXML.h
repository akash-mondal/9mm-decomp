#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x24 (never allocated alone)
struct DataSourceInfoXML {

    int m_unk_0; // +0x0
    glitch::core::stringw *m_unk_4; // +0x4
    glitch::core::stringw *m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    glitch::core::stringw *m_unk_20; // +0x20
};
}
SIZE_IS(vox::DataSourceInfoXML, 0x24); // estimated
AT(vox::DataSourceInfoXML, m_unk_0, 0x0);
AT(vox::DataSourceInfoXML, m_unk_10, 0x10);
AT(vox::DataSourceInfoXML, m_unk_20, 0x20);
