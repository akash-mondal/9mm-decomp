#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/as_function.h"
#include "gameswf/as_object.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/weak_ptr.h"
#include "gameswf/with_stack_entry.h"

namespace gameswf {
// size 0x7C
struct as_s_function : gameswf::as_function {
    struct arg_spec;
    virtual ~as_s_function(); // slot +0x00 0x3fc840
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3fd854
    HEADER_INLINE virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3fd6cc
    virtual void operator()(const gameswf::fn_call &); // slot +0x64 0x3fcb80

    as_s_function(gameswf::player *, const gameswf::action_buffer *, int, const gameswf::array<gameswf::with_stack_entry> &); // 0x3fc8b8
    HEADER_INLINE void add_arg(int, const char *); // 0x3ed6ac

    gameswf::action_buffer m_action_buffer; // +0x3C
    gameswf::array<gameswf::with_stack_entry> m_unk_48; // +0x48
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    gameswf::array<gameswf::as_s_function::arg_spec> m_unk_60; // +0x60
    bool m_unk_70; // +0x70
    unsigned char m_unk_71; // +0x71 number of local registers
    unsigned short m_unk_72; // +0x72
    gameswf::weak_ptr<gameswf::as_object> m_unk_74; // +0x74
};
}
namespace gameswf {
struct as_s_function::arg_spec {
    int m_register; // +0x0
    gameswf::tu_string m_name; // +0x4
};
SIZE_IS(gameswf::as_s_function::arg_spec, 0x18);
AT(gameswf::as_s_function::arg_spec, m_name, 0x4);
}

SIZE_IS(gameswf::as_s_function, 0x7C);
AT(gameswf::as_s_function, m_unk_60, 0x60);
AT(gameswf::as_s_function, m_unk_74, 0x74);
