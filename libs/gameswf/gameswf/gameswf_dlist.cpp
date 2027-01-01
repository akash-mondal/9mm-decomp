#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_dlist.cpp	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// A list of active characters.



#include "gameswf/gameswf_dlist.h"
#include "gameswf/gameswf_log.h"
#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf.h"
#include "gameswf/gameswf_root.h"
#include "gameswf/gameswf_player.h"



namespace gameswf
{
	/*static*/ int	display_object_info::compare(const void* _a, const void* _b)
	{
		display_object_info*	a = (display_object_info*) _a;
		display_object_info*	b = (display_object_info*) _b;

		if (a->m_character->get_depth() < b->m_character->get_depth())
		{
			return -1;
		}
		else if (a->m_character->get_depth() == b->m_character->get_depth())
		{
			return 0;
		}
		else
		{
			return 1;
		}
	}

	
	int	display_list::find_display_index(int depth)
	// Find the index in the display list of the first object
	// matching the given depth.  Failing that, return the index
	// of the first object with a larger depth.
	{
		int	size = m_display_object_array.size();
		if (size == 0)
		{
			return 0;
		}
		
		// Binary search.
		int	jump = size >> 1;
		int	index = jump;
		for (;;)
		{
			jump >>= 1;
			if (jump < 1) jump = 1;
			
			if (depth > m_display_object_array[index].m_character->get_depth())
			{
				if (index == size - 1)
				{
					index = size;
					break;
				}
				index += jump;
			}
			else if (depth < m_display_object_array[index].m_character->get_depth())
			{
				if (index == 0
				    || depth > m_display_object_array[index - 1].m_character->get_depth())
				{
					break;
				}
				index -= jump;
			}
			else
			{
				// match -- scan backward to make sure this is the first entry with this depth.
				//
				// Linear.  But multiple objects with the same depth are only allowed for
				// very old SWF's, so we don't really care.
				for (;;)
				{
					if (index == 0
					    || m_display_object_array[index - 1].m_character->get_depth() < depth)
					{
						break;
					}
					index--;
				}
				assert(m_display_object_array[index].m_character->get_depth() == depth);
				assert(index == 0 || m_display_object_array[index - 1].m_character->get_depth() < depth);
				break;
			}
		}
		
		assert(index >= 0 && index <= size);
		
		return index;
	}
	

	character*	display_list::get_character_at_depth(int depth)
	{
		int	index = get_display_index(depth);
		if (index != -1)
		{
			character*	ch = m_display_object_array[index].m_character.get_ptr();
			assert(ch->get_depth() == depth);

			return ch;
		}

		return NULL;
	}


	character*	display_list::get_character_by_name(const tu_string& name)
	{
		// See if we have a match on the display list.
		for (int i = 0, n = size(); i < n; i++)
		{
			character*	ch = get_character(i);
			if (ch->get_name() == name.c_str())
			{
				// Found it.
				return ch;
			}
		}
		return NULL;
	}

	character*	display_list::get_character_by_name_i(const tu_stringi& name)
	// Return first character with matching (case insensitive) name, if any.
	{
		character*	ch = NULL;
		m_characters_by_name.get(&name, &ch);
		return ch;
	}

	void display_list::remove(int index)
	// Removing the character at get_display_object(index).
	{
		display_object_info&	di = m_display_object_array[index];

		// indirect call onUnload & killFocus of children
		di.m_character->clear_display_objects();

		di.m_character->on_event(event_id::KILLFOCUS);
		di.m_character->on_event(event_id::UNLOAD);
		di.m_character->set_depth(0);	// is't alive

		// remove this character from listener
		remove_keypress_listener(di.m_character.get_ptr());

		smart_ptr<character>	ch = di.m_character;
		stringi_pointer name(&di.m_character->get_name());
		m_characters_by_name.erase(name);

		di.set_character(NULL);
		m_display_object_array.remove(index);

		// only the heap of the player and we still hold it
		if (ch->get_ref_count() <= 2)
		{
			ch->get_player()->notify_unused_instance(ch.get_ptr());
		}
	}

	void	display_list::add_display_object(
		character* ch, 
		int depth,
		bool replace_if_depth_is_occupied,
		const cxform* color_xform, 
		const matrix* mat, 
		const effect* eff,
		float ratio,
		Uint16 clip_depth)
	{
		assert(ch);

		int	size = m_display_object_array.size();
		int index = find_display_index(depth);

		if (replace_if_depth_is_occupied)
		{
			// Eliminate an existing object if it's in the way.
			if (index >= 0 && index < size)
			{
				display_object_info & dobj = m_display_object_array[index];

				if (dobj.m_character->get_depth() == depth)
				{
					remove(index);
				}
			}
		}
		else
		{
			// Caller wants us to allow multiple objects
			// with the same depth.  find_display_index()
			// returns the first matching depth, if there
			// are any, so the new character will get
			// inserted before all the others with the
			// same depth.  This matches the semantics
			// described by Alexi's SWF ref.  (This is all
			// for legacy SWF compatibility anyway.)
		}

		ch->set_depth(depth);

		display_object_info	di;
		di.set_character(ch);
		di.m_character->set_depth(depth);
		di.m_character->share_cxform(color_xform ? color_xform : &cxform::identity);
		di.m_character->share_matrix(mat ? mat : &matrix::identity);
		di.m_character->set_ratio(ratio);
		di.m_character->set_clip_depth(clip_depth);
		di.m_character->share_effect(eff ? eff : &effect::identity);

		// Insert into the display list...
		m_display_object_array.insert(index, di);

		stringi_pointer	name = &di.m_character->get_name();
		if (name.to_tu_string().size() > 0)
		{
			if (m_characters_by_name.find(name) == m_characters_by_name.end())
			{
				m_characters_by_name.add(name, di.m_character.get_ptr());
			}
		}

		ch->execute_frame_tags(0);
		add_keypress_listener(ch);
	}
	
	void	display_list::move_display_object(
		int depth,
		const cxform* color_xform,
		const matrix* mat,
		const effect* eff,
		float ratio,
		Uint16 clip_depth)
	// Updates the transform properties of the object at
	// the specified depth.
	{
		int	size = m_display_object_array.size();
		if (size <= 0)
		{
			// error.
			log_error("error: move_display_object() -- no objects on display list\n");
			return;
		}
		
		int	index = find_display_index(depth);
		if (index < 0 || index >= size)
		{
			return;
		}
		
		display_object_info&	di = m_display_object_array[index];
		character*	ch = di.m_character.get_ptr();
		if (ch->get_depth() != depth)
		{
			// error
			log_error("error: move_display_object() -- no object at depth %d\n", depth);
			return;
		}

		if (ch->get_accept_anim_moves() == false)
		{
			// This character is rejecting anim moves.  This happens after it
			// has been manipulated by ActionScript.
			return;
		}

		if (color_xform)
		{
			ch->share_cxform(color_xform);
		}
		if (mat)
		{
			ch->share_matrix(mat);
		}
		if (eff)
		{
			ch->share_effect(eff);
		}
		ch->set_ratio(ratio);
		// move_display_object apparently does not change clip depth!  Thanks to Alexeev Vitaly.
		// ch->set_clip_depth(clip_depth);
	}
	
	
	void	display_list::replace_display_object(
		character* ch,
		int depth,
		const cxform* color_xform,
		const matrix* mat,
		const effect* eff,
		float ratio,
		Uint16 clip_depth)
	// Puts a new character at the specified depth, replacing any
	// existing character.  Transforms that are NULL are taken
	// from the existing character.
	{
		int	size = m_display_object_array.size();
		int	index = find_display_index(depth);
		if (index < 0 || index >= size)
		{
			add_display_object(ch, depth, true, color_xform, mat, eff, ratio, clip_depth);
			return;
		}
		
		character*	old_ch = m_display_object_array[index].m_character.get_ptr();

		// the old character dies, copy what belongs to it
		matrix	matrix_copy = old_ch->get_matrix();
		cxform	cxform_copy = old_ch->get_cxform();
		effect	effect_copy = old_ch->get_effect();

		const matrix*	old_matrix = old_ch->has_own_matrix() ? &matrix_copy : &old_ch->get_matrix();
		const cxform*	old_cxform = old_ch->has_own_cxform() ? &cxform_copy : &old_ch->get_cxform();
		const effect*	old_effect = old_ch->has_own_effect() ? &effect_copy : &old_ch->get_effect();

		add_display_object(ch, depth, true, color_xform, mat, eff, ratio, clip_depth);

		if (color_xform == NULL)
		{
			if (old_cxform == &cxform_copy)
			{
				ch->set_cxform(*old_cxform);
			}
			else
			{
				ch->share_cxform(old_cxform);
			}
		}

		if (mat == NULL)
		{
			if (old_matrix == &matrix_copy)
			{
				ch->set_matrix(*old_matrix);
			}
			else
			{
				ch->share_matrix(old_matrix);
			}
		}

		if (eff == NULL)
		{
			if (old_effect == &effect_copy)
			{
				ch->set_effect(*old_effect);
			}
			else
			{
				ch->share_effect(old_effect);
			}
		}
	}
	

	void	display_list::remove_display_object(character* ch)
	// Removes the object with the specified pointer.
	{
		// find ch
		int i = get_character_by_ptr(ch);
		if (i >= 0) 
		{ 
			remove(i);
		} 
	}

	void	display_list::remove_display_object(int depth, int id)
	// Removes the object at the specified depth.
	{
//		IF_VERBOSE_DEBUG(log_msg("dl::remove(%d)\n", depth));//xxxxx

		int	size = m_display_object_array.size();
		if (size <= 0)
		{
			// it's not error
			//log_error("remove_display_object: no characters in display list\n");
			return;
		}
		
		int	index = find_display_index(depth);
		if (index < 0
		    || index >= size
		    || get_character(index)->get_depth() != depth)
		{
			// it's not error
			// log_error("remove_display_object: no character at depth %d\n", depth);
			return;
		}

		assert(get_character(index)->get_depth() == depth);
		
		if (id != -1)
		{
			// Caller specifies a specific id; scan forward til we find it.
			for (;;)
			{
				if (get_character(index)->get_id() == id)
				{
					break;
				}
				if (index + 1 >= size
				    || get_character(index + 1)->get_depth() != depth)
				{
					// Didn't find a match!
					log_error("remove_display_object: no character at depth %d with id %d\n", depth, id);
					return;
				}
				index++;
			}
			assert(index < size);
			assert(get_character(index)->get_depth() == depth);
			assert(get_character(index)->get_id() == id);
		}

		remove(index);
	}

	void display_list::add_keypress_listener(character* ch)
	{
		// has character keypress event ?
		if (ch->has_keypress_event())
		{
			if (ch->get_root())
			{
				ch->get_root()->m_keypress_listener.add(ch);
			}
		}
	}
	
	void display_list::remove_keypress_listener(character* ch)
	{
		if (ch)
		{
			if (ch->get_root())
			{
				ch->get_root()->m_keypress_listener.remove(ch);
			}
		}
	}
	
	void	display_list::clear()
	// clear the display list.
	{
		while (m_display_object_array.size() > 0)
		{
			remove(0);
		}
	}
	
	void	display_list::construct()
	{
		if (size() > 0)
		{
			// scripts may change the list, therefore we go through a copy
			array<smart_ptr<character> >&	stack = get_character(0)->get_player()->m_character_stack;
			int	i, n = size();
			for (i = n - 1; i >= 0; i--)
			{
				stack.push_back(get_character(i));
			}

			for (i = 0; i < n; i++)
			{
				character*	ch = stack.back().get_ptr();
				if (ch)
				{
					ch->construct();
				}
				stack.pop_back();
			}
		}
	}

	bool	display_list::advance(float delta_time)
	// advance referenced characters.
	{
		bool	need_advance = false;
		if (size() > 0)
		{
			// scripts may change the list, therefore we go through a copy
			array<smart_ptr<character> >&	stack = get_character(0)->get_player()->m_character_stack;
			int	i, n = size();
			for (i = n - 1; i >= 0; i--)
			{
				stack.push_back(get_character(i));
			}

			for (i = 0; i < n; i++)
			{
				character*	ch = stack.back().get_ptr();
				if (ch && ch->m_need_advance)
				{
					ch->advance(delta_time);
					need_advance |= ch->m_need_advance;
				}
				stack.pop_back();
			}
		}
		return need_advance;
	}
	
	
	void	display_list::display()
	// Display the referenced characters. Lower depths
	// are obscured by higher depths.
	{
		bool masked = false;
		int highest_masked_layer = 0;
		blend_mode::id	mask_blend_mode = blend_mode::NORMAL;
		
		for (int i = 0; i < m_display_object_array.size(); i++)
		{
			display_object_info&	dobj = m_display_object_array[i];

			character*	ch = dobj.m_character.get_ptr();
			assert(ch);

			if (ch->get_visible() == false)
			{
				// Don't display.
				continue;
			}

			// fully transparent ?
			const cxform&	cx = ch->get_cxform();
			if (cx.m_[3][0] == 0.0f && cx.m_[3][1] == 0.0f)
			{
				continue;
			}

			// check whether a previous mask should be disabled
			if (masked)
			{
				if (ch->get_depth() > highest_masked_layer)
				{
					masked = false;
	
					// turn off mask
					render::disable_mask();
				}
			}

			// check whether this object should become mask
			if (ch->get_clip_depth() > 0)
			{
				// the mask changes the blend mode of our parents
				mask_blend_mode = blend_mode::NORMAL;
				if (ch->get_player()->m_blend_modes.size() > 0)
				{
					mask_blend_mode = ch->get_player()->m_blend_modes.back();
				}
				render::begin_submit_mask();
			}

			ch->display();

			// if this object should have become a mask,
			// inform the renderer that it now has all
			// information about it
			if (ch->get_clip_depth() > 0)
			{
				render::end_submit_mask();
				highest_masked_layer = ch->get_clip_depth();
				if (mask_blend_mode != blend_mode::NORMAL)
				{
					render::set_blend_mode(mask_blend_mode);
				}
				masked = true;
			}
		}
		
		if (masked)
		{
			// If a mask masks the scene all the way up to the highest
			// layer, it will not be disabled at the end of drawing
			// the display list, so disable it manually.
			render::disable_mask();
		}
	}

	void display_list::clear_unaffected(array<int>& affected_depths) 
	{ 
		for (int i = 0; i < m_display_object_array.size(); )
		{
			display_object_info&	di = m_display_object_array[i];

			int di_depth = di.m_character->get_depth(); 
			bool is_affected = false; 

			for (int j = 0; j < affected_depths.size(); j++) 
			{ 
				if (affected_depths[j] != di_depth) 
				{ 
					continue; 
				} 
				is_affected = true; 
				break; 
			} 

			if (is_affected == false) 
			{ 
				remove(i);
				continue; 
			} 
			i++; 
		} 
	} 

	void display_list::swap_characters(character* ch1, character* ch2) 
	{ 
		if (ch1 == ch2)
		{
			return;
		}

		// find ch1 & ch2
		int i1 = get_character_by_ptr(ch1);
		int i2 = get_character_by_ptr(ch2);
		if (i1 >=0 && i2 >= 0) 
		{ 
			display_object_info tmp = m_display_object_array[i2];
			m_display_object_array[i2] = m_display_object_array[i1];
			m_display_object_array[i1] = tmp;
		} 
	} 


	void display_list::change_character_depth(character* ch, int depth)
	{
		int ch_index = get_character_by_ptr( ch );

		ch->set_depth(depth);

		display_object_info	di;
		di.set_character(ch);

		m_display_object_array.remove( ch_index );

		// Insert into the display list...
		int new_index = find_display_index(depth);

		m_display_object_array.insert(new_index, di);

	}

	// return next FREE depth number
	int display_list::get_highest_depth() 
	{ 
		int depth = ADJUST_DEPTH_VALUE - 1;
		for (int i = 0, n = size(); i < n; i++)
		{
			character*	ch = get_character(i);
			assert(ch);
			if (ch->get_depth() > depth)
			{
				depth = ch->get_depth();
			}
		}
		return depth + 1;
	}

	void	display_list::clear_refs(hash<as_object*, bool>* visited_objects,	as_object* this_ptr)
	{
		for (int i = 0, n = size(); i < n; i++)
		{
			character*	ch = get_character(i);
			if (ch)
			{
				ch->clear_refs(visited_objects, this_ptr);
			}
		}
	}

	void display_list::dump(tu_string& tabs)
	{
		tabs += "  ";
		printf("%s*** displaylist ***\n", tabs.c_str());
		for (int i = 0, n = size(); i < n; i++)
		{
			character*	ch = get_character(i);
			if (ch->get_name().size() > 0)
			{
				printf("%s%s\n", tabs.c_str(), ch->get_name().c_str());
			}
			else
			{
				printf("%s<noname>\n", tabs.c_str());
			}
		}
		tabs.resize(tabs.size() - 2);
	}
}


// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
