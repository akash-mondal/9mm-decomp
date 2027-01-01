#ifndef NDEBUG
#define NDEBUG 1
#endif
// as_transform.cpp	-- Julien Hamaide <julien.hamaide@gmail.com>	2008

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.


#include "gameswf/gameswf_as_classes/as_transform.h"
#include "gameswf/gameswf_as_classes/as_matrix.h"

namespace gameswf
{

	// Tranform( mc:MovieClip )
	void	as_global_transform_ctor(const fn_call& fn)
	{
		if (fn.nargs == 1)
		{
			smart_ptr<as_transform>	obj;
			if (character* movie = cast_to<character>(fn.arg(0).to_object()))
			{
				obj = new (swf::MEM_HINT_0) as_transform(fn.get_player(), movie);
			}
			fn.result->set_as_object(obj.get_ptr());
		}
	}

	as_transform::as_transform(player* player, character* movie_clip) :
		as_object(player)
	{
		m_movie = movie_clip;
		init();
	}

	void	as_transform::init()
	{
		{ as_value val(new (swf::MEM_HINT_0) as_color_transform(get_player(), &m_movie->get_cxform())); builtin_member("colorTransform", val); }
		{ as_value val(new (swf::MEM_HINT_0) as_color_transform(get_player(), &m_movie->get_world_cxform())); builtin_member("concatenatedColorTransform", val); }
		{ as_value val(new (swf::MEM_HINT_0) as_matrix(get_player(), &m_movie->get_matrix())); builtin_member("matrix", val); }
		{ as_value val(new (swf::MEM_HINT_0) as_matrix(get_player(), &m_movie->get_world_matrix())); builtin_member("concatenatedMatrix", val); }
	}

	bool	as_transform::set_member(const tu_stringi& name, const as_value& val)
	{
		switch (get_standard_member(name))
		{
			case M_COLOR_TRANSFORM:
			{
				as_color_transform*	color_transform = cast_to<as_color_transform>(val.to_object());
				if (color_transform)
				{
					as_object::set_member(name, val);
					m_movie->set_cxform(color_transform->m_color_transform);
				}
				return true;
			}

			case M_MATRIX:
			{
				as_matrix*	mat = cast_to<as_matrix>(val.to_object());
				if (mat)
				{
					as_object::set_member(name, val);
					m_movie->set_matrix(mat->m_matrix);
				}
				return true;
			}

			// read-only
			case M_CONCATENATED_MATRIX:
			case M_CONCATENATED_COLOR_TRANSFORM:
				return true;

			default:
				break;
		}

		return as_object::set_member(name, val);
	}

	bool	as_transform::get_member(const tu_stringi& name, as_value* val)
	{
		switch (get_standard_member(name))
		{
			case M_CONCATENATED_COLOR_TRANSFORM:
			{
				if (as_object::get_member(name, val))
				{
					as_color_transform*	color_transform = cast_to<as_color_transform>(val->to_object());
					if (color_transform)
					{
						color_transform->m_color_transform = m_movie->get_world_cxform();
					}
				}
				return true;
			}

			case M_CONCATENATED_MATRIX:
				as_object::get_member(name, val);
				return true;

			default:
				break;
		}

		return as_object::get_member(name, val);
	}
}
