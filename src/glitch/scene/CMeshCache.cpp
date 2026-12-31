// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CMeshCache.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/SAnimatedMesh.h"
#include "glitch/core/heapsort_templates.h"
#include "glitch/irrString.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace scene {
boost::intrusive_ptr<glitch::scene::IMesh> createTerrainMesh(const boost::intrusive_ptr<glitch::video::CImage> &, const boost::intrusive_ptr<glitch::video::CImage> &, const glitch::core::dimension2df &, float, glitch::video::IVideoDriver *, const glitch::core::dimension2di &, bool);
boost::intrusive_ptr<glitch::scene::IMesh> createHillPlaneMesh(unsigned int, glitch::video::IVideoDriver *, const glitch::core::dimension2df &, const glitch::core::dimension2d<unsigned int> &, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &, float, const glitch::core::dimension2df &, const glitch::core::dimension2df &);
boost::intrusive_ptr<glitch::scene::IMesh> createArrowMesh(unsigned int, glitch::video::IVideoDriver *, unsigned int, unsigned int, float, float, float, float, glitch::video::SColor, glitch::video::SColor);
boost::intrusive_ptr<glitch::scene::IMesh> createSphereMesh(unsigned int, glitch::video::IVideoDriver *, float, unsigned int, unsigned int);
}}

namespace glitch { namespace scene {

CMeshCache::MeshEntry &CMeshCache::MeshEntry::operator=(const MeshEntry &other)
{
	m_unk_0 = other.m_unk_0;
	m_referenceCounted = other.m_referenceCounted;
	return *this;
}


boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CMeshCache::addHillPlaneMesh(unsigned int vertexAttributes, const char *name, const glitch::core::dimension2df &tileSize, const glitch::core::dimension2d<unsigned int> &tileCount, const boost::intrusive_ptr<glitch::video::CMaterial> &material, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &attributeMap, float hillHeight, const glitch::core::dimension2df &countHills, const glitch::core::dimension2df &textureRepeatCount)
{
	if (!name)
		return 0;

	if (isMeshLoaded(name))
		return getMeshByFilename(name);

	boost::intrusive_ptr<IMesh> mesh = createHillPlaneMesh(vertexAttributes, m_videoDriver, tileSize, tileCount, material, attributeMap, hillHeight, countHills, textureRepeatCount);
	if (!mesh)
		return 0;

	SAnimatedMesh* animatedMesh = new SAnimatedMesh();
	if (!animatedMesh)
		return 0;

	if (mesh)
		animatedMesh->m_unk_20.push_back(mesh);
	animatedMesh->recalculateBoundingBox();

	addMesh(name, animatedMesh);
	return animatedMesh;
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CMeshCache::addTerrainMesh(const char *name, const boost::intrusive_ptr<glitch::video::CImage> &texture, const boost::intrusive_ptr<glitch::video::CImage> &heightmap, const glitch::core::dimension2df &stretchSize, float maxHeight, const glitch::core::dimension2di &defaultVertexBlockSize)
{
	if (!name)
		return 0;

	if (isMeshLoaded(name))
		return getMeshByFilename(name);

	boost::intrusive_ptr<IMesh> mesh = createTerrainMesh(texture, heightmap, stretchSize, maxHeight, m_videoDriver, defaultVertexBlockSize, false);
	if (!mesh)
		return 0;

	SAnimatedMesh* animatedMesh = new SAnimatedMesh();
	if (!animatedMesh)
		return 0;

	if (mesh)
		animatedMesh->m_unk_20.push_back(mesh);
	animatedMesh->recalculateBoundingBox();

	addMesh(name, animatedMesh);
	return animatedMesh;
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CMeshCache::addArrowMesh(unsigned int vertexAttributes, const char *name, glitch::video::SColor vtxColor0, glitch::video::SColor vtxColor1, unsigned int tesselationCylinder, unsigned int tesselationCone, float height, float cylinderHeight, float width0, float width1)
{
	if (!name)
		return 0;

	if (isMeshLoaded(name))
		return getMeshByFilename(name);

	boost::intrusive_ptr<IMesh> mesh = createArrowMesh(vertexAttributes, m_videoDriver, tesselationCylinder, tesselationCone, height, cylinderHeight, width0, width1, vtxColor0, vtxColor1);
	if (!mesh)
		return 0;

	SAnimatedMesh* animatedMesh = new SAnimatedMesh();
	if (!animatedMesh)
		return 0;

	if (mesh)
		animatedMesh->m_unk_20.push_back(mesh);
	animatedMesh->recalculateBoundingBox();

	addMesh(name, animatedMesh);
	return animatedMesh;
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CMeshCache::addSphereMesh(unsigned int vertexAttributes, const char *name, float radius, unsigned int polyCountX, unsigned int polyCountY)
{
	if (!name)
		return 0;

	if (isMeshLoaded(name))
		return getMeshByFilename(name);

	boost::intrusive_ptr<IMesh> mesh = createSphereMesh(vertexAttributes, m_videoDriver, radius, polyCountX, polyCountY);
	if (!mesh)
		return 0;

	SAnimatedMesh* animatedMesh = new SAnimatedMesh();
	if (!animatedMesh)
		return 0;

	if (mesh)
		animatedMesh->m_unk_20.push_back(mesh);
	animatedMesh->recalculateBoundingBox();

	addMesh(name, animatedMesh);
	return animatedMesh;
}

void CMeshCache::removeMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &mesh)
{
	if ( !mesh )
		return;
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted && m_unk_8[i].m_referenceCounted->getMesh(0) == mesh)
		{
			m_unk_8.erase(m_unk_8.begin() + i);
			return;
		}
	}
}

int CMeshCache::getMeshIndex(const boost::intrusive_ptr<const glitch::scene::IMesh> &mesh) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted && m_unk_8[i].m_referenceCounted->getMesh(0) == mesh)
			return (int)i;
	}

	return -1;
}

const char *CMeshCache::getMeshFilename(const boost::intrusive_ptr<const glitch::scene::IMesh> &mesh) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted && m_unk_8[i].m_referenceCounted->getMesh(0) == mesh)
			return m_unk_8[i].m_unk_0.c_str(); 
	}

	return 0;
}

bool CMeshCache::setMeshFilename(const boost::intrusive_ptr<const glitch::scene::IMesh> &mesh, const char *filename)
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted && m_unk_8[i].m_referenceCounted->getMesh(0) == mesh)
		{
			m_unk_8[i].m_unk_0 = filename;
			if (m_unk_8.size() > 1) core::heapsort(&m_unk_8[0], m_unk_8.size());
			return true;
		}
	}

	return false;
}

void CMeshCache::addMesh(const char *filename, const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &mesh)
{
	MeshEntry e;
	e.m_referenceCounted = mesh;
	e.m_unk_0 = filename;
	for (unsigned int i = 0; i < e.m_unk_0.size(); ++i) {
		unsigned char c = static_cast<unsigned char>(e.m_unk_0[i]);
		e.m_unk_0[i] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 0x20) : static_cast<char>(c);
	}

	m_unk_8.push_back(e);
}

bool CMeshCache::setMeshFilename(unsigned int index, const char *filename)
{
	if (index >= m_unk_8.size())
		return false;

	m_unk_8[index].m_unk_0 = filename;
	if (m_unk_8.size() > 1) core::heapsort(&m_unk_8[0], m_unk_8.size());
	return true;
}

bool CMeshCache::setMeshFilename(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &mesh, const char *filename)
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted == mesh)
		{
			m_unk_8[i].m_unk_0 = filename;
			if (m_unk_8.size() > 1) core::heapsort(&m_unk_8[0], m_unk_8.size());
			return true;
		}
	}

	return false;
}

bool CMeshCache::isMeshLoaded(const char *filename)
{
	return getMeshByFilename(filename) != 0;
}

void CMeshCache::clear()
{
	m_unk_8.clear();
}

CMeshCache::~CMeshCache()
{
	clear();
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CMeshCache::getMeshByFilename(const char *filename)
{
	MeshEntry e;
	e.m_unk_0 = filename;
	for (unsigned int i = 0; i < e.m_unk_0.size(); ++i) {
		unsigned char c = static_cast<unsigned char>(e.m_unk_0[i]);
		e.m_unk_0[i] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 0x20) : static_cast<char>(c);
	}
	int id = core::binary_search(m_unk_8, e);
	return (id != -1) ? m_unk_8[id].m_referenceCounted : 0;
}

void CMeshCache::removeMesh(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &mesh)
{
	if ( !mesh )
		return;
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted == mesh)
		{
			m_unk_8.erase(m_unk_8.begin() + i);
			return;
		}
	}
}

CMeshCache::CMeshCache(glitch::video::IVideoDriver *driver)
: m_videoDriver(driver)
{
}

void CMeshCache::clearUnusedMeshes()
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted->m_refCounter == 1)
		{
			m_unk_8.erase(m_unk_8.begin() + i);
			--i;
		}
	}
}

const char *CMeshCache::getMeshFilename(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &mesh) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted == mesh)
			return m_unk_8[i].m_unk_0.c_str();
	}

	return 0;
}

int CMeshCache::getMeshIndex(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &mesh) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
		if (m_unk_8[i].m_referenceCounted == mesh)
			return (int)i;

	return -1;
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CMeshCache::getMeshByIndex(unsigned int number)
{
	if (number >= m_unk_8.size())
		return 0;

	return m_unk_8[number].m_referenceCounted;
}

const char *CMeshCache::getMeshFilename(unsigned int number) const
{
	if (number >= m_unk_8.size())
		return 0;

	return m_unk_8[number].m_unk_0.c_str();
}

unsigned int CMeshCache::getMeshCount() const
{
	return m_unk_8.size();
}

}}

boost::intrusive_ptr<glitch::scene::IMesh> glitch::scene::SAnimatedMesh::clone() const {
    boost::intrusive_ptr<glitch::scene::IMesh> result(new glitch::scene::SAnimatedMesh(boost::intrusive_ptr<glitch::scene::IMesh>(), getMeshType()), true);
    glitch::scene::SAnimatedMesh* copy = static_cast<glitch::scene::SAnimatedMesh*>(result.get());
    copy->m_boundingBox = m_boundingBox;
    copy->m_unk_20 = m_unk_20;
    return result;
}
