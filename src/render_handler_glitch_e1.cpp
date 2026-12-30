#include "game/render_handler_glitch.h"
#include "gameswf/player_context.h"
#include "functions.h"
#include "globals.h"

void render_handler_glitch::set_context(gameswf::player_context *value)
{
    m_player_context = value;
    m_bufferedRenderer.m_player_context = value;
}

void render_handler_glitch::read_frame_buffer(int value, int value2, int value3, int value4, unsigned char *values)
{
}

bool render_handler_glitch::create_video_handler()
{
    return 0;
}

void render_handler_glitch::line_style_width(float value)
{
    m_unk_4B4 = value;
}

void render_handler_glitch::set_wire_frame(bool value)
{
    m_bufferedRenderer.m_unk_4 = value;
}
