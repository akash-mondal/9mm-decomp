#include "game/RenderFX.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"

static inline void InitEvent(RenderFX::Event &event, gameswf::character *character, unsigned int type, int controller)
{
    event.m_unk_C = event.m_unk_10 = 0.0f;
    event.m_unk_14 = 0.0f;
    event.m_unk_18 = 0;
    event.m_unk_8 = type;
    event.m_character = character;
    event.m_name = character->m_tu_string->c_str();
    event.m_unk_25[0] = 0;
    event.m_unk_1C = 0;
    event.m_unk_24 = false;
    event.m_unk_20 = controller;
}

void RenderFX::Update(int dt, bool pause)
{
    gameswf::smart_ptr<gameswf::root> root(m_unk_38->get_root());
    root->advance(static_cast<float>(dt) / 1000.0f, pause);

    if (!(m_inputBehavior & 0x40)) {
        for (int i = 0; i != 4; ++i) {
            if (m_controller[i].m_unk_1C.m_traits_info && m_controller[i].m_unk_1C->get_play_state() == 1) {
                RenderFX::Event event;
                InitEvent(event, m_controller[i].m_unk_1C.m_traits_info, 2, i);
                SendEvent(event);
                m_controller[i].m_unk_1C.set_ref(0);
            }
        }
    }
}
