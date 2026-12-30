#include "game/RenderFX.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"

static const char* TuStringCStr(const gameswf::tu_string* s)
{
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(s);
    if (raw[0] == 0xFF) {
        return s->m_unk_C;
    }
    return reinterpret_cast<const char*>(raw + 1);
}

void RenderFX::Update(int dt, bool pause)
{
    gameswf::root* root = m_unk_38.m_traits_info->get_root();
    if (root) {
        root->add_ref();
    }

    root->advance(static_cast<float>(dt) / 1000.0f, pause);

    if ((m_inputBehavior & 0x40) == 0) {
        RenderFX::Controller* controllers = &m_controller;
        for (int i = 0; i < 4; ++i) {
            gameswf::character* ch = controllers[i].m_unk_1C.m_traits_info;
            if (ch && ch->get_play_state() == 1) {
                RenderFX::Event ev;
                ev.m_character = ch;
                ev.m_name = TuStringCStr(ch->m_tu_string);
                ev.m_unk_8 = 2;
                ev.m_unk_C = 0;
                ev.m_unk_10 = 0;
                ev.m_unk_14 = 0;
                ev.m_unk_18 = 0;
                ev.m_unk_1C = 0;
                ev.m_unk_20 = i;
                ev.m_unk_24 = false;
                ev.m_unk_25 = false;
                SendEvent(ev);
                controllers[i].m_unk_1C.set_ref(0);
            }
        }
    }

    if (root) {
        root->drop_ref();
    }
}
