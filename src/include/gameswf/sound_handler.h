#pragma once
#include "std.h"
#include "fwd.h"
#include "gameswf/as_object_interface.h"

namespace gameswf {
struct sound_handler : gameswf::as_object_interface {
    virtual void stop_sound(int) = 0;
    virtual int load_sound(const char *) = 0;
    virtual void play_sound(gameswf::as_object *, int, int) = 0;
};
}
