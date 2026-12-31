#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/scene/IMesh.h"

namespace glitch { namespace collada {
// size about 0x18 (never allocated alone)
struct IMesh : glitch::scene::IMesh, glitch::collada::IObject {
    IMesh(const glitch::collada::CColladaDatabase &database) : glitch::collada::IObject(database), m_unk_14(0) {} // only inlined in the original
    HEADER_INLINE virtual ~IMesh() HEADER_EMPTY_BODY // slot +0x00 0x2db4de
    virtual int getType() const = 0; // slot +0x30
    virtual void onAnimate(unsigned int); // slot +0x34 0x2f08a6
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, unsigned int); // slot +0x38 0x2f08ac
    virtual void releaseProcessBuffer(glitch::video::IVideoDriver *, unsigned int); // slot +0x3C 0x2f08b6
    virtual void init(glitch::video::IVideoDriver *, bool); // slot +0x40 0x2f08bc
    virtual void setTransform(glitch::video::IVideoDriver *, const glitch::core::matrix4 &); // slot +0x44 0x2f08c2

    HEADER_INLINE int getVertexCount() const; // 0x2db7aa

    int m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::collada::IMesh, 0x18); // estimated
AT(glitch::collada::IMesh, m_unk_14, 0x14);
