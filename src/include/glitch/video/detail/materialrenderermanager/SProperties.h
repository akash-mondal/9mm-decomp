#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail { namespace materialrenderermanager {
// size not seen
struct SProperties {
    SProperties() : m_unk_4(-1), m_unk_8(EMT_COUNT) {}
    template<typename T> void onRemove(T &collection); // stands with the manager, whose table of material types it clears

    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_0; // the instance that getMaterialInstance() hands out
    int m_unk_4; // -1
    unsigned short m_unk_8; // the material type, if it is one of the engine's own
};
}}}}
