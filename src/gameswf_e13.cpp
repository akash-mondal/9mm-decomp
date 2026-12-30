#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/as_environment.h"
#include "functions.h"
#include "globals.h"

void gameswf::execute_actions(gameswf::as_environment *a_as_environment, const gameswf::array<gameswf::action_buffer *> &a_array)
{
    int i;
    for (i = 0; i < a_array.m_unk_4; i = i + 1) {
        a_array.m_unk_0[i]->execute(a_as_environment);
    }
}
