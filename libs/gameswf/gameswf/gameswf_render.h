// gameswf_render.h	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Interface to renderer back-end.


#ifndef GAMESWF_RENDER_H
#define GAMESWF_RENDER_H


#include "gameswf/gameswf_types.h"
#include "gameswf/gameswf.h"
#include "base/image.h"


namespace gameswf
{
	// Geometry of what has been drawn, so it can be drawn again without laying it out.
	struct vector2df
	{
		float	m_x, m_y;

		vector2df() {}
		vector2df(float x, float y) : m_x(x), m_y(y) {}
	};

	struct vector3df
	{
		float	m_x, m_y, m_z;

		vector3df() {}
		vector3df(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
	};

	struct vertex
	{
		vector3df	m_position;
		vector2df	m_uv;
		Uint32	m_color;
	};

	struct render_cache
	{
		struct entry
		{
			bitmap_info*	m_bitmap;
			rgba	m_color;
			rgba	m_transformed_color;
			int	m_vertex_start;
			int	m_vertex_count;
			int	m_index_start;
			int	m_index_count;
		};

		array<entry>	m_entries;
		array<vector3df>	m_positions;
		array<vector2df>	m_uvs;
		array<vertex>	m_vertices;
		array<vector3df>	m_transformed_positions;
		array<Uint16>	m_indices;
		bool	m_is_changed;
		bool	m_is_matrix_changed;
		bool	m_is_cxform_changed;

		render_cache() :
			m_is_changed(true),
			m_is_matrix_changed(true),
			m_is_cxform_changed(true)
		{
		}

		void	clear()
		{
			m_entries.resize(0);
			m_positions.resize(0);
			m_uvs.resize(0);
			m_vertices.resize(0);
			m_transformed_positions.resize(0);
			m_indices.resize(0);
			m_is_cxform_changed = true;
			m_is_matrix_changed = true;
			m_is_changed = true;
		}

		void	record(bitmap_info* bi, const vector3df* positions, const vector2df* uvs, rgba color,
			int vertex_count, Uint16* indices, int index_count);
	};

	// Is valid as long as the textures of the glyphs are not cleared.
	struct glyph_render_cache : public render_cache
	{
		sint64	m_texture_cache_time;
		sint64	m_bitmap_texture_cache_time;

		glyph_render_cache() :
			m_texture_cache_time(-1),
			m_bitmap_texture_cache_time(-1)
		{
		}

		bool	is_valid(character* ch);
	};

	extern render_handler*	s_render_handler;

	render_handler*	get_render_handler();

	namespace render
	{
		bitmap_info*	create_bitmap_info_empty();
		bitmap_info*	create_bitmap_info_alpha(int w, int h, unsigned char* data);
		bitmap_info*	create_bitmap_info_rgb(image_rgb* im);
		bitmap_info*	create_bitmap_info_rgba(image_rgba* im);
		bitmap_info*	create_bitmap_info_native(int w, int h, const membuf* data);

		inline video_handler*	create_video_handler()
		{
			return s_render_handler ? s_render_handler->create_video_handler() : NULL;
		}

		// Bracket the displaying of a frame from a movie.
		// Fill the background color, and set up default
		// transforms, etc.
		inline void	begin_display(
			rgba background_color,
			int viewport_x0, int viewport_y0,
			int viewport_width, int viewport_height,
			float x0, float x1, float y0, float y1)
		{
			if (s_render_handler)
			{
				s_render_handler->begin_display(
					background_color, viewport_x0, viewport_y0,
					viewport_width, viewport_height,
					x0, x1, y0, y1);
			}
// 			else
// 			{
// 				log_error("begin_display called, but no render_handler was registered by the app!\n");
// 			}
		}


		inline void	end_display()
		{
			if (s_render_handler) s_render_handler->end_display();
		}


		// Geometric and color transforms for mesh and line_strip rendering.
		inline void	set_matrix(const matrix& m)
		{
			if (s_render_handler) s_render_handler->set_matrix(m);
		}
		inline void	set_cxform(const cxform& cx)
		{
			if (s_render_handler) s_render_handler->set_cxform(cx);
		}

		// Draw triangles using the current fill-style 0.
		// Clears the style list after rendering.
		//
		// coords is a list of (x,y) coordinate pairs, in
		// triangle-strip order.  The type of the array should
		// be float[vertex_count*2]
		inline void	draw_mesh_strip(const coord_component coords[], int vertex_count)
		{
			if (s_render_handler) s_render_handler->draw_mesh_strip(coords, vertex_count);
		}

		inline void	draw_triangle_list(const coord_component coords[], int vertex_count, const Uint16* indices, int index_count)
		{
			if (s_render_handler) s_render_handler->draw_triangle_list(coords, vertex_count, indices, index_count);
		}
		

		// Draw a line-strip using the current line style.
		// Clear the style list after rendering.
		//
		// Coords is a list of (x,y) coordinate pairs, in
		// sequence.
		inline void	draw_line_strip(const coord_component coords[], int vertex_count)
		{
			if (s_render_handler) s_render_handler->draw_line_strip(coords, vertex_count);
		}

		inline void	fill_style_disable(int fill_side)
		{
			if (s_render_handler) s_render_handler->fill_style_disable(fill_side);
		}

		inline void	fill_style_color(int fill_side, const rgba& color)
		{
			if (s_render_handler) s_render_handler->fill_style_color(fill_side, color);
		}

		inline void	fill_style_bitmap(int fill_side, bitmap_info* bi, const matrix& m, render_handler::bitmap_wrap_mode wm)
		{
			if (s_render_handler) s_render_handler->fill_style_bitmap(fill_side, bi, m, wm);
		}

		inline void	line_style_disable()
		{
			if (s_render_handler) s_render_handler->line_style_disable();
		}

		inline void	line_style_color(rgba color)
		{
			if (s_render_handler) s_render_handler->line_style_color(color);
		}

		inline void	line_style_width(float width)
		{
			if (s_render_handler) s_render_handler->line_style_width(width);
		}

		inline void	begin_submit_mask()
		{
			if (s_render_handler) s_render_handler->begin_submit_mask();
		}

		inline void	end_submit_mask()
		{
			if (s_render_handler) s_render_handler->end_submit_mask();
		}

		inline void	disable_mask()
		{
			if (s_render_handler) s_render_handler->disable_mask();
		}
		
		inline bool is_visible(const rect& bound)
		{
			return s_render_handler ? s_render_handler->is_visible(bound) : true;
		}

		// Special function to draw a rectangular bitmap;
		// intended for textured glyph rendering.  Ignores
		// current transforms.
		inline void	draw_bitmap(const matrix& m, bitmap_info* bi, const rect& coords, const rect& uv_coords, rgba color)
		{
			if (s_render_handler)
			{
				s_render_handler->draw_bitmap(
					m, bi, coords, uv_coords, color);
			}
		}

		inline void set_cursor(render_handler::cursor_type cursor) {
			if (s_render_handler) {
				s_render_handler->set_cursor(cursor);
			}
		}

		inline void	set_blend_mode(blend_mode::id mode)
		{
			if (s_render_handler) s_render_handler->set_blend_mode(mode);
		}

		inline void	set_grid_fit(bool enable)
		{
			if (s_render_handler) s_render_handler->m_grid_fit = enable;
		}

		inline void	draw(render_cache* cache, character* ch)
		{
			if (s_render_handler) s_render_handler->draw(cache, ch);
		}

		inline void	set_context(player_context* context)
		{
			if (s_render_handler) s_render_handler->set_context(context);
		}

	};	// end namespace render
};	// end namespace gameswf


#endif // GAMESWF_RENDER_H

// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
