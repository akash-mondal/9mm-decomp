// Based on public-domain gameswf (r1714): gameswf_button.cpp
#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/button_action.h"
#include "functions.h"

namespace gameswf {

button_action::~button_action()
{
    for (int i = 0, n = m_unk_4.size(); i < n; i++) {
        destruct(m_unk_4[i]);
    }
    m_unk_4.resize(0);
}

} // namespace gameswf
