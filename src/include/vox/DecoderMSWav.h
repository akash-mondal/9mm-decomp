#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderInterface.h"

namespace vox {
// size 0x44
struct DecoderMSWav : vox::DecoderInterface {
    virtual ~DecoderMSWav(); // slot +0x00 0x1e0fde
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *); // slot +0x10 0x1e1264
    virtual void DestroyCursor(vox::DecoderCursorInterface *); // slot +0x14 0x1e0efc
    HEADER_INLINE virtual int GetType(); // slot +0x18 0x1e12a0
    HEADER_INLINE virtual stb_vorbis **GetParam(); // slot +0x1C 0x1e12aa

    char pad_4[56]; // +0x4
    vox::DataNode *m_dataNode; // +0x3C
    bool m_unk_40; // +0x40
};
}
SIZE_IS(vox::DecoderMSWav, 0x44);
AT(vox::DecoderMSWav, m_dataNode, 0x3C);
AT(vox::DecoderMSWav, m_unk_40, 0x40);
