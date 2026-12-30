// gameswf_bitmap_glyph.h

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Fonts made of colored bitmaps

#ifndef GAMESWF_BITMAP_GLYPH_H
#define GAMESWF_BITMAP_GLYPH_H

#include "gameswf/gameswf.h"
#include "gameswf/gameswf_freetype.h"
#include "gameswf/gameswf_texture_cache.h"
#include "base/membuf.h"
#include "base/tu_file.h"

namespace gameswf
{
	struct bitmap_glyph_provider;

	struct bitmap_glyph_data
	{
		int	m_pitch;
		int	m_width;
		int	m_height;
		Uint8*	m_data;
	};

	struct bitmap_glyph_metrics
	{
		int	m_bearing_x;
		int	m_bearing_y;
		int	m_width;
		int	m_height;
		int	m_advance;
	};

	struct bitmap_glyph_texture_cache : public texture_cache
	{
		bitmap_glyph_texture_cache(int width, int height);

		bool	add_glyph_region(Uint16 code, void* entity, int fontsize);
		void	get_glyph_region(Uint16 code, void* entity, int fontsize, rect& bounds);
	};

	struct bitmap_font_entity : public ref_counted
	{
		bitmap_glyph_provider*	m_provider;
		tu_string	m_filename;
		hash<int, glyph_entity*>	m_ge;	// <code, glyph_entity>
		float	m_height;

		bitmap_font_entity(bitmap_glyph_provider* provider) :
			m_provider(provider)
		{
		}

		virtual ~bitmap_font_entity();
		virtual bool	get_char_image(bitmap_glyph_data* data, Uint16 code, int fontsize,
			bitmap_glyph_metrics* metrics) = 0;

		bitmap_info*	get_char_image(Uint16 code, int fontsize, rect* bounds, float* advance);
	};

	struct default_bitmap_font_entity : public bitmap_font_entity
	{
		array<Uint32>	m_pixels;
		membuf	m_buffer;
		membuf	m_header;
		membuf*	m_data;	// the whole file if it is kept in memory
		tu_file*	m_file;

		default_bitmap_font_entity(bitmap_glyph_provider* provider, const tu_string& filename);
		virtual ~default_bitmap_font_entity();

		virtual bool	get_char_image(bitmap_glyph_data* data, Uint16 code, int fontsize,
			bitmap_glyph_metrics* metrics);
	};

	struct bitmap_glyph_provider
	{
		stringi_hash< smart_ptr<bitmap_font_entity> >	m_font_entity;
		bool	m_load_to_memory;
		bitmap_glyph_texture_cache*	m_texture_cache;

		bitmap_glyph_provider(int width, int height, bool load_to_memory) :
			m_load_to_memory(load_to_memory),
			m_texture_cache(NULL)
		{
			if (width > 0 && height > 0)
			{
				m_texture_cache = new (swf::MEM_HINT_0) bitmap_glyph_texture_cache(width, height);
			}
		}

		virtual ~bitmap_glyph_provider();
		virtual bitmap_font_entity*	get_font_entity_impl(const tu_string& filename) = 0;

		void	clear()
		{
			m_font_entity.clear();
			if (m_texture_cache)
			{
				m_texture_cache->reset();
			}
		}

		bitmap_font_entity*	get_font_entity(const tu_string& fontname, bool is_bold, bool is_italic);
	};

	struct default_bitmap_glyph_provider : public bitmap_glyph_provider
	{
		default_bitmap_glyph_provider(int width, int height, bool load_to_memory) :
			bitmap_glyph_provider(width, height, load_to_memory)
		{
		}

		virtual bitmap_font_entity*	get_font_entity_impl(const tu_string& filename)
		{
			return new (swf::MEM_HINT_0) default_bitmap_font_entity(this, filename);
		}
	};
}

#endif	// GAMESWF_BITMAP_GLYPH_H
