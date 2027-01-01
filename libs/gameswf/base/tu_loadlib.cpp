#ifndef NDEBUG
#define NDEBUG 1
#endif
// tu_loadlib.cpp	-- Vitaly Alexeev <tishka92@yahoo.com>	2007

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// plugin loader

#include "base/tu_types.h"
#include "base/container.h"
#include "base/tu_loadlib.h"
namespace gameswf {

// plugins are not supported: the program cannot load libraries

tu_loadlib::tu_loadlib(const char* library_name) :
	m_hlib(NULL)
{
	tu_string path = "lib";
	path += library_name;
	path += ".so";

	if (m_hlib == NULL)
	{
		printf("can't load shared library '%s'\n", path.c_str());
	}
}

tu_loadlib::~tu_loadlib()
{
}

void* tu_loadlib::get_function(const char* function_name)
{
	return NULL;
}

}
