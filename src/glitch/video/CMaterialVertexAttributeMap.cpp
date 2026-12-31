// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <new>

namespace glitch { namespace video {

CMaterialVertexAttributeMap::CMaterialVertexAttributeMap(const boost::intrusive_ptr<CMaterialRenderer> &renderer) : m_unk_0(0), m_materialRenderer(renderer)
{
    for (boost::intrusive_ptr<CVertexAttributeMap> *map = getMaps(), *end = map + getCount(*renderer); map != end; ++map)
        new (map) boost::intrusive_ptr<CVertexAttributeMap>();
}

CMaterialVertexAttributeMap::~CMaterialVertexAttributeMap()
{
    for (boost::intrusive_ptr<CVertexAttributeMap> *map = getMaps(), *end = map + getCount(*m_materialRenderer); map != end; ++map)
        map->~intrusive_ptr();
}

boost::intrusive_ptr<CMaterialVertexAttributeMap> CMaterialVertexAttributeMap::allocate(const boost::intrusive_ptr<CMaterialRenderer> &renderer)
{
    return new (allocateBase(renderer)) CMaterialVertexAttributeMap(renderer);
}

boost::intrusive_ptr<CMaterialVertexAttributeMap> CMaterialVertexAttributeMap::allocate(const boost::intrusive_ptr<CMaterialRenderer> &renderer,
                                                                                         const boost::intrusive_ptr<const CVertexStreams> &streams)
{
    return new (allocateBase(renderer)) CMaterialVertexAttributeMap(renderer, streams);
}

CMaterialVertexAttributeMap *CMaterialVertexAttributeMap::allocateBase(const boost::intrusive_ptr<CMaterialRenderer> &renderer)
{
    return reinterpret_cast<CMaterialVertexAttributeMap *>(
        new char[sizeof(CMaterialVertexAttributeMap) + getCount(*renderer) * sizeof(boost::intrusive_ptr<CVertexAttributeMap>)]);
}

CMaterialVertexAttributeMap::CMaterialVertexAttributeMap(const boost::intrusive_ptr<CMaterialRenderer> &renderer, const boost::intrusive_ptr<const CVertexStreams> &streams)
    : m_unk_0(0), m_materialRenderer(renderer)
{
    for (boost::intrusive_ptr<CVertexAttributeMap> *map = getMaps(), *end = map + getCount(*renderer); map != end; ++map)
        new (map) boost::intrusive_ptr<CVertexAttributeMap>(new CVertexAttributeMap(streams));
}

void CMaterialVertexAttributeMap::set(unsigned char technique, unsigned char pass, const boost::intrusive_ptr<CVertexAttributeMap> &map)
{
    getMaps()[getIndex(technique, pass)] = map;
}

}}
