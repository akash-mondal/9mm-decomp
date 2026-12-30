#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_function.h"
#include "gameswf/as_object.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size 0x40
struct as_c_function : gameswf::as_function {
    virtual ~as_c_function(); // slot +0x00 0x3fd79e
    virtual bool is(int) const; // slot +0x08 0x3fd876
    virtual void operator()(const gameswf::fn_call &); // slot +0x64 0x3fc73a

    as_c_function(gameswf::player *, void (*)(const gameswf::fn_call &)); // 0x3fc752

    gameswf::smart_ptr<gameswf::as_object> m_unk_38; // +0x38
    void (*m_unk_3C)(const gameswf::fn_call &); // +0x3C
};
}
SIZE_IS(gameswf::as_c_function, 0x40);
AT(gameswf::as_c_function, m_unk_38, 0x38);
AT(gameswf::as_c_function, m_unk_3C, 0x3C);
