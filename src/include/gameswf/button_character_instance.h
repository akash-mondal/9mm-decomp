#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size 0xC0
struct button_character_instance : gameswf::character {
    virtual ~button_character_instance(); // slot +0x00 0x3f1e30
    virtual bool on_event(const gameswf::event_id &); // slot +0x2C 0x3f1ee4
    virtual void advance(float); // slot +0x5C 0x3f25ac
    virtual gameswf::character *get_topmost_mouse_entity(float, float); // slot +0x68 0x3f1cc0
    virtual bool hit_test(float, float); // slot +0x6C 0x3f1540
    virtual void get_mouse_state(int *, int *, int *); // slot +0x70 0x3f1e78
    virtual void execute_frame_tags(int, bool); // slot +0xC8 0x3f1ace
    virtual void display(); // slot +0x120 0x3f1b3e
    virtual void get_bound(gameswf::rect *); // slot +0x12C 0x3f1bd4
    virtual gameswf::character_def *get_character_def(); // slot +0x130 0x3f1574
    virtual void get_root_movie(); // slot +0x134 0x3f1da0
    virtual bool has_keypress_event(); // slot +0x158 0x3f1a92
    virtual bool can_handle_mouse_event(); // slot +0x15C 0x3f156a

    button_character_instance(gameswf::player *, gameswf::button_character_definition *, gameswf::character *, int); // 0x3f270c

    gameswf::button_character_definition *m_character_def; // +0xA0
    gameswf::array<gameswf::smart_ptr<gameswf::character> > m_unk_A4; // +0xA4
    int m_unk_B4; // +0xB4
    int m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
};
}
SIZE_IS(gameswf::button_character_instance, 0xC0);
AT(gameswf::button_character_instance, m_character_def, 0xA0);
AT(gameswf::button_character_instance, m_unk_B4, 0xB4);
AT(gameswf::button_character_instance, m_unk_BC, 0xBC);
