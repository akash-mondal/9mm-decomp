#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/hash.h"
#include "gameswf/ref_counted.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x2C
struct face_entity : gameswf::ref_counted {
    HEADER_INLINE virtual ~face_entity(); // slot +0x00 0x3fc640

    HEADER_INLINE face_entity(FT_FaceRec_ *, gameswf::membuf *, gameswf::tu_string &); // 0x3fbf5e
    HEADER_INLINE face_entity(FT_FaceRec_ *, gameswf::tu_string &); // 0x3fbfca

    gameswf::tu_string m_tu_string; // +0xC
    gameswf::membuf *m_membuf; // +0x20
    FT_FaceRec_ *m_ft_FaceRec_; // +0x24
    gameswf::hash<int, gameswf::glyph_entity *, gameswf::fixed_size_hash<int> > m_unk_28; // +0x28
};
}
SIZE_IS(gameswf::face_entity, 0x2C);
AT(gameswf::face_entity, m_tu_string, 0xC);
AT(gameswf::face_entity, m_unk_28, 0x28);
