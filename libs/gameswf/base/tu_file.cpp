#ifndef NDEBUG
#define NDEBUG 1
#endif
// tu_file.cpp	-- Ignacio Casta�o, Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// A file class that can be customized with callbacks.


#include "base/tu_file.h"
#include "base/utility.h"
#include "base/container.h"
#include "base/membuf.h"

// the file system of the application
void*	fs_open_func(const char* name, const char* mode);
int	fs_read_func(void* dst, int bytes, void* appdata);
int	fs_write_func(const void* src, int bytes, void* appdata);
int	fs_seek_func(int pos, void* appdata);
int	fs_seek_to_end_func(void* appdata);
int	fs_tell_func(const void* appdata);
bool	fs_get_eof_func(void* appdata);
int	fs_close_func(void* appdata);

namespace gameswf {

tu_file::tu_file(
	void * appdata,
	read_func rf,
	write_func wf,
	seek_func sf,
	seek_to_end_func ef,
	tell_func tf,
	get_eof_func gef,
	close_func cf)
// Create a file using the custom callbacks.
{
	m_data = appdata;
	m_read = rf;
	m_write = wf;
	m_seek = sf;
	m_seek_to_end = ef;
	m_tell = tf;
	m_get_eof = gef;
	m_close = cf;
	m_error = TU_FILE_NO_ERROR;
}


tu_file::tu_file(const char * name, const char * mode) :
// Create a file from the given name and the given mode.
	m_data(NULL),
	m_open(NULL),
	m_read(NULL),
	m_write(NULL),
	m_seek(NULL),
	m_seek_to_end(NULL),
	m_tell(NULL),
	m_get_eof(NULL),
	m_close(NULL),
	m_error(TU_FILE_OPEN_ERROR)
{
	m_open = fs_open_func;
	m_data = fs_open_func(name, mode);
	if (m_data)
	{
		m_read = fs_read_func;
		m_write = fs_write_func;
		m_seek = fs_seek_func;
		m_seek_to_end = fs_seek_to_end_func;
		m_tell = fs_tell_func;
		m_get_eof = fs_get_eof_func;
		m_close = fs_close_func;
		m_error = TU_FILE_NO_ERROR;
	}
}


tu_file::~tu_file()
// Close this file when destroyed.
{
	close();
}


void tu_file::close() 
// Close this file.
{ 
	if (m_close)
	{
		m_close(m_data);
	}
	m_data = NULL; 
	m_read = NULL; 
	m_write = NULL; 
	m_seek = NULL; 
	m_tell = NULL; 
	m_close = NULL; 
}


void	tu_file::read_fully(membuf* dst, int bytes)
// Read into the existing memory of *dst; -1 fills it.
{
	if (bytes == -1)
	{
		bytes = dst->size();
	}

	int	offset = 0;
	while (!get_eof() && bytes > 0)
	{
		int	bytes_read = read_bytes(((char*) dst->data()) + offset, bytes);
		if (get_error()) break;
		if (bytes_read <= 0) break;
		offset += bytes_read;
		bytes -= bytes_read;
	}
}


//
// a file that reads another one in blocks
//


struct buffered_file
{
	enum { BUFFER_SIZE = 4096 };

	tu_file*	m_file;
	unsigned char	m_buffer[BUFFER_SIZE];
	int	m_position;	// position of the block in the file
	int	m_available;	// bytes that are not read yet
	int	m_offset;	// first of them in the block

	buffered_file(tu_file* file) :
		m_file(file),
		m_position(0),
		m_available(0),
		m_offset(0)
	{
	}
};


int	buffered_read(void* dst, int bytes, void* appdata)
{
	buffered_file*	buf = (buffered_file*) appdata;
	int	bytes_read = 0;
	char*	out = (char*) dst;

	while (bytes > 0)
	{
		if (buf->m_available == 0)
		{
			buf->m_position = buf->m_file->get_position();
			buf->m_available = buf->m_file->read_bytes(buf->m_buffer, buffered_file::BUFFER_SIZE);
			buf->m_offset = 0;
			if (buf->m_available == 0)
			{
				break;
			}
		}

		int	count = imin(buf->m_available, bytes);
		memcpy(out, buf->m_buffer + buf->m_offset, count);
		out += count;
		buf->m_available -= count;
		buf->m_offset += count;
		bytes -= count;
		bytes_read += count;
	}

	return bytes_read;
}


int	buffered_write(const void* src, int bytes, void* appdata)
{
	return 0;
}


int	buffered_seek(int pos, void* appdata)
{
	buffered_file*	buf = (buffered_file*) appdata;

	int	delta;
	if ((buf->m_available == 0 && buf->m_offset == 0)
		|| pos < buf->m_position
		|| (Uint32) ((delta = pos - buf->m_offset - buf->m_position) + buf->m_offset) >= buffered_file::BUFFER_SIZE)
	{
		buf->m_file->set_position(pos);
		buf->m_position = buf->m_file->get_position();
		buf->m_available = 0;
		buf->m_offset = 0;
	}
	else
	{
		buf->m_available -= delta;
		buf->m_offset += delta;
	}
	return buf->m_position + buf->m_offset;
}


int	buffered_seek_to_end(void* appdata)
{
	buffered_file*	buf = (buffered_file*) appdata;
	buf->m_file->go_to_end();
	buf->m_position = buf->m_file->get_position();
	buf->m_available = 0;
	buf->m_offset = 0;
	return 0;
}


int	buffered_tell(const void* appdata)
{
	const buffered_file*	buf = (const buffered_file*) appdata;
	return buf->m_position + buf->m_offset;
}


bool	buffered_get_eof(void* appdata)
{
	buffered_file*	buf = (buffered_file*) appdata;
	return buf->m_file->get_eof() && buf->m_available == 0;
}


int	buffered_close(void* appdata)
{
	buffered_file*	buf = (buffered_file*) appdata;
	destruct(buf);
	return 0;
}


tu_file*	get_buffered_file(tu_file* file)
{
	buffered_file*	buf = new (swf::MEM_HINT_0) buffered_file(file);
	return new (swf::MEM_HINT_0) tu_file(
		buf,
		buffered_read,
		buffered_write,
		buffered_seek,
		buffered_seek_to_end,
		buffered_tell,
		buffered_get_eof,
		buffered_close);
}

}
