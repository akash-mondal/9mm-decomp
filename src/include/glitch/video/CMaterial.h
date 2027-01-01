#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/video/detail/material.h"
#include "glitch/video/CMaterialRenderer.h"

namespace glitch { namespace video {
// size about 0x18 (never allocated alone)
struct CMaterial {
    struct SStateWithoutRenderState;
    // size about 0x4 (never allocated alone)
    struct SStateWithoutRenderState {

        unsigned char m_unk_0; // +0x0
        unsigned char m_unk_1; // +0x1
        unsigned char m_unk_2; // +0x2
        bool m_unk_3; // +0x3
    };
    ~CMaterial(); // 0x36fed0
    CMaterial(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, const char *, const glitch::video::CMaterial::SStateWithoutRenderState &, const unsigned char *, const glitch::video::detail::material::SRenderState *); // 0x370696
    HEADER_INLINE bool equals(unsigned char, const glitch::video::CMaterial &, unsigned char) const; // 0x1c8fc6
    BODY_INLINE bool operator==(const glitch::video::CMaterial &material) const // 0x1c910e
    {
        unsigned char otherTechnique = material.getTechnique();
        unsigned char technique = getTechnique();
        return equals(technique, material, otherTechnique);
    }
    BODY_INLINE bool operator<(const glitch::video::CMaterial &other) const // 0x1c9160
    {
        const unsigned char technique = getTechnique();
        const unsigned char otherTechnique = other.getTechnique();

        if (((m_stateWithoutRenderState.m_unk_2 >> technique) & 1) != 0) {
            updateHashCode(technique);
        }
        const unsigned int hash = m_unk_C[technique];

        if (((other.m_stateWithoutRenderState.m_unk_2 >> otherTechnique) & 1) != 0) {
            other.updateHashCode(otherTechnique);
        }
        const unsigned int otherHash = other.m_unk_C[otherTechnique];

        if (hash == otherHash) {
            const unsigned char count = m_unk_4->m_unk_18[technique].m_unk_4;
            const unsigned char otherCount = other.m_unk_4->m_unk_18[otherTechnique].m_unk_4;
            if (count == otherCount) {
                return compare(technique, count, other, otherTechnique);
            }
            return count < otherCount;
        }
        return hash < otherHash;
    }
    HEADER_INLINE bool getBlendEnable() const; // 0x3538b8
    unsigned char getTechnique() const; // 0x36c104
    void updateParametersHashCode(unsigned char) const; // 0x36c168
    bool compare(unsigned char, unsigned char, const glitch::video::CMaterial &, unsigned char) const; // 0x36f4a4
    bool areParametersEqual(unsigned char, unsigned char, const glitch::video::CMaterial &, unsigned char) const; // 0x36f6de
    void updateHashCode(unsigned char) const; // 0x3700c6
    void init(const unsigned char *, const glitch::video::detail::material::SRenderState *, bool); // 0x3705fe
    void reset(const glitch::video::detail::material::SRenderState *); // 0x37065a
    static glitch::video::CMaterial *allocateProcessBufferHeap(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, const char *, const glitch::video::CMaterial::SStateWithoutRenderState &, const unsigned char *, const glitch::video::detail::material::SRenderState *); // 0x370780
    glitch::video::CMaterial *cloneHeap(const char *) const; // 0x3707ee
    static boost::intrusive_ptr<glitch::video::CMaterial> allocate(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, const char *, const glitch::video::CMaterial::SStateWithoutRenderState &, const unsigned char *, const glitch::video::detail::material::SRenderState *); // 0x370848
    static boost::intrusive_ptr<glitch::video::CMaterial> allocate(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, const char *, unsigned char); // 0x3708d8
    boost::intrusive_ptr<glitch::video::CMaterial> clone(const char *) const; // 0x37092c
    HEADER_INLINE void unsetParametersDirty(unsigned char); // 0x398aaa
    HEADER_INLINE unsigned int getHashCode() const; // 0x3a46d6

    // used by IMaterialParameters; the values of the parameters stand behind the object
    const glitch::video::SShaderParameterDef *getParameterDef(unsigned short id) const { return m_unk_4->getParameterDef(id); }
    unsigned short getParameterCount() const { return m_unk_4->getParameterCount(); }
    char *getParameterBlock() const { return reinterpret_cast<char *>(const_cast<unsigned char *>(&m_unk_14)); }
    enum { TracksParameterChanges = true };
    void setTechnique(unsigned char technique) { m_stateWithoutRenderState.m_unk_0 = technique; } // only inlined in the original
    void setParametersDirty() { m_stateWithoutRenderState.m_unk_2 = 0xff; m_stateWithoutRenderState.m_unk_1 = 0xff; }

    int m_unk_0; // +0x0
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> m_unk_4; // +0x4
    glitch::video::CMaterial::SStateWithoutRenderState m_stateWithoutRenderState; // +0x8
    unsigned int *m_unk_C; // +0xC, the hash code of each technique
    glitch::core::detail::SSharedStringHeapEntry::SData *m_data; // +0x10
    unsigned char m_unk_14; // +0x14
    char pad_15[3]; // +0x15
};
}}
SIZE_IS(glitch::video::CMaterial, 0x18); // estimated
AT(glitch::video::CMaterial, m_unk_0, 0x0);
AT(glitch::video::CMaterial, m_unk_C, 0xC);
AT(glitch::video::CMaterial, m_unk_14, 0x14);
SIZE_IS(glitch::video::CMaterial::SStateWithoutRenderState, 0x4); // estimated
AT(glitch::video::CMaterial::SStateWithoutRenderState, m_unk_0, 0x0);
AT(glitch::video::CMaterial::SStateWithoutRenderState, m_unk_3, 0x3);
