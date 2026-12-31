// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CTerrainSceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/video/CImage.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/irrEnums.h"
#include <stdio.h>
#include <string.h>
#include "glitch/video/ITexture.h"

namespace glitch { namespace core {
extern glitch::core::matrix4 IdentityMatrix;
}}

namespace glitch { namespace scene {

namespace
{
	const unsigned int TEX_COORD0_BIT = 1 << video::EVA_TEX_COORD0;
	const unsigned int TEX_COORD1_BIT = 1 << video::EVA_TEX_COORD1;
	const unsigned int ALL_TEX_COORD_BITS = 0x1fffe;
	const unsigned int NORMAL_BIT = 1 << video::EVA_NORMAL;
	const unsigned int COLOR0_BIT = 1 << video::EVA_COLOR0;

	const video::E_BUFFER_MAP_ACCESS MAP_WRITE = video::EBMA_2;
	const video::E_BUFFER_MAP_ACCESS MAP_READ_WRITE = video::EBMA_3;
}

// the interface of Irrlicht's CTerrainTriangleSelector
struct ITerrainTriangleSelector : ITriangleSelector
{
	virtual void setTriangleData(CTerrainSceneNode *node, int lod) = 0;
};

static inline unsigned int getIndexTypeSize(video::E_INDEX_TYPE type)
{
	static const int sizes[] = { 1, 2, 4 };
	return sizes[type];
}

typedef video::SVertexStream::SMapBuffer<core::vector3df> Vector3Stream;
typedef video::SVertexStream::SMapBuffer<core::vector2df> Vector2Stream;
typedef video::SVertexStream::SMapBuffer<video::SColor> ColorStream;

static inline const unsigned char *getVertexData(const video::SVertexStream &stream)
{
	return reinterpret_cast<const unsigned char *>(stream.m_unk_0->m_vertex) + stream.m_unk_4;
}

static inline video::SVertexStream &getPositions(const boost::intrusive_ptr<video::CVertexStreams> &streams)
{
	return streams->getStreams()[0];
}

// reads the vertices that the buffer keeps in main memory, without mapping it
struct SVertexData
{
	SVertexData(const video::SVertexStream *stream, const unsigned char *data) : m_stream(stream), m_data(data) {}
	~SVertexData() {} // nothing to unmap

	const video::SVertexStream *m_stream;
	const unsigned char *m_data;
};

template<typename T>
struct SVertexReader : SVertexData
{
	SVertexReader(const video::SVertexStream &stream) : SVertexData(&stream, getVertexData(stream)) {}

	const T &operator[](unsigned int index) const { return *reinterpret_cast<const T *>(m_data + m_stream->m_unk_E * index); }
};

template<typename INDEX_TYPE>
void CTerrainSceneNode::preRenderIndicesCalculationsDirect(INDEX_TYPE *buffer)
{
	m_unk_1A0 = 0;

	// Then generate the indices for all patches that are visible.
	for (int i = 0; i < m_terrainData.m_unk_4C; ++i)
	{
		for (int j = 0; j < m_terrainData.m_unk_4C; ++j)
		{
			const int index = i * m_terrainData.m_unk_4C + j;
			if (m_terrainData.m_unk_78[index].m_currentLOD >= 0)
			{
				int x = 0;
				int z = 0;

				// calculate the step we take this patch, based on the patches current LOD
				const int step = 1 << m_terrainData.m_unk_78[index].m_currentLOD;

				// Loop through patch and generate indices
				while (z < m_terrainData.m_unk_48)
				{
					const int index11 = getIndex(j, i, index, x, z);
					const int index21 = getIndex(j, i, index, x + step, z);
					const int index22 = getIndex(j, i, index, x + step, z + step);
					const int index12 = getIndex(j, i, index, x, z + step);

					buffer[m_unk_1A0++] = index12;
					buffer[m_unk_1A0++] = index11;
					buffer[m_unk_1A0++] = index22;
					buffer[m_unk_1A0++] = index22;
					buffer[m_unk_1A0++] = index11;
					buffer[m_unk_1A0++] = index21;

					// increment index position horizontally
					x += step;

					// we've hit an edge
					if (x >= m_terrainData.m_unk_48)
					{
						x = 0;
						z += step;
					}
				}
			}
		}
	}

	if (m_unk_1A4 && m_triangleSelector)
		static_cast<ITerrainTriangleSelector *>(m_triangleSelector)->setTriangleData(this, -1);
}

float CTerrainSceneNode::getHeight(float x, float z) const
{
	if (!m_mesh->getMeshBufferCount())
		return 0;

	float height = -999999.9f;

	core::matrix4 rotMatrix(core::matrix4::EM4CONST_IDENTITY);
	rotMatrix = m_terrainData.m_quaternion.getMatrix();
	core::vector3df pos(x, 0.0f, z);
	rotMatrix.rotateVect(pos);
	pos -= m_terrainData.m_unk_4;
	pos /= m_terrainData.m_unk_2C;

	const int X = core::floor32(pos.X);
	const int Z = core::floor32(pos.Z);
	const int size = m_terrainData.m_unk_0;

	if (X >= 0 && X < size - 1 && Z >= 0 && Z < size - 1)
	{
		const SVertexReader<core::vector3df> positions(m_mesh->getMeshBuffer(0)->m_unk_8->getStreams()[0]);
		const core::vector3df &a = positions[X * size + Z];
		const core::vector3df &b = positions[(X + 1) * size + Z];
		const core::vector3df &c = positions[X * size + (Z + 1)];
		const core::vector3df &d = positions[(X + 1) * size + (Z + 1)];

		// offset from integer position
		const float offsetX = pos.X - X;
		const float offsetZ = pos.Z - Z;

		if (offsetX > offsetZ)
			height = a.Y + (d.Y - b.Y) * offsetZ + (b.Y - a.Y) * offsetX;
		else
			height = a.Y + (d.Y - c.Y) * offsetX + (c.Y - a.Y) * offsetZ;

		height *= m_terrainData.m_unk_2C.Y;
		height += m_terrainData.m_unk_4.Y;
	}

	return height;
}

int CTerrainSceneNode::getCurrentLODOfPatches(std::vector<int, core::SAllocator<int> > &LODs) const
{
	LODs.clear();

	const int count = m_terrainData.m_unk_4C * m_terrainData.m_unk_4C;
	for (int numLODs = 0; numLODs < count; ++numLODs)
		LODs.push_back(m_terrainData.m_unk_78[numLODs].m_currentLOD);

	return LODs.size();
}

void CTerrainSceneNode::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
		core::stringc newHeightmap = in->getString("Heightmap");
		float tcoordScale1 = in->getFloat("TextureScale1");
		float tcoordScale2 = in->getFloat("TextureScale2");

		// set possible new heightmap

		if (newHeightmap.size() != 0 && newHeightmap != m_heightmap)
		{
			io::IReadFile* file = m_heightmap_1DC->createAndOpenFile(newHeightmap.c_str());
			if (file)
			{
				loadHeightMap(file, video::SColor(255,255,255,255), 0);
				file->drop();
			}
			else
				os::Printer::log("could not open heightmap", newHeightmap.c_str(), ELOGL_1);
		}

		// set possible new scale

		if (core::equals(tcoordScale1, 0.f))
			tcoordScale1 = 1.0f;

		if (core::equals(tcoordScale2, 0.f))
			tcoordScale2 = 1.0f;

		if (!core::equals(tcoordScale1, m_textureScale1) ||
			!core::equals(tcoordScale2, m_textureScale2))
		{
			scaleTexture(tcoordScale1, tcoordScale2);
		}

		ISceneNode::deserializeAttributes(in, options);
	}

glitch::scene::CTerrainSceneNode *CTerrainSceneNode::clone(glitch::scene::ISceneNode *newParent)
{
	if (!newParent)
		newParent = m_parent;

	CTerrainSceneNode* nb = new CTerrainSceneNode(m_heightmap_1DC, m_id, m_meshBuffer->m_unk_8->m_unk_4,
		4, ETPS_17, getPosition(), getRotation(), getScale());

	nb->cloneMembers(this);

	io::IReadFile* file = m_heightmap_1DC->createAndOpenFile(m_heightmap.c_str());
	if (file)
	{
		nb->loadHeightMap(file, video::SColor(255,255,255,255), 0);
		file->drop();
	}

	nb->scaleTexture(m_textureScale1, m_textureScale2);

	for (unsigned int m = 0; m < m_mesh->getMeshBufferCount(); ++m)
	{
		if (nb->m_mesh->getMeshBufferCount() > m &&
			nb->m_mesh->getMeshBuffer(m) &&
			m_mesh->getMeshBuffer(m))
		{
			nb->m_mesh->setMaterial(m, m_mesh->getMaterial(m), m_mesh->getMaterialVertexAttributeMap(m));
		}
	}

	if (newParent)
	{
		nb->addChild(newParent);
		nb->drop();
	}
	return nb;
}

bool CTerrainSceneNode::loadHeightMap(glitch::io::IReadFile *file, glitch::video::SColor vertexColor, int smoothFactor)
{
	if (!file)
		return false;

	const unsigned int startTime = os::Timer::getRealTime();
	video::IVideoDriver* driver = m_sceneManager->m_unk_14;
	boost::intrusive_ptr<video::CImage> heightMap = driver->m_textureManager->createImageFromFile(file);

	if (!heightMap)
	{
		os::Printer::log("Unable to load heightmap.", ELOGL_1);
		return false;
	}

	m_heightmap = file->getFileName();

	// Get the dimension of the heightmap data
	m_terrainData.m_unk_0 = heightMap->m_unk_10.Width;

	switch (m_terrainData.m_unk_44)
	{
		case 9:
			if (m_terrainData.m_unk_50 > 3)
				m_terrainData.m_unk_50 = 3;
		break;
		case 17:
			if (m_terrainData.m_unk_50 > 4)
				m_terrainData.m_unk_50 = 4;
		break;
		case 33:
			if (m_terrainData.m_unk_50 > 5)
				m_terrainData.m_unk_50 = 5;
		break;
		case 65:
			if (m_terrainData.m_unk_50 > 6)
				m_terrainData.m_unk_50 = 6;
		break;
		case 129:
			if (m_terrainData.m_unk_50 > 7)
				m_terrainData.m_unk_50 = 7;
		break;
	}

	// --- Generate vertex data from heightmap ----
	const unsigned int numVertices = m_terrainData.m_unk_0 * m_terrainData.m_unk_0;

	boost::intrusive_ptr<CMeshBuffer> mb = m_mesh->getMeshBuffer(0);
	boost::intrusive_ptr<video::CVertexStreams> streams = mb->m_unk_8;
	boost::intrusive_ptr<video::IBuffer> buffer = getPositions(streams).m_unk_0;
	boost::intrusive_ptr<video::CVertexStreams> renderStreams = m_meshBuffer->m_unk_8;
	boost::intrusive_ptr<video::IBuffer> renderBuffer = getPositions(renderStreams).m_unk_0;

	if (!buffer)
	{
		buffer = driver->createBuffer(video::EBT_0, video::EBU_4, 0, 0, true);
		streams->setupStreams(buffer, 0xffffffff);
		renderBuffer = driver->createBuffer(video::EBT_0, video::EBU_4, 0, 0, true);
		renderStreams->setupStreams(renderBuffer, 0xffffffff);
	}

	const unsigned int size = getPositions(streams).m_unk_E * numVertices;
	buffer->reset(size, new unsigned char[size], true);
	streams->m_data = numVertices;
	renderBuffer->reset(size, new unsigned char[size], true);
	renderStreams->m_data = numVertices;

	boost::intrusive_ptr<video::IBuffer> indexBuffer = m_meshBuffer->m_primitiveStream.m_buffer;
	if (!indexBuffer)
	{
		indexBuffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), video::EBU_4, 0, 0, true);
		m_meshBuffer->m_primitiveStream = video::CPrimitiveStream(indexBuffer, 0, 0, 0, 0, video::EIT_16BIT, video::EPT_TRIANGLES);
	}

	{
		const unsigned int attributes = streams->m_unk_4;

		Vector3Stream positions(getPositions(streams), MAP_WRITE);
		Vector2Stream texCoords;
		if (attributes & TEX_COORD0_BIT)
			texCoords.reset(*streams->getStream(video::EVA_TEX_COORD0, &streams->getStreams()[1], streams->m_unk_10), MAP_WRITE);
		Vector2Stream texCoords2;
		if (attributes & TEX_COORD1_BIT)
			texCoords2.reset(*streams->getStream(video::EVA_TEX_COORD1, &streams->getStreams()[2], streams->m_unk_10), MAP_WRITE);
		Vector3Stream normals;
		if (attributes & NORMAL_BIT)
			normals.reset(*streams->getStream(video::EVA_NORMAL, &streams->getStreams()[1] + streams->m_unk_C, streams->m_unk_10), MAP_WRITE);
		ColorStream colors;
		if (attributes & COLOR0_BIT)
			colors.reset(*streams->getStream(video::EVA_COLOR0, &streams->getStreams()[1] + streams->m_unk_C, streams->m_unk_10), MAP_WRITE);

		// Read the heightmap to get the vertex data
		// Apply positions changes, scaling changes
		const float tdSize = 1.0f/(float)(m_terrainData.m_unk_0-1);
		int index = 0;
		float fx=0.f;
		float fx2=0.f;
		for (int x = 0; x < m_terrainData.m_unk_0; ++x)
		{
			float fz2=0.f;
			float fz=0.f;
			for (int z = 0; z < m_terrainData.m_unk_0; ++z, ++index)
			{
				positions[index] = core::vector3df(fx, heightMap->getPixel(m_terrainData.m_unk_0-x,z).getLuminance(), fz);

				if (attributes & (TEX_COORD0_BIT | TEX_COORD1_BIT))
				{
					texCoords[index] = core::vector2df(1.f-fx2, fz2);
					if (texCoords2.isMapped())
						texCoords2[index] = core::vector2df(1.f-fx2, fz2);
				}

				if (normals.isMapped())
					normals[index] = core::vector3df(0.0f, 1.0f, 0.0f);

				if (colors.isMapped())
					colors[index] = vertexColor;

				++fz;
				fz2 += tdSize;
			}
			++fx;
			fx2 += tdSize;
		}
	}

	// drop heightMap, no longer needed
	heightMap = 0;

	smoothTerrain(mb, smoothFactor);

	// calculate smooth normals for the vertices
	calculateNormals(mb);

	// We copy the data to the renderBuffer, after the normals have been calculated.
	{
		const SVertexReader<core::vector3df> positions = SVertexReader<core::vector3df>(getPositions(streams));
		Vector3Stream renderPositions(getPositions(renderStreams), MAP_WRITE);
		memcpy(renderPositions.m_unk_4, getVertexData(getPositions(streams)), size);

		for (unsigned int i = 0; i < numVertices; ++i)
			renderPositions[i] = positions[i] * m_terrainData.m_unk_2C + m_terrainData.m_unk_4;
	}

	// calculate all the necessary data for the patches and the terrain
	calculateDistanceThresholds();
	createPatches();
	calculatePatchData();

	// set the default rotation pivot point to the terrain nodes center
	m_terrainData.m_unk_20 = m_terrainData.m_unk_38;

	// Rotate the vertices of the terrain by the rotation
	// specified. Must be done after calculating the terrain data,
	// so we know what the current center of the terrain is.
	setRotation(m_terrainData.m_quaternion);

	// Pre-allocate memory for indices
	const unsigned long indexCount = m_terrainData.m_unk_4C * m_terrainData.m_unk_4C * 6 *
		m_terrainData.m_unk_48 * m_terrainData.m_unk_48;
	const video::E_INDEX_TYPE indexType = numVertices < 65535 ? video::EIT_16BIT : video::EIT_32BIT;
	const unsigned int indexSize = indexCount * getIndexTypeSize(indexType);
	indexBuffer->reset(indexSize, new unsigned char[indexSize], true);

	video::CPrimitiveStream &primitives = m_meshBuffer->m_primitiveStream;
	primitives.m_unk_14 = indexType;
	primitives.m_unk_8 = indexCount;
	primitives.m_unk_C = 0;
	primitives.m_unk_10 = numVertices;

	const unsigned int endTime = os::Timer::getRealTime();

	char tmp[255];
	snprintf(tmp, 255, "Generated terrain data (%dx%d) in %.4f seconds",
		m_terrainData.m_unk_0, m_terrainData.m_unk_0, (endTime - startTime) / 1000.0f );
	os::Printer::log(tmp, ELOGL_1);

	return true;
}

void CTerrainSceneNode::smoothTerrain(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &mb, int smoothFactor)
{
	Vector3Stream positions(mb->m_unk_8->getStreams()[0], MAP_READ_WRITE);

	for (int run = 0; run < smoothFactor; ++run)
	{
		int yd = m_terrainData.m_unk_0;
		for (int y = 1; y < m_terrainData.m_unk_0 - 1; ++y)
		{
			for (int x = 1; x < m_terrainData.m_unk_0 - 1; ++x)
			{
				positions[x + yd].Y =
					(positions[x-1 + yd].Y +
					positions[x+1 + yd].Y +
					positions[x   + yd - m_terrainData.m_unk_0].Y +
					positions[x   + yd - m_terrainData.m_unk_0].Y) * 0.25f;
			}
			yd += m_terrainData.m_unk_0;
		}
	}
}

void CTerrainSceneNode::calculateNormals(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &mb)
{
		if (!(mb->m_unk_8->m_unk_4 & NORMAL_BIT))
			return;

		Vector3Stream positions(mb->m_unk_8->getStreams()[0], MAP_READ_WRITE);
		Vector3Stream normals(mb->m_unk_8->getStreams()[static_cast<unsigned char>(mb->m_unk_8->m_unk_C + 1)], MAP_READ_WRITE);

		int count;
		core::vector3df a, b, c, t;

		for (int x=0; x<m_terrainData.m_unk_0; ++x)
		{
			for (int z=0; z<m_terrainData.m_unk_0; ++z)
			{
				count = 0;
				core::vector3df normal;

				// top left
				if (x>0 && z>0)
				{
					a = positions[(x-1)*m_terrainData.m_unk_0+z-1];
					b = positions[(x-1)*m_terrainData.m_unk_0+z];
					c = positions[x*m_terrainData.m_unk_0+z];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					a = positions[(x-1)*m_terrainData.m_unk_0+z-1];
					b = positions[x*m_terrainData.m_unk_0+z-1];
					c = positions[x*m_terrainData.m_unk_0+z];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					count += 2;
				}

				// top right
				if (x>0 && z<m_terrainData.m_unk_0-1)
				{
					a = positions[(x-1)*m_terrainData.m_unk_0+z];
					b = positions[(x-1)*m_terrainData.m_unk_0+z+1];
					c = positions[x*m_terrainData.m_unk_0+z+1];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					a = positions[(x-1)*m_terrainData.m_unk_0+z];
					b = positions[x*m_terrainData.m_unk_0+z+1];
					c = positions[x*m_terrainData.m_unk_0+z];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					count += 2;
				}

				// bottom right
				if (x<m_terrainData.m_unk_0-1 && z<m_terrainData.m_unk_0-1)
				{
					a = positions[x*m_terrainData.m_unk_0+z+1];
					b = positions[x*m_terrainData.m_unk_0+z];
					c = positions[(x+1)*m_terrainData.m_unk_0+z+1];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					a = positions[x*m_terrainData.m_unk_0+z+1];
					b = positions[(x+1)*m_terrainData.m_unk_0+z+1];
					c = positions[(x+1)*m_terrainData.m_unk_0+z];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					count += 2;
				}

				// bottom left
				if (x<m_terrainData.m_unk_0-1 && z>0)
				{
					a = positions[x*m_terrainData.m_unk_0+z-1];
					b = positions[x*m_terrainData.m_unk_0+z];
					c = positions[(x+1)*m_terrainData.m_unk_0+z];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					a = positions[x*m_terrainData.m_unk_0+z-1];
					b = positions[(x+1)*m_terrainData.m_unk_0+z];
					c = positions[(x+1)*m_terrainData.m_unk_0+z-1];
					b -= a;
					c -= a;
					t = c.crossProduct(b);
					t.normalize();
					normal += t;

					count += 2;
				}

				if (count != 0)
				{
					normal.normalize();
				}
				else
				{
					normal.set( 0.0f, 1.0f, 0.0f );
				}

				normals[x * m_terrainData.m_unk_0 + z] = normal;
			}
		}
	}

CTerrainSceneNode::CTerrainSceneNode(const boost::intrusive_ptr<glitch::io::IFileSystem> &fs, int id, unsigned int vertexAttributes, int maxLOD, glitch::scene::E_TERRAIN_PATCH_SIZE patchSize, const glitch::core::vector3df &position, const glitch::core::quaternion &rotation, const glitch::core::vector3df &scale)
: ISceneNode(id, position, rotation, scale),
	m_terrainData(patchSize, maxLOD, position, rotation, scale),
	m_mesh(new CMesh()), m_meshBuffer(0), m_unk_19C(0), m_unk_1A0(0), m_unk_1A4(false),
	m_unk_1A5(false), m_unk_1A6(true), m_unk_1A7(false),
	m_unk_1A8(-99999.9f, -99999.9f, -99999.9f), m_unk_1B4(-99999.9f, -99999.9f, -99999.9f),
	m_unk_1C4(10.0f), m_unk_1C8(1.0f), m_unk_1CC(0.1f),
	m_textureScale1(1.0f), m_textureScale2(1.0f), m_heightmap_1DC(fs)
{
	boost::intrusive_ptr<CMeshBuffer> mb(new CMeshBuffer(vertexAttributes,
		video::CPrimitiveStream(), false));
	m_mesh->addMeshBuffer(mb, 0, 0);

	m_meshBuffer = new CMeshBuffer(vertexAttributes,
		video::CPrimitiveStream(), false);

	setAutomaticCulling(ECT_FALSE);
}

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

void CTerrainSceneNode::applyTransformation()
{
	if (!m_mesh->getMeshBufferCount())
		return;

	core::matrix4 rotMatrix(core::matrix4::EM4CONST_IDENTITY);
	rotMatrix = m_terrainData.m_quaternion.getMatrix();

	Vector3Stream renderPositions(m_meshBuffer->m_unk_8->getStreams()[0], MAP_WRITE);

	const SVertexReader<core::vector3df> positions(m_mesh->getMeshBuffer(0)->m_unk_8->getStreams()[0]);

	const core::vector3df offset = m_terrainData.m_unk_4 - m_terrainData.m_unk_20;
	const unsigned int vtxCount = m_mesh->getMeshBuffer(0)->m_unk_8->m_data;

	for (unsigned int i = 0; i != vtxCount; ++i)
	{
		core::vector3df position = positions[i] * m_terrainData.m_unk_2C + offset;
		rotMatrix.inverseRotateVect(position);
		renderPositions[i] = position + m_terrainData.m_unk_20;
	}

	calculateDistanceThresholds(true);
	calculatePatchData();
}

void CTerrainSceneNode::scaleTexture(float resolution, float resolution2)
{
	if (!(m_meshBuffer->m_unk_8->m_unk_4 & ALL_TEX_COORD_BITS))
		return;

	m_textureScale1 = resolution;
	m_textureScale2 = resolution2;

	Vector2Stream texCoords(m_meshBuffer->m_unk_8->getStreams()[1], MAP_WRITE);
	Vector2Stream texCoords2;
	if (m_meshBuffer->m_unk_8->m_unk_4 & TEX_COORD1_BIT)
		texCoords2.reset(m_meshBuffer->m_unk_8->getStreams()[2], MAP_WRITE);

	const float resBySize = resolution / (float)(m_terrainData.m_unk_0-1);
	const float res2BySize = resolution2 / (float)(m_terrainData.m_unk_0-1);
	unsigned int index = 0;
	float xval = 0.f;
	float x2val = 0.f;
	for (int x=0; x<m_terrainData.m_unk_0; ++x)
	{
		float zval=0.f;
		float z2val=0.f;
		for (int z=0; z<m_terrainData.m_unk_0; ++z)
		{
			texCoords[index] = core::vector2df(1.f-xval, zval);

			if (texCoords2.isMapped())
			{
				if ( resolution2 == 0 )
				{
					texCoords2[index] = core::vector2df(1.f-xval, zval);
				}
				else
				{
					texCoords2[index] = core::vector2df(1.f-x2val, z2val);
				}
			}

			++index;
			zval += resBySize;
			z2val += res2BySize;
		}
		xval += resBySize;
		x2val += res2BySize;
	}
}

void CTerrainSceneNode::calculatePatchData()
{
		// Reset the Terrains Bounding Box for re-calculation
		m_terrainData.m_unk_54 = core::aabbox3df(999999.9f, 999999.9f, 999999.9f, -999999.9f, -999999.9f, -999999.9f);

		video::SVertexStream::SMapBuffer<const core::vector3df> positions(m_meshBuffer->m_unk_8->getStreams()[0], video::EBRMA_0);

		for( int x = 0; x < m_terrainData.m_unk_4C; ++x )
		{
			for( int z = 0; z < m_terrainData.m_unk_4C; ++z )
			{
				const int index = x * m_terrainData.m_unk_4C + z;
				m_terrainData.m_unk_78[index].m_currentLOD = 0;

				// For each patch, calculate the bounding box (mins and maxes)
				m_terrainData.m_unk_78[index].m_boundingBox = core::aabbox3df(1e30f, 1e30f, 1e30f,
					-1e30f, -1e30f, -1e30f);

				for( int xx = x*(m_terrainData.m_unk_48); xx <= ( x + 1 ) * m_terrainData.m_unk_48; ++xx )
					for( int zz = z*(m_terrainData.m_unk_48); zz <= ( z + 1 ) * m_terrainData.m_unk_48; ++zz )
						m_terrainData.m_unk_78[index].m_boundingBox.addInternalPoint( positions[xx * m_terrainData.m_unk_0 + zz] );


				// Reconfigure the bounding box of the terrain as a whole
				m_terrainData.m_unk_54.addInternalBox( m_terrainData.m_unk_78[index].m_boundingBox );

				// get center of Patch
				m_terrainData.m_unk_78[index].m_center = m_terrainData.m_unk_78[index].m_boundingBox.getCenter();

				// Assign Neighbours
				// Top
				if( x > 0 )
					m_terrainData.m_unk_78[index].m_top = &m_terrainData.m_unk_78[(x-1) * m_terrainData.m_unk_4C + z];
				else
					m_terrainData.m_unk_78[index].m_top = 0;

				// Bottom
				if( x < m_terrainData.m_unk_4C - 1 )
					m_terrainData.m_unk_78[index].m_bottom = &m_terrainData.m_unk_78[(x+1) * m_terrainData.m_unk_4C + z];
				else
					m_terrainData.m_unk_78[index].m_bottom = 0;

				// Left
				if( z > 0 )
					m_terrainData.m_unk_78[index].m_left = &m_terrainData.m_unk_78[x * m_terrainData.m_unk_4C + z - 1];
				else
					m_terrainData.m_unk_78[index].m_left = 0;

				// Right
				if( z < m_terrainData.m_unk_4C - 1 )
					m_terrainData.m_unk_78[index].m_right = &m_terrainData.m_unk_78[x * m_terrainData.m_unk_4C + z + 1];
				else
					m_terrainData.m_unk_78[index].m_right = 0;
			}
		}

		// get center of Terrain
		m_terrainData.m_unk_38 = m_terrainData.m_unk_54.getCenter();

		// if the default rotation pivot is still being used, update it.
		if( m_unk_1A6 )
		{
			m_terrainData.m_unk_20 = m_terrainData.m_unk_38;
		}
	}

void CTerrainSceneNode::render(void *data)
{
	if (!(m_unk_108 & 1) || !m_sceneManager->m_cameraSceneNode)
		return;

	if (!m_mesh->getMeshBufferCount())
		return;

	video::IVideoDriver* driver = m_sceneManager->m_unk_14;

	driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);

	if (data)
	{
		driver->setMaterial(m_mesh->getMaterial(0), m_mesh->getMaterialVertexAttributeMap(0));
		driver->drawMeshBuffer(m_meshBuffer);
	}
}

bool CTerrainSceneNode::onRegisterSceneNode()
{
	if (m_sceneManager->m_cameraSceneNode)
	{
		preRenderLODCalculations();
		preRenderIndicesCalculations();
		m_unk_1A7 = false;
	}
	return true;
}

void CTerrainSceneNode::preRenderLODCalculations()
{
		m_sceneManager->registerNodeForRendering(this, m_mesh->getMaterial(0), reinterpret_cast<void *>(1), static_cast<E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);
		// Do Not call ISceneNode::OnRegisterSceneNode(), this node should have no children

		// Determine the camera rotation, based on the camera direction.
		const core::vector3df cameraPosition = m_sceneManager->m_cameraSceneNode->getAbsolutePosition();
		const core::vector3df cameraRotation = core::line3d<float>(cameraPosition, m_sceneManager->m_cameraSceneNode->getTarget()).getVector().getHorizontalAngle();
		const float CameraFOV = m_sceneManager->m_cameraSceneNode->getFOV();

		// Only check on the Camera's Y Rotation
		if (!m_unk_1A7)
		{
			if (( __builtin_fabsf(cameraRotation.X - m_unk_1B4.X) < m_unk_1C8) &&
				( __builtin_fabsf(cameraRotation.Y - m_unk_1B4.Y) < m_unk_1C8))
			{
				if ((__builtin_fabsf(cameraPosition.X - m_unk_1A8.X) < m_unk_1C4) &&
					(__builtin_fabsf(cameraPosition.Y - m_unk_1A8.Y) < m_unk_1C4) &&
					(__builtin_fabsf(cameraPosition.Z - m_unk_1A8.Z) < m_unk_1C4))
				{
					if (__builtin_fabsf(CameraFOV-m_unk_1C0) < m_unk_1CC)
					{
						return;
					}
				}
			}
		}

		m_unk_1A8 = cameraPosition;
		m_unk_1B4 = cameraRotation;
		m_unk_1C0 = CameraFOV;

		const SViewFrustum& frustum = m_sceneManager->m_cameraSceneNode->getViewFrustum();

		// Determine each patches LOD based on distance from camera (and whether or not they are in
		// the view frustum).
		const int count = m_terrainData.m_unk_4C * m_terrainData.m_unk_4C;
		for( int j = 0; j < count; ++j )
		{
			if( frustum.m_unk_6C.intersectsWithBox( m_terrainData.m_unk_78[j].m_boundingBox ) )
			{
				const float distance = (cameraPosition.X - m_terrainData.m_unk_78[j].m_center.X) * (cameraPosition.X - m_terrainData.m_unk_78[j].m_center.X) +
					(cameraPosition.Y - m_terrainData.m_unk_78[j].m_center.Y) * (cameraPosition.Y - m_terrainData.m_unk_78[j].m_center.Y) +
					(cameraPosition.Z - m_terrainData.m_unk_78[j].m_center.Z) * (cameraPosition.Z - m_terrainData.m_unk_78[j].m_center.Z);

				for( int i = m_terrainData.m_unk_50 - 1; i >= 0; --i )
				{
					if( distance >= m_terrainData.m_unk_6C[i] )
					{
						m_terrainData.m_unk_78[j].m_currentLOD = i;
						break;
					}
					//else if( i == 0 )
					{
						// If we've turned off a patch from viewing, because of the frustum, and now we turn around and it's
						// too close, we need to turn it back on, at the highest LOD. The if above doesn't catch this.
						m_terrainData.m_unk_78[j].m_currentLOD = 0;
					}
				}
			}
			else
			{
				m_terrainData.m_unk_78[j].m_currentLOD = -1;
			}
		}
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

void CTerrainSceneNode::preRenderIndicesCalculations()
{
	const video::CPrimitiveStream& indices = m_meshBuffer->m_primitiveStream;

	const int indexType = indices.m_unk_14;
	switch (indexType)
	{
		case video::EIT_16BIT:
		{
			video::CPrimitiveStream::SMapBuffer<unsigned short> buffer(indices, MAP_WRITE);
			preRenderIndicesCalculationsDirect<unsigned short>(buffer.m_unk_4);
			break;
		}
		case video::EIT_32BIT:
		{
			video::CPrimitiveStream::SMapBuffer<unsigned int> buffer(indices, MAP_WRITE);
			preRenderIndicesCalculationsDirect<unsigned int>(buffer.m_unk_4);
			break;
		}
	}
}

void CTerrainSceneNode::createPatches()
{
		m_terrainData.m_unk_4C = (m_terrainData.m_unk_0 - 1) / ( m_terrainData.m_unk_48 );

		if (m_terrainData.m_unk_78)
			delete [] m_terrainData.m_unk_78;

		m_terrainData.m_unk_78 = new SPatch[m_terrainData.m_unk_4C * m_terrainData.m_unk_4C];
	}

unsigned int CTerrainSceneNode::getIndex(int PatchX, int PatchZ, int PatchIndex, unsigned int vX, unsigned int vZ) const
{
		// top border
		if (vZ == 0)
		{
			if (m_terrainData.m_unk_78[PatchIndex].m_top &&
				m_terrainData.m_unk_78[PatchIndex].m_currentLOD < m_terrainData.m_unk_78[PatchIndex].m_top->m_currentLOD &&
				(vX % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_top->m_currentLOD)) != 0 )
			{
				vX -= vX % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_top->m_currentLOD );
			}
		}
		else
		if ( vZ == (unsigned int)m_terrainData.m_unk_48 ) // bottom border
		{
			if (m_terrainData.m_unk_78[PatchIndex].m_bottom &&
				m_terrainData.m_unk_78[PatchIndex].m_currentLOD < m_terrainData.m_unk_78[PatchIndex].m_bottom->m_currentLOD &&
				(vX % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_bottom->m_currentLOD)) != 0)
			{
				vX -= vX % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_bottom->m_currentLOD );
			}
		}

		// left border
		if ( vX == 0 )
		{
			if (m_terrainData.m_unk_78[PatchIndex].m_left &&
				m_terrainData.m_unk_78[PatchIndex].m_currentLOD < m_terrainData.m_unk_78[PatchIndex].m_left->m_currentLOD &&
				( vZ % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_left->m_currentLOD ) ) != 0)
			{
				vZ -= vZ % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_left->m_currentLOD );
			}
		}
		else
		if ( vX == (unsigned int)m_terrainData.m_unk_48 ) // right border
		{
			if (m_terrainData.m_unk_78[PatchIndex].m_right &&
				m_terrainData.m_unk_78[PatchIndex].m_currentLOD < m_terrainData.m_unk_78[PatchIndex].m_right->m_currentLOD &&
				( vZ % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_right->m_currentLOD ) ) != 0)
			{
				vZ -= vZ % ( 1 << m_terrainData.m_unk_78[PatchIndex].m_right->m_currentLOD );
			}
		}

		if ( vZ >= (unsigned int)m_terrainData.m_unk_44 )
			vZ = m_terrainData.m_unk_48;

		if ( vX >= (unsigned int)m_terrainData.m_unk_44 )
			vX = m_terrainData.m_unk_48;

		return (vZ + ((m_terrainData.m_unk_48) * PatchZ)) * m_terrainData.m_unk_0 +
			(vX + ((m_terrainData.m_unk_48) * PatchX));
	}

const glitch::core::aabbox3df &CTerrainSceneNode::getBoundingBox() const
{
		return m_terrainData.m_unk_54;
	}

const glitch::core::vector3df &CTerrainSceneNode::getScale() const
{
	return m_terrainData.m_unk_2C;
}

const glitch::core::quaternion &CTerrainSceneNode::getRotation() const
{
	return m_terrainData.m_quaternion;
}

const glitch::core::vector3df &CTerrainSceneNode::getPosition() const
{
	return m_terrainData.m_unk_4;
}

E_SCENE_NODE_TYPE CTerrainSceneNode::getType() const
{
	return static_cast<E_SCENE_NODE_TYPE>(0x72726574);
}

boost::intrusive_ptr<glitch::scene::CMeshBuffer> CTerrainSceneNode::getRenderBuffer() const
{
	return m_meshBuffer;
}

unsigned int CTerrainSceneNode::getMaterialCount() const
{
	return m_mesh->getMeshBufferCount();
}

boost::intrusive_ptr<glitch::video::CMaterial> CTerrainSceneNode::getMaterial(unsigned int index) const
{
	return m_mesh->getMaterial(index);
}

}}
