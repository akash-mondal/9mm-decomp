#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_bitmap_glyph.cpp

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Fonts made of colored bitmaps

#include <stddef.h>
#include "gameswf/gameswf_bitmap_glyph.h"
#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf_log.h"

// finds the file of a font, provided by the application
bool get_fontfile(const char* font_name, bool is_bold, bool is_italic, char* file_name, int size);

namespace gameswf
{

	// big endian values, at a place in a buffer
	static inline Uint32	read_be32(const Uint8* p, int offset)
	{
		return (p[offset] << 24) | ((p + 1)[offset] << 16) | ((p + 2)[offset] << 8) | (p + 3)[offset];
	}

	static inline Uint16	read_be16(const Uint8* p, int offset)
	{
		return (p[offset] << 8) | (p + 1)[offset];
	}

	// big endian, followed by the offsets of the glyphs and one more offset for the end
	struct bitmap_font_header
	{
		Uint8	m_magic[4];
		Uint8	m_version[4];
		Uint8	m_reserved[4];
		Uint8	m_glyph_count[4];
		Uint8	m_width[4];
		Uint8	m_height[4];
		Uint8	m_bearing_y[4];
		Uint8	m_line_height[4];
		Uint8	m_advance[4];
		Uint8	m_first_code[4];
		Uint8	m_offsets[4];
	};

	//
	//	bitmap_glyph_texture_cache
	//

	bitmap_glyph_texture_cache::bitmap_glyph_texture_cache(int width, int height) :
		texture_cache(width, height, 4, false)
	{
	}

	static inline texture_cache::key	make_key(Uint16 code, void* entity, int fontsize)
	{
		texture_cache::key	k;
		k.m_glyph = (Uint64) (Uint32) entity | ((Uint64) code << 32) | ((Uint64) ((Uint16) fontsize & 0xFF) << 48);
		k.m_filter = 0;
		return k;
	}

	bool	bitmap_glyph_texture_cache::add_glyph_region(Uint16 code, void* entity, int fontsize)
	{
		Uint8*	buffer = lock();

		bitmap_glyph_data	glyph;
		bitmap_glyph_metrics	metrics;
		if (((bitmap_font_entity*) entity)->get_char_image(&glyph, code, fontsize, &metrics) == false)
		{
			return false;
		}

		int	width = glyph.m_width + 1;
		int	height = glyph.m_height + 1;
		get_region_size_requirement(width, height);

		region*	r = find_available_region(width, height);
		if (r == NULL)
		{
			return false;
		}
		r->m_timestamp = m_timestamp++;

		m_used_regions[make_key(code, entity, fontsize)] = r;

		rect	bounds;
		get_region_bounds(r, bounds);

		int	bpp = m_bytes_per_pixel;
		Uint8*	start = buffer + int(bounds.m_y_min * m_bitmap->get_width() * bpp + bounds.m_x_min * bpp);
		int	pitch = m_bitmap->get_width() * bpp;

		Uint8*	dst = start;
		for (int i = 0; i < height; i++)
		{
			memset(dst, 0, bpp * width);
			dst += pitch;
		}

		for (int i = 0; i < glyph.m_height; i++)
		{
			memcpy(start + i * pitch, glyph.m_data + i * glyph.m_pitch, bpp * glyph.m_width);
		}
		return true;
	}

	void	bitmap_glyph_texture_cache::get_glyph_region(Uint16 code, void* entity, int fontsize, rect& bounds)
	{
		key	k = make_key(code, entity, fontsize);
		region*	r = NULL;
		if (m_used_regions.get(k, &r) == false)
		{
			if (add_glyph_region(code, entity, fontsize) == false)
			{
				// it is full, start again
				s_render_handler->flush();
				reset();
				add_glyph_region(code, entity, fontsize);
			}
			m_used_regions.get(k, &r);
		}

		if (r)
		{
			get_region_bounds(r, bounds);
		}
	}

	//
	//	default_bitmap_font_entity
	//

	default_bitmap_font_entity::default_bitmap_font_entity(bitmap_glyph_provider* provider, const tu_string& filename) :
		bitmap_font_entity(provider),
		m_data(NULL),
		m_file(NULL)
	{
		m_filename = filename;
		m_height = 1.0f;

		m_file = new (swf::MEM_HINT_0) tu_file(filename.c_str(), "rb");
		if (m_file->get_app_data_DEBUG())
		{
			m_file->go_to_end();
			int	size = m_file->get_position();
			m_file->set_position(0);

			m_header.resize(sizeof(bitmap_font_header) - 4);
			m_file->read_fully(&m_header);

			float	line_height = read_be32((const Uint8*) m_header.data(), offsetof(bitmap_font_header, m_line_height));
			float	scale = 1024.0f / (line_height * 20.0f);
			m_height = line_height * scale;

			// now with all offsets
			m_header.resize(read_be32((const Uint8*) m_header.data(), offsetof(bitmap_font_header, m_glyph_count)) * 4 + sizeof(bitmap_font_header));
			m_file->set_position(0);
			m_file->read_fully(&m_header);

			if (m_provider->m_load_to_memory)
			{
				m_data = new (swf::MEM_HINT_0) membuf();
				m_data->resize(size - m_header.size());
				m_file->read_fully(m_data);
				destruct(m_file);
				m_file = NULL;
			}
		}
		else
		{
			destruct(m_file);
			m_file = NULL;
		}
	}

	default_bitmap_font_entity::~default_bitmap_font_entity()
	{
		if (m_data)
		{
			destruct(m_data);
		}
		if (m_file)
		{
			destruct(m_file);
		}
	}

	bitmap_info*	bitmap_font_entity::get_char_image(Uint16 code, int fontsize, rect* bounds, float* advance)
	{
		// form hash key
		int key = (fontsize << 16) | code;

		// try to find the stored image of character
		glyph_entity* ge = NULL;
		if (m_ge.get(key, &ge) == false)
		{
			bitmap_glyph_data	glyph;
			bitmap_glyph_metrics	metrics;
			if (get_char_image(&glyph, code, fontsize, &metrics) == false)
			{
				return NULL;
			}

			if (m_provider->m_texture_cache == NULL)
			{
				log_error("bitmap texture cache not initialized\n");
				return NULL;
			}

			ge = new (swf::MEM_HINT_0) glyph_entity();

			int	width = glyph.m_width + 1;
			int	height = glyph.m_height + 1;
			texture_cache::get_region_size_requirement(width, height);
			ge->m_bounds.m_x_max = float(glyph.m_width) / float(width);
			ge->m_bounds.m_y_max = float(glyph.m_height) / float(height);

			ge->m_bounds.m_x_min = float(-metrics.m_bearing_x) / float(metrics.m_width);
			ge->m_bounds.m_y_min = float(metrics.m_bearing_y) / float(metrics.m_height);
			ge->m_bounds.m_x_min *= - ge->m_bounds.m_x_max;
			ge->m_bounds.m_y_min *= ge->m_bounds.m_y_max;

			ge->m_advance = metrics.m_advance * 20.0f;

			// keep image of character
			m_ge.add(key, ge);
		}

		*bounds = ge->m_bounds;
		*advance = ge->m_advance;
		return m_provider->m_texture_cache->m_bitmap.get_ptr();
	}

	bool	default_bitmap_font_entity::get_char_image(bitmap_glyph_data* data, Uint16 code, int fontsize,
		bitmap_glyph_metrics* metrics)
	{
		const Uint8*	header = (const Uint8*) m_header.data();
		int	magic = read_be32(header, offsetof(bitmap_font_header, m_magic));
		int	version = read_be32(header, offsetof(bitmap_font_header, m_version));
		int	reserved = read_be32(header, offsetof(bitmap_font_header, m_reserved));
		int	glyph_count = read_be32(header, offsetof(bitmap_font_header, m_glyph_count));
		int	width = read_be32(header, offsetof(bitmap_font_header, m_width));
		int	height = read_be32(header, offsetof(bitmap_font_header, m_height));
		int	bearing_y = read_be32(header, offsetof(bitmap_font_header, m_bearing_y));
		int	line_height = read_be32(header, offsetof(bitmap_font_header, m_line_height));
		int	total_width = read_be32(header, offsetof(bitmap_font_header, m_advance));
		int	first_code = read_be32(header, offsetof(bitmap_font_header, m_first_code));

		int	index = code - first_code;
		int	position = offsetof(bitmap_font_header, m_offsets) + index * 4;
		if (index >= 0 && index < glyph_count)
		{
			int	offset = read_be32(header, position);
			int	next_offset = read_be32(header, position + 4);
			int	size = next_offset - offset;
			if (size != 0)
			{
				const Uint8*	p;
				if (m_data)
				{
					p = (const Uint8*) m_data->data() + offset - m_header.size();
				}
				else
				{
					if (m_buffer.size() < size)
					{
						m_buffer.resize(size);
					}
					m_file->set_position(offset);
					m_file->read_fully(&m_buffer, size);
					p = (const Uint8*) m_buffer.data();
				}

				int	bearing_x = read_be16(p, 0);
				int	advance = read_be16(p, 2);

				if (data)
				{
					// run length encoded pixels
					int	count = height * width;
					if (m_pixels.size() < count)
					{
						m_pixels.resize(count);
					}

					int	pos = 4;
					int	i = 0;
					while (i < count)
					{
						int	code = p[pos++];
						bool	is_repeated = (code & 0x80) != 0;
						int	n = (code & 0x7F) + 1;
						Uint32	color = 0;
						for (int j = 0; j < n; j++)
						{
							if (is_repeated == false || j == 0)
							{
								color = __builtin_bswap32(read_be32(p, pos));
								pos += 4;
							}
							m_pixels[i] = color;
						i++;
						}
					}

					data->m_pitch = width * 4;
					data->m_data = (Uint8*) &m_pixels[0];
					data->m_width = width;
					data->m_height = height;
				}

				if (metrics)
				{
					metrics->m_bearing_x = bearing_x;
					metrics->m_bearing_y = bearing_y;
					metrics->m_width = width;
					metrics->m_height = height;
					metrics->m_advance = int(int(total_width - bearing_x + advance + 1)
						* (1024.0f / (fontsize * 20.0f)));
				}
				return true;
			}
		}
		return false;
	}

	bitmap_font_entity::~bitmap_font_entity()
	{
		for (hash<int, glyph_entity*>::iterator it = m_ge.begin(); it != m_ge.end(); ++it)
		{
			destruct(it->second);
		}
	}

	//
	//	bitmap_glyph_provider
	//

	bitmap_glyph_provider::~bitmap_glyph_provider()
	{
		clear();
		if (m_texture_cache)
		{
			destruct(m_texture_cache);
		}
	}

	bitmap_font_entity*	bitmap_glyph_provider::get_font_entity(const tu_string& fontname, bool is_bold, bool is_italic)
	{
		// form hash key
		tu_string key = fontname;
		if (is_bold)
		{
			key += "B";
		}
		if (is_italic)
		{
			key += "I";
		}

		smart_ptr<bitmap_font_entity>	fe;
		if (m_font_entity.get(key, &fe) == false)
		{
			char	filename[256];
			memset(filename, 0, sizeof(filename));
			if (get_fontfile(fontname.c_str(), is_bold, is_italic, filename, sizeof(filename))
				&& (strstr(filename, ".fnt") || strstr(filename, ".FNT")))
			{
				// the same file may serve several names
				for (stringi_hash< smart_ptr<bitmap_font_entity> >::iterator it = m_font_entity.begin();
					it != m_font_entity.end(); ++it)
				{
					bitmap_font_entity*	loaded = it->second.get_ptr();
					if (loaded && loaded->m_filename == filename)
					{
						m_font_entity.add(key, loaded);
						return loaded;
					}
				}
				fe = get_font_entity_impl(filename);
			}
			m_font_entity[key] = fe;
		}
		return fe.get_ptr();
	}

}	// end of namespace gameswf
