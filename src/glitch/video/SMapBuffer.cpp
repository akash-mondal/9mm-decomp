#include "glitch/video/detail/SMapBufferBase.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video { namespace detail {

// the members are in the header
template SMapBufferBase<E_BUFFER_MAP_ACCESS, (E_BUFFER_MAP_ACCESS)4>::SMapBufferBase(const boost::intrusive_ptr<IBuffer> &, E_BUFFER_MAP_ACCESS);
template SMapBufferBase<E_BUFFER_MAP_ACCESS, (E_BUFFER_MAP_ACCESS)4>::~SMapBufferBase();
template void SMapBufferBase<E_BUFFER_MAP_ACCESS, (E_BUFFER_MAP_ACCESS)4>::reset(const boost::intrusive_ptr<IBuffer> &, E_BUFFER_MAP_ACCESS);
template SMapBufferBase<E_BUFFER_READ_MAP_ACCESS, (E_BUFFER_READ_MAP_ACCESS)1>::~SMapBufferBase();

}}}
