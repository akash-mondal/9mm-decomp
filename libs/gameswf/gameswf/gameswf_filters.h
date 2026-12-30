// gameswf_filters.h	-- Julien Hamaide <julien.hamaide@gmail.com> 2008

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Filters

#ifndef GAMESWF_FILTERS_H
#define GAMESWF_FILTERS_H

#include "gameswf_stream.h"

namespace gameswf
{
	void read_filter_list(stream* in, effect& eff);

	// Draws filters into memory
	struct filter_engine
	{
		struct raster
		{
			Uint8*	m_data;
			int	m_x;
			int	m_y;
			int	m_width;
			int	m_height;
			int	m_pitch;
			int	m_components;

			raster() :
				m_components(1)
			{
			}

			Uint8*	get_origin() const
			{
				return m_data + m_pitch * m_y + m_x;
			}
		};

		struct params
		{
			const filter*	m_filter;
			raster	m_source;
			raster	m_dest;

			void	swap()
			{
				raster	r = m_source;
				m_source = m_dest;
				m_dest = r;
			}
		};

		static filter_engine*	s_instance;	// renders filters of whole characters if there is one

		static void	apply_blur_v(params& p);
		static void	apply_blur_h(params& p);
		static void	copy(raster& source, raster& dest);
		static void	apply(params& p);
	};
}

#endif //GAMESWF_FILTERS_H

// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
