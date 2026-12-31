#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/SMapTextureWrite.h"
#include "boost/scoped_array.hpp"

namespace glitch { namespace video { namespace {
// size 0x10
struct SLoadInfo : glitch::video::SMapTextureWrite {
    SLoadInfo() : m_unk_C(false), m_unk_D(false) {}

    boost::scoped_array<char> m_unk_8; // +0x8, the data of the file when it cannot be read into the texture
    bool m_unk_C; // +0xC, the pixels have to be converted
    bool m_unk_D; // +0xD, the bytes have to be swapped
};
}}}
