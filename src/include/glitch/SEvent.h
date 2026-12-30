#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x20 (never allocated alone)
struct SEvent {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    union { // which one is valid: m_unk_0
        struct { // 0: gui
            glitch::gui::IGUIElement *m_iguiElement; // +0x8
            glitch::gui::CGUIModalScreen *m_cguiModalScreen; // +0xC
            int m_unk_10; // +0x10
            int m_unk_14; // +0x14
            float m_unk_18; // +0x18
            unsigned int m_unk_1C; // +0x1C
        };
        struct { // 1: mouse
            int m_mouseX; // +0x8
            int m_mouseY; // +0xC
            int m_unk_10m; // +0x10
            int m_unk_14m; // +0x14
            float m_wheel; // +0x18
            unsigned int m_mouseEvent; // +0x1C
        };
        struct { // 2: key
            int m_keyChar; // +0x8
            int m_key; // +0xC
            bool m_isKeyPressed; // +0x10
            bool m_isShift; // +0x11
            bool m_isControl; // +0x12
        };
        struct { // 4: joystick
            int m_control; // +0x8
            int m_controlValue; // +0xC
        };
    };
};
}
SIZE_IS(glitch::SEvent, 0x20); // estimated
AT(glitch::SEvent, m_unk_0, 0x0);
AT(glitch::SEvent, m_unk_10, 0x10);
AT(glitch::SEvent, m_unk_1C, 0x1C);
