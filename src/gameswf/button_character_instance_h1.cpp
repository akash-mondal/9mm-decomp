// gameswf/button_character_instance_h1.cpp
#include "gameswf/button_character_instance.h"
#include "gameswf/button_character_definition.h"
#include "gameswf/event_id.h"
#include "gameswf/sound_handler.h"

namespace gameswf {

sound_handler *get_sound_handler();

enum mouse_state { MOUSE_UP, MOUSE_DOWN, MOUSE_OVER };

bool button_character_instance::on_event(const event_id &id)
{
    const smart_ptr<character> thisPtr(this);
    const smart_ptr<character> parent(get_parent());

    if (parent == NULL || !m_character_def) {
        return false;
    }

    const smart_ptr<button_character_definition> def(m_character_def);
    bool called = false;

    if (id.m_unk_0 == event_id::KEY_PRESS) {
        static const event_id s_key[32] = {
            event_id(),
            event_id(event_id::KEY_PRESS, key::LEFT),
            event_id(event_id::KEY_PRESS, key::RIGHT),
            event_id(event_id::KEY_PRESS, key::HOME),
            event_id(event_id::KEY_PRESS, key::END),
            event_id(event_id::KEY_PRESS, key::INSERT),
            event_id(event_id::KEY_PRESS, key::DELETEKEY),
            event_id(),
            event_id(event_id::KEY_PRESS, key::BACKSPACE),
            event_id(), event_id(), event_id(), event_id(),
            event_id(event_id::KEY_PRESS, key::ENTER),
            event_id(event_id::KEY_PRESS, key::UP),
            event_id(event_id::KEY_PRESS, key::DOWN),
            event_id(event_id::KEY_PRESS, key::PGUP),
            event_id(event_id::KEY_PRESS, key::PGDN),
            event_id(event_id::KEY_PRESS, key::TAB)
            // the others follow ASCII
        };

        for (int i = 0; i < def->m_unk_34.size(); ++i) {
            const int keycode = (def->m_unk_34[i].m_unk_0 & 0xfe00) >> 9;
            event_id key_event = keycode < 32
                ? s_key[keycode]
                : event_id(event_id::KEY_PRESS, static_cast<unsigned char>(keycode));
            if (key_event == id) {
                parent->do_actions(def->m_unk_34[i].m_unk_4);
                called = true;
            }
        }
    } else {
        switch (id.m_unk_0) {
        case event_id::ROLL_OUT:
        case event_id::RELEASE_OUTSIDE:
            m_unk_BC = MOUSE_UP;
            break;
        case event_id::RELEASE:
        case event_id::ROLL_OVER:
        case event_id::DRAG_OUT:
            m_unk_BC = MOUSE_OVER;
            break;
        case event_id::PRESS:
        case event_id::DRAG_OVER:
            m_unk_BC = MOUSE_DOWN;
            break;
        default:
            return false;
        }

        if (def->m_as_object) {
            sound_handler *sound = get_sound_handler();
            if (sound) {
                int soundIndex;
                switch (id.m_unk_0) {
                case event_id::ROLL_OUT:
                    soundIndex = 0;
                    break;
                case event_id::ROLL_OVER:
                    soundIndex = 1;
                    break;
                case event_id::PRESS:
                    soundIndex = 2;
                    break;
                case event_id::RELEASE:
                    soundIndex = 3;
                    break;
                default:
                    soundIndex = -1;
                    break;
                }

                if (soundIndex >= 0) {
                    const button_character_definition::button_sound_info &buttonSound =
                        def->m_as_object->m_button_sounds[soundIndex];
                    if (buttonSound.m_sound_id > 0) {
                        if (buttonSound.m_sound_style.m_unk_1) {
                            sound->stop_sound(buttonSound.m_sam->m_sound_handler_id);
                        } else {
                            sound->play_sound(buttonSound.m_sam->m_sound_handler_id,
                                buttonSound.m_sound_style.m_unk_10);
                        }
                    }
                }
            }
        }

        int conditions = 0;
        if (id.m_unk_0 == event_id::ROLL_OVER) {
            conditions |= button_action::IDLE_TO_OVER_UP;
        } else if (id.m_unk_0 == event_id::ROLL_OUT) {
            conditions |= button_action::OVER_UP_TO_IDLE;
        } else if (id.m_unk_0 == event_id::PRESS) {
            conditions |= button_action::OVER_UP_TO_OVER_DOWN;
        } else if (id.m_unk_0 == event_id::RELEASE) {
            conditions |= button_action::OVER_DOWN_TO_OVER_UP;
        } else if (id.m_unk_0 == event_id::DRAG_OUT) {
            conditions |= button_action::OVER_DOWN_TO_OUT_DOWN;
        } else if (id.m_unk_0 == event_id::DRAG_OVER) {
            conditions |= button_action::OUT_DOWN_TO_OVER_DOWN;
        } else if (id.m_unk_0 == event_id::RELEASE_OUTSIDE) {
            conditions |= button_action::OUT_DOWN_TO_IDLE;
        }

        for (int i = 0; i < def->m_unk_34.size(); ++i) {
            if (def->m_unk_34[i].m_unk_0 & conditions) {
                parent->do_actions(def->m_unk_34[i].m_unk_4);
                called = true;
            }
        }
    }

    return called;
}

}
