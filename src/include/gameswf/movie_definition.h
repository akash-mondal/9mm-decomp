#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/character_def.h"

namespace gameswf {
// size about 0x20 (never allocated alone)
struct movie_definition : gameswf::character_def {
    struct import_visitor;
    // size about 0x4 (never allocated alone)
    struct import_visitor {
        virtual ~import_visitor() {} // slot +0x00
        virtual void visit(const char *) = 0; // slot +0x08
    };
    HEADER_INLINE virtual ~movie_definition(); // slot +0x00 0x409a1a
    virtual void output_cached_data(gameswf::tu_file *, const gameswf::cache_options &) = 0; // slot +0x1C
    virtual void input_cached_data(gameswf::tu_file *) = 0; // slot +0x20
    virtual int get_version() const = 0; // slot +0x2C
    virtual float get_width_pixels() const = 0; // slot +0x30
    virtual float get_height_pixels() const = 0; // slot +0x34
    virtual int get_frame_count() const = 0; // slot +0x38
    virtual float get_frame_rate() const = 0; // slot +0x3C
    virtual gameswf::root *create_instance() = 0; // slot +0x40
    virtual void visit_imported_movies(gameswf::movie_definition::import_visitor *) = 0; // slot +0x44
    virtual int get_bitmap_info_count() const = 0; // slot +0x48
    virtual gameswf::bitmap_info *get_bitmap_info(int) const = 0; // slot +0x4C
};
}
SIZE_IS(gameswf::movie_definition, 0x20); // estimated
SIZE_IS(gameswf::movie_definition::import_visitor, 0x4); // estimated
