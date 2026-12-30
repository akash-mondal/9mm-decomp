#include "gameswf/movie_definition_sub.h"
#include "gameswf/stream.h"
#include "functions.h"
#include "globals.h"

void gameswf::define_video_loader(gameswf::stream *a_stream, int value, gameswf::movie_definition_sub *a_movie_definition_sub)
{
    a_stream->read_u16();
}

void gameswf::end_loader(gameswf::stream *a_stream, int value, gameswf::movie_definition_sub *a_movie_definition_sub)
{
}

void gameswf::jpeg_tables_loader(gameswf::stream *a_stream, int value, gameswf::movie_definition_sub *a_movie_definition_sub)
{
    a_stream->get_position();
    a_stream->get_tag_end_position();
}

void gameswf::define_tabindex_loader(gameswf::stream *a_stream, int value, gameswf::movie_definition_sub *a_movie_definition_sub)
{
    a_stream->read_u16();
    a_stream->read_u16();
}
