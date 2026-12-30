// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CDefaultSceneNodeFactory.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/SColor.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace scene {

unsigned int CDefaultSceneNodeFactory::getCreatableSceneNodeTypeCount() const
{
	return m_unk_8.size();
}

glitch::scene::E_SCENE_NODE_TYPE CDefaultSceneNodeFactory::getCreateableSceneNodeType(unsigned int idx) const
{
	if (idx<m_unk_8.size())
		return m_unk_8[idx].m_unk_0;
	else
		return ESNT_UNKNOWN;
}

const char *CDefaultSceneNodeFactory::getCreateableSceneNodeTypeName(unsigned int type) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
		if (m_unk_8[i].m_unk_0 == type)
			return m_unk_8[i].m_unk_4.c_str();

	return 0;
}

glitch::scene::ISceneNode *CDefaultSceneNodeFactory::addSceneNode(const char *typeName, glitch::scene::ISceneNode *parent)
{
	return addSceneNode( getTypeFromName(typeName), parent );
}

glitch::scene::E_SCENE_NODE_TYPE CDefaultSceneNodeFactory::getTypeFromName(const char *name) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
		if (m_unk_8[i].m_unk_4 == name)
			return m_unk_8[i].m_unk_0;

	return ESNT_UNKNOWN;
}

}}
