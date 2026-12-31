// Based on public-domain gameswf (r1714): gameswf_sprite.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/movie_definition_sub.h"
#include "gameswf/sound_handler.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/tu_string.h"
#include "functions.h"

namespace gameswf {

extern sound_handler *get_sound_handler();
extern bool string_to_number(double *result, const char *str);

bool sprite_instance::goto_frame(const tu_string &target_frame_name)
{
    double frame_number;
    if (string_to_number(&frame_number, target_frame_name.c_str())) {
        return goto_frame(static_cast<int>(frame_number) - 1);
    }
    return goto_labeled_frame(reinterpret_cast<const tu_stringi &>(target_frame_name));
}

} // namespace gameswf
