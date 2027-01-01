// gameswf_text.h	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Code for the text tags.


//TODO: csm_textsetting() is common for text_def & edit_text_def
//	therefore make new base class for text_def & edit_text_def
//	and move csm_textsetting() to it.

#include "base/utf8.h"
#include "base/utility.h"
#include "gameswf/gameswf_impl.h"
#include "gameswf/gameswf_shape.h"
#include "gameswf/gameswf_stream.h"
#include "gameswf/gameswf_log.h"
#include "gameswf/gameswf_font.h"
#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf_as_classes/as_textformat.h"
#include "gameswf/gameswf_root.h"
#include "gameswf/gameswf_movie_def.h"
#include <map>

namespace gameswf
{


#define WIDTH_FUDGE 80.0f

	void	as_global_textfield_ctor(const fn_call& fn);
	void	set_textformat(const fn_call& fn);
	void	get_textformat(const fn_call& fn);

	// Helper struct.
	struct text_style
	{
		int	m_font_id;
		smart_ptr<font>	m_font;
		rgba	m_color;
		bool	m_underline;
		float	m_x_offset;
		float	m_y_offset;
		float	m_text_height;
		bool	m_has_x_offset;
		bool	m_has_y_offset;
		bool	m_has_font;	// false for a record that consists of an image

		text_style() :
			m_font_id(-1),
			m_font(NULL),
			m_underline(false),
			m_x_offset(0),
			m_y_offset(0),
			m_text_height(1.0f),
			m_has_x_offset(false),
			m_has_y_offset(false),
			m_has_font(true)
		{
		}

		void	resolve_font(movie_definition_sub* root_def)
		{
			if (m_font == NULL && m_has_font)
			{
				assert(m_font_id >= 0);

				m_font = root_def->get_font(m_font_id);
				if (m_font == NULL)
				{
					log_error("error: text style with undefined font; font_id = %d\n", m_font_id);
				}
			}
		}
	};


	// Helper structs.

	struct text_glyph_record
	{
		text_style	m_style;
		array<glyph>	m_glyphs;

		void	read(stream* in, int glyph_count, int glyph_bits, int advance_bits)
		{
			m_glyphs.resize(glyph_count);
			for (int i = 0; i < glyph_count; i++)
			{
				m_glyphs[i].m_glyph_index = in->read_uint(glyph_bits);
				m_glyphs[i].m_glyph_advance = (float) in->read_sint(advance_bits);
			}
		}
	};

	//
	// text_character_def
	//

	struct text_character_def : public character_def
	{
		movie_definition_sub*	m_root_def;
		rect	m_rect;
		matrix	m_matrix;
		array<text_glyph_record>	m_text_glyph_records;

		// Flash 8
		bool m_use_flashtype;
		int m_grid_fit;
		float m_thickness;
		float m_sharpness;

		text_character_def(player* player, movie_definition_sub* root_def);

		void	read(stream* in, int tag_type, movie_definition_sub* m);
		void	display(character* inst);
		void	csm_textsetting(stream* in, int tag_type);

		virtual void get_bound(rect* bound);
	};

	//
	// edit_text_character_def
	//

	struct edit_text_character_def : public character_def
	// A definition for a text display character, whose text can
	// be changed at runtime (by script or host).
	{
		movie_definition_sub*	m_root_def;
		rect			m_rect;
		tu_string		m_var_name;
		bool			m_word_wrap;
		bool			m_multiline;
		bool			m_password;	// show asterisks instead of actual characters
		bool			m_readonly;
		bool			m_auto_size;	// resize our bound to fit the text
		bool			m_no_select;
		bool			m_border;	// forces white background and black border -- silly, but sometimes used
		bool			m_html;

		// Allowed HTML (from Alexi's SWF Reference):
		//
		// <a href=url target=targ>...</a> -- hyperlink
		// <b>...</b> -- bold
		// <br> -- line break
		// <font face=name size=[+|-][0-9]+ color=#RRGGBB>...</font>  -- font change; size in TWIPS
		// <i>...</i> -- italic
		// <li>...</li> -- list item
		// <p>...</p> -- paragraph
		// <tab> -- insert tab
		// <TEXTFORMAT>  </TEXTFORMAT>
		//   [ BLOCKINDENT=[0-9]+ ]
		//   [ INDENT=[0-9]+ ]
		//   [ LEADING=[0-9]+ ]
		//   [ LEFTMARGIN=[0-9]+ ]
		//   [ RIGHTMARGIN=[0-9]+ ]
		//   [ TABSTOPS=[0-9]+{,[0-9]+} ]
		//
		// Change the different parameters as indicated. The
		// sizes are all in TWIPs. There can be multiple
		// positions for the tab stops. These are seperated by
		// commas.
		// <U>...</U> -- underline


		bool	m_use_outlines;	// when true, use specified SWF internal font.  Otherwise, renderer picks a default font

		int	m_font_id;
		font*	m_font;
		float	m_text_height;

		rgba	m_color;
		int	m_max_length;

		enum alignment
		{
			ALIGN_LEFT = 0,
			ALIGN_RIGHT,
			ALIGN_CENTER,
			ALIGN_JUSTIFY	// probably don't need to implement...
		};
		alignment	m_alignment;

		float	m_left_margin;	// extra space between box border and text
		float	m_right_margin;
		float	m_indent;	// how much to indent the first line of multiline text
		float	m_leading;	// extra space between lines (in addition to default font line spacing)
		tu_string	m_default_text;

		// Flash 8
		bool m_use_flashtype;
		int m_grid_fit;
		float m_thickness;
		float m_sharpness;

		edit_text_character_def(player* player, int width, int height);
		edit_text_character_def(player* player, movie_definition_sub* root_def);
		~edit_text_character_def();

		character*	create_character_instance(character* parent, int id);
		void	read(stream* in, int tag_type, movie_definition_sub* m);
		void	csm_textsetting(stream* in, int tag_type);

		virtual void get_bound(rect* bound) {
			*bound = m_rect;
		}
	};

	// Texts of buttons that are kept when the button is created again.
	struct EditTextCache
	{
		std::map<tu_string, tu_string>	m_texts;
		mutable std::map<tu_string, tu_string>::const_iterator	m_current;
		bool	m_enabled;

		EditTextCache() : m_enabled(false) {}

		const char*	GetBtnCache(const tu_string& name) const
		{
			m_current = m_texts.find(name);
			return m_current != m_texts.end() ? m_current->second.c_str() : NULL;
		}
	};

	//
	// edit_text_character
	//

	struct edit_text_character : public character
	{
		// Style of a run of text
		struct text_attributes
		{
			smart_ptr<font>	m_font;
			int	m_size;
			rgba	m_color;
			bool	m_underline;

			text_attributes() :
				m_size(12),
				m_color(0, 0, 0, 1),
				m_underline(false)
			{
			}
		};

		// Unique id of a gameswf resource
		enum { m_class_id = AS_EDIT_TEXT };
		virtual bool is(int class_id) const
		{
			if (m_class_id == class_id) return true;
			else return character::is(class_id);
		}

		static EditTextCache	m_SharedCachePool;

		smart_ptr<edit_text_character_def>	m_def;
		array<text_glyph_record>	m_text_glyph_records;
		array<fill_style>	m_dummy_style;	// used to pass a color on to shape_character::display()
		array<line_style>	m_dummy_line_style;
		glyph_render_cache	m_render_cache;
		rect	m_text_bounding_box;	// bounds of dynamic text, as laid out
		tu_string	m_text;
		bool	m_has_focus;
		Uint8	m_image_width_only;	// an image does not raise the line it stands in
		int	m_cursor;
		float	m_xcursor;
		float	m_ycursor;

		// position of the next run
		float	m_xpen;
		float	m_ypen;
		int	m_last_line_start_record;
		int	m_last_space_record;
		int	m_last_space_glyph;

		// instance specific
		rgba	m_color;
		float	m_text_height;
		smart_ptr<font>	m_font;
		edit_text_character_def::alignment	m_alignment;
		float	m_left_margin;
		float	m_right_margin;
		float	m_indent;
		float	m_leading;
		float	m_letter_spacing;
		rgba	m_background_color;
		bool	m_is_resized;

		edit_text_character(player* player, character* parent, edit_text_character_def* def, int id);
		~edit_text_character();

		virtual character_def*	get_character_def() { return m_def.get_ptr();	}
		void	init(const character* ch, bool reset);
		virtual void	recycle(character* parent, int id);
		void	reset_format(as_textformat* tf);

		root*	get_root();
		void	show_cursor();
		void	display();
		virtual bool	on_event(const event_id& id);
		virtual bool	can_handle_mouse_event();
		virtual bool	hit_test(float x, float y);
		character*	get_topmost_mouse_entity(float x, float y);
		void	set_text_value(const tu_string& new_text, bool html);
		virtual const char*	to_string();
		bool	set_member(const tu_stringi& name, const as_value& val);
		bool	get_member(const tu_stringi& name, as_value* val);
		void	format_text(bool html);
		void	append_text(const tu_string& text, text_attributes& attr, bool html);
		void	append_image(const tu_string& name, int width, int height);
		void	preload_glyphs();
		void	preload_glyphs(const filter* f);
		void	Resize(const float& scale);

		virtual void	advance(float delta_time);

		virtual void	update_world_matrix()
		{
			character::update_world_matrix();
			m_render_cache.m_is_matrix_changed = true;
		}

		virtual void	update_world_cxform()
		{
			character::update_world_cxform();
			m_render_cache.m_is_cxform_changed = true;
		}

		const tu_string&	get_var_name() const { return m_def->m_var_name; }

		// Reset our text bounding box to the given point.
		void	reset_bounding_box(float x, float y)
		{
			m_text_bounding_box.m_x_min = x;
			m_text_bounding_box.m_x_max = x;
			m_text_bounding_box.m_y_min = y;
			m_text_bounding_box.m_y_max = y;
		}

		void	align_line(edit_text_character_def::alignment align, int last_line_start_record, float x)
		// Does LEFT/CENTER/RIGHT alignment on the records in
		// m_text_glyph_records[], starting with
		// last_line_start_record and going through the end of
		// m_text_glyph_records.
		{
			// @@ WIDTH_FUDGE is a total fudge to make it match the Flash player!  Maybe
			// we have a bug?
			const rect &	r = m_def->m_rect;
			float	extra_space = r.m_x_max - r.m_x_min - m_right_margin - x - WIDTH_FUDGE;

			// extra_space may be < 0
			float	shift_right = 0.0f;

			if (align == edit_text_character_def::ALIGN_LEFT)
			{
				// Nothing to do; already aligned left.
				return;
			}
			else if (align == edit_text_character_def::ALIGN_CENTER)
			{
				// Distribute the space evenly on both sides.
				shift_right = extra_space / 2;
			}
			else if (align == edit_text_character_def::ALIGN_RIGHT)
			{
				// Shift all the way to the right.
				shift_right = extra_space;
			}

			// Shift the beginnings of the records on this line.
			for (int i = last_line_start_record; i < m_text_glyph_records.size(); i++)
			{
				text_glyph_record&	rec = m_text_glyph_records[i];

				if (rec.m_style.m_has_x_offset)
				{
					rec.m_style.m_x_offset += shift_right;
				}
			}

			// This fix the cursor position with centered texts
			// Thanks Francois Guibert
			m_xcursor += shift_right;
		}

	private:

		void	set_text(const tu_string& new_text, bool html);

	};

}	// end namespace gameswf


// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
