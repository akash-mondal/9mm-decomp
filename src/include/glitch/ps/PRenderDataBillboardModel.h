#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x100 (never allocated alone), from glitch::ps::PRenderDataBillboardModel<glitch::ps::SParticle, glitch::ps::PSNullShaderParametersBaker, glitch::ps::PSNullColorBaker<glitch::ps::SPartic
template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> struct PRenderDataBillboardModel : glitch::ps::IParticleContext<T0> {
    virtual ~PRenderDataBillboardModel(); // slot +0x00
    virtual glitch::video::CVertexStreams **getRenderData(int); // slot +0x08 0x2e2944
    virtual boost::intrusive_ptr<glitch::video::CVertexStreams> getRenderVertexStreams(); // slot +0x0C 0x2dfaa6
    virtual int getRenderBufferSizeNeeded() const; // slot +0x10 0x2dfad2
    virtual void setRenderBuffer(void *, unsigned long); // slot +0x14 0x2e21f4
    virtual void initPRenderDataModel(); // slot +0x18 0x2e34f0
    virtual void initPRenderData(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x1C 0x2dfaf6
    virtual int applyPRenderData(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x20 0x2e513a

    PRenderDataBillboardModel(); // 0x2e5cd4
    void deallocateBuffer(); // 0x2e2186
};
}}
