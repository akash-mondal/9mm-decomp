// gameswf_freetype.h	-- Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Truetype font rasterizer based on freetype library

#ifndef GAMESWF_FREETYPE_H
#define GAMESWF_FREETYPE_H

#include "base/tu_config.h"

#include "gameswf/gameswf.h"
#include "gameswf/gameswf_canvas.h"
#include "gameswf/gameswf_texture_cache.h"
#include "base/membuf.h"

#include <ft2build.h>
#include FT_OUTLINE_H
#include FT_FREETYPE_H
#include FT_GLYPH_H
#include FT_BITMAP_H

namespace gameswf
{
	struct glyph_provider;

	// helper

	struct glyph_entity
	{
		smart_ptr<bitmap_info> m_bi;
		float m_advance;
		rect m_bounds;
	};

	struct face_entity : public ref_counted
	{
		tu_string	m_filename;
		membuf*	m_data;	// the file if it is kept in memory
		FT_Face m_face;
		hash<int, glyph_entity*> m_ge;	// <code, glyph_entity>

		face_entity(FT_Face face, tu_string& filename) :
			m_data(NULL),
			m_face(face)
		{
			assert(face);
			m_filename = filename;
		}

		face_entity(FT_Face face, membuf* data, tu_string& filename) :
			m_data(data),
			m_face(face)
		{
			assert(face);
			m_filename = filename;
		}

		~face_entity()
		{
			FT_Done_Face(m_face);
			for (hash<int, glyph_entity*>::iterator it = m_ge.begin(); it != m_ge.end(); ++it)
			{
				destruct(it->second);
			}
			if (m_data)
			{
				destruct(m_data);
			}
		}

	};

	// Glyphs with their filters
	struct glyph_texture_cache : public texture_cache
	{
		struct filter_info
		{
			Uint8	m_glow;
			Uint8	m_blur_x;
			Uint8	m_blur_y;

			filter_info(Uint8 glow = 0, Uint8 blur_x = 0, Uint8 blur_y = 0) :
				m_glow(glow),
				m_blur_x(blur_x),
				m_blur_y(blur_y)
			{
			}
		};

		array<Uint8>	m_buffer;
		glyph_provider*	m_provider;

		glyph_texture_cache(glyph_provider* provider, int width, int height) :
			texture_cache(width, height, 1, false),
			m_provider(provider)
		{
		}

		static key	make_key(Uint16 code, void* entity, int fontsize, const filter_info& filter)
		{
			key	k;
			k.m_glyph = (Uint64) (Uint32) entity | ((Uint64) code << 32) | ((Uint64) ((Uint16) fontsize & 0xFF) << 48);
			k.m_filter = (filter.m_blur_x << 16) | (filter.m_blur_y << 8) | filter.m_glow;
			return k;
		}

		bool	add_glyph_region(Uint16 code, void* entity, int fontsize, filter_info& filter, bool take_used);
		void	get_glyph_region(Uint16 code, void* entity, int fontsize, filter_info& filter, rect& bounds);
	};

	struct glyph_provider
	{
		glyph_provider(int width, int height, bool load_to_memory, float scale);
		~glyph_provider();
		
		face_entity* get_face_entity(const tu_string& fontname,
			bool is_bold, bool is_italic);

		image_alpha* draw_bitmap(const FT_Bitmap& bitmap);
		bitmap_info* get_char_image(Uint16 code, 
			const tu_string& fontname, bool is_bold, bool is_italic, int fontsize,
			rect* bounds, float* advance);

		void	clear()
		{
			m_face_entity.clear();
			if (m_texture_cache)
			{
				m_texture_cache->reset();
			}
		}

		FT_Library	m_lib;
		float m_scale;
		bool	m_load_to_memory;
		tu_string	m_key;
		smart_ptr<canvas> m_canvas;
		string_hash< smart_ptr<face_entity> > m_face_entity;
		glyph_texture_cache*	m_texture_cache;
	};
}

#endif	// GAMESWF_FREETYPE_H
