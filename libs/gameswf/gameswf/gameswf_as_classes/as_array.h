// array.h	-- Thatcher Ulrich <tu@tulrich.com> 2003, Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Action Script Array implementation code for the gameswf SWF player library.


#ifndef GAMESWF_AS_ARRAY_H
#define GAMESWF_AS_ARRAY_H

#include "gameswf/gameswf_action.h"	// for as_object

namespace gameswf
{

	void	as_global_array_ctor(const fn_call& fn);
	void	as_array_tostring(const fn_call& fn);
	void	as_array_push(const fn_call& fn);
	void	as_array_pop(const fn_call& fn);
	void	as_array_concat(const fn_call& fn);
	void	as_array_join(const fn_call& fn);
	void	as_array_reverse(const fn_call& fn);
	void	as_array_sort(const fn_call& fn);
	void	as_array_shift(const fn_call& fn);
	void	as_array_unshift(const fn_call& fn);
	void	as_array_slice(const fn_call& fn);
	void	as_array_splice(const fn_call& fn);
	void	as_array_length(const fn_call& fn);

	as_object*	array_init(player* player);

	struct as_array : public as_object
	{
		// Unique id of a gameswf resource
		enum { m_class_id = AS_ARRAY };
		virtual bool is(int class_id) const
		{
			if (m_class_id == class_id) return true;
			else return as_object::is(class_id);
		}

		// options of sort()
		enum sort_options
		{
			CASEINSENSITIVE = 1,
			DESCENDING = 2,
			UNIQUESORT = 4,
			RETURNINDEXEDARRAY = 8,
			NUMERIC = 16
		};

		as_array(player* player);
		virtual const char*	to_string();
		virtual bool	set_member(const tu_stringi& name, const as_value& val);
		virtual bool	get_member(const tu_stringi& name, as_value* val);
		virtual bool	set_member(int index, const as_value& val);
		virtual bool	get_member(int index, as_value* val);
		virtual void	enumerate(as_environment* env);
		virtual void	clear_refs(hash<as_object*, bool>* visited_objects, as_object* this_ptr);
		virtual void	this_alive();

		void	push(const as_value& val) { m_array.push_back(val); }
		void	pop(as_value* val);
		void	erase(int index) { m_array.remove(index); }
		void	clear() { m_array.resize(0); }
		int	size() const { return m_array.size(); }
		as_value&	operator[](int index) { return m_array[index]; }

		tu_string	m_string_value;
		array<as_value>	m_array;
	};

}	// end namespace gameswf


#endif // GAMESWF_AS_ARRAY_H


// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
