#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_3_function.h"
#include "gameswf/class_info.h"
#include "gameswf/instance_info.h"
#include "gameswf/metadata_info.h"
#include "gameswf/ref_counted.h"
#include "gameswf/script_info.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0xCC
struct abc_def : gameswf::ref_counted {
    virtual ~abc_def(); // slot +0x00 0x3e5360

    abc_def(gameswf::player *); // 0x3e5092
    gameswf::as_3_function *get_class_constructor(gameswf::tu_string &) const; // 0x3e551a
    void read_cpool(gameswf::stream *); // 0x3e553c
    void read(gameswf::stream *, gameswf::movie_definition_sub *); // 0x3e5ab4

    gameswf::array<int> m_unk_C; // +0xC
    gameswf::array<unsigned int> m_unk_1C; // +0x1C
    gameswf::array<double> m_unk_2C; // +0x2C
    gameswf::array<gameswf::tu_string> m_unk_3C; // +0x3C
    gameswf::array<gameswf::namespac> m_unk_4C; // +0x4C
    gameswf::array<gameswf::array<int> > m_unk_5C; // +0x5C
    gameswf::array<gameswf::multiname> m_unk_6C; // +0x6C
    gameswf::array<gameswf::smart_ptr<gameswf::as_3_function> > m_unk_7C; // +0x7C
    gameswf::array<gameswf::smart_ptr<gameswf::metadata_info> > m_unk_8C; // +0x8C
    gameswf::array<gameswf::smart_ptr<gameswf::instance_info> > m_unk_9C; // +0x9C
    gameswf::array<gameswf::smart_ptr<gameswf::class_info> > m_unk_AC; // +0xAC
    gameswf::array<gameswf::smart_ptr<gameswf::script_info> > m_unk_BC; // +0xBC
};
}
SIZE_IS(gameswf::abc_def, 0xCC);
AT(gameswf::abc_def, m_unk_C, 0xC);
AT(gameswf::abc_def, m_unk_6C, 0x6C);
AT(gameswf::abc_def, m_unk_BC, 0xBC);
