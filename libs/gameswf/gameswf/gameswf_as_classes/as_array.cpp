#ifndef NDEBUG
#define NDEBUG 1
#endif
// array.cpp	-- Thatcher Ulrich <tu@tulrich.com> 2003, Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

#include <algorithm>
#include "gameswf/gameswf_as_classes/as_array.h"
#include "gameswf/gameswf_function.h"

namespace gameswf
{

	as_array::as_array(player* player) :
		as_object(player)
	{
		set_ctor(as_global_array_ctor);
	}

	void	as_array::enumerate(as_environment* env)
	{
		as_object::enumerate(env);
		for (int i = 0, n = m_array.size(); i < n; i++)
		{
			env->push(int(i));
		}
	}

	bool	as_array::set_member(int index, const as_value& val)
	{
		if (index < 0)
		{
			return false;
		}
		if (index >= m_array.size())
		{
			m_array.resize(index + 1);
		}
		m_array[index] = val;
		return true;
	}

	bool	as_array::get_member(int index, as_value* val)
	{
		if (index >= 0 && index < m_array.size())
		{
			*val = m_array[index];
			return true;
		}
		return false;
	}

	void	as_array::clear_refs(hash<as_object*, bool>* visited_objects, as_object* this_ptr)
	{
		// Is it a reentrance ?
		if (visited_objects->get(this, NULL))
		{
			return;
		}
		as_object::clear_refs(visited_objects, this_ptr);

		for (int i = 0; i < m_array.size(); i++)
		{
			as_object* obj = m_array[i].to_object();
			if (obj)
			{
				obj->clear_refs(visited_objects, this_ptr);
			}
		}
	}

	void	as_array::this_alive()
	{
		// Whether there were we here already ?
		if (m_player->is_garbage(this))
		{
			as_object::this_alive();
			for (int i = 0, n = m_array.size(); i < n; i++)
			{
				as_object* obj = m_array[i].to_object();
				if (obj && m_player->is_garbage(obj))
				{
					obj->this_alive();
				}
			}
		}
	}

	const char*	as_array::to_string()
	{
		m_string_value = "";
		for (int i = 0, n = m_array.size(); i < n; i++)
		{
			as_value val;
			m_string_value += m_array[i].to_string();
			if (i < n - 1)
			{
				m_string_value += ",";
			}
		}
		return m_string_value.c_str();
	}

	static bool	is_index(const tu_stringi& name)
	{
		for (const char* p = name.c_str(); *p; p++)
		{
			if (*p < '0' || *p > '9')
			{
				return false;
			}
		}
		return true;
	}

	bool	as_array::set_member(const tu_stringi& name, const as_value& val)
	{
		if (is_index(name) && set_member(atoi(name.c_str()), val))
		{
			return true;
		}
		return as_object::set_member(name, val);
	}

	bool	as_array::get_member(const tu_stringi& name, as_value* val)
	{
		if (get_builtin(BUILTIN_ARRAY_METHOD, name, val))
		{
			if (val->is_property())
			{
				val->set_property_target(this);
			}
			return true;
		}

		if (as_object::get_member(name, val))
		{
			return true;
		}
		return is_index(name) && get_member(atoi(name.c_str()), val);
	}

	void	as_array::pop(as_value* val)
	// Removes the last element from an array and returns the value of that element.
	{
		*val = m_array.back();
		m_array.pop_back();
	}

	as_object*	array_init(player* player)
	{
		as_object*	ctor = new (swf::MEM_HINT_0) as_c_function(player, as_global_array_ctor);
		ctor->builtin_member("CASEINSENSITIVE", as_array::CASEINSENSITIVE);
		ctor->builtin_member("DESCENDING", as_array::DESCENDING);
		ctor->builtin_member("UNIQUESORT", as_array::UNIQUESORT);
		ctor->builtin_member("RETURNINDEXEDARRAY", as_array::RETURNINDEXEDARRAY);
		ctor->builtin_member("NUMERIC", as_array::NUMERIC);
		return ctor;
	}

	void	as_array_slice(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		int	size = a->size();

		int	start = 0;
		if (fn.nargs > 0)
		{
			start = fn.arg(0).to_int();
			if (start < 0)
			{
				start += size;
			}
		}

		int	end = size;
		if (fn.nargs > 1)
		{
			end = fn.arg(1).to_int();
			if (end < 0)
			{
				end += size;
			}
		}

		start = iclamp(start, 0, size);
		end = iclamp(end, 0, size);

		smart_ptr<as_array>	result = new (swf::MEM_HINT_0) as_array(fn.get_player());
		for (int i = start; i < end; i++)
		{
			result->push((*a)[i]);
		}
		fn.result->set_as_object(result.get_ptr());
	}

	void	as_global_array_ctor(const fn_call& fn)
	// Constructor for ActionScript class Array.
	{
		smart_ptr<as_array>	ao = new (swf::MEM_HINT_0) as_array(fn.get_player());

		// case of "var x = ["abc","def", 1,2,3,4,..];"
		// called from "init array" operation only
		if (fn.nargs == -1 && fn.first_arg_bottom_index == -1)
		{
			// Use the arguments as initializers.
			int	size = fn.env->pop().to_int();
			for (int i = 0; i < size; i++)
			{
				ao->push(fn.env->pop());
			}
		}
		else

		// case of "var x = new Array(777)"
		if (fn.nargs == 1)
		{
			// Create an empty array with the given number of undefined elements.
			int size = fn.arg(0).to_int();
			for (int i = 0; i < size; i++)
			{
				ao->push(as_value());
			}
		}
		else

		// case of "var x = new Array(1,2,3,4,5,6,7,8,..);"
		{
			assert(fn.env);

			// Use the arguments as initializers.
			for (int i = 0; i < fn.nargs; i++)
			{
				ao->push(fn.arg(i));
			}
		}

		fn.result->set_as_object(ao.get_ptr());
	}

	void	as_array_unshift(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		array<as_value>	old;
		old = a->m_array;
		a->clear();
		for (int i = 0; i < fn.nargs; i++)
		{
			a->push(fn.arg(i));
		}
		for (int i = 0; i < old.size(); i++)
		{
			a->push(old[i]);
		}
		fn.result->set_int(a->size());
	}

	void	as_array_shift(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		as_value	val;
		a->get_member(0, &val);
		a->erase(0);
		*fn.result = val;
	}

	void	as_array_reverse(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		as_value	temp;
		int	size = a->size();
		for (int i = 0; i < size / 2; i++)
		{
			temp = (*a)[i];
			(*a)[i] = (*a)[size - i - 1];
			(*a)[size - i - 1] = temp;
		}
	}

	void	as_array_join(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		tu_string	delimiter(",");
		if (fn.nargs > 0)
		{
			delimiter = fn.arg(0).to_tu_string();
		}

		tu_string	result;
		for (int i = 0, n = a->size(); i < n; i++)
		{
			result += (*a)[i].to_tu_string();
			if (i < n - 1)
			{
				result += delimiter;
			}
		}
		fn.result->set_tu_string(result);
	}

	void	as_array_concat(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		smart_ptr<as_array>	result = new (swf::MEM_HINT_0) as_array(fn.get_player());
		for (int i = 0, n = a->size(); i < n; i++)
		{
			result->push((*a)[i]);
		}

		for (int i = 0; i < fn.nargs; i++)
		{
			as_array*	arg = cast_to<as_array>(fn.arg(i).to_object());
			if (arg)
			{
				for (int j = 0, n = arg->size(); j < n; j++)
				{
					result->push((*arg)[j]);
				}
			}
		}
		fn.result->set_as_object(result.get_ptr());
	}

	void	as_array_pop(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		as_value	val;
		a->pop(&val);
		*fn.result = val;
	}

	void	as_array_push(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		for (int i = 0; i < fn.nargs; i++)
		{
			a->push(fn.arg(i));
		}
		fn.result->set_int(a->size());
	}

	void	as_array_tostring(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		fn.result->set_tu_string(a->to_string());
	}

	void	as_array_length(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		fn.result->set_int(a->size());
	}

	void	as_array_splice(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		int	size = a->size();

		int	start = 0;
		if (fn.nargs > 0)
		{
			start = fn.arg(0).to_int();
			if (start < 0)
			{
				start += size;
			}
		}

		int	count = size - start;
		if (fn.nargs > 1)
		{
			count = fn.arg(1).to_int();
		}

		as_value	new_val;
		if (fn.nargs > 2)
		{
			new_val = fn.arg(2);
		}

		int	first = iclamp(start, 0, size);
		int	last = iclamp(start + count, 0, size);

		smart_ptr<as_array>	removed = new (swf::MEM_HINT_0) as_array(fn.get_player());
		array<as_value>	rest;
		for (int i = 0; i < size; i++)
		{
			as_value	val((*a)[i]);
			if (i == first && new_val.is_undefined() == false)
			{
				rest.push_back(new_val);
			}

			if (i >= first && i < last)
			{
				removed->push(val);
			}
			else
			{
				rest.push_back(val);
			}
		}
		a->m_array = rest;
		fn.result->set_as_object(removed.get_ptr());
	}

	// "less" for std::sort

	struct standard_array_sorter
	{
		as_value	m_unused;
		int	m_options;

		standard_array_sorter(int options) : m_options(options) {}

		bool	operator()(const as_value& a, const as_value& b)
		{
			bool	result;
			if (m_options & as_array::NUMERIC)
			{
				result = a.to_number() < b.to_number();
			}
			else if (m_options & as_array::CASEINSENSITIVE)
			{
				if (a.to_tu_stringi() == b.to_tu_stringi())
				{
					if (a.to_tu_string() == b.to_tu_string())
					{
						result = &a < &b;
					}
					else
					{
						result = a.to_tu_string() < b.to_tu_string();
					}
				}
				else
				{
					result = a.to_tu_stringi() < b.to_tu_stringi();
				}
			}
			else
			{
				if (a.to_tu_string() == b.to_tu_string())
				{
					result = &a < &b;
				}
				else
				{
					result = a.to_tu_string() < b.to_tu_string();
				}
			}

			return (m_options & as_array::DESCENDING) ? !result : result;
		}
	};

	struct custom_array_sorter
	{
		const as_value&	m_function;
		as_environment*	m_env;

		custom_array_sorter(const as_value& function, as_environment* env) :
			m_function(function),
			m_env(env)
		{
		}

		bool	operator()(const as_value& a, const as_value& b)
		{
			m_env->push(a);
			m_env->push(b);
			as_value	result = call_method(m_function, m_env, m_function, 2, m_env->get_top_index(), "???");
			m_env->drop(2);
			return result.to_int() == 1;
		}
	};

	void	as_array_sort(const fn_call& fn)
	{
		as_array*	a = cast_to<as_array>(fn.this_ptr);
		as_value	compare_function;
		int	options = 0;
		int	index = 0;
		if (fn.nargs > 0 && fn.arg(0).is_function())
		{
			compare_function = fn.arg(0);
			index = 1;
		}
		if (index < fn.nargs)
		{
			options = fn.arg(index).to_int();
		}

		if (a->size() > 0)
		{
			if (compare_function.is_undefined())
			{
				standard_array_sorter	sorter(options);
				std::sort(&(*a)[0], &(*a)[0] + a->size(), sorter);
			}
			else
			{
				std::sort(&(*a)[0], &(*a)[0] + a->size(), custom_array_sorter(compare_function, fn.env));
			}
		}
		fn.result->set_as_object(a);
	}

}
