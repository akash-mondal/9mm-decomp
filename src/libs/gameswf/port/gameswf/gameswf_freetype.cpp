#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_freetype.cpp	-- Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// TrueType font rasterizer based on freetype library
// Also serve as fontlib

#include "base/tu_config.h"

#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf_freetype.h"
#include "gameswf/gameswf_filters.h"
#include "gameswf/gameswf_log.h"
#include "gameswf/gameswf_canvas.h"
#include "base/utility.h"
#include "base/container.h"
#include "base/tu_file.h"

// finds the file of a font, provided by the application
bool get_fontfile(const char* font_name, bool is_bold, bool is_italic, char* file_name, int size);

namespace gameswf
{

	extern Uint8	sqrt_table[256];

	static inline float	fast_sqrt(float f)
	// f is 0..1
	{
		return sqrt_table[int(fmin(fmax(f * 255.0f, 0), 255))] / 255.0f;
	}

	//
	//	glyph_texture_cache
	//

	bool	glyph_texture_cache::add_glyph_region(Uint16 code, void* entity, int fontsize, filter_info& filter, bool take_used)
	{
		float	scale = m_provider->m_scale;
		Uint8	glow = filter.m_glow;
		Uint8	blur_x = filter.m_blur_x;
		Uint8	blur_y = filter.m_blur_y;
		face_entity*	fe = (face_entity*) entity;

		Uint8*	buffer = lock();

		FT_Set_Pixel_Sizes(fe->m_face, 0, int(fontsize * scale));
		if (FT_Load_Char(fe->m_face, code, FT_LOAD_RENDER))
		{
			return false;
		}

		FT_Bitmap	gray_bitmap;
		FT_Bitmap*	bitmap;
		bool	is_mono = fe->m_face->glyph->bitmap.pixel_mode == FT_PIXEL_MODE_MONO;
		if (is_mono)
		{
			FT_Bitmap_New(&gray_bitmap);
			FT_Bitmap_Convert(m_provider->m_lib, &fe->m_face->glyph->bitmap, &gray_bitmap, 1);
			for (int i = 0, n = gray_bitmap.rows * gray_bitmap.width; i < n; i++)
			{
				gray_bitmap.buffer[i] = gray_bitmap.buffer[i] * 255;
			}
			bitmap = &gray_bitmap;
		}
		else
		{
			bitmap = &fe->m_face->glyph->bitmap;
		}

		glow = Uint8(glow * scale);
		blur_x = Uint8(blur_x * scale);
		blur_y = Uint8(blur_y * scale);

		int	width = bitmap->pitch + 2;
		int	height = bitmap->rows + 2;
		if (glow > 0)
		{
			width += glow * 2 + 2;
			height += glow * 2 + 2;
		}
		else if (blur_x > 0 || blur_y > 0)
		{
			width += blur_x * 2 + 2;
			height += blur_y * 2 + 2;
		}
		get_region_size_requirement(width, height);

		region*	r = take_used ? find_used_region(width, height) : find_available_region(width, height);
		if (r == NULL)
		{
			return false;
		}
		r->m_timestamp = m_timestamp++;

		m_used_regions[make_key(code, entity, fontsize, filter)] = r;

		rect	bounds;
		get_region_bounds(r, bounds);

		int	bpp = m_bytes_per_pixel;
		Uint8*	start = buffer + int(bounds.m_y_min * m_bitmap->get_width() * bpp + bounds.m_x_min * bpp);
		Uint8*	dst = buffer + int((bounds.m_y_min + 1.0f) * m_bitmap->get_width() * bpp + (bounds.m_x_min + 1.0f) * bpp);
		int	dst_pitch = m_bitmap->get_width() * bpp;

		for (int i = 0; i < height; i++)
		{
			memset(start, 0, bpp * width);
			start += dst_pitch;
		}

		const Uint8*	src = bitmap->buffer;
		int	src_pitch = bitmap->pitch;
		int	src_width = bitmap->width;
		int	src_height = bitmap->rows;

		if (glow > 0)
		{
			m_buffer.resize(height * width);
			memset(&m_buffer[0], 0, m_buffer.size());

			// draw the glyph many times, weaker with the distance
			float	reach = glow * 2.0f;
			for (int y = glow * 2 + 1; y >= 0; y--)
			{
				for (int x = glow * 2 + 1; x >= 0; x--)
				{
					const Uint8*	in = bitmap->buffer;
					Uint8*	out = &m_buffer[0] + y * width + x;
					float	strength = fast_sqrt(fast_sqrt((reach - abs(x - glow) - abs(y - glow)) / reach));
					for (int j = 0; j < bitmap->rows; j++)
					{
						for (int i = 0; i < bitmap->width; i++)
						{
							int	value = imin(int(in[i] * strength), 255);
							out[i] = imax(value, out[i]);
						}
						in += bitmap->pitch;
						out += width;
					}
				}
			}

			src = &m_buffer[0];
			src_pitch = width;
			src_width = width - 1;
			src_height = height - 1;
		}
		else if (blur_x > 0 || blur_y > 0)
		{
			int	size = (height + blur_y * 2) * (width + blur_x * 2);
			m_buffer.resize(size * 2);
			memset(&m_buffer[0], 0, m_buffer.size());

			filter_engine::raster	glyph_raster;
			glyph_raster.m_data = bitmap->buffer;
			glyph_raster.m_y = 0;
			glyph_raster.m_x = 0;
			glyph_raster.m_pitch = bitmap->pitch;
			glyph_raster.m_width = bitmap->width;
			glyph_raster.m_height = bitmap->rows;

			filter_engine::raster	raster;
			raster.m_data = &m_buffer[0];
			raster.m_x = blur_x;
			raster.m_y = blur_y;
			raster.m_pitch = width;
			raster.m_width = width - 1;
			raster.m_height = height - 1;
			filter_engine::copy(glyph_raster, raster);

			gameswf::filter	blur;
			blur.m_type = gameswf::filter::BLUR;
			blur.m_blur_x = blur_x;
			blur.m_blur_y = blur_y;
			blur.m_passes = 1;

			filter_engine::params	params;
			params.m_filter = &blur;
			params.m_source.m_data = &m_buffer[0];
			params.m_source.m_x = 0;
			params.m_source.m_y = 0;
			params.m_source.m_pitch = width;
			params.m_source.m_width = width - 1;
			params.m_source.m_height = height - 1;
			params.m_dest.m_data = &m_buffer[0] + size;
			params.m_dest.m_x = 0;
			params.m_dest.m_y = 0;
			params.m_dest.m_pitch = width;
			params.m_dest.m_width = width - 1;
			params.m_dest.m_height = height - 1;
			filter_engine::apply(params);

			src = params.m_dest.m_data;
			src_pitch = width;
			src_width = width - 1;
			src_height = height - 1;
		}

		for (int i = 0; i < src_height; i++)
		{
			if (bpp == 1)
			{
				memcpy(dst, src, src_width);
			}
			else
			{
				const Uint8*	in = src;
				Uint8*	out = dst;
				int	x = src_width;
				while (x-- > 0)
				{
					out[0] = 255;
					out[1] = 255;
					out[2] = 255;
					out[3] = *in++;
					out += 4;
				}
			}
			dst += dst_pitch;
			src += src_pitch;
		}

		if (is_mono)
		{
			FT_Bitmap_Done(m_provider->m_lib, &gray_bitmap);
		}
		return true;
	}

	image_alpha* glyph_provider::draw_bitmap(const FT_Bitmap& bitmap)
	{
		// You must use power-of-two dimensions!!
		int	w = 2; while (w < bitmap.pitch || w < 4) { w <<= 1; }
		int	h = 1; while (h < bitmap.rows) { h <<= 1; }

		image_alpha* alpha = create_alpha(w, h);
		memset(alpha->m_data, 0, alpha->m_width * alpha->m_height);

		// copy image to alpha
		for (int i = 0; i < bitmap.rows; i++)
		{
			uint8*	src = bitmap.buffer + bitmap.pitch * i;
			uint8*	dst = alpha->m_data + alpha->m_pitch * i;
			int	x = bitmap.width;
			while (x-- > 0)
			{
				*dst++ = *src++;
			}
		}

		return alpha;
	}

	//
	//	glyph provider implementation
	//

	glyph_provider::glyph_provider(int width, int height, bool load_to_memory, float scale) :
		m_lib(NULL),
		m_scale(scale),
		m_load_to_memory(load_to_memory),
		m_texture_cache(NULL)
	{
		int	error = FT_Init_FreeType(&m_lib);
		if (error)
		{
			fprintf(stderr, "can't init FreeType!  error = %d\n", error);
			exit(1);
		}

		if (width > 0 && height > 0)
		{
			m_texture_cache = new (swf::MEM_HINT_0) glyph_texture_cache(this, width, height);
		}
	}

	bool get_fontfile(const char* font_name, tu_string& file_name, bool is_bold, bool is_italic)
	// gets font file name by font name
	{
		if (font_name == NULL)
		{
			return false;
		}

		char	buffer[256];
		memset(buffer, 0, sizeof(buffer));
		if (::get_fontfile(font_name, is_bold, is_italic, buffer, sizeof(buffer)))
		{
			file_name = buffer;
			return true;
		}

		// hack
		if (strstr(font_name, "Times New Roman"))
		{
			file_name = "/usr/share/fonts/truetype/times";
			if (is_bold && is_italic)
			{
				file_name += "bi";
			}
			else
			if (is_bold)
			{
				file_name +=  "b";
			}
			else
			if (is_italic)
			{
				file_name +=  "b";
			}
			file_name += ".ttf";

			return true;
		}

		return false;
	}

	void	glyph_texture_cache::get_glyph_region(Uint16 code, void* entity, int fontsize, filter_info& filter, rect& bounds)
	{
		key	k = make_key(code, entity, fontsize, filter);
		region*	r = NULL;
		if (m_used_regions.get(k, &r) == false)
		{
			if (add_glyph_region(code, entity, fontsize, filter, false) == false)
			{
				// it is full
				s_render_handler->flush();
				if (add_glyph_region(code, entity, fontsize, filter, true) == false)
				{
					reset();
					add_glyph_region(code, entity, fontsize, filter, false);
				}
			}
			m_used_regions.get(k, &r);
		}

		if (r)
		{
			get_region_bounds(r, bounds);
		}
	}

	face_entity* glyph_provider::get_face_entity(const tu_string& fontname, 
		bool is_bold, bool is_italic)
	{

		// form hash key
		m_key = fontname;
		if (is_bold)
		{
			m_key += "B";
		}
		if (is_italic)
		{
			m_key += "I";
		}

		// first try to find from hash
		smart_ptr<face_entity> fe;
		if (m_face_entity.get(m_key, &fe))
		{
			return fe.get_ptr();
		}

		tu_string font_filename;
		if (get_fontfile(fontname.c_str(), font_filename, is_bold, is_italic) == false)
		{
			log_error("can't find font file '%s'\n", fontname.c_str());
			m_face_entity.add(m_key, NULL);
			return NULL;
		}

		// the same file may serve several names
		for (string_hash< smart_ptr<face_entity> >::iterator it = m_face_entity.begin();
			it != m_face_entity.end(); ++it)
		{
			face_entity*	loaded = it->second.get_ptr();
			if (loaded->m_filename == font_filename)
			{
				m_face_entity.add(m_key, loaded);
				return loaded;
			}
		}

		FT_Face face = NULL;
		bool is_loaded = false;
		if (m_load_to_memory)
		{
			tu_file	file(font_filename.c_str(), "rb");
			if (file.get_app_data_DEBUG())
			{
				file.go_to_end();
				int	size = file.get_position();
				file.set_position(0);

				membuf*	data = new (swf::MEM_HINT_0) membuf();
				data->resize(size);
				file.read_fully(data);
				FT_New_Memory_Face(m_lib, (const FT_Byte*) data->data(), size, 0, &face);
				if (face)
				{
					fe = new (swf::MEM_HINT_0) face_entity(face, data, font_filename);
					m_face_entity.add(m_key, fe);
					is_loaded = true;
				}
				else
				{
					destruct(data);
				}
			}
		}
		else
		{
			FT_New_Face(m_lib, font_filename.c_str(), 0, &face);
			fe = new (swf::MEM_HINT_0) face_entity(face, font_filename);
			m_face_entity.add(m_key, fe);
			is_loaded = true;
		}

		if (is_loaded == false)
		{
			log_error("some error opening font '%s'\n", font_filename.c_str());
		}
		return fe.get_ptr();
	}

	//
	// Get image of character as bitmap
	//

	bitmap_info* glyph_provider::get_char_image(Uint16 code, 
		const tu_string& fontname, bool is_bold, bool is_italic, int fontsize,
		rect* bounds, float* advance)
	{
		face_entity* fe = get_face_entity(fontname, is_bold, is_italic);
		if (fe == NULL)
		{
			return NULL;
		}

		// form hash key
		int key = (fontsize << 16) | code;

		// try to find the stored image of character
		glyph_entity* ge = NULL;
		if (fe->m_ge.get(key, &ge) == false)
		{
			FT_Set_Pixel_Sizes(fe->m_face, 0, int(fontsize * m_scale));

			if (m_texture_cache == NULL)
			{
				if (FT_Load_Char(fe->m_face, code, FT_LOAD_RENDER))
				{
					return NULL;
				}

				ge = new (swf::MEM_HINT_0) glyph_entity();

				image_alpha* im = draw_bitmap(fe->m_face->glyph->bitmap);
				ge->m_bi = render::create_bitmap_info_alpha(im->m_width, im->m_height, im->m_data);
				destruct(im);

				ge->m_bounds.m_x_max = float(fe->m_face->glyph->bitmap.width) /
					float(ge->m_bi->get_width());
				ge->m_bounds.m_y_max = float(fe->m_face->glyph->bitmap.rows) /
					float(ge->m_bi->get_height());
			}
			else
			{
				if (FT_Load_Char(fe->m_face, code, FT_LOAD_DEFAULT))
				{
					return NULL;
				}

				ge = new (swf::MEM_HINT_0) glyph_entity();

				int	width = fe->m_face->glyph->metrics.width / 64 + 2;
				int	height = fe->m_face->glyph->metrics.height / 64 + 2;
				texture_cache::get_region_size_requirement(width, height);
				ge->m_bounds.m_x_max = float((fe->m_face->glyph->metrics.width + 128) / 64) / float(width);
				ge->m_bounds.m_y_max = float((fe->m_face->glyph->metrics.height + 128) / 64) / float(height);
			}

			ge->m_bounds.m_x_min = fe->m_face->glyph->metrics.width > 0 ?
				float(fe->m_face->glyph->metrics.horiBearingX - 64) / float(fe->m_face->glyph->metrics.width + 128) : 0.0f;
			ge->m_bounds.m_y_min = fe->m_face->glyph->metrics.height > 0 ?
				float(fe->m_face->glyph->metrics.horiBearingY + 64) / float(fe->m_face->glyph->metrics.height + 128) : 0.0f;
			ge->m_bounds.m_x_min *= - ge->m_bounds.m_x_max;
			ge->m_bounds.m_y_min *= ge->m_bounds.m_y_max;

			float scale = 16.0f / fontsize;	// hack
			ge->m_advance = (float) fe->m_face->glyph->metrics.horiAdvance * scale;

			// keep image of character
			fe->m_ge.add(key, ge);
		}

		*bounds = ge->m_bounds;
		*advance = ge->m_advance;
		if (m_texture_cache == NULL)
		{
			return ge->m_bi.get_ptr();
		}
		return m_texture_cache->m_bitmap.get_ptr();
	}

	glyph_provider::~glyph_provider()
	{
		clear();
		if (m_texture_cache)
		{
			destruct(m_texture_cache);
		}

		int error = FT_Done_FreeType(m_lib);
		if (error)
		{
			fprintf(stderr, "can't close FreeType!  error = %d\n", error);
		}
	}

}	// end of namespace gameswf
