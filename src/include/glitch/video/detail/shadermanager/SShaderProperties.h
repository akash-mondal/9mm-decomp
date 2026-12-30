#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video { namespace detail { namespace shadermanager {
// size not seen
struct SShaderProperties {
    template<typename T> void onRemove(T &) {}
    boost::intrusive_ptr<glitch::IReferenceCounted> m_unk_0;
};
}}}}
