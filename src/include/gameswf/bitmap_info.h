#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct bitmap_info : gameswf::ref_counted {
    enum filter_mode { FILTER_MODE_1 = 1 }; // values seen in the code, names unknown
    HEADER_INLINE virtual ~bitmap_info(); // slot +0x00 0x415996
    HEADER_INLINE virtual void layout(); // slot +0x08 0x415826
    HEADER_INLINE virtual void unlayout(); // slot +0x0C 0x41582c
    HEADER_INLINE virtual void activate(); // slot +0x10 0x415832
    HEADER_INLINE virtual void set_writable(); // slot +0x14 0x415838
    HEADER_INLINE virtual int lock(); // slot +0x18 0x41583e
    HEADER_INLINE virtual void unlock(); // slot +0x1C 0x415846
    HEADER_INLINE virtual void set_texture(glitch::video::ITexture *, int, int); // slot +0x20 0x41584c
    HEADER_INLINE virtual int get_width() const; // slot +0x24 0x415852
    HEADER_INLINE virtual int get_height() const; // slot +0x28 0x41585a
    HEADER_INLINE virtual void set_min_filter(gameswf::bitmap_info::filter_mode); // slot +0x2C 0x415862
    HEADER_INLINE virtual void set_mag_filter(gameswf::bitmap_info::filter_mode); // slot +0x30 0x415868
    HEADER_INLINE virtual bool is_layout() const; // slot +0x34 0x41586e
    HEADER_INLINE virtual int get_internal_width() const; // slot +0x38 0x415876
    HEADER_INLINE virtual int get_internal_height() const; // slot +0x3C 0x415884
    HEADER_INLINE virtual gameswf::tu_string get_name() const; // slot +0x40 0x41594c
};
}
SIZE_IS(gameswf::bitmap_info, 0xC); // estimated
