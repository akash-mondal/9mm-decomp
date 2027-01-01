#include "glitch/ps/PSConstants.h"
#include "glitch/core/SAllocator.h"
#include <map>

namespace glitch {

namespace video { struct IBatchBaker; }

std::map<unsigned int, video::IBatchBaker *, std::less<unsigned int>, core::SAllocator<std::pair<const unsigned int, video::IBatchBaker *> > > BakerMap;

}
