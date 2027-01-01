// gameswf.cpp	-- Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// gameswf player implementation
// Here are collected all static variables,
// init_action() and clear_libray()


#ifndef player_H
#define player_H

#include "base/utility.h"
#include "base/tu_loadlib.h"
#include "gameswf/gameswf_value.h"
#include "base/smart_ptr.h"
#include "base/weak_ptr.h"

namespace gameswf
{
	as_value	get_property(as_object* obj, int prop_number);
	void	set_property(as_object* obj, int prop_number, const as_value& val);

	fscommand_callback	get_fscommand_callback();
	void	register_fscommand_callback(fscommand_callback handler);

	string_hash<tu_loadlib*>* get_shared_libs();
	void clear_shared_libs();

	struct glyph_provider;
	struct bitmap_glyph_provider;
	struct player;

	// What several players share.
	struct sprite_instance;
	struct edit_text_character;
	struct edit_text_character_def;
	struct movie_definition_sub;

	struct player_context : public ref_counted
	{
		glyph_provider*	m_glyph_provider;
		bitmap_glyph_provider*	m_bitmap_glyph_provider;
		array<player*>	m_players;
		int	m_movie_count;
		int	get_next_movie_id() { return m_movie_count++; }
		void*	m_user_data;

		player_context();
		virtual ~player_context();
	};

	// Strings for objects without player.
	const tu_string*	get_static_string(const tu_string& str);

	struct player : public ref_counted
	{
		array<smart_ptr<as_object> >	m_heap;
		array<smart_ptr<character> >	m_character_stack;	// characters being advanced or constructed
		permanent_string_cache	m_string_cache;
		int	m_watermark;
		smart_ptr<as_object>	m_global;
		smart_ptr<as_object>	m_stage;
		Uint64 m_start_time;
		weak_ptr<root> m_current_root;
		tu_string m_workdir;
		stringi_hash< smart_ptr<character_def> > m_chardef_library;
		tu_string m_flash_vars;
		as_value	m_unk_78;
		as_value	m_movieclip_ctor;
		void*	m_user_data;
		bool	m_use_cached_text;
		bool	m_unk_95;
		array<blend_mode::id>	m_blend_modes;	// of the sprites being displayed
		player_context*	m_context;

		// instances that can be used again
		array<smart_ptr<character> >	m_unused_sprites;
		array<smart_ptr<character> >	m_unused_generic_characters;
		array<smart_ptr<character> >	m_unused_edit_texts;

		exported_module  player(player_context* context);
		exported_module  ~player();

		// external interface
		exported_module root* get_root();
		exported_module void set_root(root* m);
		exported_module void notify_key_event(key::code k, bool down);
		exported_module void verbose_action(bool val);
		exported_module void verbose_parse(bool val);
		exported_module void set_flash_vars(const tu_string& param);
		exported_module const char* get_workdir() const;
		exported_module void set_workdir(const char* dir);
	
		// @@ Hm, need to think about these creation API's.  Perhaps
		// divide it into "low level" and "high level" calls.  Also,
		// perhaps we need a "context" object that contains all
		// global-ish flags, libraries, callback pointers, font
		// library, etc.
		//
		// Create a gameswf::movie_definition from the given file name.
		// Normally, will also try to load any cached data file
		// (".gsc") that corresponds to the given movie file.  This
		// will still work even if there is no cache file.  You can
		// disable the attempts to load cache files by calling
		// gameswf::use_cache_files(false).
		//
		// Uses the registered file-opener callback to read the files
		// themselves.
		//
		// This calls add_ref() on the newly created definition; call
		// drop_ref() when you're done with it.
		// Or use smart_ptr<T> from base/smart_ptr.h if you want.
		exported_module movie_definition*	create_movie(const char* filename);
		exported_module	smart_ptr<root>  load_file(const char* filename);


		// Create/hook built-ins.
		exported_module void action_init();
	
		// Clean up any stray heap stuff we've allocated.

		// library stuff, for sharing resources among different movies.
		stringi_hash< smart_ptr<character_def> >* get_chardef_library();
		void clear_library();

		as_object* get_global() const;
		void notify_key_object(key::code k, bool down);
		Uint64 get_start_time()	{ return m_start_time; }


		// the garbage manager
		inline void set_alive(as_object* obj);
		inline bool is_garbage(as_object* obj);
		void clear_heap();
		void set_as_garbage();
		void clear_garbage();

		void clear_unused_instances();
		as_object* get_stage() const;

		// They use unused instances again if there are some.
		sprite_instance*	create_sprite_instance(movie_definition_sub* def, root* r, character* parent, int id);
		character*	create_generic_character(character_def* def, character* parent, int id);
		edit_text_character*	create_edit_text_character(edit_text_character_def* def, character* parent, int id);
		void	notify_unused_instance(character* ch);
		

	};
}

#include "gameswf/gameswf_object.h"
#include "gameswf/gameswf_environment.h"

namespace gameswf
{
	inline root* fn_call::get_root() const
	{
		return env->get_player()->get_root();
	}
}

#endif

