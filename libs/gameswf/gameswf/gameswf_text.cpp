#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_text.cpp	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Code for the text tags.


//TODO: csm_textsetting() is common for text_def & edit_text_def
//	therefore make new base class for text_def & edit_text_def
//	and move csm_textsetting() to it.

#include "compare.h"
#include "gameswf/gameswf_text.h"
#include "gameswf/gameswf_sprite.h"
#include "gameswf/gameswf_filters.h"
#include "gameswf/gameswf_bitmap_glyph.h"
#include "gameswf/gameswf_player.h"

namespace gameswf
{
	EditTextCache	edit_text_character::m_SharedCachePool;

	void	as_global_textfield_ctor(const fn_call& fn)
	// Constructor for ActionScript class XMLSocket
	{
		root* rm = fn.get_player()->get_root();
		edit_text_character_def* empty_text_def = new (swf::MEM_HINT_0) edit_text_character_def(fn.get_player(), 0, 0);
		character* ch = new (swf::MEM_HINT_0) edit_text_character(fn.get_player(),
			NULL, empty_text_def, 0);
		fn.result->set_as_object(ch);
	}

	// Render the given glyph records.

	static void	display_glyph_records(
		character* inst,
		array<text_glyph_record>& records,
		movie_definition_sub* root_def,
		const point& offset,
		rgba* color,
		Uint8 glow,
		Uint8 blur_x,
		Uint8 blur_y,
		render_cache* cache)
	{
		render_handler*	rh = s_render_handler;
		if (rh == NULL)
		{
			return;
		}

		player_context*	context = inst->get_player()->m_context;
		glyph_texture_cache*	glyph_cache = context->m_glyph_provider->m_texture_cache;
		bitmap_glyph_texture_cache*	bitmap_cache = context->m_bitmap_glyph_provider->m_texture_cache;

		glyph_texture_cache::filter_info	no_filter;
		glyph_texture_cache::filter_info	blur_filter(0, blur_x, blur_y);

		fill_style	dummy_style_buffer;
		line_style	dummy_line_style_buffer;
		array<fill_style>	dummy_style(&dummy_style_buffer, 1);	// used to pass a color on to shape_character::display()
		array<line_style>	dummy_line_style(&dummy_line_style_buffer, 1);
		dummy_style.resize(1);

		matrix	mat = inst->m_world_matrix;
		mat.concatenate_translation(offset.m_x, offset.m_y);

		const cxform&	cx = inst->m_world_cxform;
		float	pixel_scale = inst->get_pixel_scale();

		matrix	base_matrix = mat;
		base_matrix.get_max_scale();

		float	provider_scale = context->m_glyph_provider->m_scale;
		float	em_size = 1024.0f * provider_scale;	// the EM square is 1024 x 1024
		float	blur_x_size = blur_x * 2.0f * provider_scale;
		float	blur_y_size = blur_y * 2.0f * provider_scale;
		float	glow_size = glow * 2.0f * provider_scale;

		Uint16	indices[6] = { 0, 1, 2, 1, 2, 3 };

		float	scale = 1.0f;
		float	x = 0.0f;
		float	y = 0.0f;

		for (int i = 0; i < records.size(); i++)
		{
			// Draw the characters within the current record; i.e. consecutive
			// chars that share a particular style.
			text_glyph_record&	rec = records[i];

			rec.m_style.resolve_font(root_def);

			font*	fnt = rec.m_style.m_font.get_ptr();
			if (fnt == NULL && rec.m_style.m_has_font)
			{
				continue;
			}

			scale = rec.m_style.m_text_height / em_size;

			// Flash 8
			// All the EMSquare coordinates are multiplied by 20 at export,
			// allowing fractional resolution to 1/20 of a unit.
			if (fnt != NULL && fnt->is_define_font3())
			{
				scale /= 20.0f;
			}
			float	inv_scale = 1.0f / scale;

			mat = base_matrix;
			mat.concatenate_scale(scale);

			if (rec.m_style.m_has_x_offset)
			{
				x = rec.m_style.m_x_offset;
			}
			if (rec.m_style.m_has_y_offset)
			{
				y = rec.m_style.m_y_offset;
			}

			dummy_style[0].set_color(rec.m_style.m_color);

			rgba	text_color = color ? *color : rec.m_style.m_color;
			rgba	transformed_color = cx.transform(text_color);
			float	unscaled_y = y * inv_scale;

			for (int j = 0; j < rec.m_glyphs.size(); j++)
			{
				const glyph& g = rec.m_glyphs[j];

				mat = base_matrix;
				mat.concatenate_translation(x, y);
				mat.concatenate_scale(scale);

				if (g.m_glyph_index == (Uint16) -1 && g.m_fontlib_glyph == NULL)
				{
					// Invalid glyph; render it as an empty box.
					rh->set_matrix(mat);
					rh->line_style_color(transformed_color);

					// The EM square is 1024x1024, but usually isn't filled up.
					// We'll use about half the width, and around 3/4 the height.
					// Values adjusted by eye.
					// The Y baseline is at 0; negative Y is up.
					static const coord_component s_empty_char_box[5 * 2] =
					{
						32,   32,
						480,   32,
						480, -656,
						32, -656,
						32,   32
					};
					rh->draw_line_strip(s_empty_char_box, 5);
				}
				else
				{
					if (rec.m_style.m_underline)
					{
						rh->set_matrix(mat);
						rh->line_style_color(transformed_color);

						coord_component	line[4] = { 0, 60, rec.m_glyphs[j].m_glyph_advance / scale, 60 };
						rh->draw_line_strip(line, 2);
					}

					if (g.m_fontlib_glyph.get_ptr())
					{
						rect	bounds;
						rect	uv_bounds;
						if (g.m_type == glyph::IMAGE)
						{
							bounds.m_x_min = 0;
							bounds.m_y_min = -g.m_bounds.m_y_max;
							bounds.m_x_max = g.m_bounds.m_x_max;
							bounds.m_y_max = 0;

							uv_bounds.m_x_min = 0;
							uv_bounds.m_y_min = 0;
							uv_bounds.m_x_max = 1.0f;
							uv_bounds.m_y_max = 1.0f;
						}
						else
						if (g.m_bounds.m_x_max > 0 && g.m_bounds.m_y_max > 0)
						{
							bounds.m_y_max = g.m_bounds.m_y_max - g.m_bounds.m_y_min;
							bounds.m_x_max = g.m_bounds.m_x_max - g.m_bounds.m_x_min;
							bounds.m_x_min = - g.m_bounds.m_x_min;
							bounds.m_y_min = - g.m_bounds.m_y_min;

							float	s_EM_scale = 1024.0f / g.m_fontsize;
							float	xscale;
							float	yscale;

							if (glyph_cache || bitmap_cache)
							{
								bitmap_info*	bi = g.m_fontlib_glyph.get_ptr();
								if (bi == glyph_cache->m_bitmap.get_ptr())
								{
									glyph_cache->get_glyph_region(g.m_code, g.m_font_entity, g.m_fontsize, no_filter, uv_bounds);
								}
								else
								{
									bitmap_cache->get_glyph_region(g.m_code, g.m_font_entity, g.m_fontsize, uv_bounds);
								}

								xscale = s_EM_scale * uv_bounds.width();
								yscale = s_EM_scale * uv_bounds.height();

								if ((blur_x || blur_y) && bi == glyph_cache->m_bitmap.get_ptr())
								{
									rect	blurred;
									glyph_cache->get_glyph_region(g.m_code, g.m_font_entity, g.m_fontsize, blur_filter, blurred);

									float	w = uv_bounds.width();
									float	h = uv_bounds.height();
									uv_bounds.m_x_min = blurred.m_x_min;
									uv_bounds.m_x_max = blurred.m_x_min + w;
									uv_bounds.m_y_min = blurred.m_y_min;
									uv_bounds.m_y_max = blurred.m_y_min + h;

									bounds.m_x_max += blur_x_size / uv_bounds.width();
									bounds.m_y_max += blur_y_size / uv_bounds.height();
									uv_bounds.m_x_max -= (1.0f - g.m_bounds.m_x_max) * uv_bounds.width() - blur_x_size;
									uv_bounds.m_y_max -= (1.0f - g.m_bounds.m_y_max) * uv_bounds.height() - blur_y_size;
								}
								else
								if (glow && bi == glyph_cache->m_bitmap.get_ptr())
								{
									glyph_texture_cache::filter_info	glow_filter(glow, 0, 0);
									rect	glowing;
									glyph_cache->get_glyph_region(g.m_code, g.m_font_entity, g.m_fontsize, glow_filter, glowing);

									float	w = uv_bounds.width();
									float	h = uv_bounds.height();
									uv_bounds.m_x_min = glowing.m_x_min;
									uv_bounds.m_x_max = glowing.m_x_min + w;
									uv_bounds.m_y_min = glowing.m_y_min;
									uv_bounds.m_y_max = glowing.m_y_min + h;

									bounds.m_x_max += glow_size / uv_bounds.width();
									bounds.m_y_max += glow_size / uv_bounds.height();
									uv_bounds.m_x_max -= (1.0f - g.m_bounds.m_x_max) * uv_bounds.width() - glow_size;
									uv_bounds.m_y_max -= (1.0f - g.m_bounds.m_y_max) * uv_bounds.height() - glow_size;
								}
								else
								{
									uv_bounds.m_x_max -= (1.0f - g.m_bounds.m_x_max) * uv_bounds.width();
									uv_bounds.m_y_max -= (1.0f - g.m_bounds.m_y_max) * uv_bounds.height();
								}

								uv_bounds.m_x_min /= bi->get_width();
								uv_bounds.m_y_min /= bi->get_height();
								uv_bounds.m_x_max /= bi->get_width();
								uv_bounds.m_y_max /= bi->get_height();
							}
							else
							{
								uv_bounds.m_x_min = 0;
								uv_bounds.m_y_min = 0;
								uv_bounds.m_x_max = g.m_bounds.m_x_max;
								uv_bounds.m_y_max = g.m_bounds.m_y_max;

								xscale = g.m_fontlib_glyph->get_width() * s_EM_scale;
								yscale = g.m_fontlib_glyph->get_height() * s_EM_scale;
							}

							if (fnt != NULL && fnt->is_define_font3())
							{
								xscale *= 20.0f;
								yscale *= 20.0f;
							}

							bounds.m_x_min *= xscale;
							bounds.m_x_max *= xscale;
							bounds.m_y_min *= yscale;
							bounds.m_y_max *= yscale;
						}
						else
						{
							x += rec.m_glyphs[j].m_glyph_advance;
							continue;
						}

						rh->draw_bitmap(mat, g.m_fontlib_glyph.get_ptr(), bounds, uv_bounds, transformed_color);

						if (cache)
						{
							bounds.m_x_min = (x * inv_scale + bounds.m_x_min) * scale + offset.m_x;
							bounds.m_x_max = (x * inv_scale + bounds.m_x_max) * scale + offset.m_x;
							bounds.m_y_min = (unscaled_y + bounds.m_y_min) * scale + offset.m_y;
							bounds.m_y_max = (unscaled_y + bounds.m_y_max) * scale + offset.m_y;

							vector3df	positions[4] =
							{
								vector3df(bounds.m_x_min, bounds.m_y_min, 0.0f),
								vector3df(bounds.m_x_max, bounds.m_y_min, 0.0f),
								vector3df(bounds.m_x_min, bounds.m_y_max, 0.0f),
								vector3df(bounds.m_x_max, bounds.m_y_max, 0.0f)
							};
							vector2df	uvs[4] =
							{
								vector2df(uv_bounds.m_x_min, uv_bounds.m_y_min),
								vector2df(uv_bounds.m_x_max, uv_bounds.m_y_min),
								vector2df(uv_bounds.m_x_min, uv_bounds.m_y_max),
								vector2df(uv_bounds.m_x_max, uv_bounds.m_y_max)
							};
							cache->record(g.m_fontlib_glyph.get_ptr(), positions, uvs, text_color, 4, indices, 6);
						}
					}
					else
					if ((Sint16) g.m_glyph_index >= 0)
					{
						// static text
						shape_character_def* sh = fnt->get_glyph_by_index((Sint16) g.m_glyph_index);
						if (sh)
						{
							sh->display(mat, cx, pixel_scale, dummy_style, dummy_line_style);
						}
					}
				}

				x += rec.m_glyphs[j].m_glyph_advance;
			}
		}
	}

	int	preload_glyph_codes(player_context* context, Uint16* codes, int count, font* fnt, int fontsize, const filter* f)
	// Puts the glyphs into the texture cache.
	{
		glyph	g;
		g.m_fontsize = fontsize;

		int	i;
		for (i = 0; i < count; i++)
		{
			g.m_code = codes[i];
			if (fnt->get_glyph(&g, g.m_code, fontsize))
			{
				glyph_texture_cache*	glyph_cache = context->m_glyph_provider->m_texture_cache;
				if (glyph_cache || context->m_bitmap_glyph_provider->m_texture_cache)
				{
					rect	bounds;
					if (g.m_fontlib_glyph == glyph_cache->m_bitmap)
					{
						glyph_texture_cache::filter_info	info;
						if (f)
						{
							if (f->m_type == filter::GLOW)
							{
								info.m_glow = f->m_blur_x > f->m_blur_y ? (int) f->m_blur_x : (int) f->m_blur_y;
							}
							else
							if (f->m_type == filter::DROP_SHADOW || f->m_type == filter::BLUR)
							{
								info.m_blur_x = (int) f->m_blur_x;
								info.m_blur_y = (int) f->m_blur_y;
							}
						}
						context->m_glyph_provider->m_texture_cache->get_glyph_region(g.m_code, g.m_font_entity, g.m_fontsize, info, bounds);
					}
					else
					{
						context->m_bitmap_glyph_provider->m_texture_cache->get_glyph_region(g.m_code, g.m_font_entity, g.m_fontsize, bounds);
					}
				}
			}
		}
		return i;
	}

	text_character_def::text_character_def(player* player, movie_definition_sub* root_def) :
		character_def(player),
		m_root_def(root_def),
		m_use_flashtype(false),
		m_grid_fit(0),
		m_thickness(0.0f),
		m_sharpness(0.0f)
	{
		assert(m_root_def);
	}

	void	text_character_def::read(stream* in, int tag_type, movie_definition_sub* m)
	{
		assert(m != NULL);
		assert(tag_type == 11 || tag_type == 33);

		m_rect.read(in);
		m_matrix.read(in);

		int	glyph_bits = in->read_u8();
		int	advance_bits = in->read_u8();

		IF_VERBOSE_PARSE(log_msg("begin text records\n"));

		bool	last_record_was_style_change = false;

		text_style	style;
		for (;;)
		{
			int	first_byte = in->read_u8();

			if (first_byte == 0)
			{
				// This is the end of the text records.
				IF_VERBOSE_PARSE(log_msg("end text records\n"));
				break;
			}

			// Style changes and glyph records just alternate.
			// (Contrary to what most SWF references say!)
			if (last_record_was_style_change == false)
			{
				// This is a style change.

				last_record_was_style_change = true;

				bool	has_font = (first_byte >> 3) & 1;
				bool	has_color = (first_byte >> 2) & 1;
				bool	has_y_offset = (first_byte >> 1) & 1;
				bool	has_x_offset = (first_byte >> 0) & 1;

				IF_VERBOSE_PARSE(log_msg("  text style change\n"));

				if (has_font)
				{
					Uint16	font_id = in->read_u16();
					style.m_font_id = font_id;
					IF_VERBOSE_PARSE(log_msg("  has_font: font id = %d\n", font_id));
				}
				if (has_color)
				{
					if (tag_type == 11)
					{
						style.m_color.read_rgb(in);
					}
					else
					{
						assert(tag_type == 33);
						style.m_color.read_rgba(in);
					}
					IF_VERBOSE_PARSE(log_msg("  has_color\n"));
				}
				if (has_x_offset)
				{
					style.m_has_x_offset = true;
					style.m_x_offset = in->read_s16();
					IF_VERBOSE_PARSE(log_msg("  has_x_offset = %g\n", style.m_x_offset));
				}
				else
				{
					style.m_has_x_offset = false;
					style.m_x_offset = 0.0f;
				}
				if (has_y_offset)
				{
					style.m_has_y_offset = true;
					style.m_y_offset = in->read_s16();
					IF_VERBOSE_PARSE(log_msg("  has_y_offset = %g\n", style.m_y_offset));
				}
				else
				{
					style.m_has_y_offset = false;
					style.m_y_offset = 0.0f;
				}
				if (has_font)
				{
					style.m_text_height = in->read_u16();
					IF_VERBOSE_PARSE(log_msg("  text_height = %g\n", style.m_text_height));
				}
			}
			else
			{
				// Read the glyph record.

				last_record_was_style_change = false;

				int	glyph_count = first_byte;

				// 					if (! last_record_was_style_change)
				// 					{
				// 						glyph_count &= 0x7F;
				// 					}
				// 					// else { Don't mask the top bit; the first record is allowed to have > 127 glyphs. }

				m_text_glyph_records.resize(m_text_glyph_records.size() + 1);
				m_text_glyph_records.back().m_style = style;
				m_text_glyph_records.back().read(in, glyph_count, glyph_bits, advance_bits);

				IF_VERBOSE_PARSE(log_msg("  glyph_records: count = %d\n", glyph_count));
			}
		}
	}


	void	text_character_def::display(character* inst)
	// Draw the string.
	{
		display_glyph_records(inst, m_text_glyph_records, m_root_def, point(0, 0), NULL, 0, 0, 0, NULL);
	}

	void	text_character_def::csm_textsetting(stream* in, int tag_type)
	{
		assert(tag_type == 74);	// Flash 8

		m_use_flashtype = in->read_uint(2) == 0 ? false : true;

		// 0 = Do not use grid fitting. AlignmentZones and LCD sub-pixel information
		// will not be used.
		// 1 = Pixel grid fit. Only supported for left-aligned dynamic text.
		// This setting provides the ultimate in FlashType readability, with
		// crisp letters aligned to pixels.
		// 2 = Sub-pixel grid fit. Align letters to the 1/3 pixel used by LCD monitors.
		// Can also improve quality for CRT output.
		m_grid_fit = in->read_uint(3);

		in->read_uint(3); // reserved;

		m_thickness = in->read_fixed();
		m_sharpness = in->read_fixed();

		in->read_u8();	// reserved

		IF_VERBOSE_PARSE(
			log_msg("reading CSMTextSetting tag\n");
		log_msg("	m_use_flashtype = %s\n", m_use_flashtype ? "true" : "false");
		log_msg("	m_grid_fit = %d\n", m_grid_fit);
		log_msg("	m_thickness = %f\n", m_thickness);
		log_msg("	m_sharpness = %f\n", m_sharpness);
		);

	}

	void text_character_def::get_bound(rect* bound)
	{
		*bound = m_rect;
	}

	void	define_text_loader(stream* in, int tag_type, movie_definition_sub* m)
	// Read a DefineText tag.
	{
		assert(tag_type == 11 || tag_type == 33);

		Uint16	character_id = in->read_u16();

		text_character_def*	ch = new (swf::MEM_HINT_0) text_character_def(m->get_player(), m);
		IF_VERBOSE_PARSE(log_msg("text_character, id = %d\n", character_id));
		ch->read(in, tag_type, m);

		// IF_VERBOSE_PARSE(print some stuff);

		m->add_character(character_id, ch);
	}


	//
	// edit_text_character_def
	//

	// creates empty dynamic text field
	edit_text_character_def::edit_text_character_def(player* player, int width, int height) :
		character_def(player),
		m_root_def(NULL),
		m_word_wrap(false),
		m_multiline(false),
		m_password(false),
		m_readonly(false),
		m_auto_size(false),
		m_no_select(false),
		m_border(false),
		m_html(false),
		m_use_outlines(false),
		m_font_id(-1),
		m_font(NULL),
		m_text_height(PIXELS_TO_TWIPS(12)),	//	default 12
		m_max_length(0),
		m_alignment(ALIGN_LEFT),
		m_left_margin(0.0f),
		m_right_margin(0.0f),
		m_indent(0.0f),
		m_leading(0.0f),
		m_use_flashtype(false),
		m_grid_fit(0),
		m_thickness(0.0f),
		m_sharpness(0.0f)
	{
		m_rect.m_x_min = 0;
		m_rect.m_y_min = 0;
		m_rect.m_x_max = PIXELS_TO_TWIPS(width);
		m_rect.m_y_max = PIXELS_TO_TWIPS(height);

		m_color.set(0, 0, 0, 255);
		m_font = new (swf::MEM_HINT_0) font(player);
	}

	edit_text_character_def::edit_text_character_def(player* player, movie_definition_sub* root_def) :
		character_def(player),
		m_root_def(root_def),
		m_word_wrap(false),
		m_multiline(false),
		m_password(false),
		m_readonly(false),
		m_auto_size(false),
		m_no_select(false),
		m_border(false),
		m_html(false),
		m_use_outlines(false),
		m_font_id(-1),
		m_font(NULL),
		m_text_height(PIXELS_TO_TWIPS(12)),	//	default 12
		m_max_length(0),
		m_alignment(ALIGN_LEFT),
		m_left_margin(0.0f),
		m_right_margin(0.0f),
		m_indent(0.0f),
		m_leading(0.0f),
		m_use_flashtype(false),
		m_grid_fit(0),
		m_thickness(0.0f),
		m_sharpness(0.0f)
	{
		assert(m_root_def);
		m_color.set(0, 0, 0, 255);
	}

	edit_text_character_def::~edit_text_character_def()
	{
	}

	void	removeHTML(tu_string& text)
	// Keeps what stands in the innermost tag.
	{
		const char*	start = text.c_str();
		const char*	end = strstr(start, "</");
		const char*	p = end;
		for (int i = text.size(); i >= 0; i--)
		{
			if (*p == '>')
			{
				int	length = end - (p + 1);
				if (length > 0)
				{
					char	inner[512];
					memcpy(inner, p + 1, length);
					inner[length] = 0;
					text = inner;
				}
				else
				{
					text = "";
				}
				break;
			}
			p--;
		}
	}

	void	edit_text_character_def::read(stream* in, int tag_type, movie_definition_sub* m)
	{
		assert(m != NULL);
		assert(tag_type == 37);

		m_rect.read(in);

		in->align();
		bool	has_text = in->read_uint(1) ? true : false;
		m_word_wrap = in->read_uint(1) ? true : false;
		m_multiline = in->read_uint(1) ? true : false;
		m_password = in->read_uint(1) ? true : false;
		m_readonly = in->read_uint(1) ? true : false;
		bool	has_color = in->read_uint(1) ? true : false;
		bool	has_max_length = in->read_uint(1) ? true : false;
		bool	has_font = in->read_uint(1) ? true : false;

		in->read_uint(1);	// reserved
		m_auto_size = in->read_uint(1) ? true : false;
		bool	has_layout = in->read_uint(1) ? true : false;
		m_no_select = in->read_uint(1) ? true : false;
		m_border = in->read_uint(1) ? true : false;
		in->read_uint(1);	// reserved
		m_html = in->read_uint(1) ? true : false;
		m_use_outlines = in->read_uint(1) ? true : false;

		if (has_font)
		{
			m_font_id = in->read_u16();
			m_text_height = (float) in->read_u16();
		}

		if (has_color)
		{
			m_color.read_rgba(in);
		}

		if (has_max_length)
		{
			m_max_length = in->read_u16();
		}

		if (has_layout)
		{
			m_alignment = (alignment) in->read_u8();
			m_left_margin = (float) in->read_u16();
			m_right_margin = (float) in->read_u16();
			m_indent = (float) in->read_s16();
			m_leading = (float) in->read_s16();
		}

		in->read_string(&m_var_name);

		if (has_text)
		{
			in->read_string(&m_default_text);
			removeHTML(m_default_text);
		}

		IF_VERBOSE_PARSE(log_msg("edit_text_char, varname = %s, text = %s\n",
			m_var_name.c_str(), m_default_text.c_str()));
	}

	void	edit_text_character_def::csm_textsetting(stream* in, int tag_type)
	{
		assert(tag_type == 74);	// Flash 8
		m_use_flashtype = in->read_uint(2) == 0 ? false : true;

		// 0 = Do not use grid fitting. AlignmentZones and LCD sub-pixel information
		// will not be used.
		// 1 = Pixel grid fit. Only supported for left-aligned dynamic text.
		// This setting provides the ultimate in FlashType readability, with
		// crisp letters aligned to pixels.
		// 2 = Sub-pixel grid fit. Align letters to the 1/3 pixel used by LCD monitors.
		// Can also improve quality for CRT output.
		m_grid_fit = in->read_uint(3);

		in->read_uint(3); // reserved;

		m_thickness = in->read_fixed();
		m_sharpness = in->read_fixed();

		in->read_u8();	// reserved

		IF_VERBOSE_PARSE(
			log_msg("reading CSMTextSetting tag\n");
		log_msg("	m_use_flashtype = %s\n", m_use_flashtype ? "true" : "false");
		log_msg("	m_grid_fit = %d\n", m_grid_fit);
		log_msg("	m_thickness = %f\n", m_thickness);
		log_msg("	m_sharpness = %f\n", m_sharpness);
		);

	}

	// Splits HTML text into runs with one style
	struct html_reader
	{
		array<edit_text_character::text_attributes>	m_attributes;

		bool	parse_tag(stringi_hash<tu_string>& attributes, const char* tag)
		// The name of the tag becomes the attribute "name".
		{
			if (tag[0] == '/')
			{
				return false;
			}

			const char*	end = strchr(tag, ' ');
			if (end == NULL)
			{
				end = strchr(tag, '/');
				if (end == NULL)
				{
					end = tag + strlen(tag);
				}
			}

			tu_string	name(tag, end - tag);
			attributes.set(tu_string("name"), name);

			const char*	equal = strchr(tag, '=');
			while (equal)
			{
				const char*	attribute_end = equal;
				while (*attribute_end == ' ')
				{
					attribute_end--;
				}
				const char*	attribute_start = equal;
				while (*attribute_start != ' ')
				{
					attribute_start--;
				}

				const char*	double_quote = strchr(equal, '"');
				const char*	single_quote = strchr(equal, '\'');
				if (double_quote == NULL && single_quote == NULL)
				{
					return false;
				}

				const char*	quote;
				if (double_quote && single_quote)
				{
					quote = double_quote <= single_quote ? double_quote : single_quote;
				}
				else
				{
					quote = single_quote ? single_quote : double_quote;
				}

				const char*	value_end = strchr(quote + 1, *quote);
				if (value_end == NULL)
				{
					return false;
				}

				tu_string	attribute(attribute_start + 1, attribute_end - attribute_start - 1);
				tu_string	value(quote + 1, value_end - quote - 1);
				attributes.set(attribute, value);

				equal = strchr(value_end, '=');
			}
			return true;
		}

		void	parse(edit_text_character* et)
		{
			if (et->m_text.size() == 0)
			{
				return;
			}

			edit_text_character::text_attributes	attr;
			attr.m_color = et->m_color;
			attr.m_font = et->m_font;
			attr.m_size = (int) et->m_text_height;
			m_attributes.push_back(attr);

			const char*	text = et->m_text.c_str();
			int	paragraph_count = 0;
			int	i = 0;
			while (i < et->m_text.size())
			{
				if (text[i] == '<')
				{
					const char*	end = strchr(text + i, '>');
					if (end == NULL || i + 1 >= et->m_text.size())
					{
						break;
					}

					if (text[i + 1] == '/')
					{
						if (m_attributes.size() > 1)
						{
							m_attributes.resize(m_attributes.size() - 1);
						}
					}
					else
					{
						char	tag[512];
						memset(tag, 0, sizeof(tag));
						memcpy(tag, &text[i + 1], end - &text[i] - 1);

						stringi_hash<tu_string>	attributes;
						parse_tag(attributes, tag);

						edit_text_character::text_attributes	attr;
						attr = m_attributes.back();

						tu_string	name;
						if (attributes.get(tu_string("name"), &name))
						{
							if (name == "p")
							{
								if (paragraph_count > 0)
								{
									et->append_text("\n", m_attributes.back(), true);
								}
								paragraph_count++;
							}
							else
							if (name == "font")
							{
								tu_string	face;
								if (attributes.get("face", &face))
								{
									font*	f = new (swf::MEM_HINT_0) font(et->get_player());
									f->copy_from(attr.m_font.get_ptr());
									f->set_name(face);
									attr.m_font = f;
								}

								tu_string	color;
								if (attributes.get("color", &color) && color.size() > 0)
								{
									if (color[0] == '#')
									{
										int	rgb = 0xFF000000;
										for (int k = color.size() - 1, shift = 0; k > 0; k--, shift += 4)
										{
											char	digit = tolower(color[k]);
											if (digit >= '0' && digit <= '9')
											{
												rgb |= (digit - '0') << shift;
											}
											else
											if (digit >= 'a' && digit <= 'f')
											{
												rgb |= (digit - 'a' + 10) << shift;
											}
										}
										attr.m_color = rgba(rgb);
									}
									else
									{
										attr.m_color = rgba(int(atoi(color.c_str()) | 0xFF000000));
									}
								}

								tu_string	size;
								if (attributes.get("size", &size))
								{
									if (strchr(size.c_str(), '%'))
									{
										size.erase(size.size() - 1, 1);
										attr.m_size = m_attributes.back().m_size * atoi(size.c_str()) / 100;
									}
									else
									if (strchr(size.c_str(), '+') == size.c_str())
									{
										attr.m_size = m_attributes.back().m_size + (int) PIXELS_TO_TWIPS(atoi(size.c_str() + 1));
									}
									else
									if (strchr(size.c_str(), '-') == size.c_str())
									{
										attr.m_size = m_attributes.back().m_size - (int) PIXELS_TO_TWIPS(atoi(size.c_str() + 1));
									}
									else
									if (atoi(size.c_str()) > 0)
									{
										attr.m_size = (int) PIXELS_TO_TWIPS(atoi(size.c_str()));
									}
								}
								m_attributes.push_back(attr);
							}
							else
							if (name == "b")
							{
								font*	f = new (swf::MEM_HINT_0) font(et->get_player());
								f->copy_from(attr.m_font.get_ptr());
								f->set_bold(true);
								attr.m_font = f;
								m_attributes.push_back(attr);
							}
							else
							if (name == "i")
							{
								font*	f = new (swf::MEM_HINT_0) font(et->get_player());
								f->copy_from(attr.m_font.get_ptr());
								f->set_italic(true);
								attr.m_font = f;
								m_attributes.push_back(attr);
							}
							else
							if (name == "u")
							{
								attr.m_underline = true;
								m_attributes.push_back(attr);
							}
							else
							if (name == "img")
							{
								tu_string	src;
								tu_string	width;
								tu_string	height;
								attributes.get("src", &src);
								attributes.get("width", &width);
								attributes.get("height", &height);
								et->append_image(src, atoi(width.c_str()), atoi(height.c_str()));
							}
						}
					}
					i = end + 1 - text;
				}
				else
				{
					const char*	end = strchr(text + i, '<');
					bool	last = false;
					if (end == NULL)
					{
						last = true;
						end = text + et->m_text.size();
					}
					tu_string	s(text + i, end - (text + i));
					et->append_text(s, m_attributes.back(), true);
					if (last)
					{
						break;
					}
					i = end - text;
				}
			}
		}
	};

	//
	// edit_text_character
	//

	void	set_textformat(const fn_call& fn)
	{
		edit_text_character* et = cast_to<edit_text_character>(fn.this_ptr);
		assert(et);
		if (fn.nargs == 1)
		{
			as_textformat* tf = cast_to<as_textformat>(fn.arg(0).to_object());
			et->reset_format(tf);
		}
	}

	void	get_textformat(const fn_call& fn)
	{
		edit_text_character* et = cast_to<edit_text_character>(fn.this_ptr);
		assert(et);

		as_global_textformat_ctor(fn);
		fn.result->to_object()->set_member("leftMargin", TWIPS_TO_PIXELS(et->m_left_margin));
		fn.result->to_object()->set_member("indent", TWIPS_TO_PIXELS(et->m_indent));
		fn.result->to_object()->set_member("rightMargin", TWIPS_TO_PIXELS(et->m_right_margin));
		fn.result->to_object()->set_member("leading", TWIPS_TO_PIXELS(et->m_leading));
		fn.result->to_object()->set_member("letterSpacing", TWIPS_TO_PIXELS(et->m_letter_spacing));
		fn.result->to_object()->set_member("color", et->m_color.m_a << 24 | et->m_color.m_r << 16 | et->m_color.m_b | et->m_color.m_g << 8);
		fn.result->to_object()->set_member("size", TWIPS_TO_PIXELS(et->m_text_height));

		if (et->m_alignment == edit_text_character_def::ALIGN_LEFT)
		{
			fn.result->to_object()->set_member("align", *fn.get_player()->m_string_cache.get("left"));
		}
		else
		if (et->m_alignment == edit_text_character_def::ALIGN_CENTER)
		{
			fn.result->to_object()->set_member("align", *fn.get_player()->m_string_cache.get("center"));
		}
		else
		if (et->m_alignment == edit_text_character_def::ALIGN_RIGHT)
		{
			fn.result->to_object()->set_member("align", *fn.get_player()->m_string_cache.get("right"));
		}
		else
		if (et->m_alignment == edit_text_character_def::ALIGN_JUSTIFY)
		{
			fn.result->to_object()->set_member("align", *fn.get_player()->m_string_cache.get("justify"));
		}

		fn.result->to_object()->set_member("font", *fn.get_player()->m_string_cache.get(et->m_font->get_name()));
		fn.result->to_object()->set_member("bold", et->m_font->is_bold());
		fn.result->to_object()->set_member("italic", et->m_font->is_italic());

		if (et->m_image_width_only == true)
		{
			fn.result->to_object()->set_member("imageWrapping", *fn.get_player()->m_string_cache.get("widthOnly"));
		}
		else
		{
			fn.result->to_object()->set_member("imageWrapping", *fn.get_player()->m_string_cache.get("normal"));
		}
	}

	edit_text_character::edit_text_character(player* player, character* parent,
			edit_text_character_def* def, int id)	:
		character(player, parent, id, AS_EDIT_TEXT),
		m_def(def),
		m_has_focus(false), 
		m_image_width_only(false),
		m_cursor(0), 
		m_xcursor(0.0f), 
		m_ycursor(0.0f),
		m_xpen(0.0f),
		m_ypen(0.0f),
		m_last_line_start_record(0),
		m_last_space_record(0),
		m_last_space_glyph(-1),
		m_is_resized(false)
	{
		assert(m_def != NULL);
		init(parent, true);
	}

	void	edit_text_character::init(const character* ch, bool reset)
	// Take over the defaults of our definition.
	{
		m_has_focus = false;
		m_image_width_only = false;
		m_cursor = 0;
		m_xcursor = 0.0f;
		m_ycursor = 0.0f;
		m_xpen = 0.0f;
		m_ypen = 0.0f;
		m_last_line_start_record = 0;
		m_last_space_record = 0;
		m_last_space_glyph = -1;

		m_color = m_def->m_color;
		m_font = m_def->m_font;
		m_alignment = m_def->m_alignment;
		m_left_margin = m_def->m_left_margin;
		m_right_margin = m_def->m_right_margin;
		m_indent = m_def->m_indent;
		m_leading = m_def->m_leading;
		if (m_letter_spacing >= 0.0f)
		{
			m_letter_spacing = 0.0f;
		}
		m_background_color.set(255, 255, 255, 255);

		const char*	text = NULL;
		if (m_SharedCachePool.m_enabled)
		{
			text = m_SharedCachePool.GetBtnCache(*ch->m_name);
		}

		if (reset || text == NULL)
		{
			m_text_height = m_def->m_text_height;
		}

		if (text == NULL)
		{
			text = m_def->m_default_text.c_str();
		}

		// first set default text value
		set_text(text, false);

		// then reset VAR / TEXT_FIELD value
		set_text_value(to_string(), false);

		m_dummy_style.resize(0);
		m_dummy_style.push_back(fill_style());

		m_need_advance = get_var_name().size() > 0;
	}

	void	edit_text_character::recycle(character* parent, int id)
	{
		character::recycle(parent, id);
		init(parent, false);
	}

	edit_text_character::~edit_text_character() 
	{ 
		// on_event(event_id::KILLFOCUS) will be executed
		// during remove_display_object()
	} 

	void edit_text_character::reset_format(as_textformat* tf)
	{
		assert(tf);
		as_value val;

		if (tf->get_member("leftMargin", &val))
		{
			m_left_margin = PIXELS_TO_TWIPS(val.to_float());
		}

		if (tf->get_member("indent", &val))
		{
			m_indent = PIXELS_TO_TWIPS(val.to_float());
		}

		if (tf->get_member("rightMargin", &val))
		{
			m_right_margin = PIXELS_TO_TWIPS(val.to_float());
		}

		if (tf->get_member("leading", &val))
		{
			m_leading = PIXELS_TO_TWIPS(val.to_float());
		}

		if (tf->get_member("letterSpacing", &val))
		{
			m_letter_spacing = PIXELS_TO_TWIPS(val.to_float());
		}

		if (tf->get_member("color", &val))
		{
			int rgb = val.to_int();
			Uint8 r = (rgb >> 16) & 0xFF;
			Uint8 g = (rgb >> 8) & 0xFF;
			Uint8 b = rgb & 0xFF;
			m_color.set(r, g, b, 255);
		}

		if (tf->get_member("size", &val))
		{
			m_text_height = PIXELS_TO_TWIPS(val.to_float());
		}

		if (tf->get_member("align", &val))
		{
			if (val.to_tu_string() == "left")
			{
				m_alignment = edit_text_character_def::ALIGN_LEFT;
			}
			else
			if (val.to_tu_string() == "center")
			{
				m_alignment = edit_text_character_def::ALIGN_CENTER;
			}
			else
			if (val.to_tu_string() == "right")
			{
				m_alignment = edit_text_character_def::ALIGN_RIGHT;
			}
			else
			if (val.to_tu_string() == "justify")
			{
				m_alignment = edit_text_character_def::ALIGN_JUSTIFY;
			}
		}

		tu_string fontname = m_font->get_name();
		if (tf->get_member("font", &val))
		{
			fontname = val.to_tu_string();
		}

		bool bold = m_font->is_bold();
		if (tf->get_member("bold", &val))
		{
			bold = val.to_bool();
		}

		bool italic  = m_font->is_italic();
		if (tf->get_member("italic", &val))
		{
			italic = val.to_bool();
		}

		if (tf->get_member("imageWrapping", &val))
		{
			m_image_width_only = val.to_tu_string() == "widthOnly";
		}

		if (italic  != m_font->is_italic() ||
				bold  != m_font->is_bold() ||
				fontname  != m_font->get_name())
		{
			// try to find embedded font
			character_def* res = find_exported_resource(fontname);
			font* embedded_font = NULL;
			if (res)
			{
				embedded_font = cast_to<font>(res);
			}

			if (embedded_font)
			{
				// we have embedded font
				m_font = cast_to<font>(embedded_font);
			}
			else
			{
				m_font = new (swf::MEM_HINT_0) font(get_player());
			}
			m_font->set_bold(bold);
			m_font->set_italic(italic);
			m_font->set_name(fontname);
		}

		format_text(false);
	}

	void	edit_text_character::Resize(const float& scale)
	// Works only once.
	{
		if (m_is_resized == false)
		{
			m_text_height *= scale;
			m_is_resized = true;
		}
	}

	bool	edit_text_character::hit_test(float x, float y)
	{
		return get_topmost_mouse_entity(x, y) != NULL;
	}

	root* edit_text_character::get_root()
	{
		return get_parent()->get_root(); 
	} 

	void edit_text_character::show_cursor() 
	{ 
		coord_component x = (coord_component) m_xcursor; 
		coord_component y = (coord_component) m_ycursor; 
		coord_component h = (coord_component) m_text_height;

		coord_component box[4]; 
		box[0] = x; 
		box[1] = y; 
		box[2] = x; 
		box[3] = y + h; 

		matrix mat = get_world_matrix(); 
		render::set_matrix(mat); 
		render::line_style_color(rgba(255, 0, 0, 255));   // red cursor 
		render::line_style_width(PIXELS_TO_TWIPS(2));
		render::draw_line_strip(box, 2);        // draw line 
	} 

	void edit_text_character::display() 
	{ 
		root*	r = get_player()->get_root();
		if (r->m_buffering_text && r->m_flushing_buffered_text == false)
		{
			// all texts are drawn after the shapes
			r->m_buffered_text.push_back(this);
			return;
		}

		update_matrices();

		if (m_def->m_border == true) 
		{ 
			matrix  mat = m_world_matrix; 

			// @@ hm, should we apply the color xform?  It seems logical; need to test. 
			// cxform       cx = get_world_cxform(); 

			// Show white background + black bounding box. 
			render::set_matrix(mat); 

			point   coords[4]; 
			coords[0] = m_def->m_rect.get_corner(0); 
			coords[1] = m_def->m_rect.get_corner(1); 
			coords[2] = m_def->m_rect.get_corner(3); 
			coords[3] = m_def->m_rect.get_corner(2); 

			coord_component icoords[18] = 
			{ 
				// strip (fill in) 
				(coord_component) coords[0].m_x, (coord_component) coords[0].m_y, 
				(coord_component) coords[1].m_x, (coord_component) coords[1].m_y, 
				(coord_component) coords[2].m_x, (coord_component) coords[2].m_y, 
				(coord_component) coords[3].m_x, (coord_component) coords[3].m_y, 

				// outline 
				(coord_component) coords[0].m_x, (coord_component) coords[0].m_y, 
				(coord_component) coords[1].m_x, (coord_component) coords[1].m_y, 
				(coord_component) coords[3].m_x, (coord_component) coords[3].m_y, 
				(coord_component) coords[2].m_x, (coord_component) coords[2].m_y, 
				(coord_component) coords[0].m_x, (coord_component) coords[0].m_y, 
			}; 

			render::fill_style_color(0,	m_background_color);
			render::draw_mesh_strip(&icoords[0], 4); 

			render::line_style_color(rgba(0,0,0,255)); 
			render::line_style_width(0);
			render::draw_line_strip(&icoords[8], 5); 
		} 

		if (get_player()->m_context->m_glyph_provider->m_scale != 1.0f)
		{
			render::set_grid_fit(false);
		}
		else
		{
			render::set_grid_fit(m_def->m_grid_fit != 0);
		}

		// Draw our actual text. 
		if (get_player()->m_use_cached_text && m_render_cache.m_is_changed == false && m_render_cache.is_valid(this))
		{
			render::draw(&m_render_cache, this);
		}
		else
		{
			render_cache*	cache = get_player()->m_use_cached_text ? &m_render_cache : NULL;
			if (cache)
			{
				cache->clear();
			}

			bool	draw_text = true;
			if (filter_engine::s_instance == NULL)
			{
				// the filters of the nearest parent that has some
				character*	ch = this;
				while (ch)
				{
					if (ch->m_effect->m_filters.size() > 0)
					{
						break;
					}
					ch = ch->get_parent();
				}

				if (ch)
				{
					for (int i = ch->m_effect->m_filters.size() - 1; i >= 0; i--)
					{
						const filter&	f = ch->m_effect->m_filters[i];
						if (f.m_type == filter::GLOW)
						{
							float	blur_x = f.m_blur_x;
							float	blur_y = f.m_blur_y;

							rgba	color;
							color.m_b = f.m_glow.m_color.m_b;
							color.m_g = f.m_glow.m_color.m_g;
							color.m_r = f.m_glow.m_color.m_r;
							color.m_a = f.m_glow.m_color.m_a;
							float	glow_y = f.m_blur_y;
							float	glow_x = f.m_blur_x;
							int	alpha = (int) (color.m_a * (f.m_glow.m_passes / 10.0f));
							Uint8	opacity;
							if (alpha < 255) opacity = alpha; else opacity = 255;
							color.m_a = opacity;
							if (opacity == 0)
							{
								continue;
							}

							point	offset(PIXELS_TO_TWIPS(-(int) blur_x), PIXELS_TO_TWIPS(-(int) blur_y));
							display_glyph_records(this, m_text_glyph_records, m_def->m_root_def, offset, &color,
								(Uint8) (int) fmax(glow_x, glow_y), 0, 0, cache);
						}
						else
						if (f.m_type == filter::DROP_SHADOW)
						{
							int	blur_x = (int) f.m_blur_x;
							int	blur_y = (int) f.m_blur_y;
							float	distance = f.m_drop_shadow.m_distance;
							float	angle = f.m_drop_shadow.m_angle;
							float	x = -blur_x + distance * cos(angle);
							float	y = -blur_y + distance * sin(angle);

							rgba	color;
							color.m_b = f.m_drop_shadow.m_color.m_b;
							color.m_g = f.m_drop_shadow.m_color.m_g;
							color.m_r = f.m_drop_shadow.m_color.m_r;
							color.m_a = f.m_drop_shadow.m_color.m_a;

							point	offset(PIXELS_TO_TWIPS(x), PIXELS_TO_TWIPS(y));
							display_glyph_records(this, m_text_glyph_records, m_def->m_root_def, offset, &color,
								0, blur_x, blur_y, cache);
						}
						else
						if (f.m_type == filter::BLUR)
						{
							Uint8	blur_x = (Uint8) f.m_blur_x;
							Uint8	blur_y = (Uint8) f.m_blur_y;
							if (blur_x || blur_y)
							{
								int	x = blur_x;
								int	y = blur_y;
								point	offset(PIXELS_TO_TWIPS(-x), PIXELS_TO_TWIPS(-y));
								display_glyph_records(this, m_text_glyph_records, m_def->m_root_def, offset, NULL,
									0, blur_x, blur_y, cache);
								draw_text = false;
							}
						}
					}
				}
			}

			if (draw_text && m_text_glyph_records.size() > 0)
			{
				point	offset(0, 0);
				display_glyph_records(this, m_text_glyph_records, m_def->m_root_def, offset, NULL, 0, 0, 0, cache);
			}

			if (cache)
			{
				cache->m_is_changed = false;
			}
		}

		if (m_has_focus) 
		{ 
			show_cursor(); 
		} 

		if (m_custom && m_custom->m_display_callback)
		{
			do_display_callback(); 
		}
	} 

	bool edit_text_character::on_event(const event_id& id) 
	{ 
		if (m_def->m_readonly == true) 
		{ 
			return false; 
		} 

		switch (id.m_id) 
		{ 
			case event_id::SETFOCUS: 
			{ 
				get_root()->set_active_entity(this);
				if (m_has_focus == false) 
				{ 
					// Invoke user defined event handler
					as_value function;
					if (get_member("onSetFocus", &function))
					{
						as_environment env(get_player());
						env.push(as_value());	// oldfocus, TODO
						gameswf::call_method(function, &env, this, 1, env.get_top_index(), "???");
					}

					get_root()->m_keypress_listener.add(this);
					m_has_focus = true; 
					m_cursor = m_text.size(); 
					format_text(false); 
				} 
				break; 
			} 

		case event_id::KILLFOCUS: 
			{ 
				if (m_has_focus == true) 
				{ 
					// Invoke user defined event handler
					as_value function;
					if (get_member("onKillFocus", &function))
					{
						as_environment env(get_player());
						env.push(as_value());	// newfocus, TODO
						gameswf::call_method(function, &env, this, 1, env.get_top_index(), "???");
					}

					m_has_focus = false; 
					get_root()->m_keypress_listener.remove(this); 
					format_text(false); 
				} 
				break; 
			} 

		case event_id::KEY_PRESS: 
			{ 
				tu_string s(m_text); 

				// may be m_text is changed in ActionScript 
				m_cursor = imin(m_cursor, m_text.size()); 

				switch (id.m_key_code) 
				{ 
				case key::BACKSPACE: 
					if (m_cursor > 0) 
					{ 
						s.erase(m_cursor - 1, 1); 
						m_cursor--; 
						set_text_value(s, false); 
					} 
					break; 

				case key::DELETEKEY: 
					if (s.size() > m_cursor) 
					{ 
						s.erase(m_cursor, 1); 
						set_text_value(s, false); 
					} 
					break; 

				case key::HOME: 
				case key::PGUP: 
				case key::UP: 
					m_cursor = 0; 
					format_text(false); 
					break; 

				case key::END: 
				case key::PGDN: 
				case key::DOWN: 
					m_cursor = m_text.size(); 
					format_text(false); 
					break; 

				case key::LEFT: 
					m_cursor = m_cursor > 0 ? m_cursor - 1 : 0; 
					format_text(false); 
					break; 

				case key::RIGHT: 
					m_cursor = m_cursor < m_text.size() ? m_cursor + 1 : m_text.size(); 
					format_text(false); 
					break; 

				default: 
					{ 
						s.insert(m_cursor, id.m_key_code); 
						m_cursor++; 
						set_text_value(s, false); 
						break; 
					} 
				} 
			} 

		default: 
			return false; 
		} 
		return true; 
	} 

	bool edit_text_character::can_handle_mouse_event() 
	{
		return m_def->m_readonly == false;
	}

	character*  edit_text_character::get_topmost_mouse_entity(float x, float y) 
	{ 
		if (m_visible == false) 
		{ 
			return NULL; 
		} 

		const matrix&  m = *m_matrix;

		point   p; 
		m.transform_by_inverse(&p, point(x, y)); 

		if (m_def->m_rect.point_test(p.m_x, p.m_y)) 
		{ 
			return this; 
		} 
		return NULL; 
	} 

	void edit_text_character::advance(float delta_time) 
	{ 
		to_string();
	}

	void	edit_text_character::set_text(const tu_string& new_text, bool html)
	// Local. Set our text to the given string.
	{
		if (m_text == new_text)
		{
			return;
		}

		m_text = new_text;
		if (m_def->m_max_length > 0	&& m_text.length() > m_def->m_max_length)
		{
			m_text.resize(m_def->m_max_length);
		}
		format_text(html);
	}

	void	edit_text_character::set_text_value(const tu_string& new_text, bool html)
	// Set our text to the given string.
	{
		// set our text
		set_text(new_text, html);

		// set VAR
		if (get_var_name().size() > 0)
		{
			as_object* ch = get_parent();	// target, default is parent
			tu_string path;
			tu_string var = get_var_name();
			if (as_environment::parse_path(get_var_name(), &path, &var))
			{
				ch = ch->find_target(path.c_str());
			}

			if (ch)
			{
				ch->set_member(var, new_text.c_str());
			}
		}
	}

	const char*	edit_text_character::to_string()
	{
		// get text from VAR
		if (get_var_name().size() > 0)
		{
			as_object* ch = get_parent();	// target, default is parent
			tu_string path;
			tu_string var = get_var_name();
			if (as_environment::parse_path(get_var_name(), &path, &var))
			{
				ch = ch->find_target(path.c_str());
			}

			if (ch)
			{
				as_value val;
				if (ch->get_member(var, &val) && val.to_object() != this)
				{
					if (val.to_tu_string() != m_text)
					{
						set_text(val.to_tu_string().c_str(), false);
					}
				}
			}
		}

		return m_text.c_str();
	}


	bool	edit_text_character::set_member(const tu_stringi& name, const as_value& val)
	// We have a "text" member.
	{
		// first try text field properties
		as_standard_member	std_member = get_standard_member(name);
		switch (std_member)
		{
			default:
				break;

			case M_TEXT:
			{
				tu_string	text;
				set_text_value(val.to_string(text), false);
				break;
			}

			case M_HTMLTEXT:
			{
				tu_string	text;
				set_text_value(val.to_string(text), true);
				break;
			}

			case M_TEXTCOLOR:
			{
				// The arg is 0xRRGGBB format.
				rgba color(val.to_number());
				m_color.m_r = color.m_r;
				m_color.m_g = color.m_g;
				m_color.m_b = color.m_b;
				m_color.m_a = color.m_a;
				format_text(false);
				break;
			}

			case M_BORDER:
				m_def->m_border = val.to_bool();
				format_text(false);
				break;

			case M_MULTILINE:
				m_def->m_multiline = val.to_bool();
				format_text(false);
				break;

			case M_WORDWRAP:
				m_def->m_word_wrap = val.to_bool();
				format_text(false);
				break;

			case M_TYPE:
				// Specifies the type of text field.
				// There are two values: "dynamic", which specifies a dynamic text field
				// that cannot be edited by the user, and "input", 
				// which specifies an input text field.
				if (val.to_tu_stringi() == "input")
				{
					m_def->m_readonly = false;
				}
				else
				if (val.to_tu_stringi() == "dynamic")
				{
					m_def->m_readonly = true;
				}
				else
				{
					// log_error("not input &  dynamic");
				}
				break;

			case M_BACKGROUNDCOLOR:
				m_background_color = rgba(val.to_number());
				format_text(false);
				break;
		}

		return character::set_member(name, val);
	}


	bool	edit_text_character::get_member(const tu_stringi& name, as_value* val)
	{
		// first try text field properties
		as_standard_member	std_member = get_standard_member(name);
		switch (std_member)
		{
			default:
				break;

			case M_TEXT:
			case M_HTMLTEXT:
				val->set_tu_string(m_text);
				break;

			case M_TEXTCOLOR:
				// Return color in 0xRRGGBB format
				val->set_int((m_color.m_r << 16) + (m_color.m_g << 8) + m_color.m_b);
				break;
		
			case M_TEXTWIDTH:
				// Return the width, in pixels, of the text as laid out.
				// (I.e. the actual text content, not our defined
				// bounding box.)
				//
				// In local coords.  Verified against Macromedia Flash.
				val->set_double(TWIPS_TO_PIXELS(m_text_bounding_box.width()));
				break;

			case M_TEXTHEIGHT:
				val->set_double(TWIPS_TO_PIXELS(m_text_bounding_box.height()));
				break;

			case M_BORDER:
				val->set_bool(m_def->m_border);
				break;

			case M_MULTILINE:
				val->set_bool(m_def->m_multiline);
				break;
		
			case M_WORDWRAP:
				val->set_bool(m_def->m_word_wrap);
				break;

			case M_TYPE:
				val->set_tu_string(m_def->m_readonly ? "dynamic" : "input");
				break;

			case M_BACKGROUNDCOLOR:
				val->set_int(m_background_color.m_r << 16 | m_background_color.m_g << 8 |
					m_background_color.m_b);
				break;

		}

		return get_builtin(BUILTIN_EDIT_TEXT_METHOD, name, val) ? true : character::get_member(name, val);
	}

	void	edit_text_character::preload_glyphs(const filter* f)
	{
		array<Uint16>	codes;
		for (int i = 0; i < m_text_glyph_records.size(); i++)
		{
			const text_glyph_record&	rec = m_text_glyph_records[i];

			codes.resize(0);
			for (int j = 0; j < rec.m_glyphs.size(); j++)
			{
				codes.push_back(rec.m_glyphs[j].m_code);
			}

			if (codes.size() > 0)
			{
				preload_glyph_codes(get_player()->m_context, &codes[0], codes.size(), rec.m_style.m_font.get_ptr(),
					(int) TWIPS_TO_PIXELS(rec.m_style.m_text_height), f);
			}
		}
	}

	void	edit_text_character::preload_glyphs()
	{
		for (int i = 0; i < m_effect->m_filters.size(); i++)
		{
			preload_glyphs(&m_effect->m_filters[i]);
		}
		preload_glyphs(NULL);
	}

	// Convert the characters in m_text into a series of
	// text_glyph_records to be rendered.
	void	edit_text_character::format_text(bool html)
	{
		m_render_cache.m_is_changed = true;
		m_text_glyph_records.resize(0);
		m_xpen = 0;
		m_ypen = 0;
		m_last_line_start_record = 0;
		m_last_space_record = 0;
		m_last_space_glyph = -1;
		reset_bounding_box(0, 0);

		if (m_font == NULL)
		{
			return;
		}

		if (html)
		{
			html_reader	reader;
			reader.parse(this);
		}
		else
		{
			text_attributes	attr;
			attr.m_color = m_color;
			attr.m_font = m_font;
			attr.m_size = (int) m_text_height;
			append_text(m_text, attr, false);
		}
		align_line(m_alignment, m_last_line_start_record, m_xpen);

		if (m_def->m_multiline == false && m_text_glyph_records.size() > 1)
		{
			// a single line that has been wrapped is centered around its first record
			float	max_y = 0.0f;
			for (int i = 0; isLessRef(i, m_text_glyph_records.size()); i++)
			{
				if (m_text_glyph_records[i].m_style.m_has_y_offset)
				{
					max_y = m_text_glyph_records[i].m_style.m_y_offset > max_y ? m_text_glyph_records[i].m_style.m_y_offset : max_y;
				}
			}

			float	shift = max_y * -0.5f + (m_text_glyph_records[0].m_style.m_text_height * -0.5f + m_text_glyph_records[0].m_style.m_y_offset);
			for (int i = 0; i < m_text_glyph_records.size(); i++)
			{
				if (m_text_glyph_records[i].m_style.m_has_y_offset)
				{
					m_text_glyph_records[i].m_style.m_y_offset += shift;
				}
			}
		}

		if (get_root()->m_preload_glyphs)
		{
			preload_glyphs();
		}
	}

	void	edit_text_character::append_image(const tu_string& name, int width, int height)
	{
		bitmap_info*	bi;
		character_def*	res = find_exported_resource(name);
		if (res && res->is(AS_BITMAP_CHARACTER_DEF))
		{
			bi = ((bitmap_character_def*) res)->get_bitmap_info();
		}
		else
		if (s_texture_loader_callback)
		{
			glitch::video::ITexture*	texture = s_texture_loader_callback(name.c_str(), width, height);
			if (texture == NULL)
			{
				return;
			}
			bi = s_render_handler->create_bitmap_info_texture(texture);
		}
		else
		{
			return;
		}

		if (width <= 0)
		{
			width = bi->get_width();
		}
		if (height <= 0)
		{
			height = bi->get_height();
		}

		glyph	g;
		g.m_type = glyph::IMAGE;
		g.m_fontlib_glyph = bi;
		g.m_glyph_advance = PIXELS_TO_TWIPS(width);
		g.m_fontsize = 1024;
		g.m_code = (Uint16) -1;
		g.m_bounds.m_x_min = 0;
		g.m_bounds.m_y_min = 0;
		g.m_bounds.m_x_max = PIXELS_TO_TWIPS(width);
		g.m_bounds.m_y_max = PIXELS_TO_TWIPS(height);

		float	y = PIXELS_TO_TWIPS(height) + m_ypen;

		text_glyph_record	rec;
		if (m_text_glyph_records.size() > 0)
		{
			rec.m_style = m_text_glyph_records.back().m_style;
			if (y > rec.m_style.m_y_offset && m_image_width_only == false)
			{
				// the whole line gets the height of the image
				int	i = m_text_glyph_records.size() - 1;
				while (true)
				{
					if (i < 0)
					{
						break;
					}
					if (m_text_glyph_records[i].m_style.m_y_offset != rec.m_style.m_y_offset)
					{
						break;
					}
					m_text_glyph_records[i].m_style.m_y_offset = y;
					i--;
				}
				rec.m_style.m_y_offset = y;
			}
		}
		else
		{
			rec.m_style.m_y_offset = y;
		}

		rec.m_style.m_x_offset = fmax(0, m_left_margin + m_indent) + m_xpen;
		rec.m_style.m_font = NULL;
		rec.m_style.m_color.set(255, 255, 255, 255);
		rec.m_style.m_underline = false;
		rec.m_style.m_text_height = 1024.0f;
		rec.m_style.m_has_x_offset = true;
		rec.m_style.m_has_y_offset = true;
		rec.m_style.m_has_font = false;

		m_xpen += PIXELS_TO_TWIPS(width);

		rec.m_glyphs.push_back(g);
		m_text_glyph_records.push_back(rec);
	}

	void	edit_text_character::append_text(const tu_string& text, text_attributes& attr, bool html)
	// Lay out text behind what is there already.
	{
		float	text_height = attr.m_size;
		float	scale = text_height / (1024.0f * get_player()->m_context->m_glyph_provider->m_scale);	// the EM square is 1024 x 1024

		// Flash 8
		// All the EMSquare coordinates are multiplied by 20 at export,
		// allowing fractional resolution to 1/20 of a unit.
		if (attr.m_font->is_define_font3())
		{
			scale /= 20.0f;
		}

		float	units_per_em = attr.m_font->get_units_per_em();
		float	line_height = attr.m_size * (attr.m_font->get_height() / units_per_em);
		if (line_height == 0.0f)
		{
			line_height = attr.m_size;
		}

		text_glyph_record	rec;	// one to work on

		float	y_offset = attr.m_size + m_ypen + (attr.m_font->get_leading() - attr.m_font->get_descent()) * scale;
		if (m_text_glyph_records.size() > 0)
		{
			rec.m_style = m_text_glyph_records.back().m_style;
			if (y_offset > rec.m_style.m_y_offset)
			{
				// the whole line gets the height of its biggest text
				for (int i = m_text_glyph_records.size() - 1; i >= 0 && m_text_glyph_records[i].m_style.m_y_offset == rec.m_style.m_y_offset; i--)
				{
					m_text_glyph_records[i].m_style.m_y_offset = y_offset;
				}
				rec.m_style.m_y_offset = y_offset;
			}
		}
		else
		{
			rec.m_style.m_y_offset = y_offset;
		}

		rec.m_style.m_x_offset = fmax(0, m_left_margin + m_indent);
		rec.m_style.m_font = attr.m_font;
		rec.m_style.m_color = attr.m_color;
		rec.m_style.m_underline = attr.m_underline;
		rec.m_style.m_text_height = attr.m_size;
		rec.m_style.m_has_x_offset = true;
		rec.m_style.m_has_y_offset = true;
		rec.m_style.m_has_font = true;

		float	start_x = rec.m_style.m_x_offset + m_xpen;
		rec.m_style.m_x_offset = start_x;
		float	start_y = rec.m_style.m_y_offset;
		float	x = start_x;
		float	y = start_y;

		float	leading = attr.m_font->get_leading() * scale + m_leading;

		Uint32	last_code = (Uint32) -1;
		int character_idx = 0; 
		m_xcursor = x; 
		m_ycursor = y; 

		const char*	p = text.c_str();
		Uint32	code;
		while (true)
		{
			code = decode_next_unicode_character(&p);
			if (code == 0)
			{
				break;
			}
			x += attr.m_font->get_kerning_adjustment(last_code, (int) code) * scale;

			if (code == 13 || code == 10)
			{
				// newline.

				// Frigging Flash seems to use '\r' (13) as its
				// default newline character.  DOS-style \r\n
				// sequences are treated as one newline.
				if (code == 10 && last_code == 13)
				{
					last_code = code;
					continue;
				}
				// Close out this stretch of glyphs.
				m_text_glyph_records.push_back(rec);
				align_line(m_alignment, m_last_line_start_record, x);

				x = fmax(0, m_left_margin + m_indent);	// new paragraphs get the indent.
				y += leading + line_height;

				// Start a new record on the next line.
				rec.m_glyphs.resize(0);
				rec.m_style.m_font = attr.m_font;
				rec.m_style.m_color = attr.m_color;
				rec.m_style.m_underline = attr.m_underline;
				rec.m_style.m_x_offset = x;
				rec.m_style.m_y_offset = y;
				rec.m_style.m_text_height = attr.m_size;
				rec.m_style.m_has_x_offset = true;
				rec.m_style.m_has_y_offset = true;
				rec.m_style.m_has_font = true;

				m_last_space_glyph = -1;
				m_last_space_record = m_text_glyph_records.size();
				m_last_line_start_record = m_text_glyph_records.size();

				last_code = code;
				continue;
			}
			if (code == 8)
			{
				// backspace (ASCII BS).

				// This is a limited hack to enable overstrike effects.
				// It backs the cursor up by one character and then continues
				// the layout.  E.g. you can use this to display an underline
				// cursor inside a simulated text-entry box.
				//
				// ActionScript understands the '\b' escape sequence
				// for inserting a BS character.
				//
				// ONLY WORKS FOR BACKSPACING OVER ONE CHARACTER, WON'T BS
				// OVER NEWLINES, ETC.

				if (rec.m_glyphs.size() > 0)
				{
					// Peek at the previous glyph, and zero out its advance
					// value, so the next char overwrites it.
					float	advance = rec.m_glyphs.back().m_glyph_advance;
					x -= advance;	// maintain formatting
					rec.m_glyphs.back().m_glyph_advance = 0;	// do the BS effect
				}
			}
			else
			{

			// Remember where word breaks occur.
			float	width = 1.0f;
			if (code == '|' || code == ' ')
			{
				if (code == '|')
				{
					width = 0.0f;
				}
				m_last_space_glyph = rec.m_glyphs.size();
				m_last_space_record = m_text_glyph_records.size();
				code = ' ';
			}
			else
			if (code == 0xA0)
			{
				code = ' ';
			}
			else
			if (code == '&' && html && memcmp(p, "nbsp;", 5) == 0)
			{
				p += 5;
				code = ' ';
			}

			// find glyph
			glyph	g;
			if (attr.m_font->get_glyph(&g, (Uint16) code, (int) TWIPS_TO_PIXELS(attr.m_size)) == false)
			{
				// error -- missing glyph!
				// Log an error, but don't log too many times.
				static int	s_log_count = 0;
				if (s_log_count < 10)
				{
					s_log_count++;
					log_error("edit_text_character::display() -- missing glyph for char %d "
						"-- make sure character shapes for font %s are being exported "
						"into your SWF file!\n",
						code,
						attr.m_font->get_name().c_str());
				}
			}

			g.m_glyph_advance = (g.m_glyph_advance + m_letter_spacing) * (scale * width);
			g.m_fontsize = (int) TWIPS_TO_PIXELS(attr.m_size);
			g.m_code = (Uint16) code;

			rec.m_glyphs.push_back(g);

			x += g.m_glyph_advance;
			if (x >= m_def->m_rect.width() - m_right_margin - WIDTH_FUDGE)
			{
				// Whoops, we just exceeded the box width.  Do word-wrap.

				// Insert newline.

				// Close out this stretch of glyphs.
				m_text_glyph_records.push_back(rec);
				float	previous_x = x;

				x = m_left_margin;
				y += leading + line_height;

				// Start a new record on the next line.
				rec.m_glyphs.resize(0);
				rec.m_style.m_font = attr.m_font;
				rec.m_style.m_color = attr.m_color;
				rec.m_style.m_underline = attr.m_underline;
				rec.m_style.m_x_offset = x;
				rec.m_style.m_y_offset = y;
				rec.m_style.m_text_height = attr.m_size;
				rec.m_style.m_has_x_offset = true;
				rec.m_style.m_has_y_offset = true;

				int	last_record = m_text_glyph_records.size() - 1;
				text_glyph_record&	last_line = m_text_glyph_records[last_record];
				if (m_last_space_glyph == -1)
				{
					// Pull the previous glyph down onto the
					// new line.
					if (last_line.m_glyphs.size() > 0)
					{
						rec.m_glyphs.push_back(last_line.m_glyphs.back());
						x += last_line.m_glyphs.back().m_glyph_advance;
						previous_x -= last_line.m_glyphs.back().m_glyph_advance;
						last_line.m_glyphs.resize(last_line.m_glyphs.size() - 1);
					}
				}
				else
				{
					// Move the previous word down onto the next line.

					previous_x -= m_text_glyph_records[m_last_space_record].m_glyphs[m_last_space_glyph].m_glyph_advance;

					int	first = m_last_space_record == last_record ? m_last_space_glyph + 1 : 0;
					for (int i = first; i < last_line.m_glyphs.size(); i++)
					{
						rec.m_glyphs.push_back(last_line.m_glyphs[i]);
						x += last_line.m_glyphs[i].m_glyph_advance;
						previous_x -= last_line.m_glyphs[i].m_glyph_advance;
					}
					last_line.m_glyphs.resize(m_last_space_record == m_text_glyph_records.size() - 1 ? m_last_space_glyph : 0);
				}

				align_line(m_alignment, m_last_line_start_record, previous_x);

				m_last_space_glyph = -1;
				m_last_space_record = m_text_glyph_records.size();
				m_last_line_start_record = m_text_glyph_records.size();
			}

			if (m_cursor > character_idx) 
			{ 
				m_xcursor = x; 
				m_ycursor = y; 
			} 
			character_idx++; 

			// Expand the bounding-box to the lower-right corner of each glyph as
			// we generate it.
			m_text_bounding_box.expand_to_point(x, y + attr.m_font->get_descent() * scale);
			}
			last_code = code;
		}
		m_xcursor += attr.m_font->get_leading() * scale; 
		m_ycursor -= attr.m_size + (attr.m_font->get_leading() - attr.m_font->get_descent()) * scale; 

		// Add this line to our output.
		m_text_glyph_records.push_back(rec);

		x -= start_x;
		m_xpen += x;
		y -= start_y;
		m_ypen += y;
	}

	character*	edit_text_character_def::create_character_instance(character* parent, int id)
	{
		if (m_font == NULL)
		{
			// Resolve the font, if possible.
			if (m_root_def)
			{
				m_font = m_root_def->get_font(m_font_id);
				if (m_font == NULL)
				{
					log_error("error: text style with undefined font; font_id = %d\n", m_font_id);
				}
			}
		}

		return get_player()->create_edit_text_character(this, parent, id);
	}


	void	define_edit_text_loader(stream* in, int tag_type, movie_definition_sub* m)
	// Read a DefineText tag.
	{
		assert(tag_type == 37);

		Uint16	character_id = in->read_u16();

		edit_text_character_def*	ch = new (swf::MEM_HINT_0) edit_text_character_def(m->get_player(), m);
		IF_VERBOSE_PARSE(log_msg("edit_text_char, id = %d\n", character_id));
		ch->read(in, tag_type, m);

		m->add_character(character_id, ch);
	}

}	// end namespace gameswf


// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
// edit
