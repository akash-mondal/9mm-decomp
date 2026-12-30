#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/ps/IParticleContext.h"
#include "glitch/ps/PRenderData.h"

namespace glitch { namespace ps {
// size about 0x100 (never allocated alone), from glitch::ps::PRenderDataBillboardModel<glitch::ps::SParticle, glitch::ps::PSNullShaderParametersBaker, glitch::ps::PSNullColorBaker<glitch::ps::SPartic
template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> struct PRenderDataBillboardModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~PRenderDataBillboardModel(); // slot +0x00
    HEADER_INLINE virtual glitch::video::CVertexStreams **getRenderData(int); // slot +0x08 0x2e2944
    virtual boost::intrusive_ptr<glitch::video::CVertexStreams> getRenderVertexStreams(); // slot +0x0C 0x2dfaa6
    HEADER_INLINE virtual int getRenderBufferSizeNeeded() const; // slot +0x10 0x2dfad2
    HEADER_INLINE virtual void setRenderBuffer(void *, unsigned long); // slot +0x14 0x2e21f4
    HEADER_INLINE virtual void initPRenderDataModel(); // slot +0x18 0x2e34f0
    virtual void initPRenderData(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x1C 0x2dfaf6
    HEADER_INLINE virtual int applyPRenderData(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x20 0x2e513a

    HEADER_INLINE PRenderDataBillboardModel(); // 0x2e5cd4
    HEADER_INLINE void deallocateBuffer(); // 0x2e2186

    glitch::scene::CMeshBuffer *m_meshBuffer; // +0x4
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_8; // +0x8
    unsigned short m_unk_C; // +0xC
    glitch::ps::PRenderData m_pRenderData; // +0x10
    glitch::core::matrix4 m_unk_30; // +0x30
    glitch::core::aabbox3df m_unk_74; // +0x74
    bool m_unk_8C; // +0x8C
    void *m_unk_90; // +0x90
    unsigned long m_unk_94; // +0x94
    int m_renderBufferSizeNeeded; // +0x98
    glitch::core::stringw *m_unk_9C; // +0x9C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_A0; // +0xA0
};
}}
