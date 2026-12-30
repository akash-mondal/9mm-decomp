#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IMesh.h"

namespace glitch { namespace collada {
// size about 0x24 (never allocated alone)
struct ISkinnedMesh : glitch::collada::IMesh {
    HEADER_INLINE virtual ~ISkinnedMesh() HEADER_EMPTY_BODY // slot +0x00 0x2db50e
    virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x2f2462
    virtual void releaseProcessBuffer(glitch::video::IVideoDriver *, unsigned int); // slot +0x3C 0x2f2468
    virtual void setTransform(glitch::video::IVideoDriver *, const glitch::core::matrix4 &); // slot +0x44 0x2f2580
    virtual void updateTechnique(unsigned int) = 0; // slot +0x48
    virtual void skin(unsigned int) = 0; // slot +0x4C
    virtual bool needOutputBuffer() const = 0; // slot +0x50
    virtual void setIsSkinningEnabled(bool); // slot +0x54 0x2f2454
    virtual glitch::core::matrix4 getTransform(const glitch::core::matrix4 &) const; // slot +0x58 0x2f25b8

    bool m_isSkinningEnabled; // +0x18
    glitch::collada::SInstanceModularSkin *m_instanceModularSkin; // +0x1C
    bool m_unk_20; // +0x20
    char pad_21[1]; // +0x21
    bool m_unk_22; // +0x22
    bool m_unk_23; // +0x23
};
}}
SIZE_IS(glitch::collada::ISkinnedMesh, 0x24); // estimated
AT(glitch::collada::ISkinnedMesh, m_isSkinningEnabled, 0x18);
AT(glitch::collada::ISkinnedMesh, m_unk_20, 0x20);
AT(glitch::collada::ISkinnedMesh, m_unk_23, 0x23);
