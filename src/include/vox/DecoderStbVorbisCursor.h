#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderCursorInterface.h"

namespace vox {
// size 0x28
struct DecoderStbVorbisCursor : vox::DecoderCursorInterface {
    virtual ~DecoderStbVorbisCursor(); // slot +0x00 0x1e427e
    virtual int Decode(void *, int); // slot +0x10 0x1e41be
    virtual bool HasData(); // slot +0x18 0x1e40c4
    virtual int Seek(unsigned int); // slot +0x28 0x1e4136

    DecoderStbVorbisCursor(vox::DecoderInterface *, vox::StreamCursorInterface *); // 0x1e42fa

    stb_vorbis *m_stb_vorbis; // +0x20
    unsigned int m_unk_24; // +0x24
};
}
SIZE_IS(vox::DecoderStbVorbisCursor, 0x28);
AT(vox::DecoderStbVorbisCursor, m_stb_vorbis, 0x20);
AT(vox::DecoderStbVorbisCursor, m_unk_24, 0x24);
