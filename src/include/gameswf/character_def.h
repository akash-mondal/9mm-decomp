#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object_interface.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size about 0x20 (never allocated alone)
struct character_def : gameswf::as_object_interface {
    HEADER_INLINE virtual ~character_def(); // slot +0x00 0x4352b6
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x43435c
    HEADER_INLINE virtual void display(gameswf::character *); // slot +0x0C 0x43436a
    HEADER_INLINE virtual bool point_test_local(float, float); // slot +0x10 0x434370
    HEADER_INLINE virtual void get_bound(gameswf::rect *); // slot +0x14 0x434378
    virtual gameswf::character *create_character_instance(gameswf::character *, int); // slot +0x18 0x401c36
    HEADER_INLINE virtual void output_cached_data(gameswf::tu_file *, const gameswf::cache_options &); // slot +0x1C 0x43437e
    HEADER_INLINE virtual void input_cached_data(gameswf::tu_file *); // slot +0x20 0x434384
    HEADER_INLINE virtual void csm_textsetting(gameswf::stream *, int); // slot +0x24 0x43438a
    HEADER_INLINE virtual gameswf::as_function *instanciate_class(gameswf::character *) const; // slot +0x28 0x434390

    HEADER_INLINE character_def(gameswf::player *); // 0x4351c0
    void set_registered_class_constructor(const gameswf::as_value &); // 0x3ff31e
    void instanciate_registered_class(gameswf::character *); // 0x4017b4

    FORCE_INLINE gameswf::player *get_player() const { return m_unk_18.get_ptr(); }

    int m_unk_C; // +0xC
    gameswf::weak_ptr<gameswf::as_function> m_unk_10; // +0x10, constructor of the registered class
    gameswf::weak_ptr<gameswf::player> m_unk_18; // +0x18
};
}
SIZE_IS(gameswf::character_def, 0x20); // estimated
AT(gameswf::character_def, m_unk_C, 0xC);
AT(gameswf::character_def, m_unk_18, 0x18);
