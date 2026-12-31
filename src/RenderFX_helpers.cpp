#include "game/RenderFX.h"
#include "gameswf/character.h"
#include "gameswf/matrix.h"
#include "gameswf/player.h"
#include "gameswf/point.h"
#include "gameswf/tu_file.h"
#include "gameswf/tu_string.h"
#include <cstdio>
#include <cstring>

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {
bool get_verbose_parse();
}

bool CanHandleMouseEvent(gameswf::character *character)
{
    if (!character)
        return false;

    if (strstr(character->m_tu_string->c_str(), "btn")) {
        if (character->is(2))
            return *reinterpret_cast<const bool *>(reinterpret_cast<const char *>(character) + 0xea);
        return true;
    }

    return character->m_unk_9C;
}

gameswf::point GetLocalPosition(gameswf::character *character, float x, float y)
{
    y *= 20.0f;
    x *= 20.0f;

    gameswf::matrix world = *character->get_world_matrix();
    gameswf::matrix inv;
    inv.set_inverse(world);

    gameswf::point result;
    result.m_unk_0 = x * inv.m_unk_0 + y * inv.m_unk_4 + inv.m_unk_8;
    result.m_unk_4 = x * inv.m_unk_C + y * inv.m_unk_10 + inv.m_unk_14;
    return result;
}

static void message_log(const char *msg)
{
    if (gameswf::get_verbose_parse()) {
        fputs(msg, stdout);
        fflush(stdout);
    }
}

static void log_callback(bool error, const char *msg)
{
    message_log(msg);
    if (error) {
        fputs(msg, stderr);
        fflush(stderr);
    }
}

static gameswf::tu_file *file_opener(const char *path)
{
    return new (swf::MEM_HINT_0) gameswf::tu_file(path, "rb");
}

static void fscommand_callback_handler(gameswf::character *character, const char *command, const char *arg)
{
    gameswf::player *pl = reinterpret_cast<gameswf::weak_ptr<gameswf::player> *>(
        &static_cast<gameswf::as_object *>(character)->m_smart_ptr_proxy)->get_ptr();
    RenderFX *rfx = pl->m_renderFX;
    if (rfx->m_unk_FC) {
        rfx->m_unk_FC->OnFSCommand(command, arg);
    }
}
