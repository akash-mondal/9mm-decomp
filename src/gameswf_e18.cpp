#include "glitch/video/IVideoDriver.h"
#include "game/render_handler_glitch.h"
#include "functions.h"
#include "globals.h"

const char *gameswf::realloc_internal(void *data, unsigned long unsignedlong, unsigned long unsignedlong2, swf::MemHint memHint)
{
    unsigned int number = unsignedlong2;
    unsigned int n = unsignedlong;
    void *dest = reinterpret_cast<void *>(SwfAlloc(unsignedlong, static_cast<swf::MemHint>(0)));
    if (number <= n) {
        n = number;
    }
    memcpy(dest, data, n);
    SwfFree(data);
    return static_cast<char *>(dest);
}

render_handler_glitch *gameswf::create_render_handler_irrlicht(void *data)
{
    render_handler_glitch *object = new (swf::MEM_HINT_0) render_handler_glitch(static_cast<glitch::video::IVideoDriver *>(data));
    return object;
}
