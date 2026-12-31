#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include <setjmp.h>

// size about 0x60 (never allocated alone)
struct png_struct_def {

    jmp_buf jmpbuf; // +0x0
    void (*error_fn)(png_struct_def *, const char *); // +0x48
    void (*warning_fn)(png_struct_def *, const char *); // +0x4C
    void *error_ptr; // +0x50
    void (*write_data_fn)(png_struct_def *, unsigned char *, unsigned long); // +0x54
    void (*read_data_fn)(png_struct_def *, unsigned char *, unsigned long); // +0x58
    void *io_ptr; // +0x5C
};
SIZE_IS(png_struct_def, 0x60); // estimated
AT(png_struct_def, io_ptr, 0x5C);
