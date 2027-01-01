#include "glitch/scene/CMeshCache.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/core/binary_search_templates.h"

template int glitch::core::binary_search(const std::vector<glitch::scene::CMeshCache::MeshEntry, glitch::core::SAllocator<glitch::scene::CMeshCache::MeshEntry> > &, const glitch::scene::CMeshCache::MeshEntry &);
