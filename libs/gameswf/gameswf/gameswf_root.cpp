#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_root.cpp	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Some implementation for SWF player.

// Useful links:
//
// http://sswf.sourceforge.net/SWFalexref.html
// http://www.openswf.org

#include "gameswf/engine_constants.h"
#include "gameswf/gameswf_movie_def.h"
#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf_root.h"
#include "gameswf/gameswf_sprite.h"
#include "base/tu_random.h"

namespace gameswf
{
	static tu_mutex	s_gameswf_engine;
	tu_mutex&	gameswf_engine_mutex()
	{
		return s_gameswf_engine;
	}



	root::root(player* player, movie_def_impl* def)	:
		m_def(def),
		m_movie(NULL),
		m_viewport_x0(0),
		m_viewport_y0(0),
		m_viewport_width(1),
		m_viewport_height(1),
		m_pixel_scale(1.0f),
		m_background_color(0, 0, 0, 255),
		m_mouse_x(0),
		m_mouse_y(0),
		m_mouse_buttons(0),
		m_unk_48(0.0f),
		m_unk_4C(0.0f),
		m_active_controller(NULL),
		m_userdata(NULL),
		m_on_event_load_called(false),
		m_buffering_text(false),
		m_flushing_buffered_text(false),
		m_preload_glyphs(false),
		m_current_active_entity(NULL),

		// the first time we needs do advance() and
		// then display() certainly
		m_time_remainder(1.0f),

		m_frame_time(1.0f),
		m_garbage_timer(0.0f),
		m_player(player)
	{
		assert(m_def != NULL);
		set_display_viewport(0, 0, (int) m_def->get_width_pixels(), (int) m_def->get_height_pixels());
		m_frame_time = 1.0f / m_def->get_frame_rate();
		player->set_root(this);
	}

	root::~root()
	{
		assert(m_movie != NULL);
		m_movie = NULL;

		assert(m_def != NULL);
		m_def = NULL;
	}

	void root::set_active_entity(character* ch)
	{
		smart_ptr<character>	active_entity = m_current_active_entity;
		if (m_current_active_entity != active_entity)
		{
			// First to clean focus
			if (m_current_active_entity != NULL)
			{
				m_current_active_entity->on_event(event_id::KILLFOCUS);
				m_current_active_entity = NULL;
			}

			// Then to set focus
			if (active_entity != NULL)
			{
				if (active_entity->on_event(event_id::SETFOCUS))
				{
					m_current_active_entity = active_entity;
				}
			}
		}

		m_current_active_entity = ch;
	}


	// movie info

	int	root::get_movie_version()
	{
		return m_def->get_version();
	}

	int	root::get_movie_width()
	{
		return (int) m_def->get_width_pixels();
	}
	int	root::get_movie_height()
	{
		return (int) m_def->get_height_pixels();
	}
	float	root::get_movie_fps()
	{
		return m_def->get_frame_rate();
	}



	void	root::set_root_movie(character* root_movie)
	{
		m_movie = root_movie;
		assert(m_movie != NULL);
	}

	void	root::set_display_viewport(int x0, int y0, int w, int h)
	{
		if (m_viewport_x0 != x0 || m_viewport_y0 != y0 || m_viewport_width != w || m_viewport_height != h)
		{
			m_viewport_x0 = x0;
			m_viewport_y0 = y0;
			m_viewport_width = w;
			m_viewport_height = h;
			set_display_bounds(x0, y0, w, h, EXACT_FIT);
		}
	}

	static inline bool	is_portrait()
	{
		return s_render_handler->get_orientation() == ORIENTATION_PORTRAIT
			|| s_render_handler->get_orientation() == ORIENTATION_PORTRAIT_180;
	}

	void	root::set_display_bounds(int x0, int y0, int w, int h, scale_mode mode)
	// Place the movie in the viewport.
	{
		const rect&	frame = m_def->m_frame_size;
		bool	portrait = is_portrait();
		float	scale_x, scale_y;
		if (portrait)
		{
			scale_x = w / TWIPS_TO_PIXELS(frame.width());
			scale_y = h / TWIPS_TO_PIXELS(frame.height());
		}
		else
		{
			scale_x = w / TWIPS_TO_PIXELS(frame.height());
			scale_y = h / TWIPS_TO_PIXELS(frame.width());
		}

		// keep the proportions
		float	aspect = scale_y / scale_x;
		if ((mode == NO_BORDER && aspect < 1.0f) || (mode == SHOW_ALL && aspect >= 1.0f))
		{
			int	dh = int(h / aspect) - h;
			y0 -= dh / 2;
			h += dh;
		}
		else if (mode == NO_BORDER || mode == SHOW_ALL)
		{
			int	dw = int(w * aspect) - w;
			x0 -= dw / 2;
			w += dw;
		}

		if (m_display_x0 != x0 || m_display_y0 != y0 || m_display_width != w || m_display_height != h)
		{
			m_display_x0 = x0;
			m_display_y0 = y0;
			m_display_width = w;
			m_display_height = h;

			// Recompute pixel scale.
			if (portrait)
			{
				scale_x = m_display_width / TWIPS_TO_PIXELS(m_def->m_frame_size.width());
				scale_y = m_display_height / TWIPS_TO_PIXELS(m_def->m_frame_size.height());
			}
			else
			{
				scale_x = m_display_width / TWIPS_TO_PIXELS(m_def->m_frame_size.height());
				scale_y = m_display_height / TWIPS_TO_PIXELS(m_def->m_frame_size.width());
			}
			m_pixel_scale = fmax(scale_x, scale_y);

			// Tell the scripts which part of the movie can be seen.
			if (m_player != NULL)
			{
				point	top_left;
				point	bottom_right(float(m_viewport_x0) + float(m_viewport_width), float(m_viewport_y0) + float(m_viewport_height));
				screen_to_logical(top_left);
				screen_to_logical(bottom_right);

				as_object*	viewport = new (swf::MEM_HINT_0) as_object(m_player.get_ptr());
				viewport->set_member("xMin", top_left.m_x);
				viewport->set_member("yMin", top_left.m_y);
				viewport->set_member("xMax", bottom_right.m_x);
				viewport->set_member("yMax", bottom_right.m_y);
				m_player->get_global()->set_member("Viewport", viewport);
			}
		}
	}

	void	root::screen_to_logical(point& pt)
	// from pixels of the screen to pixels of the movie
	{
		orientation_mode	orientation = s_render_handler->get_orientation();
		if (orientation == ORIENTATION_PORTRAIT || orientation == ORIENTATION_PORTRAIT_180)
		{
			float	scale_x = m_display_width / TWIPS_TO_PIXELS(m_def->m_frame_size.width());
			float	scale_y = m_display_height / TWIPS_TO_PIXELS(m_def->m_frame_size.height());
			pt.m_x = (pt.m_x - m_display_x0) / scale_x;
			pt.m_y = (pt.m_y - m_display_y0) / scale_y;
		}
		else
		{
			float	scale_x = m_display_height / TWIPS_TO_PIXELS(m_def->m_frame_size.width());
			float	scale_y = m_display_width / TWIPS_TO_PIXELS(m_def->m_frame_size.height());
			pt.m_x = (pt.m_x - m_display_y0) / scale_x;
			pt.m_y = (pt.m_y - m_display_x0) / scale_y;
		}
	}

	void	root::logical_to_screen(point& pt)
	{
		orientation_mode	orientation = s_render_handler->get_orientation();
		bool	portrait = orientation == ORIENTATION_PORTRAIT || orientation == ORIENTATION_PORTRAIT_180;

		float	width, height;
		if (portrait)
		{
			width = m_def->m_frame_size.width();
			height = m_def->m_frame_size.height();
		}
		else
		{
			width = m_def->m_frame_size.height();
			height = m_def->m_frame_size.width();
		}

		float	scale_x = float(m_viewport_width) / m_display_width;
		float	scale_y = float(m_viewport_height) / m_display_height;
		float	offset_x = PIXELS_TO_TWIPS(m_display_x0) / (m_display_width / TWIPS_TO_PIXELS(width));
		float	offset_y = PIXELS_TO_TWIPS(m_display_y0) / (m_display_height / TWIPS_TO_PIXELS(height));

		if (portrait)
		{
			pt.m_x = scale_x * pt.m_x - offset_x;
			pt.m_y = scale_y * pt.m_y - offset_y;
		}
		else
		{
			pt.m_x = scale_y * pt.m_x - offset_y;
			pt.m_y = scale_x * pt.m_y - offset_x;
		}
	}


	void	root::notify_mouse_state(int x, int y, int buttons)
	// The host app uses this to tell the movie where the
	// user's mouse pointer is.
	{
		m_mouse_x = x;
		m_mouse_y = y;
		m_mouse_buttons = buttons;
	}

	void	root::get_mouse_state(int* x, int* y, int* buttons)
	// Use this to retrieve the last state of the mouse, as set via
	// notify_mouse_state().  Coordinates are in PIXELS, NOT TWIPS.
	{
		assert(x);
		assert(y);
		assert(buttons);

		*x = m_mouse_x;
		*y = m_mouse_y;
		*buttons = m_mouse_buttons;
	}

	character*	root::get_root_movie() { return m_movie.get_ptr(); }

	void	root::start_drag(character* ch, bool lock_center, bool has_bound, rect& bound)
	{
		assert(ch);

		if( m_drag_state.m_character != NULL )
		{
			stop_drag();
		}

		m_drag_state.m_character = ch;
		m_drag_state.m_lock_center = lock_center;
		m_drag_state.m_bound = has_bound;
		m_drag_state.m_bound_x0 = bound.m_x_min;
		m_drag_state.m_bound_y0 = bound.m_y_min;
		m_drag_state.m_bound_x1 = bound.m_x_max;
		m_drag_state.m_bound_y1 = bound.m_y_max;
		m_drag_state.m_has_offset = false;

		ch->notify_need_advance();
	}

	void	root::stop_drag()
	{
		m_drag_state.m_character = NULL;
	}

	movie_definition*	root::get_movie_definition() { return m_movie->get_movie_definition(); }

	void	root::set_frame_rate(float rate)
	{
		if (rate >= 1 && rate <= 120)
		{
			m_frame_time = 1.0f / rate;
			m_def->set_frame_rate(rate); 
		}
	}

	float	root::get_pixel_scale() const
	// Return the size of a logical movie pixel as
	// displayed on-screen, with the current device
	// coordinates.
	{
		return m_pixel_scale;
	}


	void	root::set_background_color(const rgba& color)
	{
		m_background_color = color;
	}


	float	root::get_background_alpha() const
	{
		return m_background_color.m_a / 255.0f;
	}

	void	root::advance(float delta_time, bool fixed_step)
	{
		// advance Action script objects
		m_advance_listener.advance(delta_time);

		m_time_remainder += delta_time;
		m_garbage_timer -= delta_time;
		if (m_time_remainder >= m_frame_time)
		{
			// this should be called infinitely to not repeat
			// the game situation after restart
			tu_random::next_random();

			if (m_on_event_load_called == false)
			{
				set_flash_vars(m_player->m_flash_vars);
			}

			while (m_time_remainder >= m_frame_time)
			{
				if (m_on_event_load_called == false)
				{
					cast_to<sprite_instance>(m_movie.get_ptr())->do_init_actions();
					m_movie->construct();
				}

				m_movie->advance(fixed_step ? m_frame_time : delta_time);

				if (m_on_event_load_called == false)
				{
					// Must do loading events.  For child sprites this is
					// done by the dlist, but root movies don't get added
					// to a dlist, so we do it here.
					m_on_event_load_called = true;
					m_movie->on_event(event_id::LOAD);
				}

				m_time_remainder -= m_frame_time;
				if (fixed_step == false)
				{
					break;
				}
			}

			if (m_garbage_timer <= 0.0f)
			{
				m_player->set_as_garbage();
				m_advance_listener.alive();
				m_movie->this_alive();
				m_player->clear_garbage();
				m_player->m_unk_95 = false;
				m_garbage_timer = GARBAGE_COLLECT_INTERVAL;
			}

			m_time_remainder = fmod(m_time_remainder, m_frame_time);
		}
	}



	bool	root::has_looped() const { return m_movie->has_looped(); }

	void	root::display()
	{
		if (m_movie->get_visible() == false)
		{
			// Don't display.
			return;
		}

		if (m_on_event_load_called == false)
		{
			// nothing to show yet
			advance(1.0f);
		}

		begin_display();
		if (m_movie != NULL)
		{
			m_movie->display();
		}
		flush_buffered_text();
		end_display();
	}

	void	root::begin_display()
	{
		point	top_left(m_def->m_frame_size.m_x_min, m_def->m_frame_size.m_y_min);
		point	bottom_right(m_def->m_frame_size.m_x_max, m_def->m_frame_size.m_y_max);
		logical_to_screen(top_left);
		logical_to_screen(bottom_right);

		render::set_blend_mode(blend_mode::NORMAL);
		render::set_context(m_player->m_context);
		render::begin_display(
			m_background_color,
			m_viewport_x0, m_viewport_y0,
			m_viewport_width, m_viewport_height,
			top_left.m_x, bottom_right.m_x,
			top_left.m_y, bottom_right.m_y);
	}

	void	root::end_display()
	{
		render::end_display();
		render::set_context(NULL);
	}

	void	root::flush_buffered_text()
	{
		if (m_buffered_text.size() > 0)
		{
			m_flushing_buffered_text = true;
			for (int i = 0; i < m_buffered_text.size(); i++)
			{
				m_buffered_text[i]->display();
			}
			m_flushing_buffered_text = false;
			m_buffered_text.resize(0);
		}
	}

	bool	root::goto_labeled_frame(const tu_stringi& label)
	{
		int	target_frame = -1;
		if (m_def->get_labeled_frame(label, &target_frame))
		{
			m_movie->goto_frame(target_frame);
			return true;
		}
		else
		{
			IF_VERBOSE_ACTION(
				log_error("error: movie_impl::goto_labeled_frame('%s') unknown label\n", label.c_str()));
			return false;
		}
	}

	void	root::set_play_state(character::play_state s) { m_movie->set_play_state(s); }
	character::play_state	root::get_play_state() const { return m_movie->get_play_state(); }

	void	root::set_variable(const char* path_to_var, const char* new_value)
	{
		m_movie->set_variable(path_to_var, new_value);
	}

	void	root::set_variable(const char* path_to_var, const wchar_t* new_value)
	{
		m_movie->set_variable(path_to_var, new_value);
	}

	const char*	root::get_variable(const char* path_to_var) const
	{
		return m_movie->get_variable(path_to_var);
	}

	// For ActionScript interfacing convenience.
	const char*	root::call_method(const char* method_name, const char* method_arg_fmt, ...)
	{
		assert(m_movie != NULL);

		va_list	args;
		va_start(args, method_arg_fmt);
		const char*	result = m_movie->call_method_args(method_name, method_arg_fmt, args);
		va_end(args);

		return result;
	}

	const char*	root::call_method_args(const char* method_name, const char* method_arg_fmt, va_list args)
	{
		assert(m_movie != NULL);
		return m_movie->call_method_args(method_name, method_arg_fmt, args);
	}
	
	tu_string root::call_method(const char* method_name, as_value * arguments, int argument_count )
	{
		assert(m_movie != NULL);
		return m_movie->call_method(method_name, arguments, argument_count);
	}

	void	root::set_visible(bool visible) { m_movie->set_visible(visible); }
	bool	root::get_visible() const { return m_movie->get_visible(); }

	void* root::get_userdata() { return m_userdata; }
	void root::set_userdata(void * ud ) { m_userdata = ud;  }

	void	root::attach_display_callback(const char* path_to_object, void (*callback)(void* user_ptr), void* user_ptr)
	{
		m_movie->attach_display_callback(path_to_object, callback, user_ptr);
	}

	// parse Flash vars and create _root variables
	// Flash vars come in the format:
	// myvar1=value1,myvar2=value2,myvar3=value3,...
	void root::set_flash_vars(const tu_string& vars)
	{
		for (const char* word = vars.c_str(); *word; )
		{
			const char* delimiter = strchr(word, '=');
			if (delimiter == NULL)
			{
				// no value
				return;
			}
			tu_string varname(word, int(delimiter - word));

			word = delimiter + 1;
			delimiter = strchr(word, ',');
			if (delimiter == NULL)
			{
				delimiter = vars.c_str() + vars.size();
			}
			tu_string value(word, int(delimiter - word));
		
			get_root_movie()->set_member(varname, value.c_str());
			word = delimiter + 1;
		}

	}

}
