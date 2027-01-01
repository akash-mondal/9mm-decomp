// The pools of matrices and boxes (boost).
#include "glitch/core/SAlignedMalloc.h"
#include "glitch/core/aabbox3d.h"
#include <boost/pool/object_pool.hpp>

template bool boost::pool<glitch::core::SAlignedMalloc<4> >::purge_memory();
template bool boost::pool<glitch::core::SAllocator<glitch::core::aabbox3df, (glitch::memory::E_MEMORY_HINT)0> >::purge_memory();
template boost::object_pool<glitch::core::aabbox3df, glitch::core::SAllocator<glitch::core::aabbox3df, (glitch::memory::E_MEMORY_HINT)0> >::~object_pool();
