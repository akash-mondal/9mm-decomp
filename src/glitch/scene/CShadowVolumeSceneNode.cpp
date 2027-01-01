// Copyright (C) 2002-2007 Nikolaus Gebhardt
// This file is based on the "Irrlicht Engine" and was changed for Glitch.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CShadowVolumeSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/os/byteswap.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include <cmath>
#include <cstring>

namespace glitch {
namespace scene {

namespace {

const unsigned short NO_VERTEX = 0xffff;

// the two vertices of an edge in the order in which the triangle runs through them
FORCE_INLINE std::pair<unsigned short, unsigned short> getOrientedEdge(const unsigned short *triangle, const unsigned short *edge)
{
	std::pair<unsigned short, unsigned short> result(edge[0], edge[1]);
	for (int i = 0; i != 3; ++i)
	{
		if (edge[0] == triangle[i])
		{
			const int next = i == 2 ? 0 : i + 1;
			result.second = edge[0];
			result.first = edge[1];
			if (edge[1] == triangle[next])
			{
				result.second = edge[1];
				result.first = edge[0];
			}
		}
	}
	return result;
}

FORCE_INLINE unsigned int getVertexCount(const boost::intrusive_ptr<const CMeshBuffer> &meshBuffer)
{
	return meshBuffer->getVertexStreams()->m_data;
}

}

inline CShadowVolumeSceneNode::SShadowVolume &CShadowVolumeSceneNode::SShadowVolume::operator=(const SShadowVolume &other)
{
	m_meshConnectivity = other.m_meshConnectivity;
	m_unk_4 = other.m_unk_4;
	m_unk_10 = other.m_unk_10;
	m_unk_14 = other.m_unk_14;
	m_unk_18 = other.m_unk_18;
	m_unk_1C = other.m_unk_1C;
	m_unk_20 = other.m_unk_20;
	m_unk_24 = other.m_unk_24;
	m_referenceCounted = other.m_referenceCounted;
	m_primitiveStream = other.m_primitiveStream;
	m_unk_44 = other.m_unk_44;
	m_unk_46 = other.m_unk_46;
	m_unk_48 = other.m_unk_48;
	return *this;
}

inline CShadowVolumeSceneNode::SShadowVolume::SShadowVolume(const SShadowVolume &other)
	: m_meshConnectivity(other.m_meshConnectivity), m_unk_4(other.m_unk_4), m_unk_10(other.m_unk_10), m_unk_14(other.m_unk_14),
	m_unk_18(other.m_unk_18), m_unk_1C(other.m_unk_1C), m_unk_20(other.m_unk_20), m_unk_24(other.m_unk_24),
	m_referenceCounted(other.m_referenceCounted), m_primitiveStream(other.m_primitiveStream), m_unk_44(other.m_unk_44),
	m_unk_46(other.m_unk_46), m_unk_48(other.m_unk_48)
{
}

inline E_SCENE_NODE_TYPE CShadowVolumeSceneNode::getType() const
{
	return static_cast<E_SCENE_NODE_TYPE>(0x77646873); // "shdw"
}

void CShadowVolumeSceneNode::updateShadowVolumes()
{
	m_unk_14C = 0;
	if (!m_mesh)
		return;

	const bool useDriverLights = m_unk_128.empty();
	const unsigned int bufferCount = m_mesh->getMeshBufferCount();
	const unsigned int lightCount = !useDriverLights ? m_unk_128.size() : m_sceneManager->m_unk_14->m_unk_12;

	core::matrix4 inverse(m_parent->getAbsoluteTransformation(), core::matrix4::EM4CONST_COPY);
	const core::vector3df parentPosition = m_parent->getAbsolutePosition();
	inverse.makeInverse();

	for (unsigned int i = 0; i < lightCount; ++i)
	{
		boost::intrusive_ptr<video::CLight> light = !useDriverLights ? m_unk_128[i] : m_sceneManager->m_unk_14->getDynamicLight(i);
		if (light->m_type != video::ELT_AMBIENT)
		{
			const unsigned int type = light->m_type;
			if (type < video::ELT_DIRECTIONAL)
			{
				const float *const matrix = light->m_transformationSource.m_unk_0->M;
				core::vector3df position(matrix[12], matrix[13], matrix[14]);
				if (light->m_castShadows && __builtin_fabsf(position.getDistanceFromSQ(parentPosition)) <= light->m_radius * light->m_radius * 4.0f)
				{
					inverse.transformVect(position);
					if (position != core::vector3df(0.0f, 0.0f, 0.0f))
					{
						for (i = 0; i != bufferCount; ++i)
							createShadowVolume(m_mesh->getMeshBuffer(i), position, static_cast<video::E_LIGHT_TYPE>(type));
					}
				}
			}
			else if (light->m_type == video::ELT_DIRECTIONAL)
			{
				const float *const matrix = light->m_transformationSource.m_unk_0->M + 8;
				core::vector3df direction(matrix[0], matrix[1], matrix[2]);
				inverse.rotateVect(direction);
				if (direction != core::vector3df(0.0f, 0.0f, 0.0f))
				{
					for (i = 0; i != bufferCount; ++i)
						createShadowVolume(m_mesh->getMeshBuffer(i), direction, static_cast<video::E_LIGHT_TYPE>(type));
				}
			}
		}
	}
	m_unk_16D = false;
}

void CShadowVolumeSceneNode::createShadowVolume(const boost::intrusive_ptr<const CMeshBuffer> &meshBuffer, const core::vector3df &light, video::E_LIGHT_TYPE type)
{
	const video::CPrimitiveStream::SMapBuffer<const unsigned short> indices(meshBuffer->m_primitiveStream, video::EBRMA_1);
	const unsigned int triangleCount = meshBuffer->m_primitiveStream.m_unk_8 / 3;

	SShadowVolume *volume;
	bool isNew;
	if (m_unk_11C.size() > m_unk_14C)
	{
		// reuse an old volume
		volume = &m_unk_11C[m_unk_14C];
		if (volume->m_unk_1C >= getVertexCount(meshBuffer) * 2)
		{
			volume->m_unk_18 = 0;
			isNew = false;
		}
		else
		{
			volume->m_unk_1C = getVertexCount(meshBuffer) * 2;
			volume->m_unk_18 = 0;
			delete[] volume->m_unk_10;
			volume->m_unk_10 = new core::vector3df[volume->m_unk_1C];
			delete[] volume->m_unk_14;
			volume->m_unk_14 = new unsigned short[triangleCount * 24];
			volume->m_unk_46 = 0xffff;
			volume->m_unk_48 = 0;
			isNew = true;
		}
		++m_unk_14C;
	}
	else
	{
		m_unk_11C.push_back(SShadowVolume());
		volume = &m_unk_11C[m_unk_11C.size() - 1];
		const unsigned int volumeVertexCount = getVertexCount(meshBuffer) * 2;
		volume->m_unk_1C = volumeVertexCount;
		volume->m_unk_18 = 0;
		volume->m_unk_10 = new core::vector3df[volumeVertexCount];
		volume->m_unk_14 = new unsigned short[triangleCount * 24];
		volume->m_unk_46 = 0xffff;
		volume->m_unk_48 = 0;
		++m_unk_14C;
		isNew = true;
	}

	if (!m_unk_16C || m_unk_16D || isNew)
	{
		const video::SVertexStream::SMapBuffer<const core::vector3df> positions(meshBuffer->getVertexStreams()->getStreams()[0], video::EBRMA_1);
		const unsigned int vertexCount = getVertexCount(meshBuffer);
		for (unsigned int i = 0; i != vertexCount; ++i)
			volume->m_unk_10[i * 2] = positions[i];
	}

	if (m_unk_16F)
		createSilhouetteVolume(meshBuffer, indices, triangleCount, light, type, volume, m_unk_16E);
	else
		createFacingTriangleVolume(indices, triangleCount, light, type, volume, m_unk_16E);

	if (!volume->m_unk_20)
	{
		volume->m_unk_20 = video::CVertexStreams::allocate(1);
		volume->m_unk_24 = m_sceneManager->m_unk_14->createBuffer(video::EBT_0, video::EBU_4, volume->m_unk_1C * sizeof(core::vector3df), volume->m_unk_10, false);
		volume->m_unk_20->setupStreams(volume->m_unk_24, 0xffffffff);
		volume->m_unk_20->m_data = volume->m_unk_1C;
		volume->m_referenceCounted = m_sceneManager->m_unk_14->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), video::EBU_4, volume->m_unk_1C * 3 * sizeof(unsigned short), volume->m_unk_14, false);
		volume->m_primitiveStream = video::CPrimitiveStream(volume->m_referenceCounted, 0, volume->m_unk_18, volume->m_unk_46, volume->m_unk_48, 1, 6);
	}
	else
	{
		if (volume->m_unk_20->m_data != volume->m_unk_1C)
			volume->m_unk_20->m_data = volume->m_unk_1C;
		volume->m_unk_24->markChanged();
		volume->m_primitiveStream.m_unk_8 = volume->m_unk_18;
		volume->m_primitiveStream.m_unk_C = volume->m_unk_46;
		volume->m_primitiveStream.m_unk_10 = volume->m_unk_48;
		volume->m_referenceCounted->markChanged();
	}
}

void CShadowVolumeSceneNode::createSilhouetteVolume(const boost::intrusive_ptr<const CMeshBuffer> &meshBuffer, const video::CPrimitiveStream::SMapBuffer<const unsigned short> &, unsigned int, const core::vector3df &light, video::E_LIGHT_TYPE type, SShadowVolume *volume, bool withCaps)
{
	const SSilhouette *const silhouette = volume->m_meshConnectivity;
	if (!silhouette)
	{
		volume->m_meshConnectivity = new SSilhouette(meshBuffer);
		volume->m_meshConnectivity->m_connectivity.creatEdgeList(m_unk_16C);
	}
	if (volume->m_unk_4 != light || m_unk_16D || !m_unk_16C)
	{
		volume->m_meshConnectivity->m_unk_18.clear();
		volume->m_meshConnectivity->createSilhouette(light, type, meshBuffer);
		volume->m_unk_4 = light;
	}

	core::vector3df source = light;
	if (type == video::ELT_DIRECTIONAL)
		source = light * m_unk_168;

	if (withCaps)
	{
		const unsigned int triangleCount = silhouette->m_connectivity.m_unk_14;
		const unsigned short *triangle = silhouette->m_connectivity.m_unk_10->m_unk_0;
		for (unsigned int i = 0; i != triangleCount; ++i, triangle += 3)
		{
			if (!silhouette->m_unk_24[i])
				continue;

			const unsigned short vertex0 = triangle[0] * 2;
			const unsigned short vertex1 = triangle[1] * 2;
			const unsigned short vertex2 = triangle[2] * 2;
			volume->m_unk_10[vertex0 + 1] = getProjectedVertex(volume->m_unk_10[vertex0], source, type, true);
			volume->m_unk_10[vertex1 + 1] = getProjectedVertex(volume->m_unk_10[vertex1], source, type, true);
			volume->m_unk_10[vertex2 + 1] = getProjectedVertex(volume->m_unk_10[vertex2], source, type, true);
			volume->m_unk_10[vertex0] += (volume->m_unk_10[vertex0] - source).normalize() * m_unk_170;
			volume->m_unk_10[vertex1] += (volume->m_unk_10[vertex1] - source).normalize() * m_unk_170;
			volume->m_unk_10[vertex2] += (volume->m_unk_10[vertex2] - source).normalize() * m_unk_170;

			volume->m_unk_14[volume->m_unk_18++] = vertex0;
			volume->m_unk_14[volume->m_unk_18++] = vertex1;
			volume->m_unk_14[volume->m_unk_18++] = vertex2;
			volume->m_unk_14[volume->m_unk_18++] = vertex0 + 1;
			volume->m_unk_14[volume->m_unk_18++] = vertex2 + 1;
			volume->m_unk_14[volume->m_unk_18++] = vertex1 + 1;
			volume->m_unk_46 = core::min_<unsigned int>(core::min_<unsigned int>(core::min_<unsigned int>(volume->m_unk_46, vertex0), vertex1), vertex2);
			volume->m_unk_48 = core::max_<unsigned int>(core::max_<unsigned int>(core::max_<unsigned int>(volume->m_unk_48, vertex0 + 1), vertex1 + 1), vertex2 + 1);
		}
	}

	typedef std::vector<std::pair<unsigned short, unsigned short>, core::SAllocator<std::pair<unsigned short, unsigned short> > > EdgeList;
	const EdgeList &edges = volume->m_meshConnectivity->m_unk_18;
	for (EdgeList::const_iterator it = edges.begin(); it != edges.end(); ++it)
	{
		const unsigned int vertex0 = it->first * 2;
		const unsigned int vertex1 = it->second * 2;
		volume->m_unk_10[vertex0 + 1] = getProjectedVertex(volume->m_unk_10[vertex0], source, type, withCaps);
		volume->m_unk_10[vertex1 + 1] = getProjectedVertex(volume->m_unk_10[vertex1], source, type, withCaps);
		if (volume->m_unk_10)
		{
			const unsigned int next0 = vertex0 + 1;
			const unsigned int next1 = vertex1 + 1;
			volume->m_unk_14[volume->m_unk_18++] = vertex0;
			volume->m_unk_14[volume->m_unk_18++] = next0;
			volume->m_unk_14[volume->m_unk_18++] = vertex1;
			volume->m_unk_14[volume->m_unk_18++] = vertex1;
			volume->m_unk_14[volume->m_unk_18++] = next0;
			volume->m_unk_14[volume->m_unk_18++] = next1;
		}
		volume->m_unk_46 = core::min_<unsigned int>(core::min_<unsigned int>(volume->m_unk_46, vertex0), vertex1);
		volume->m_unk_48 = core::max_<unsigned int>(core::max_<unsigned int>(volume->m_unk_48, vertex0 + 2), vertex1 + 2);
	}
}

CShadowVolumeSceneNode::~CShadowVolumeSceneNode()
{
	delete[] m_unk_144;
	m_unk_11C.clear();
	unSetupMaterials();
}

CShadowVolumeSceneNode::SShadowVolume::~SShadowVolume()
{
	delete m_meshConnectivity;
	delete[] m_unk_10;
	delete[] m_unk_14;
}

void CShadowVolumeSceneNode::setShadowMesh(const boost::intrusive_ptr<const IMesh> &mesh)
{
	m_mesh = mesh;
	m_unk_16D = true;
}

void CShadowVolumeSceneNode::SSilhouette::createSilhouette(core::vector3df light, video::E_LIGHT_TYPE type, const boost::intrusive_ptr<const CMeshBuffer> &meshBuffer)
{
	const video::SVertexStream::SMapBuffer<const core::vector3df> positions(meshBuffer->getVertexStreams()->getStreams()[0], video::EBRMA_1);
	const unsigned short *const triangles = m_connectivity.m_unk_10->m_unk_0;
	const unsigned int triangleCount = m_connectivity.m_unk_14;

	delete[] m_unk_24;
	m_unk_24 = new bool[triangleCount];

	core::vector3df toLight = light;
	const unsigned short *triangle = triangles;
	for (unsigned int i = 0; i != triangleCount; ++i, triangle += 3)
	{
		if (type != video::ELT_DIRECTIONAL)
			toLight = light - positions[triangle[0]];
		const core::triangle3df face(positions[triangle[0]], positions[triangle[1]], positions[triangle[2]]);
		m_unk_24[i] = toLight.dotProduct(face.getNormal()) <= 0.0f;
	}

	for (std::vector<CMeshConnectivity::SEdge, core::SAllocator<CMeshConnectivity::SEdge> >::const_iterator it = m_connectivity.m_unk_4.begin(); it != m_connectivity.m_unk_4.end(); ++it)
	{
		const CMeshConnectivity::SEdge &edge = *it;
		if (edge.m_unk_C == 1)
		{
			if (m_unk_24[edge.m_unk_4[0]])
				m_unk_18.push_back(getOrientedEdge(&triangles[edge.m_unk_4[0] * 3], edge.m_vertices));
		}
		else if (edge.m_unk_C == 2)
		{
			if (m_unk_24[edge.m_unk_4[0]] != m_unk_24[edge.m_unk_4[1]])
			{
				std::pair<unsigned short, unsigned short> oriented(edge.m_vertices[0], edge.m_vertices[1]);
				if (m_unk_24[edge.m_unk_4[0]])
					oriented = getOrientedEdge(&triangles[edge.m_unk_4[0] * 3], edge.m_vertices);
				else
					oriented = getOrientedEdge(&triangles[edge.m_unk_4[1] * 3], edge.m_vertices);
				m_unk_18.push_back(oriented);
			}

		}
	}
}

bool CShadowVolumeSceneNode::onRegisterSceneNode()
{
	const core::vector3df *const position = 0;
	m_sceneManager->registerNodeForRendering(this, 0, reinterpret_cast<void *>(1), static_cast<E_SCENE_NODE_RENDER_PASS>(5), position, 0x7fffffff);
	if (!m_unk_118)
		m_sceneManager->registerNodeForRendering(this, 0, reinterpret_cast<void *>(2), static_cast<E_SCENE_NODE_RENDER_PASS>(5), position, 0x7fffffff);
	return true;
}

int CShadowVolumeSceneNode::save(io::IWriteFile *file, bool enabled, const core::matrix4 &transformation, os::E_ENDIAN endian)
{
	int written = 0;
	if (!enabled)
		return written;

	const bool swap = endian == 1;
	updateShadowVolumes();

	const char magic[] = "STSV";
	written = file->write(magic, 4);
	unsigned short byteOrder;
	if (swap)
		byteOrder = os::byteswap(static_cast<unsigned short>(0x1234));
	else
		byteOrder = 0x1234;
	written += file->write(&byteOrder, sizeof(byteOrder));
	written += file->write(&m_unk_16E, sizeof(m_unk_16E));

	float value;
	if (swap)
	{
		value = os::byteswap(m_boundingBox.MinEdge.X);
		written += file->write(&value, sizeof(value));
		value = os::byteswap(m_boundingBox.MinEdge.Y);
		written += file->write(&value, sizeof(value));
		value = os::byteswap(m_boundingBox.MinEdge.Z);
		written += file->write(&value, sizeof(value));
		value = os::byteswap(m_boundingBox.MaxEdge.X);
		written += file->write(&value, sizeof(value));
		value = os::byteswap(m_boundingBox.MaxEdge.Y);
		written += file->write(&value, sizeof(value));
		value = os::byteswap(m_boundingBox.MaxEdge.Z);
		written += file->write(&value, sizeof(value));
	}
	else
	{
		value = m_boundingBox.MinEdge.X;
		written += file->write(&value, sizeof(value));
		value = m_boundingBox.MinEdge.Y;
		written += file->write(&value, sizeof(value));
		value = m_boundingBox.MinEdge.Z;
		written += file->write(&value, sizeof(value));
		value = m_boundingBox.MaxEdge.X;
		written += file->write(&value, sizeof(value));
		value = m_boundingBox.MaxEdge.Y;
		written += file->write(&value, sizeof(value));
		value = m_boundingBox.MaxEdge.Z;
		written += file->write(&value, sizeof(value));
	}

	unsigned int vertexCount = 0;
	unsigned int vertexTotal = 0;
	unsigned int indexTotal = 0;
	for (unsigned int i = 0; i < m_unk_14C; ++i)
	{
		indexTotal += m_unk_11C[i].m_unk_18;
		vertexTotal += m_unk_11C[i].m_unk_1C;
	}

	// only the vertices that are used go into the file
	unsigned short *newVertices = new unsigned short[vertexTotal];
	memset(newVertices, 0xff, vertexTotal * sizeof(unsigned short));
	unsigned short *indices = new unsigned short[indexTotal];
	std::vector<core::vector3df> vertices;
	const core::matrix4 &matrix = m_parent ? m_parent->getAbsoluteTransformation() : transformation;

	unsigned short index = 0;
	unsigned short firstIndex = 0;
	index = firstIndex;
	unsigned int firstVertex = 0;
	for (unsigned int i = 0; i < m_unk_14C; ++i)
	{
		const unsigned int indexCount = m_unk_11C[i].m_unk_18;
		for (unsigned int j = 0; j != indexCount; ++j)
		{
			const SShadowVolume &volume = m_unk_11C[i];
			const unsigned short oldVertex = volume.m_unk_14[j] + firstVertex;
			if (newVertices[oldVertex] == NO_VERTEX)
			{
				core::vector3df vertex;
				matrix.transformVect(vertex, volume.m_unk_10[oldVertex - firstVertex]);
				unsigned short newVertex;
				if (swap)
				{
					vertices.push_back(core::vector3df(os::byteswap(vertex.X), os::byteswap(vertex.Y), os::byteswap(vertex.Z)));
					newVertex = os::byteswap(static_cast<unsigned short>(vertexCount));
				}
				else
				{
					vertices.push_back(vertex);
					newVertex = vertexCount;
				}
				newVertices[oldVertex] = newVertex;
				indices[index] = newVertex;
				++vertexCount;
			}
			else
			{
				indices[index] = newVertices[oldVertex];
			}
			++index;
		}
		firstIndex += indexCount;
		firstVertex += m_unk_11C[i].m_unk_1C;
	}
	delete[] newVertices;

	unsigned int count = swap ? os::byteswap(vertexCount) : vertexCount;
	written += file->write(&count, sizeof(count));
	written += file->write(&vertices[0], vertexCount * sizeof(core::vector3df));
	unsigned int fileIndexCount = swap ? os::byteswap(indexTotal) : indexTotal;
	written += file->write(&fileIndexCount, sizeof(fileIndexCount));
	written += file->write(indices, indexTotal * sizeof(unsigned short));
	delete[] indices;

	const unsigned short minVertex = 0;
	const unsigned short maxVertex = swap ? os::byteswap(static_cast<unsigned short>(vertexCount)) : vertexCount;
	written += file->write(&minVertex, sizeof(minVertex));
	written += file->write(&maxVertex, sizeof(maxVertex));
	return written;
}

CShadowVolumeSceneNode::CShadowVolumeSceneNode(video::IVideoDriver *driver, const boost::intrusive_ptr<const IMesh> &mesh, int id, E_SHADOW_VOLUME_TYPE type, float infinity)
	: IShadowVolumeSceneNode(id), m_mesh(mesh), m_unk_144(0), m_unk_148(0), m_unk_14C(0), m_unk_168(infinity), m_unk_16C((type & 0xf) != 0),
	m_unk_16D(m_unk_16C), m_unk_16E((type & 0xaa) != 0), m_unk_16F((type & 0xcc) != 0), m_unk_170(0.5f)
{
	setAutomaticCulling(ECT_FALSE);
	setupMaterials(driver);
}

void CShadowVolumeSceneNode::render(void *pass)
{
	video::IVideoDriver *driver = m_sceneManager->m_unk_14;
	if (!m_unk_14C || !driver)
		return;

	driver->setTransform(video::ETS_WORLD, m_parent->getAbsoluteTransformation());
	if (pass == reinterpret_cast<void *>(1))
	{
		if (m_unk_16E)
			Material->setTechnique(TechniqueZFail[0]);
		else
			Material->setTechnique(TechniqueZPass[0]);
	}
	else if (pass == reinterpret_cast<void *>(2))
	{
		if (m_unk_16E)
			Material->setTechnique(TechniqueZFail[1]);
		else
			Material->setTechnique(TechniqueZPass[1]);
	}
	driver->setMaterial(Material, 0);

	for (unsigned int i = 0; i < m_unk_14C; ++i)
		driver->draw(m_unk_11C[i].m_unk_20, m_unk_11C[i].m_primitiveStream, 0);
}

CShadowVolumeSceneNode::SSilhouette::~SSilhouette()
{
	delete[] m_unk_24;
}

int CShadowVolumeSceneNode::save(char *fileName, bool enabled, const core::matrix4 &transformation)
{
	io::IWriteFile *file = io::createWriteFile(fileName, false);
	const int written = save(file, enabled, transformation, os::EE_0);
	file->drop();
	return written;
}

void CShadowVolumeSceneNode::createFacingTriangleVolume(const video::CPrimitiveStream::SMapBuffer<const unsigned short> &indices, unsigned int triangleCount, const core::vector3df &light, video::E_LIGHT_TYPE type, SShadowVolume *volume, bool withCaps)
{
	if (!m_unk_144 || triangleCount * 6 > m_unk_148)
	{
		delete[] m_unk_144;
		m_unk_148 = triangleCount * 6;
		m_unk_144 = new unsigned short[m_unk_148];
	}

	core::vector3df source = light;
	if (type == video::ELT_DIRECTIONAL)
		source = light * m_unk_168;

	unsigned int edgeCount = 0;
	core::vector3df *vertices = volume->m_unk_10;
	for (unsigned int i = 0; i != triangleCount; ++i)
	{
		const unsigned short vertex0 = indices.m_unk_4[i * 3 + 0] * 2;
		const unsigned short vertex1 = indices.m_unk_4[i * 3 + 1] * 2;
		const unsigned short vertex2 = indices.m_unk_4[i * 3 + 2] * 2;
		bool isFacing;
		if (type == video::ELT_DIRECTIONAL)
			isFacing = light.dotProduct((vertices[vertex1] - vertices[vertex0]).crossProduct(vertices[vertex2] - vertices[vertex0])) >= 0.0f;
		else
			isFacing = (light - vertices[vertex0]).dotProduct((vertices[vertex1] - vertices[vertex0]).crossProduct(vertices[vertex2] - vertices[vertex0])) >= 0.0f;
		if (isFacing)
		{
			m_unk_144[edgeCount * 2 + 0] = vertex0;
			m_unk_144[edgeCount * 2 + 1] = vertex1;
			m_unk_144[edgeCount * 2 + 2] = vertex1;
			m_unk_144[edgeCount * 2 + 3] = vertex2;
			m_unk_144[edgeCount * 2 + 4] = vertex2;
			m_unk_144[edgeCount * 2 + 5] = vertex0;
			edgeCount += 3;

			if (withCaps && volume->m_unk_10 && volume->m_unk_14)
			{
				volume->m_unk_10[vertex0 + 1] = getProjectedVertex(volume->m_unk_10[vertex0], source, type, true);
				volume->m_unk_10[vertex1 + 1] = getProjectedVertex(volume->m_unk_10[vertex1], source, type, true);
				volume->m_unk_10[vertex2 + 1] = getProjectedVertex(volume->m_unk_10[vertex2], source, type, true);
				volume->m_unk_10[vertex0] += (volume->m_unk_10[vertex0] - source).normalize() * m_unk_170;
				volume->m_unk_10[vertex1] += (volume->m_unk_10[vertex1] - source).normalize() * m_unk_170;
				volume->m_unk_10[vertex2] += (volume->m_unk_10[vertex2] - source).normalize() * m_unk_170;

				volume->m_unk_14[volume->m_unk_18++] = vertex0;
				volume->m_unk_14[volume->m_unk_18++] = vertex1;
				volume->m_unk_14[volume->m_unk_18++] = vertex2;
				volume->m_unk_14[volume->m_unk_18++] = vertex0 + 1;
				volume->m_unk_14[volume->m_unk_18++] = vertex2 + 1;
				volume->m_unk_14[volume->m_unk_18++] = vertex1 + 1;
				unsigned int lo = core::min_<unsigned int>(volume->m_unk_46, vertex0);
				lo = core::min_<unsigned int>(lo, vertex1);
				volume->m_unk_46 = core::min_<unsigned int>(lo, vertex2);
				volume->m_unk_48 = core::max_<unsigned int>(core::max_<unsigned int>(core::max_<unsigned int>(volume->m_unk_48, vertex0 + 1), vertex1 + 1), vertex2 + 1);
			}
		}
	}

	for (unsigned int i = 0; i != edgeCount; ++i)
	{
		const unsigned int vertex0 = m_unk_144[i * 2 + 0];
		const unsigned int vertex1 = m_unk_144[i * 2 + 1];
		const unsigned int dst0 = vertex0 + 1;
		const unsigned int dst1 = vertex1 + 1;
		volume->m_unk_10[dst0] = getProjectedVertex(volume->m_unk_10[vertex0], source, type, withCaps);
		volume->m_unk_10[dst1] = getProjectedVertex(volume->m_unk_10[vertex1], source, type, withCaps);
		if (volume->m_unk_10 && volume->m_unk_14)
		{
			volume->m_unk_14[volume->m_unk_18++] = vertex0;
			volume->m_unk_14[volume->m_unk_18++] = vertex0 + 1;
			volume->m_unk_14[volume->m_unk_18++] = vertex1;
			volume->m_unk_14[volume->m_unk_18++] = vertex1;
			volume->m_unk_14[volume->m_unk_18++] = vertex0 + 1;
			volume->m_unk_14[volume->m_unk_18++] = vertex1 + 1;
		}
		volume->m_unk_46 = core::min_<unsigned int>(core::min_<unsigned int>(volume->m_unk_46, vertex0), vertex1);
		volume->m_unk_48 = core::max_<unsigned int>(core::max_<unsigned int>(volume->m_unk_48, dst0 + 1), dst1 + 1);
	}
}

core::vector3df CShadowVolumeSceneNode::getProjectedVertex(const core::vector3df &vertex, const core::vector3df &light, video::E_LIGHT_TYPE type, bool normalize)
{
	core::vector3df result = type == video::ELT_DIRECTIONAL ? vertex - light : vertex - (normalize ? (light - vertex).normalize() : light - vertex) * m_unk_168;
	if (!m_unk_134.empty())
	{
		core::vector3df hit;
		for (std::vector<core::plane3df, core::SAllocator<core::plane3df> >::const_iterator it = m_unk_134.begin(); it != m_unk_134.end(); ++it)
		{
			if (it->getIntersectionWithLimitedLine(vertex, result, hit))
				result = hit;
		}
	}
	return result;
}

const core::aabbox3df &CShadowVolumeSceneNode::getBoundingBox() const
{
	return m_boundingBox;
}

bool CShadowVolumeSceneNode::load(io::IReadFile *)
{
	return false;
}

CShadowVolumeSceneNode::SShadowVolume::SShadowVolume()
	: m_meshConnectivity(0), m_unk_10(0), m_unk_14(0), m_unk_18(0), m_unk_1C(0), m_primitiveStream(0, 0, 0, 0, 0xff, 6), m_unk_44(0),
	m_unk_46(0xffff), m_unk_48(0)
{
}

}
}
