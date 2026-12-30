#include "gameswf/rgba.h"
#include "gameswf/stream.h"
#include "functions.h"
#include "globals.h"

void gameswf::rgba::read(gameswf::stream *a_stream, int value)
{
    if (value <= 0x16) {
        read_rgb(a_stream);
        return;
    }
    read_rgba(a_stream);
}
