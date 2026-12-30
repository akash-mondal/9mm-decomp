// gameswf_root.h	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Some implementation code for the gameswf SWF player library.


#ifndef GAMESWF_ROOT_H
#define GAMESWF_ROOT_H


#include "gameswf/gameswf.h"
#include "gameswf/gameswf_action.h"
#include "gameswf/gameswf_types.h"
#include "gameswf/gameswf_log.h"
#include "gameswf/gameswf_character.h"
#include "gameswf/gameswf_mutex.h"
#include "gameswf/gameswf_listener.h"
#include "gameswf/gameswf_player.h"
#include <assert.h>
#include "base/container.h"
#include "base/utility.h"
#include "base/smart_ptr.h"
#include <stdarg.h>

namespace gameswf
{
	struct movie_def_impl;

	tu_mutex&	gameswf_engine_mutex();

	//
	// Helper to generate mouse events, given mouse state & history.
	//

	struct mouse_button_state
	{
		smart_ptr<character>	m_active_entity;	// entity that currently owns the mouse pointer
		smart_ptr<character>	m_topmost_entity;	// what's underneath the mouse right now

		bool	m_mouse_button_state_last;		// previous state of mouse button
		bool	m_mouse_button_state_current;		// current state of mouse button

		bool	m_mouse_inside_entity_last;	// whether mouse was inside the active_entity last frame

		mouse_button_state()
			:
			m_mouse_button_state_last(0),
			m_mouse_button_state_current(0),
			m_mouse_inside_entity_last(false)
		{
		}
	};

	// seconds between two garbage collections
	const float	GARBAGE_COLLECT_INTERVAL = 2.0f;

	//
	// root
	//
	// Global, shared root state for a movie and all its characters.
	//
	struct root : public ref_counted
	{
		smart_ptr<movie_def_impl>	m_def;
		smart_ptr<character>	m_movie;
		int			m_viewport_x0, m_viewport_y0, m_viewport_width, m_viewport_height;

		// part of the viewport that the movie covers
		int			m_display_x0, m_display_y0, m_display_width, m_display_height;
		float		m_pixel_scale;

		rgba		m_background_color;
		int			m_mouse_x, m_mouse_y, m_mouse_buttons;
		float		m_unk_48;
		float		m_unk_4C;
		int			m_active_controller;
		void*		m_userdata;
		character::drag_state	m_drag_state;	// @@ fold this into m_mouse_button_state?
		mouse_button_state m_mouse_button_state;
		bool		m_on_event_load_called;
		bool		m_buffering_text;
		bool		m_flushing_buffered_text;
		bool		m_preload_glyphs;

		smart_ptr<character> m_current_active_entity;
		float	m_time_remainder;
		float m_frame_time;
		float	m_garbage_timer;	// seconds to the next garbage collection
		array<smart_ptr<character> >	m_buffered_text;	// drawn on top of the movie

		// listeners
		listener m_keypress_listener;
		listener m_advance_listener;

		weak_ptr<player> m_player;

		root(player* player, movie_def_impl* def);
		~root();

		void set_active_entity(character* ch);
		void	set_root_movie(character* root_movie);

		exported_module void	set_display_viewport(int x0, int y0, int w, int h);
		void	set_display_bounds(int x0, int y0, int w, int h, scale_mode mode);
		void	screen_to_logical(point& pt);
		void	logical_to_screen(point& pt);
		exported_module void	notify_mouse_state(int x, int y, int buttons);
		virtual void	get_mouse_state(int* x, int* y, int* buttons);
		exported_module character*	get_root_movie();

		void	start_drag(character* ch, bool lock_center, bool has_bound, rect& bound);
		void	stop_drag();
		movie_definition*	get_movie_definition();

		void	set_frame_rate(float rate);

		virtual float	get_pixel_scale() const;

		exported_module void	set_background_color(const rgba& color);
		float	get_background_alpha() const;
		exported_module void	advance(float delta_time, bool fixed_step = false);

		virtual bool	has_looped() const;

		exported_module void	display();
		void	begin_display();
		void	end_display();
		void	flush_buffered_text();

		virtual bool	goto_labeled_frame(const tu_stringi& label);
		virtual void	set_play_state(character::play_state s);
		virtual character::play_state	get_play_state() const;
		virtual void	set_variable(const char* path_to_var, const char* new_value);
		virtual void	set_variable(const char* path_to_var, const wchar_t* new_value);
		virtual const char*	get_variable(const char* path_to_var) const;
		virtual const char*	call_method(const char* method_name, const char* method_arg_fmt, ...);
		virtual const char*	call_method_args(const char* method_name, const char* method_arg_fmt, 
			va_list args);
		virtual tu_string	call_method(const char* method_name, as_value * arguments, int argument_count );

		virtual void	set_visible(bool visible);
		virtual bool	get_visible() const;

		virtual void* get_userdata();
		virtual void set_userdata(void * ud );

		virtual void	attach_display_callback(const char* path_to_object,
			void (*callback)(void* user_ptr), void* user_ptr);

		virtual int	get_movie_version();
		virtual int	get_movie_width();
		virtual int	get_movie_height();
		virtual float	get_movie_fps();

		void set_flash_vars(const tu_string& vars);
	};
}

#endif
