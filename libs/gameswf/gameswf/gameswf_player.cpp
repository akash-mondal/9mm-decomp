#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf.cpp	-- Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// here are collected all statics of gameswf library and also
// init_library and clear_library implementation

#include "base/tu_timer.h"
#include "base/tu_file.h"
#include "base/tu_random.h"
#include "gameswf/gameswf_player.h"
#include "gameswf/gameswf_bitmap_glyph.h"
#include "gameswf/gameswf_freetype.h"
#include "gameswf/gameswf_root.h"
#include "gameswf/gameswf_impl.h"
#include "gameswf/gameswf_sprite.h"
#include "gameswf/gameswf_movie_def.h"
#include "gameswf/gameswf_function.h"
#include "gameswf/gameswf_object.h"
#include "gameswf/gameswf_action.h"

// action script classes
#include "gameswf/gameswf_as_sprite.h"
#include "gameswf/gameswf_text.h"
#include "gameswf/gameswf_as_classes/as_array.h"
#include "gameswf/gameswf_as_classes/as_sound.h"
#include "gameswf/gameswf_as_classes/as_key.h"
#include "gameswf/gameswf_as_classes/as_math.h"
#include "gameswf/gameswf_as_classes/as_mcloader.h"
#include "gameswf/gameswf_as_classes/as_netstream.h"
#include "gameswf/gameswf_as_classes/as_netconnection.h"
#include "gameswf/gameswf_as_classes/as_textformat.h"
#include "gameswf/gameswf_as_classes/as_string.h"
#include "gameswf/gameswf_as_classes/as_color.h"
#include "gameswf/gameswf_as_classes/as_date.h"
#include "gameswf/gameswf_as_classes/as_flash.h"
#include "gameswf/gameswf_as_classes/as_broadcaster.h"
#include "gameswf/gameswf_as_classes/as_selection.h"
#include "gameswf/gameswf_as_classes/as_number.h"
#include "gameswf/gameswf_as_classes/as_boolean.h"
#include "gameswf/gameswf_as_classes/as_global.h"

namespace gameswf
{

	void close_glyph_provider();
	void clears_tag_loaders();
	void clear_disasm();

	//
	//	gameswf's statics
	//

	bool	s_use_cached_movie_def = true;

	//
	// file_opener callback stuff
	//

	static file_opener_callback	s_opener_function = NULL;

	void	register_file_opener_callback(file_opener_callback opener)
	// Host calls this to register a function for opening files,
	// for loading movies.
	{
		s_opener_function = opener;
	}

	static bool	s_use_cache_files = false;

	void	set_use_cache_files(bool use_cache)
	// Enable/disable attempts to read cache files when loading
	// movies.
	{
		s_use_cache_files = use_cache;
	}


	static permanent_string_cache	s_static_strings;

	const tu_string*	get_static_string(const tu_string& str)
	{
		return s_static_strings.get(str);
	}

	// standard method map, this stuff should be high optimized

	static stringi_hash<as_value>*	s_standard_method_map[BUILTIN_COUNT];
	void clear_standard_method_map()
	{
		for (int i = 0; i < BUILTIN_COUNT; i++)
		{
			if (s_standard_method_map[i])
			{
				delete s_standard_method_map[i];
			}
		}
	}

	bool get_builtin(builtin_object id, const tu_stringi& name, as_value* val)
	{
		if (s_standard_method_map[id])
		{
			return s_standard_method_map[id]->get(name, val);
		}
		return false;
	}

	stringi_hash<as_value>* new_standard_method_map(builtin_object id)
	{
		if (s_standard_method_map[id] == NULL)
		{
			s_standard_method_map[id] = new (swf::MEM_HINT_0) stringi_hash<as_value>;
		}
		return s_standard_method_map[id];
	}

	void standard_method_map_init()
	{
		// setup builtin methods
		stringi_hash<as_value>* map;

		// as_object builtins
		map = new_standard_method_map(BUILTIN_OBJECT_METHOD);
		map->add("addProperty", as_object_addproperty);
		map->add("registerClass", as_object_registerclass);
		map->add("hasOwnProperty", as_object_hasownproperty);
		map->add("watch", as_object_watch);
		map->add("unwatch", as_object_unwatch);

		// flash9
		map->add("addEventListener", as_object_add_event_listener);

		// for debugging
#ifdef _DEBUG
		map->add("dump", as_object_dump);
#endif

		// as_number builtins
		map = new_standard_method_map(BUILTIN_NUMBER_METHOD);
		map->add("toString", as_number_to_string);
		map->add("valueOf", as_number_valueof);

		// as_boolean builtins
		map = new_standard_method_map(BUILTIN_BOOLEAN_METHOD);
		map->add("toString", as_boolean_to_string);
		map->add("valueOf", as_boolean_valueof);

		// as_string builtins
		map = new_standard_method_map(BUILTIN_STRING_METHOD);
		map->add("toString", string_to_string);
		map->add("fromCharCode", string_from_char_code);
		map->add("charCodeAt", string_char_code_at);
		map->add("concat", string_concat);
		map->add("indexOf", string_index_of);
		map->add("lastIndexOf", string_last_index_of);
		map->add("slice", string_slice);
		map->add("split", string_split);
		map->add("substring", string_substring);
		map->add("substr", string_substr);
		map->add("toLowerCase", string_to_lowercase);
		map->add("toUpperCase", string_to_uppercase);
		map->add("charAt", string_char_at);
		map->add("length", as_value(string_length, as_value()));

		// as_s_function builtins
		map = new_standard_method_map(BUILTIN_FUNCTION_METHOD);
		map->add("call", as_s_function_call);

		// sprite_instance builtins
		map = new_standard_method_map(BUILTIN_SPRITE_METHOD);
		map->add("play", sprite_play);
		map->add("stop", sprite_stop);
		map->add("gotoAndStop", sprite_goto_and_stop);
		map->add("gotoAndPlay", sprite_goto_and_play);
		map->add("nextFrame", sprite_next_frame);
		map->add("prevFrame", sprite_prev_frame);
		map->add("getBytesLoaded", sprite_get_bytes_loaded);
		map->add("getBytesTotal", sprite_get_bytes_total);
		map->add("swapDepths", sprite_swap_depths);
		map->add("duplicateMovieClip", sprite_duplicate_movieclip);
		map->add("getDepth", sprite_get_depth);
		map->add("createEmptyMovieClip", sprite_create_empty_movieclip);
		map->add("removeMovieClip", sprite_remove_movieclip);
		map->add("hitTest", sprite_hit_test);
		map->add("getBounds", sprite_get_bounds);
		map->add("localToGlobal", sprite_local_global);
		map->add("globalToLocal", sprite_global_local);
		map->add("startDrag", sprite_start_drag);
		map->add("stopDrag", sprite_stop_drag);
		map->add("loadMovie", sprite_loadmovie);
		map->add("unloadMovie", sprite_unloadmovie);
		map->add("getNextHighestDepth", sprite_getnexthighestdepth);
		map->add("getInstanceAtDepth", sprite_instance_at_depth);
		map->add("createTextField", sprite_create_text_field);
		map->add("attachMovie", sprite_attach_movie);

		// drawing API
		map->add("beginFill", sprite_begin_fill);
		map->add("endFill", sprite_end_fill);
		map->add("lineTo", sprite_line_to);
		map->add("moveTo", sprite_move_to);
		map->add("curveTo", sprite_curve_to);
		map->add("clear", sprite_clear);
		map->add("lineStyle", sprite_line_style);

		// gameSWF extension
		// reset root FPS
		map->add("setFPS", sprite_set_fps);

		// Flash9
		map->add("addFrameScript", sprite_add_script);

		// edit_text_character builtins
		map = new_standard_method_map(BUILTIN_EDIT_TEXT_METHOD);
		map->add("setTextFormat", set_textformat);
		map->add("getTextFormat", get_textformat);

		// as_array builtins
		map = new_standard_method_map(BUILTIN_ARRAY_METHOD);
		map->add("toString", as_array_tostring);
		map->add("push", as_array_push);
		map->add("pop", as_array_pop);
		map->add("concat", as_array_concat);
		map->add("join", as_array_join);
		map->add("reverse", as_array_reverse);
		map->add("sort", as_array_sort);
		map->add("shift", as_array_shift);
		map->add("unshift", as_array_unshift);
		map->add("slice", as_array_slice);
		map->add("splice", as_array_splice);
		map->add("length", as_value(as_array_length, as_value()));

	}

	// Standard property lookup.

	static stringi_hash<as_standard_member>	s_standard_property_map;
	void clear_standard_property_map()
	{
		s_standard_property_map.clear();
	}

#ifdef WIN32
	static tu_string s_gameswf_version("WIN");
#else
	static tu_string s_gameswf_version("LINUX");
#endif

	const char* get_gameswf_version() {	return s_gameswf_version.c_str(); }

	// dynamic library stuff, for sharing DLL/shared library among different movies.

	static string_hash<tu_loadlib*> s_shared_libs;

	string_hash<tu_loadlib*>* get_shared_libs()
	{
		return &s_shared_libs;
	}

#ifdef GAMESWF_UNUSED	// the program does not have this function
	void clear_shared_libs()
	{
		for (string_hash<tu_loadlib*>::iterator it = s_shared_libs.begin();
			it != s_shared_libs.end(); ++it)
		{
			destruct(it->second);
		}
		s_shared_libs.clear();
	}
#endif

	// External interface.

	static fscommand_callback	s_fscommand_handler = NULL;

	fscommand_callback	get_fscommand_callback()
	{
		return s_fscommand_handler;
	}

	void	register_fscommand_callback(fscommand_callback handler)
	{
		s_fscommand_handler = handler;
	}

	as_standard_member	get_standard_member(const tu_stringi& name)
	{
		if (s_standard_property_map.size() == 0)
		{
			s_standard_property_map.set_capacity(int(AS_STANDARD_MEMBER_COUNT));

			s_standard_property_map.add("_x", M_X);
			s_standard_property_map.add("_y", M_Y);
			s_standard_property_map.add("_xscale", M_XSCALE);
			s_standard_property_map.add("_yscale", M_YSCALE);
			s_standard_property_map.add("_currentframe", M_CURRENTFRAME);
			s_standard_property_map.add("_totalframes", M_TOTALFRAMES);
			s_standard_property_map.add("_alpha", M_ALPHA);
			s_standard_property_map.add("_visible", M_VISIBLE);
			s_standard_property_map.add("_width", M_WIDTH);
			s_standard_property_map.add("_height", M_HEIGHT);
			s_standard_property_map.add("_rotation", M_ROTATION);
			s_standard_property_map.add("_target", M_TARGET);
			s_standard_property_map.add("_framesloaded", M_FRAMESLOADED);
			s_standard_property_map.add("_name", M_NAME);
			s_standard_property_map.add("_droptarget", M_DROPTARGET);
			s_standard_property_map.add("_url", M_URL);
			s_standard_property_map.add("_highquality", M_HIGHQUALITY);
			s_standard_property_map.add("_focusrect", M_FOCUSRECT);
			s_standard_property_map.add("_soundbuftime", M_SOUNDBUFTIME);
			s_standard_property_map.add("_xmouse", M_XMOUSE);
			s_standard_property_map.add("_ymouse", M_YMOUSE);
			s_standard_property_map.add("_parent", M_PARENT);
			s_standard_property_map.add("text", M_TEXT);
			s_standard_property_map.add("htmlText", M_HTMLTEXT);
			s_standard_property_map.add("textWidth", M_TEXTWIDTH);
			s_standard_property_map.add("textHeight", M_TEXTHEIGHT);
			s_standard_property_map.add("textColor", M_TEXTCOLOR);
			s_standard_property_map.add("border", M_BORDER);
			s_standard_property_map.add("multiline", M_MULTILINE);
			s_standard_property_map.add("wordWrap", M_WORDWRAP);
			s_standard_property_map.add("type", M_TYPE);
			s_standard_property_map.add("backgroundColor", M_BACKGROUNDCOLOR);
			s_standard_property_map.add("_this", M_THIS);
			s_standard_property_map.add("this", MTHIS);
			s_standard_property_map.add("_root", M_ROOT);
			s_standard_property_map.add(".", MDOT);
			s_standard_property_map.add("..", MDOT2);
			s_standard_property_map.add("_level0", M_LEVEL0);
			s_standard_property_map.add("_global", M_GLOBAL);
			s_standard_property_map.add("Stage", M_STAGE);
			s_standard_property_map.add("enabled", M_ENABLED);
			s_standard_property_map.add("transform", M_TRANSFORM);
			s_standard_property_map.add("matrix", M_MATRIX);
			s_standard_property_map.add("concatenatedMatrix", M_CONCATENATED_MATRIX);
			s_standard_property_map.add("colorTransform", M_COLOR_TRANSFORM);
			s_standard_property_map.add("concatenatedColorTransform", M_CONCATENATED_COLOR_TRANSFORM);
		}

		as_standard_member	result = M_INVALID_MEMBER;
		s_standard_property_map.get(name, &result);

		return result;
	}

	//
	// properties by number
	//

	static const tu_string	s_property_names[] =
	{
		tu_string("_x"),
		tu_string("_y"),
		tu_string("_xscale"),
		tu_string("_yscale"),
		tu_string("_currentframe"),
		tu_string("_totalframes"),
		tu_string("_alpha"),
		tu_string("_visible"),
		tu_string("_width"),
		tu_string("_height"),
		tu_string("_rotation"),
		tu_string("_target"),
		tu_string("_framesloaded"),
		tu_string("_name"),
		tu_string("_droptarget"),
		tu_string("_url"),
		tu_string("_highquality"),
		tu_string("_focusrect"),
		tu_string("_soundbuftime"),
		tu_string("@@ mystery"),
		tu_string("_xmouse"),
		tu_string("_ymouse"),
	};

	as_value	get_property(as_object* obj, int prop_number)
	{
		as_value	val;
		if (prop_number >= 0 && prop_number < int(sizeof(s_property_names)/sizeof(s_property_names[0])))
		{
			obj->get_member(s_property_names[prop_number], &val);
		}
		else
		{
			log_error("error: invalid property query, property number %d\n", prop_number);
		}
		return val;
	}

	void	set_property(as_object* obj, int prop_number, const as_value& val)
	{
		if (prop_number >= 0 && prop_number < int(sizeof(s_property_names)/sizeof(s_property_names[0])))
		{
			obj->set_member(s_property_names[prop_number], val);
		}
		else
		{
			log_error("error: invalid set_property, property number %d\n", prop_number);
		}
	}


	//
	//	player
	//

	// 'Stage' object
	struct as_stage : public as_object
	{
		// Unique id of a gameswf resource
		enum { m_class_id = AS_STAGE };
		virtual bool is(int class_id) const
		{
			if (m_class_id == class_id) return true;
			else return as_object::is(class_id);
		}

		as_stage(player* player) :
			as_object(player)
		{
			as_object::set_member("width", 1);
			as_object::set_member("height", 1);
		}

		virtual bool	get_member(const tu_stringi& name, as_value* val)
		{
			if (name == "width")
			{
				val->set_int(get_player()->get_root()->get_movie_width());
				return true;
			}
			else if (name == "height")
			{
				val->set_int(get_player()->get_root()->get_movie_height());
				return true;
			}
			return false;
		}
	};

	player_context::player_context() :
		m_glyph_provider(NULL),
		m_bitmap_glyph_provider(NULL),
		m_movie_count(0),
		m_user_data(NULL)
	{
	}

	player_context::~player_context()
	{
		if (m_glyph_provider)
		{
			destruct(m_glyph_provider);
		}
		if (m_bitmap_glyph_provider)
		{
			destruct(m_bitmap_glyph_provider);
		}
	}

	player::player(player_context* context)
	{
		m_context = context;
		m_watermark = 1;

		m_global = new (swf::MEM_HINT_0) as_object(this);
		m_stage = new (swf::MEM_HINT_0) as_stage(this);
		m_unk_78.set_as_object(new (swf::MEM_HINT_0) as_object(this));
		m_movieclip_ctor.set_as_c_function(as_global_movieclip_ctor);

		action_init();

		m_context->m_players.push_back(this);

		// set startup random position
		Uint64 t = tu_timer::get_systime();
		t &= 0xFF;	// truncate
		for (Uint64 i = 0; i < t; i++)
		{
			tu_random::next_random();
		}

		m_user_data = NULL;
		m_use_cached_text = false;
		m_unk_95 = true;
	}

	player::~player()
	{
		// Clean up gameswf as much as possible, so valgrind will help find actual leaks.
		clear_unused_instances();
		m_current_root = NULL;
		m_global = NULL;

		for (int i = 0, n = m_context->m_players.size(); i < n; i++)
		{
			player* p = m_context->m_players[i];
			if (this == p)
			{
				m_context->m_players.remove(i);
				break;
			}
		}

		clear_heap();

		gameswf_engine_mutex().lock();

		clear_library();

		gameswf_engine_mutex().unlock();
	}

	// Instances that left the display lists are used again.

	sprite_instance*	player::create_sprite_instance(movie_definition_sub* def, root* r, character* parent, int id)
	{
		sprite_instance*	sprite;
		if (m_unused_sprites.size() > 0)
		{
			sprite = (sprite_instance*) m_unused_sprites.back().get_ptr();
			sprite->set_root(r);
			sprite->m_def = def;
			sprite->recycle(parent, id);
			if (sprite->get_ref_count() == 1)
			{
				m_heap.push_back((as_object*) sprite);
			}
			set_alive(sprite);
			m_unused_sprites.pop_back();
		}
		else
		{
			sprite = new (swf::MEM_HINT_0) sprite_instance(this, def, r, parent, id);
		}
		return sprite;
	}

	character*	player::create_generic_character(character_def* def, character* parent, int id)
	{
		generic_character*	ch;
		if (m_unused_generic_characters.size() > 0)
		{
			ch = (generic_character*) m_unused_generic_characters.back().get_ptr();
			ch->m_def = def;
			ch->recycle(parent, id);
			if (ch->get_ref_count() == 1)
			{
				m_heap.push_back((as_object*) ch);
			}
			set_alive(ch);
			m_unused_generic_characters.pop_back();
		}
		else
		{
			ch = new (swf::MEM_HINT_0) generic_character(this, def, parent, id);
		}
		return ch;
	}

	edit_text_character*	player::create_edit_text_character(edit_text_character_def* def, character* parent, int id)
	{
		edit_text_character*	ch;
		if (m_unused_edit_texts.size() > 0)
		{
			ch = (edit_text_character*) m_unused_edit_texts.back().get_ptr();
			ch->m_def = def;
			ch->recycle(parent, id);
			if (ch->get_ref_count() == 1)
			{
				m_heap.push_back((as_object*) ch);
			}
			set_alive(ch);
			m_unused_edit_texts.pop_back();
		}
		else
		{
			ch = new (swf::MEM_HINT_0) edit_text_character(this, parent, def, id);
		}
		return ch;
	}

	void	player::notify_unused_instance(character* ch)
	// Keep it for the next one of the same class.
	{
		m_unk_95 = true;
		ch->detach_weak_proxy();

		switch (ch->m_instance_class)
		{
			case AS_SPRITE:
				m_unused_sprites.push_back(ch);
				break;

			case AS_GENERIC_CHARACTER:
				cast_to<generic_character>(ch)->m_def = NULL;
				m_unused_generic_characters.push_back(ch);
				break;

			case AS_EDIT_TEXT:
				cast_to<edit_text_character>(ch)->set_text_value("", false);
				m_unused_edit_texts.push_back(ch);
				break;

			default:
				return;
		}

		ch->m_members.clear();

		hash<as_object*, bool>	visited_objects;
		ch->clear_refs(&visited_objects, ch);
	}

	void player::clear_unused_instances()
	{
		m_unused_sprites.resize(0);
		m_unused_generic_characters.resize(0);
		m_unused_edit_texts.resize(0);
	}

	void player::set_flash_vars(const tu_string& param)
	// Allow pass user variables to Flash
	{
		m_flash_vars = param;
	}

#ifdef GAMESWF_UNUSED	// the program does not have this function
	void player::verbose_action(bool val)
	{
		set_verbose_action(val);
	}
#endif

#ifdef GAMESWF_UNUSED	// the program does not have this function
	void player::verbose_parse(bool val)
	{
		set_verbose_parse(val);
	}
#endif

	void	as_global_trace(const fn_call& fn);
	void	player::action_init()
	// Create/hook built-ins.
	{
		m_start_time = tu_timer::get_ticks();

		//
		// global init
		//

		set_alive(m_global.get_ptr());
		m_global->m_members.set_capacity(32);
		m_global->builtin_member("trace", as_global_trace);
		m_global->builtin_member("Object", as_global_object_ctor);
		m_global->builtin_member("Sound", as_global_sound_ctor);
		m_global->builtin_member("Array", array_init(this));
		m_global->builtin_member("MovieClip", as_global_movieclip_ctor);
		m_global->builtin_member("TextField", as_global_textfield_ctor);
		m_global->builtin_member("TextFormat", as_global_textformat_ctor);

		//			m_global->set_member("XML", as_value(xml_new));
		m_global->builtin_member("MovieClipLoader", as_global_mcloader_ctor);
		m_global->builtin_member("String", as_global_string_ctor);
		m_global->builtin_member("Number", as_global_number_ctor);
		m_global->builtin_member("Boolean", as_global_boolean_ctor);
		m_global->builtin_member("Color", as_global_color_ctor);
		m_global->builtin_member("Date", as_global_date_ctor);
		m_global->builtin_member("Selection", selection_init(this));

		// ASSetPropFlags
		m_global->builtin_member("ASSetPropFlags", as_global_assetpropflags);

		// for video
		m_global->builtin_member("NetStream", as_global_netstream_ctor);
		m_global->builtin_member("NetConnection", as_global_netconnection_ctor);

		m_global->builtin_member("math", math_init(this));
		m_global->builtin_member("Key", key_init(this));
		m_global->builtin_member("AsBroadcaster", broadcaster_init(this));
		m_global->builtin_member("flash", flash_init(this));

		// global builtins functions
		m_global->builtin_member("setInterval",  as_global_setinterval);
		m_global->builtin_member("clearInterval",  as_global_clearinterval);
		m_global->builtin_member("getVersion",  as_global_get_version);
		m_global->builtin_member("parseFloat",  as_global_parse_float);
		m_global->builtin_member("parseInt",  as_global_parse_int);
		m_global->builtin_member("isNaN",  as_global_isnan);
		m_global->builtin_member("$version",  *m_string_cache.get("gameSWF"));
		m_global->builtin_member("getActiveController",  as_global_get_active_controller);

	}


	as_object* player::get_global() const
	{
		return m_global.get_ptr();
	}

	as_object* player::get_stage() const
	{
		return m_stage.get_ptr();
	}

#ifdef GAMESWF_UNUSED	// the program does not have this function
	void player::notify_key_object(key::code k, bool down)
	{
		as_value	kval;
		as_object* global = get_global();
		global->get_member("Key", &kval);
		as_key*	ko = cast_to<as_key>(kval.to_object());
		if (ko)
		{
			if (down) ko->set_key_down(k);
			else ko->set_key_up(k);
		}
		else
		{
			log_error("gameswf::notify_key_event(): no Key built-in\n");
		}
	}
#endif

	root* player::get_root()
	{
		// on exit m_current_root may be NULL
//		assert(m_current_root.get_ptr() != NULL);
		return m_current_root.get_ptr();
	}

	void player::set_root(root* m)
	{
		assert(m != NULL);
		m_current_root = m;
	}

	const char* player::get_workdir() const
	{
		return m_workdir.c_str();
	}

	void player::set_workdir(const char* dir)
	{
		assert(dir != NULL);
		m_workdir = dir;
	}

	// library stuff, for sharing resources among different movies.
	stringi_hash< smart_ptr<character_def> >* player::get_chardef_library()
	{
		return &m_chardef_library;
	}

	void player::clear_library()
		// Drop all library references to movie_definitions, so they
		// can be cleaned up.
	{
		for (stringi_hash< smart_ptr<character_def> >::iterator it = 
			m_chardef_library.begin(); it != m_chardef_library.end(); ++it)
		{
			if (it->second->get_ref_count() > 1)
			{
				printf("memory leaks is found out: on exit movie_definition_sub ref_count > 1\n");
				printf("this = 0x%p, ref_count = %d\n", it->second.get_ptr(),
					it->second->get_ref_count());

				// to detect memory leaks
				while (it->second->get_ref_count() > 1)	it->second->drop_ref();
			}
		}
		m_chardef_library.clear();
	}

	void	ensure_loaders_registered();
	movie_definition*	player::create_movie(const char* filename)
	{
		assert(filename);

		// Is the movie already in the library?
		if (s_use_cached_movie_def)
		{
			smart_ptr<character_def>	m;
			get_chardef_library()->get(filename, &m);
			if (m != NULL)
			{
				// Return cached movie.
				return cast_to<movie_definition>(m.get_ptr());
			}
		}

		if (s_opener_function == NULL)
		{
			// Don't even have a way to open the file.
			log_error("error: no file opener function; can't create movie.	"
				"See gameswf::register_file_opener_callback\n");
			return NULL;
		}

		tu_file* in = s_opener_function(filename);
		if (in == NULL)
		{
			log_error("failed to open '%s'; can't create movie.\n", filename);
			return NULL;
		}
		else if (in->get_error())
		{
			log_error("error: file opener can't open '%s'\n", filename);
			destruct(in);
			return NULL;
		}

		ensure_loaders_registered();

		movie_def_impl*	m = new (swf::MEM_HINT_0) movie_def_impl(this, DO_LOAD_BITMAPS, DO_NOT_LOAD_FONT_SHAPES);

		m->read(in);

		// "in" will be deleted after termination of the loader thread
		//	delete in;

		if (m && s_use_cache_files)
		{
			// Try to load a .gsc file.
			tu_string	cache_filename(filename);
			cache_filename += ".gsc";
			tu_file*	cache_in = s_opener_function(cache_filename.c_str());
			if (cache_in == NULL
				|| cache_in->get_error() != TU_FILE_NO_ERROR)
			{
				// Can't open cache file; don't sweat it.
				IF_VERBOSE_PARSE(log_msg("note: couldn't open cache file '%s'\n", cache_filename.c_str()));

//				m->generate_font_bitmaps();	// can't read cache, so generate font texture data.
			}
			else
			{
				// Load the cached data.
				m->input_cached_data(cache_in);
			}

			destruct(cache_in);
		}

		// We should not do m->add_ref() in order to prevent memory leaks
		// More correctly to do so:
		// smart_ptr<movie_definition_sub> md = create_movie_sub("my.swf")
		//		m->add_ref();

		if (s_use_cached_movie_def)
		{
			get_chardef_library()->add(filename, m);
		}

		return m;
	}

	smart_ptr<root> player::load_file(const char* infile)
	// Load the actual movie.
	{
		smart_ptr<gameswf::movie_definition>	md = create_movie(infile);
		if (md == NULL)
		{
			fprintf(stderr, "error: can't create a movie from '%s'\n", infile);
			return NULL;
		}

		smart_ptr<gameswf::root>	m = md->create_instance();
		if (m == NULL)
		{
			fprintf(stderr, "error: can't create movie instance\n");
			return NULL;
		}

		int	movie_version = m->get_movie_version();

	#ifdef _DEBUG
		log_msg("Playing %s, swf version %d\n", infile, movie_version);
	#else
		IF_VERBOSE_PARSE(log_msg("Playing %s, swf version %d\n", infile, movie_version));
	#endif

		return m;
	}

	// garbage collector

	void player::clear_heap()
	{
		for (int i = 0; i < m_heap.size(); i++)
		{
			as_object* obj = m_heap[i].get_ptr();
			if (obj)
			{
				if (obj->get_ref_count() > 1)
				{
					hash<as_object*, bool> visited_objects;
					obj->clear_refs(&visited_objects, obj);
				}
			}
		}
		m_heap.resize(0);
	}

	void player::set_as_garbage()
	{
		m_watermark++;
	}

	void player::clear_garbage()
	{
		m_global->this_alive();
		for (int i = m_heap.size() - 1; i >= 0; i--)
		{
			as_object* obj = m_heap[i].get_ptr();
			if (obj)
			{
				if (is_garbage(obj))
				{
					if (obj->get_ref_count() > 1)
					{
						hash<as_object*, bool> visited_objects;
						obj->clear_refs(&visited_objects, obj);
					}
					m_heap[i] = m_heap.back();
					m_heap.remove(m_heap.size() - 1);
				}
			}
		}
	}

}
