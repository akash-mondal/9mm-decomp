#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/shape_character_def.h"

namespace gameswf {
// size 0x9C
struct canvas : gameswf::shape_character_def {
    virtual ~canvas(); // slot +0x00 0x3f2c40
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3f2d52

    canvas(gameswf::player *); // 0x3f2cfa
    void close_path(); // 0x3f2904
    void end_fill(); // 0x3f2982
    void add_path(bool); // 0x3f29b8
    void curve_to(float, float, float, float); // 0x3f2a62
    void move_to(float, float); // 0x3f2af2
    void set_line_style(unsigned short, const gameswf::rgba &); // 0x3f2b3a
    void begin_fill(const gameswf::rgba &); // 0x3f2ba8
    void line_to(float, float); // 0x3f2c70

    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    int m_unk_94; // +0x94
    int m_unk_98; // +0x98
};
}
SIZE_IS(gameswf::canvas, 0x9C);
AT(gameswf::canvas, m_unk_88, 0x88);
AT(gameswf::canvas, m_unk_90, 0x90);
AT(gameswf::canvas, m_unk_98, 0x98);
