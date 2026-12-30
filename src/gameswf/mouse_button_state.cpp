#include "gameswf/mouse_button_state.h"
#include "functions.h"
#include "globals.h"

gameswf::mouse_button_state::~mouse_button_state()
{
    if (m_unk_4) {
        m_unk_4->drop_ref();
    }
    if (m_unk_0) {
        m_unk_0->drop_ref();
    }
}
