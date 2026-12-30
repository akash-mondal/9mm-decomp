// weak_ptr.h -- by Thatcher Ulrich <tu@tulrich.com> 2008

// This code has been donated to the Public Domain.  Do whatever you
// want with it.

// Weak pointer; can be combined with smart_ptr<> or gc_ptr<>.


#ifndef WEAK_PTR_H
#define WEAK_PTR_H

#include "base/smart_ptr.h"
namespace gameswf {

// Helper for making objects that can have weak_ptr's.
class weak_proxy
{
public:
	weak_proxy()
		:
		m_ref_count(0),
		m_alive(true)
	{
	}

	// weak_ptr's call this to determine if their pointer is valid or not.
	bool	is_alive() const { return m_alive; }

	// Only the actual object should call this.
	void	notify_object_died() { m_alive = false; }

	void	add_ref()
	{
		assert(m_ref_count >= 0);
		m_ref_count++;
	}
	void	drop_ref()
	{
		assert(m_ref_count > 0);

		m_ref_count--;
		if (m_ref_count == 0)
		{
			// Now we die.
			free_internal(this, 0);
		}
	}

private:
	// Don't use these.
	weak_proxy(const weak_proxy& w) { assert(0); }
	void	operator=(const weak_proxy& w) { assert(0); }

	int	m_ref_count;
	bool	m_alive;
};


// Holds a counted reference to the proxy of an object.
class smart_ptr_proxy
{
public:
	smart_ptr_proxy() : m_proxy(NULL) {}
	smart_ptr_proxy(const smart_ptr_proxy& p) : m_proxy(p.m_proxy)
	{
		if (m_proxy)
		{
			m_proxy->add_ref();
		}
	}

	~smart_ptr_proxy()
	{
		if (m_proxy)
		{
			m_proxy->drop_ref();
		}
	}

	void	operator=(const smart_ptr_proxy& p) { set_ref(p.m_proxy); }
	void	operator=(weak_proxy* proxy) { set_ref(proxy); }
	weak_proxy*	operator->() const { return m_proxy; }
	bool	operator==(weak_proxy* p) const { return m_proxy == p; }
	bool	operator!=(weak_proxy* p) const { return m_proxy != p; }

private:
	void	set_ref(weak_proxy* proxy)
	{
		if (proxy != m_proxy)
		{
			if (m_proxy)
			{
				m_proxy->drop_ref();
			}
			m_proxy = proxy;

			if (m_proxy)
			{
				m_proxy->add_ref();
			}
		}
	}

	weak_proxy*	m_proxy;
};


// A weak pointer points at an object, but the object may be deleted
// at any time, in which case the weak pointer automatically becomes
// NULL.  The only way to use a weak pointer is by converting it to a
// strong pointer (i.e. for temporary use).
//
// The class pointed to must have a "weak_proxy* get_weak_proxy()" method.

template<class T>
class weak_ptr
{
public:
	weak_ptr()
		:
		m_ptr(0)
	{
	}

	weak_ptr(T* ptr)
		:
		m_ptr(0)
	{
		operator=(ptr);
	}

	weak_ptr(const smart_ptr<T>& ptr)
	{
		operator=(ptr.get_ptr());
	}

	// Default constructor and assignment from weak_ptr<T> are OK.

	void	operator=(T* ptr)
	{
		m_ptr = ptr;
		if (m_ptr)
		{
			m_proxy = m_ptr->get_weak_proxy();
			assert(m_proxy != NULL);
			assert(m_proxy->is_alive());
		}
		else
		{
			m_proxy = NULL;
		}
	}

	void	operator=(const smart_ptr<T>& ptr) { operator=(ptr.get_ptr()); }

	bool	operator==(const smart_ptr<T>& ptr) const
	{
		check_proxy();
		return m_ptr == ptr.get_ptr();
	}

	bool	operator!=(const smart_ptr<T>& ptr) const
	{
		check_proxy();
		return m_ptr != ptr.get_ptr();
	}

	bool	operator==(T* ptr) const 
	{
		check_proxy();
		return m_ptr == ptr; 
	}

	bool	operator!=(T* ptr) const 
	{
		check_proxy();
		return m_ptr != ptr;
	}

	T*	operator->() const
	{
		check_proxy();
		assert(m_ptr);
		return m_ptr;
	}

	T*	get_ptr() const 
	{
		check_proxy();
		return m_ptr; 
	}

	// Conversion to smart_ptr.
	operator smart_ptr<T>()
	{
		check_proxy();
		return smart_ptr<T>(m_ptr);
	}

	bool	operator==(T* ptr) { check_proxy(); return m_ptr == ptr; }
	bool	operator==(const smart_ptr<T>& ptr) { check_proxy(); return m_ptr == ptr.get_ptr(); }

	// for hash< weak_ptr<...>, ...>
	bool	operator==(const weak_ptr<T>& ptr) const
	{
		check_proxy();
		ptr.check_proxy();
		return m_ptr == ptr.m_ptr; 
	}

private:
	void check_proxy() const
	// Set m_ptr to NULL if the object died.
	{
		if (m_ptr)
		{
			assert(m_proxy != NULL);
			if (m_proxy->is_alive() == false)
			{
				// Underlying object went away.
				m_proxy = NULL;
				m_ptr = NULL;
			}
		}
	}

	mutable smart_ptr_proxy	m_proxy;
	mutable T*	m_ptr;
};



}
#endif  // WEAK_PTR_H
