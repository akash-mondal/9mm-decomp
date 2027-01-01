#ifndef NDEBUG
#define NDEBUG 1
#endif
// gameswf_filters.cpp	-- Julien Hamaide <julien.hamaide@gmail.com> 2008

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// Filters

#include "gameswf/gameswf.h"
#include "gameswf/gameswf_types.h"
#include "gameswf/gameswf_log.h"
#include "gameswf/gameswf_stream.h"
#include "gameswf/gameswf_filters.h"
#include "gameswf/gameswf_texture_cache.h"

namespace gameswf
{

	effect	effect::identity;

	static void	gaussian_kernel(float* kernel, int radius)
	// the sum of all 2 * radius + 1 values is 1
	{
		float	deviation = radius * 0.5f;
		float	factor = 1.0f / (deviation * 2.50662827f);	// square root of 2 pi
		float	divisor = deviation * (deviation + deviation);
		float	sum = 0.0f;
		for (int i = -radius; i <= radius; i++)
		{
			float	value = float(factor * exp(-i * i / divisor));
			kernel[i + radius] = value;
			sum += value;
		}

		for (int i = 0; i < radius * 2 + 1; i++)
		{
			kernel[i] /= sum;
		}
	}

	filter_engine*	filter_engine::s_instance = NULL;

	void	filter_engine::apply_blur_v(params& p)
	{
		int	radius = int(p.m_filter->m_blur_y);
		int	components = p.m_source.m_components;

		float	kernel[256];
		gaussian_kernel(kernel, radius);

		Uint8*	source = p.m_source.get_origin();
		Uint8*	dest = p.m_dest.get_origin();
		if (int(p.m_filter->m_blur_y * 2.0f) <= 0)
		{
			return;
		}

		for (int x = 0; x < p.m_source.m_width; x++)
		{
			Uint8*	in = source + x;
			Uint8*	out = dest + x;
			for (int y = 0; y < p.m_source.m_height; y++)
			{
				int	first = y - radius < 0 ? -y : -radius;
				int	last = y + radius < p.m_source.m_height ? radius : p.m_source.m_height - 1 - y;
				if (p.m_source.m_components == 4)
				{
					const Uint8*	pixel = in + first * components;
					float	r = 0, g = 0, b = 0, a = 0;
					for (int i = first; i <= last; i++)
					{
						float	weight = kernel[i + radius];
						float	alpha = pixel[3] * weight / 255.0f;
						r += pixel[0] * alpha;
						g += pixel[1] * alpha;
						b += pixel[2] * alpha;
						a += pixel[3] * weight;
						pixel += 4;
					}
					out[0] = (Uint8) r;
					out[1] = (Uint8) g;
					out[2] = (Uint8) b;
					out[3] = (Uint8) a;
				}
				else
				{
					const Uint8*	pixel = in + first * p.m_source.m_pitch;
					float	sum = 0;
					for (int i = first; i <= last; i++)
					{
						sum += *pixel * kernel[i + radius];
						pixel += p.m_source.m_pitch;
					}
					*out = (Uint8) sum;
				}
				in += p.m_source.m_pitch;
				out += p.m_dest.m_pitch;
			}
		}
	}

	void	filter_engine::apply_blur_h(params& p)
	{
		int	radius = int(p.m_filter->m_blur_x);
		int	components = p.m_source.m_components;

		float	kernel[256];
		gaussian_kernel(kernel, radius);

		Uint8*	source = p.m_source.get_origin();
		Uint8*	dest = p.m_dest.get_origin();
		if (int(p.m_filter->m_blur_x * 2.0f) <= 0)
		{
			return;
		}

		for (int y = 0; y < p.m_source.m_height; y++)
		{
			Uint8*	in = source;
			Uint8*	out = dest;
			for (int x = 0; x < p.m_source.m_width; x++)
			{
				int	first = x - radius < 0 ? -x : -radius;
				int	last = x + radius < p.m_source.m_width ? radius : p.m_source.m_width - 1 - x;
				if (p.m_source.m_components == 4)
				{
					const Uint8*	pixel = in + first * components;
					float	r = 0, g = 0, b = 0, a = 0;
					for (int i = first; i <= last; i++)
					{
						float	weight = kernel[i + radius];
						float	alpha = pixel[3] * weight / 255.0f;
						r += pixel[0] * alpha;
						g += pixel[1] * alpha;
						b += pixel[2] * alpha;
						a += pixel[3] * weight;
						pixel += 4;
					}
					out[0] = (Uint8) r;
					out[1] = (Uint8) g;
					out[2] = (Uint8) b;
					out[3] = (Uint8) a;
					out += 4;
					in += 4;
				}
				else
				{
					const Uint8*	pixel = in + first;
					float	sum = 0;
					for (int i = first; i <= last; i++)
					{
						sum += *pixel * kernel[i + radius];
						pixel++;
					}
					*out = (Uint8) sum;
					out++;
					in++;
				}
			}
			source += p.m_source.m_pitch;
			dest += p.m_dest.m_pitch;
		}
	}

	void	filter_engine::copy(raster& source, raster& dest)
	{
		int	source_pitch = source.m_pitch;
		Uint8*	in = source.get_origin();
		int	dest_pitch = dest.m_pitch;
		Uint8*	out = dest.get_origin();
		for (int i = 0; i < source.m_height; i++)
		{
			memcpy(out, in, source.m_width * source.m_components);
			in += source_pitch;
			out += dest_pitch;
		}
	}


	void read_filter_list(stream* in, effect& eff)
	{
		// reads FILTERLIST
		int filters = in->read_u8();
		eff.m_filters.reserve(filters);
		for (int i = 0; i < filters; i++)
		{
			filter f;
			f.m_type = (filter::type) in->read_u8();
			switch (f.m_type)
			{
			case 0 : // DropShadowFilter
				{
					rgba drop_shadow_color;
					drop_shadow_color.read_rgba(in);	// RGBA Color of the shadow
					f.m_drop_shadow.m_color = drop_shadow_color;
					f.m_blur_x = in->read_fixed();	// Horizontal blur amount
					f.m_blur_y = in->read_fixed();	// Vertical blur amount
					f.m_drop_shadow.m_angle = in->read_fixed();	// Radian angle of the drop shadow
					f.m_drop_shadow.m_distance = in->read_fixed();	// Distance of the drop shadow
					f.m_drop_shadow.m_strength = in->read_s8();	// hack, must be FIXED8 Strength of the drop shadow
					f.m_drop_shadow.m_inner_shadow = in->read_bool();	// Inner shadow mode
					f.m_drop_shadow.m_knockout = in->read_bool();	// Knockout mode
					f.m_drop_shadow.m_composite_source = in->read_bool();	// Composite source Always 1
					f.m_drop_shadow.m_passes = in->read_uint(5); // passes
					f.m_drop_shadow.m_reserved = in->read_u8();// If not present, when parsing several filters, filter type is not correct
					eff.m_filters.push_back(f);
					break;
				}

			case 1 : // BlurFilter
				{
					f.m_blur_x = in->read_fixed(); // Horizontal blur amount
					f.m_blur_y = in->read_fixed(); // Vertical blur amount
					f.m_passes = in->read_uint(5);	// Number of blur passes
					in->read_uint(3);	// Reserved UB[3] Must be 0
					eff.m_filters.push_back(f);
					break;
				}

			case 2 : // GlowFilter
				{
					rgba glow_color;
					glow_color.read_rgba(in);	//RGBA Color of the shadow
					f.m_glow.m_color = glow_color;
					f.m_blur_x = in->read_fixed();	// Horizontal blur amount
					f.m_blur_y = in->read_fixed();	// Vertical blur amount
					f.m_passes = 1;
					f.m_glow.m_strength = in->read_s8();	// hack, must be FIXED8 Strength of the drop shadow
					f.m_glow.m_inner_glow = in->read_bool();	// Inner glow mode
					f.m_glow.m_knockout = in->read_bool();	// Knockout mode
					f.m_glow.m_composite_source = in->read_bool();	// Composite source Always 1
					f.m_glow.m_passes = in->read_uint(5); // passes
					in->read_u8();// If not present, when parsing several filters, filter type is not correct
					eff.m_filters.push_back(f);
					break;
				}

			case 3 : // BevelFilter
				{
					rgba shadow_color;
					shadow_color.read_rgba(in);	//RGBA Color of the shadow
					rgba highlight_color;
					highlight_color.read_rgba(in);	//RGBA Color of the highlight
					float blur_x = in->read_fixed();	// Horizontal blur amount
					float blur_y = in->read_fixed();	// Vertical blur amount
					float angle = in->read_fixed();	// Radian angle of the drop shadow
					float distance = in->read_fixed();	// Distance of the drop shadow
					float strength = in->read_s8();	// hack, must be FIXED8 Strength of the drop shadow
					bool inner_shadow = in->read_bool();	// Inner shadow mode
					bool knockout = in->read_bool();	// Knockout mode
					bool composite_source = in->read_bool();	// Composite source Always 1
					bool on_top = in->read_bool();	// Composite source Always 1
					int passes = in->read_uint(4); // passes
					in->read_u8();// If not present, when parsing several filters, filter type is not correct
					IF_VERBOSE_PARSE(log_msg("  filter = BevelFilter\n" ));
					break;
				}

			case 4 : // GradientGlowFilter
				{
					int num_colors = in->read_u8();		// Number of colors in the gradient
					for (int i = 0; i < num_colors; i++)
					{
						rgba gradient_colors;
						gradient_colors.read_rgba(in);	// RGBA[NumColors] Gradient colors
					}
					for (int i = 0; i < num_colors; i++)
					{
						int gradient_ratio = in->read_u8();	// UI8[NumColors] Gradient ratios
					}
					float blur_x = in->read_fixed();	// Horizontal blur amount
					float blur_y = in->read_fixed();	// Vertical blur amount
					float angle = in->read_fixed();	// Radian angle of the drop shadow
					float distance = in->read_fixed();	// Distance of the drop shadow
					float strength = in->read_s8();	// hack, must be FIXED8 Strength of the drop shadow
					bool inner_shadow = in->read_bool();	// Inner shadow mode
					bool knockout = in->read_bool();	// Knockout mode
					bool composite_source = in->read_bool();	// Composite source Always 1
					bool on_top = in->read_bool();	// Composite source Always 1
					int passes = in->read_uint(4); // passes
					IF_VERBOSE_PARSE(log_msg("  filter = GradientGlowFilter\n" ));
					break;
				}

			case 5 : // ConvolutionFilter
				{
					int matrix_x = in->read_u8();	// Horizontal matrix size
					int matrix_y = in->read_u8();	// Vertical matrix size
					float divisor = in->read_float();	// Divisor applied to the matrix values
					float bias = in->read_float();	// Bias applied to the matrix values
					for (int k = 0; k < matrix_x * matrix_y; k++)
					{
						in->read_float();	// Matrix values
					}
					rgba default_color;
					default_color.read_rgba(in);	// RGBA Default color for pixels outside the image
					in->read_uint(6);		// Reserved UB[6] Must be 0
					bool clamp = in->read_bool();	// UB[1] Clamp mode
					bool preserve_alpha = in->read_bool();	// UB[1]
					IF_VERBOSE_PARSE(log_msg("  filter = ConvolutionFilter\n" ));
					break;
				}

			case 6 : // ColorMatrixFilter
				// matrix is float[20]
				for (int k = 0; k < 20; k++)
				{
					in->read_float();
				}
				IF_VERBOSE_PARSE(log_msg("  filter = ColorMatrixFilter\n" ));
				break;

			case 7 : // GradientBevelFilter
				{
					int num_colors = in->read_u8();		// Number of colors in the gradient
					for (int i = 0; i < num_colors; i++)
					{
						rgba gradient_colors;
						gradient_colors.read_rgba(in);	// RGBA[NumColors] Gradient colors
					}
					for (int i = 0; i < num_colors; i++)
					{
						int gradient_ratio = in->read_u8();	// UI8[NumColors] Gradient ratios
					}
					float blur_x = in->read_fixed();	// Horizontal blur amount
					float blur_y = in->read_fixed();	// Vertical blur amount
					float angle = in->read_fixed();	// Radian angle of the drop shadow
					float distance = in->read_fixed();	// Distance of the drop shadow
					float strength = in->read_s8();	// hack, must be FIXED8 Strength of the drop shadow
					bool inner_shadow = in->read_bool();	// Inner shadow mode
					bool knockout = in->read_bool();	// Knockout mode
					bool composite_source = in->read_bool();	// Composite source Always 1
					bool on_top = in->read_bool();	// Composite source Always 1
					int passes = in->read_uint(4); // passes
					in->read_u8();// If not present, when parsing several filters, filter type is not correct
					IF_VERBOSE_PARSE(log_msg("  filter = GradientBevelFilter\n" ));
					break;
				}

			default:
				assert(0);	// invalid input
			}
		}
	}

	void	filter_engine::apply(params& p)
	{
		switch (p.m_filter->m_type)
		{
		case filter::DROP_SHADOW:
			copy(p.m_source, p.m_dest);
			break;

		case filter::BLUR:
			if (p.m_filter->m_blur_x > 0)
			{
				apply_blur_h(p);
				p.swap();
			}
			if (p.m_filter->m_blur_y > 0)
			{
				apply_blur_v(p);
				p.swap();
			}
			p.swap();
			break;

		case filter::GLOW:
			{
				p.swap();
				Uint8*	line = p.m_dest.m_data;
				for (int i = 0; i < p.m_dest.m_height; i++)
				{
					memset(line, 0, p.m_dest.m_pitch);
					line += p.m_dest.m_pitch;
				}
				break;
			}

		default:
			break;
		}
	}
}

// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
