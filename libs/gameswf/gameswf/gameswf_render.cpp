#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_render.cpp	-- Willem Kokke <willem@mindparity.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Interface to back-end renderer.


#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf_log.h"
#include "gameswf/gameswf_player.h"
#include "gameswf/gameswf_character.h"
#include "gameswf/gameswf_freetype.h"
#include "gameswf/gameswf_bitmap_glyph.h"


namespace gameswf 
{
	render_handler*	s_render_handler;

	void set_render_handler(render_handler* r)
	{
		s_render_handler = r;
	}

	render_handler* get_render_handler()
	{
		return s_render_handler;
	}


	namespace render
	{
		struct bogus_bi : public bitmap_info
		{
		};


		bitmap_info*	create_bitmap_info_empty()
		{
			Uint8	white[4] = { 255 };
			if (s_render_handler) return s_render_handler->create_bitmap_info_alpha(2, 2, white);
			else return new (swf::MEM_HINT_0) bogus_bi;
		}

		bitmap_info*	create_bitmap_info_alpha(int w, int h, unsigned char* data)
		{
			if (s_render_handler) return s_render_handler->create_bitmap_info_alpha(w, h, data);
			else return new (swf::MEM_HINT_0) bogus_bi;
		}

		bitmap_info*	create_bitmap_info_rgb(image_rgb* im)
		{
			if (s_render_handler) return s_render_handler->create_bitmap_info_rgb(im);
			else return new (swf::MEM_HINT_0) bogus_bi;
		}

		bitmap_info*	create_bitmap_info_rgba(image_rgba* im)
		{
			if (s_render_handler) return s_render_handler->create_bitmap_info_rgba(im);
			else return new (swf::MEM_HINT_0) bogus_bi;
		}

		bitmap_info*	create_bitmap_info_native(int w, int h, const membuf* data)
		{
			if (s_render_handler) return s_render_handler->create_bitmap_info_native(w, h, data);
			else return new (swf::MEM_HINT_0) bogus_bi;
		}
	}

	bool	glyph_render_cache::is_valid(character* ch)
	{
		player_context*	context = ch->get_player()->m_context;
		bool	is_changed = m_is_changed;

		texture_cache*	cache = context->m_glyph_provider->m_texture_cache;
		if (cache && m_texture_cache_time != (sint64) cache->m_reset_timestamp)
		{
			m_texture_cache_time = cache->m_reset_timestamp;
			is_changed = true;
		}

		cache = context->m_bitmap_glyph_provider->m_texture_cache;
		if (cache && m_bitmap_texture_cache_time != (sint64) cache->m_reset_timestamp)
		{
			m_bitmap_texture_cache_time = cache->m_reset_timestamp;
			return false;
		}
		return !is_changed;
	}

	void	render_cache::record(bitmap_info* bi, const vector3df* positions, const vector2df* uvs, rgba color,
		int vertex_count, Uint16* indices, int index_count)
	{
		entry	e;
		e.m_vertex_start = m_positions.size();
		e.m_vertex_count = vertex_count;
		e.m_index_start = m_indices.size();
		e.m_index_count = index_count;

		m_positions.resize(m_positions.size() + vertex_count);
		memcpy(&m_positions[e.m_vertex_start], positions, vertex_count * sizeof(vector3df));
		m_uvs.resize(m_uvs.size() + vertex_count);
		memcpy(&m_uvs[e.m_vertex_start], uvs, vertex_count * sizeof(vector2df));
		m_indices.resize(m_indices.size() + index_count);

		if (m_entries.size() > 0 && m_entries.back().m_bitmap == bi && m_entries.back().m_color == color)
		{
			// goes on with the last one
			int	offset = e.m_vertex_start - m_entries.back().m_vertex_start;
			for (int i = 0, index = e.m_index_start; i < index_count; i++, index++)
			{
				m_indices[index] = indices[i] + offset;
			}
			m_entries.back().m_vertex_count += e.m_vertex_count;
			m_entries.back().m_index_count += e.m_index_count;
		}
		else
		{
			memcpy(&m_indices[e.m_index_start], indices, index_count * sizeof(Uint16));
			e.m_bitmap = bi;
			e.m_color = color;
			e.m_transformed_color = color;
			m_entries.push_back(e);
		}
	}

}
