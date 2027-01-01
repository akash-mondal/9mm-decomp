// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/filter_engine.h"
#include "gameswf/filter.h"
#include "functions.h"
#include <cmath>
#include <algorithm>

namespace gameswf {

void gaussian_kernel(float *kernel, int radius)
{
    float sigma = static_cast<float>(radius) * 0.5f;
    float norm = 1.0f / (sigma * 2.5066282746310002f);
    float denom = sigma * (sigma + sigma);
    float sum = 0.0f;
    int j = radius;
    for (int i = -radius; i <= radius; ++i, --j) {
        float w = static_cast<float>(exp(static_cast<double>(static_cast<float>(i * j) / denom)) * static_cast<double>(norm));
        kernel[radius + i] = w;
        sum += w;
    }
    int count = radius * 2 + 1;
    for (int i = 0; i < count; ++i) {
        kernel[i] /= sum;
    }
}

void filter_engine::apply_blur_v(params &p)
{
    const filter &e = *reinterpret_cast<const filter *>(p.m_unk_0);
    const float blur = e.m_unk_24;
    const int radius = static_cast<int>(blur);
    const int bpp = p.m_unk_4.m_unk_18;
    float kernel[257];
    gaussian_kernel(kernel, radius);
    const int src_stride = p.m_unk_4.m_unk_14;
    if (static_cast<int>(blur + blur) <= 0)
        return;

    unsigned char *src_col0 = reinterpret_cast<unsigned char *>(p.m_unk_4.m_unk_0) +
                              (p.m_unk_4.m_unk_4 + p.m_unk_4.m_unk_8 * src_stride);
    unsigned char *dst_col0 = reinterpret_cast<unsigned char *>(p.m_unk_20.m_unk_0) +
                              (p.m_unk_20.m_unk_4 + p.m_unk_20.m_unk_8 * p.m_unk_20.m_unk_14);

    for (int col = 0; col < p.m_unk_4.m_unk_C; ++col) {
        unsigned char *s_col = src_col0 + col;
        unsigned char *d_col = dst_col0 + col;
        for (int row = 0; row < p.m_unk_4.m_unk_10; ++row) {
            const int start = (row - radius >= 0) ? -radius : -row;
            const int end = (p.m_unk_4.m_unk_10 > row + radius) ? radius : (p.m_unk_4.m_unk_10 - 1 - row);
            const float *k = kernel + radius;
            if (p.m_unk_4.m_unk_18 == 4) {
                float c0 = 0.0f;
                float c1 = 0.0f;
                float c2 = 0.0f;
                float ca = 0.0f;
                const float *kb = kernel + radius;
                    for (int j = start; j <= end; ++j) {
                        const unsigned char *t = s_col + bpp * j;
                        const float alpha = static_cast<float>(t[3]);
                        const float w = (kb[j] * alpha) / 255.0f;
                        c0 += static_cast<float>(t[0]) * w;
                        c1 += static_cast<float>(t[1]) * w;
                        c2 += static_cast<float>(t[2]) * w;
                        ca += kb[j] * alpha;
                    }
                d_col[0] = static_cast<unsigned char>(static_cast<int>(c0));
                d_col[1] = static_cast<unsigned char>(static_cast<int>(c1));
                d_col[2] = static_cast<unsigned char>(static_cast<int>(c2));
                d_col[3] = static_cast<unsigned char>(static_cast<int>(ca));
            } else {
                float acc = 0.0f;
                const unsigned char *px = s_col + src_stride * start;
                for (int j = start; j <= end; ++j, px += src_stride) {
                    acc += static_cast<float>(*px) * k[j];
                }
                d_col[0] = static_cast<unsigned char>(static_cast<int>(acc));
            }
            s_col += src_stride;
            d_col += p.m_unk_20.m_unk_14;
        }
    }
}

void filter_engine::apply_blur_h(params &p)
{
    const filter &e = *reinterpret_cast<const filter *>(p.m_unk_0);
    const float blur = e.m_unk_20;
    const int radius = static_cast<int>(blur);
    const int bpp = p.m_unk_4.m_unk_18;
    float kernel[256];
    gaussian_kernel(kernel, radius);
    const int column_step = p.m_unk_4.m_unk_18;
    unsigned char *s_row = reinterpret_cast<unsigned char *>(p.m_unk_4.m_unk_0) +
                           (p.m_unk_4.m_unk_4 + p.m_unk_4.m_unk_8 * p.m_unk_4.m_unk_14);
    unsigned char *d_row = reinterpret_cast<unsigned char *>(p.m_unk_20.m_unk_0) +
                           (p.m_unk_20.m_unk_4 + p.m_unk_20.m_unk_8 * p.m_unk_20.m_unk_14);
    if (static_cast<int>(blur + blur) <= 0)
        return;
    const int width = p.m_unk_4.m_unk_C;
    const int height = p.m_unk_4.m_unk_10;
    if (width <= 0 || height <= 0)
        return;
    const int src_stride = p.m_unk_4.m_unk_14;
    const int src_x = p.m_unk_4.m_unk_4;
    unsigned char *dst_data = reinterpret_cast<unsigned char *>(p.m_unk_20.m_unk_0);
    const int dst_y = p.m_unk_20.m_unk_8;
    const int dst_stride = p.m_unk_20.m_unk_14;

    for (int row = 0; row < p.m_unk_4.m_unk_10; ++row) {
        unsigned char *s = s_row;
        unsigned char *d = d_row;
        for (int col = 0; col < p.m_unk_4.m_unk_C; ++col, s += (bpp == 4) ? 4 : 1, d += (bpp == 4) ? 4 : 1) {
            const int start = (col - radius >= 0) ? -radius : -col;
            const int end = (width > col + radius) ? radius : (width - 1 - col);
            if (bpp == 4) {
                const float *k = kernel + (radius + start);
                float c2 = 0.0f;
                float c1 = 0.0f;
                float c0 = 0.0f;
                float ca = 0.0f;
                {
                    const unsigned char *t0 = s + 4 * start;
                    const int span = end - start;
                    for (int j = 0; j <= span; ++j) {
                        const unsigned char *t = t0 + 4 * j;
                        const float alpha = static_cast<float>(t[3]);
                        const float w = (k[j] * alpha) / 255.0f;
                        c0 += static_cast<float>(t[0]) * w;
                        c1 += static_cast<float>(t[1]) * w;
                        c2 += static_cast<float>(t[2]) * w;
                        ca += k[j] * alpha;
                    }
                }
                d[0] = static_cast<unsigned char>(static_cast<int>(c0));
                d[1] = static_cast<unsigned char>(static_cast<int>(c1));
                d[2] = static_cast<unsigned char>(static_cast<int>(c2));
                d[3] = static_cast<unsigned char>(static_cast<int>(ca));
            } else {
                const float *k = kernel + (radius + start);
                float acc = 0.0f;
                {
                    const unsigned char *px = s + start;
                    const int span = end - start;
                    for (int j = 0; j <= span; ++j) {
                        acc += static_cast<float>(px[j]) * k[j];
                    }
                }
                d[0] = static_cast<unsigned char>(static_cast<int>(acc));
            }
        }
        s_row += p.m_unk_4.m_unk_14;
        d_row += p.m_unk_20.m_unk_14;
    }
}

void filter_engine::apply(params &p)
{
    int t = reinterpret_cast<filter *>(p.m_unk_0)->m_unk_0;
    switch (t) {
    case 0:
        copy(p.m_unk_4, p.m_unk_20);
        break;
    case 2:
    {
        unsigned char *dst = reinterpret_cast<unsigned char *>(p.m_unk_4.m_unk_0);
        std::swap(p.m_unk_4, p.m_unk_20);
        for (int y = 0; y < p.m_unk_20.m_unk_10; ++y) {
            memset(dst, 0, p.m_unk_20.m_unk_14);
            dst += p.m_unk_20.m_unk_14;
        }
    }
        break;
    case 1:
        if (reinterpret_cast<filter *>(p.m_unk_0)->m_unk_20 > 0.0f) {
            apply_blur_h(p);
            std::swap(p.m_unk_4, p.m_unk_20);
        }
        if (reinterpret_cast<filter *>(p.m_unk_0)->m_unk_24 > 0.0f) {
            apply_blur_v(p);
            std::swap(p.m_unk_4, p.m_unk_20);
        }
        std::swap(p.m_unk_4, p.m_unk_20);
        break;
    }
}

} // namespace gameswf
