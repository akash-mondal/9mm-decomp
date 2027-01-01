#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_texture_cache.cpp

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Many small images in one texture

#include "gameswf/gameswf_texture_cache.h"
#include "gameswf/gameswf_render.h"
#include "gameswf/gameswf_player.h"
#include "gameswf/gameswf_freetype.h"
#include "gameswf/gameswf_bitmap_glyph.h"
#include "base/image.h"

namespace gameswf
{

	texture_cache::texture_cache(int width, int height, int bytes_per_pixel, bool is_target) :
		m_timestamp(0),
		m_reset_timestamp(0),
		m_bytes_per_pixel(bytes_per_pixel),
		m_data(NULL)
	{
		get_region_size_requirement(width, height);

		if (m_bytes_per_pixel == 1)
		{
			m_bitmap = s_render_handler->create_bitmap_info_alpha(width, height, NULL);
			m_bitmap->set_writable();
		}
		else if (is_target)
		{
			m_bitmap = s_render_handler->create_bitmap_info_target(width, height);
			m_bitmap->set_writable();
		}
		else
		{
			image_rgba*	im = new (swf::MEM_HINT_0) image_rgba(width, height);
			memset(im->m_data, 0, im->m_pitch * im->m_height);
			m_bitmap = s_render_handler->create_bitmap_info_rgba(im);
			m_bitmap->set_writable();
			destruct(im);
		}

		reset();
	}

	void	texture_cache::get_region_size_requirement(int& width, int& height)
	// Rounds up to whole blocks.
	{
		int	columns = width % BLOCK_SIZE > 0 ? width / BLOCK_SIZE + 1 : width / BLOCK_SIZE;
		width = imax(columns * BLOCK_SIZE, BLOCK_SIZE);
		int	rows = height % BLOCK_SIZE > 0 ? height / BLOCK_SIZE + 1 : height / BLOCK_SIZE;
		height = imax(rows * BLOCK_SIZE, BLOCK_SIZE);
	}

	void	texture_cache::reset()
	{
		m_used_regions.clear();
		m_available_regions.resize(0);
		m_reset_timestamp = ++m_timestamp;

		int	columns = m_bitmap->get_width() / BLOCK_SIZE;
		int	rows = m_bitmap->get_height() / BLOCK_SIZE;
		if (m_data)
		{
			memset(m_data, 0, m_bitmap->get_width() * m_bitmap->get_height() * m_bytes_per_pixel);
		}

		m_regions.resize(columns * rows);

		region	all;
		all.m_width = columns;
		all.m_height = rows;
		m_regions[0] = all;
		m_available_regions.push_back(&m_regions[0]);
	}

	void	texture_cache::subdivide_region(region* r, int width, int height)
	// Keeps the upper left part, the rest becomes available.
	{
		int	old_width = r->m_width;
		int	old_height = r->m_height;
		int	texture_width = m_bitmap->get_width();
		int	index = r - &m_regions[0];

		if (old_width - width > 0)
		{
			region*	right = &m_regions[index + width];
			right->m_width = old_width - width;
			right->m_height = height;
			right->m_timestamp = 0;
			m_available_regions.push_back(right);
		}

		if (old_height - height > 0)
		{
			region*	bottom = &m_regions[index + texture_width / BLOCK_SIZE * height];
			bottom->m_width = old_width;
			bottom->m_height = old_height - height;
			bottom->m_timestamp = 0;
			m_available_regions.push_back(bottom);
		}

		r->m_width = width;
		r->m_height = height;
	}

	texture_cache::region*	texture_cache::find_available_region(int width, int height)
	{
		width /= BLOCK_SIZE;
		height /= BLOCK_SIZE;

		int	best = -1;
		for (int i = 0, n = m_available_regions.size(); i < n; i++)
		{
			region*	r = m_available_regions[i];
			if (width <= r->m_width && height <= r->m_height)
			{
				if (best == -1
					|| r->m_width < m_available_regions[best]->m_width
					|| r->m_height < m_available_regions[best]->m_height)
				{
					best = i;
				}
			}
		}

		region*	result = NULL;
		if (best != -1)
		{
			result = m_available_regions[best];
			m_available_regions.remove(best);
			if (width < result->m_width || height < result->m_height)
			{
				subdivide_region(result, width, height);
			}
		}
		return result;
	}

	texture_cache::region*	texture_cache::find_used_region(int width, int height)
	// Takes the region away that was given out first.
	{
		width /= BLOCK_SIZE;
		height /= BLOCK_SIZE;

		region*	oldest = NULL;
		key	oldest_key;
		for (hash<key, region*, fixed_size_hash<key> >::iterator it = m_used_regions.begin();
			it != m_used_regions.end(); ++it)
		{
			if (width <= it->second->m_width && height <= it->second->m_height)
			{
				if (oldest == NULL || it->second->m_timestamp < oldest->m_timestamp)
				{
					oldest_key = it->first;
					oldest = it->second;
				}
			}
		}

		if (oldest)
		{
			m_used_regions.erase(oldest_key);
			if (width < oldest->m_width || height < oldest->m_height)
			{
				subdivide_region(oldest, width, height);
			}
			m_reset_timestamp = m_timestamp;
		}
		return oldest;
	}

	void	texture_cache::unlock_all(player_context* context)
	{
		if (context->m_glyph_provider->m_texture_cache)
		{
			context->m_glyph_provider->m_texture_cache->unlock();
		}
		if (context->m_bitmap_glyph_provider->m_texture_cache)
		{
			context->m_bitmap_glyph_provider->m_texture_cache->unlock();
		}
	}

}	// end of namespace gameswf
