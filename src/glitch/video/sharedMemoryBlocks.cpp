// The reference counters of the objects that are allocated in one block with their data.
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"

namespace glitch {

template<typename T0> void ISharedMemoryBlockHeader<T0>::drop() const
{
    if (--const_cast<ISharedMemoryBlockHeader<T0> *>(this)->m_unk_0 == 0)
        delete reinterpret_cast<const T0 *>(this);
}

template void ISharedMemoryBlockHeader<video::CMaterial>::drop() const;
template void ISharedMemoryBlockHeader<video::CMaterialRenderer>::drop() const;
template void ISharedMemoryBlockHeader<video::CMaterialVertexAttributeMap>::drop() const;
template void ISharedMemoryBlockHeader<video::CVertexStreams>::drop() const;

}
