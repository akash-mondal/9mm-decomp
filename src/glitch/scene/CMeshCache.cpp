// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CMeshCache.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/IMesh.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace core { template<typename M0> void heapsort(M0 *, int); }}

namespace glitch { namespace scene {

void CMeshCache::addMesh(const char *filename, const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &mesh)
{
	mesh->grab();

	MeshEntry e;
	e.m_referenceCounted = mesh;
	e.m_unk_0 = filename;
	core::makeLower(e.m_unk_0);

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
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
		m_unk_8[i].m_referenceCounted->drop();

	m_unk_8.clear();
}

CMeshCache::~CMeshCache()
{
	clear();
}

void CMeshCache::removeMesh(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &mesh)
{
	if ( !mesh )
		return;
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
	{
		if (m_unk_8[i].m_referenceCounted == mesh)
		{
			m_unk_8[i].m_referenceCounted->drop();
			m_unk_8.erase(m_unk_8.begin() + i);
			return;
		}
	}
}

const char *CMeshCache::getMeshFilename(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &mesh) const
{
	if(!mesh)
		return 0;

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
