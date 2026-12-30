// gameswf_texture_cache.h

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Many small images in one texture

#ifndef GAMESWF_TEXTURE_CACHE_H
#define GAMESWF_TEXTURE_CACHE_H

#include "gameswf/gameswf.h"
#include "base/container.h"

namespace gameswf
{
	struct player_context;

	struct texture_cache
	{
		enum
		{
			BLOCK_SIZE = 16
		};

		struct key
		{
			Uint64	m_glyph;	// entity, character code and size
			Uint64	m_filter;

			bool	operator==(const key& k) const
			{
				return m_glyph == k.m_glyph && m_filter == k.m_filter;
			}
		};

		// in blocks
		struct region
		{
			Uint64	m_timestamp;
			int	m_width;
			int	m_height;
		};

		Uint64	m_timestamp;
		Uint64	m_reset_timestamp;	// regions given out before are not valid any more
		array<region>	m_regions;
		array<region*>	m_available_regions;
		hash<key, region*, fixed_size_hash<key> >	m_used_regions;
		smart_ptr<bitmap_info>	m_bitmap;
		int	m_bytes_per_pixel;
		Uint8*	m_data;	// while locked

		texture_cache(int width, int height, int bytes_per_pixel, bool is_target);
		~texture_cache()
		{
			unlock();
		}

		Uint8*	lock()
		{
			if (m_data == NULL)
			{
				m_data = m_bitmap->lock();
				if (m_used_regions.size() == 0)
				{
					memset(m_data, 0, m_bitmap->get_width() * m_bitmap->get_height() * m_bytes_per_pixel);
				}
			}
			return m_data;
		}

		void	unlock()
		{
			if (m_data)
			{
				m_bitmap->unlock();
				m_data = NULL;
			}
		}

		void	get_region_bounds(const region* r, rect& bounds)
		// in pixels
		{
			int	columns = m_bitmap->get_width() >> 4;
			int	index = r - &m_regions[0];
			int	width = r->m_width * BLOCK_SIZE;
			int	height = r->m_height * BLOCK_SIZE;
			bounds.m_x_min = float((index & (columns - 1)) * BLOCK_SIZE);
			bounds.m_y_min = float((index / columns) * BLOCK_SIZE);
			bounds.m_x_max = bounds.m_x_min + width;
			bounds.m_y_max = bounds.m_y_min + height;
		}

		static void	get_region_size_requirement(int& width, int& height);
		static void	unlock_all(player_context* context);

		void	reset();
		void	subdivide_region(region* r, int width, int height);
		region*	find_available_region(int width, int height);
		region*	find_used_region(int width, int height);
	};
}

#endif	// GAMESWF_TEXTURE_CACHE_H
