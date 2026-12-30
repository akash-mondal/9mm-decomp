// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CTerrainSceneNode.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/IReadFile.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/os/Printer.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"

namespace glitch { namespace scene {

CTerrainSceneNode::~CTerrainSceneNode()
{
		delete [] m_terrainData.m_unk_78;


	}

void CTerrainSceneNode::setScale(const glitch::core::vector3df &scale)
{
		m_terrainData.m_unk_2C = scale;
		applyTransformation();
		m_unk_1A7 = true;
	}

void CTerrainSceneNode::setRotation(const glitch::core::quaternion &rotation)
{
		m_terrainData.m_quaternion = rotation;
		applyTransformation();
		m_unk_1A7 = true;
	}

void CTerrainSceneNode::setPosition(const glitch::core::vector3df &newpos)
{
		m_terrainData.m_unk_4 = newpos;
		applyTransformation();
		m_unk_1A7 = true;
	}

void CTerrainSceneNode::calculateDistanceThresholds(bool scalechanged)
{
		// Only update the LODDistanceThreshold if it's not manually changed
		if (!m_unk_1A5)
		{
			m_terrainData.m_unk_6C.resize(0);
			// Determine new distance threshold for determining what LOD to draw patches at
			m_terrainData.m_unk_6C.reserve(m_terrainData.m_unk_50);

			const double size = m_terrainData.m_unk_44 * m_terrainData.m_unk_44 *
					m_terrainData.m_unk_2C.X * m_terrainData.m_unk_2C.Z;
			for (int i=0; i<m_terrainData.m_unk_50; ++i)
			{
				m_terrainData.m_unk_6C.push_back(size * ((i+1+ i / 2) * (i+1+ i / 2)));
			}
		}
	}

void CTerrainSceneNode::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
		ISceneNode::serializeAttributes(out, options);

		out->addString("Heightmap", m_heightmap.c_str());
		out->addFloat("TextureScale1", m_textureScale1);
		out->addFloat("TextureScale2", m_textureScale2);
	}

const glitch::core::aabbox3df &CTerrainSceneNode::getBoundingBox() const
{
		return m_terrainData.m_unk_54;
	}

}}



bool glitch::scene::CTerrainSceneNode::onRegisterSceneNode()
{
    if (m_sceneManager->m_cameraSceneNode) {
        preRenderLODCalculations();
        preRenderIndicesCalculations();
        m_unk_1A7 = 0;
    }
    return 1;
}
