// Copyright (C) 2002-2007 Nikolaus Gebhardt
// This file is based on the "Irrlicht Engine" and was changed for Glitch.
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "functions.h"
#include "globals.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SVertexStream.h"
#include <cmath>
#include <cstring>

namespace glitch
{
namespace scene
{

typedef video::SVertexStream::SMapBuffer<core::vector3df> VectorMap;
typedef video::SVertexStream::SMapBuffer<core::vector2df> TexCoordMap;
typedef video::SVertexStream::SMapBuffer<video::SColor> ColorMap;
typedef video::CPrimitiveStream::SMapBuffer<unsigned short> IndexMap;

template<typename T0> inline void setValue(const video::SVertexStream::SMapBuffer<T0> &map, unsigned int index, const T0 &value) { if (map.m_unk_4) map[index] = value; }
enum
{
	ATTRIBUTE_TEXCOORD0 = 1,
	ATTRIBUTE_NORMAL = 17,
	ATTRIBUTE_COLOR = 18,
	INDEX_TYPE_SHORT = 1,
	PRIMITIVE_TRIANGLES = 6,
	MAX_SPHERE_POLYS = 32767 // prevents an overflow of the 16 bit indices
};

boost::intrusive_ptr<IMesh> createCubeMesh(unsigned int attributes, video::IVideoDriver *driver, float size)
{
	static const unsigned short Indices[36] =
	{
		0, 1, 2, 0, 2, 3,
		4, 5, 6, 4, 6, 7,
		8, 9, 10, 8, 10, 11,
		12, 13, 14, 12, 14, 15,
		16, 17, 18, 16, 18, 19,
		20, 21, 22, 20, 22, 23
	};

	boost::intrusive_ptr<CMeshBuffer> buffer = createMeshBuffer(attributes, driver, 24, 36);

	{
		IndexMap indices(buffer->m_primitiveStream, video::EBMA_4);
		memcpy(indices.m_unk_4, Indices, sizeof(Indices));
	}

	struct SCubeVertex
	{
		core::vector3df Pos;
		core::vector3df Normal;
		core::vector2df TCoords;
	};
	static const SCubeVertex Vertices[24] =
	{
		{ core::vector3df(-0.5f, -0.5f, -0.5f), core::vector3df(0.0f, 0.0f, -1.0f), core::vector2df(1.0f, 1.0f) },
		{ core::vector3df(-0.5f, 0.5f, -0.5f), core::vector3df(0.0f, 0.0f, -1.0f), core::vector2df(1.0f, 0.0f) },
		{ core::vector3df(0.5f, 0.5f, -0.5f), core::vector3df(0.0f, 0.0f, -1.0f), core::vector2df(0.0f, 0.0f) },
		{ core::vector3df(0.5f, -0.5f, -0.5f), core::vector3df(0.0f, 0.0f, -1.0f), core::vector2df(0.0f, 1.0f) },
		{ core::vector3df(0.5f, -0.5f, -0.5f), core::vector3df(1.0f, 0.0f, 0.0f), core::vector2df(1.0f, 1.0f) },
		{ core::vector3df(0.5f, 0.5f, -0.5f), core::vector3df(1.0f, 0.0f, 0.0f), core::vector2df(1.0f, 0.0f) },
		{ core::vector3df(0.5f, 0.5f, 0.5f), core::vector3df(1.0f, 0.0f, 0.0f), core::vector2df(0.0f, 0.0f) },
		{ core::vector3df(0.5f, -0.5f, 0.5f), core::vector3df(1.0f, 0.0f, 0.0f), core::vector2df(0.0f, 1.0f) },
		{ core::vector3df(0.5f, -0.5f, 0.5f), core::vector3df(0.0f, 0.0f, 1.0f), core::vector2df(1.0f, 1.0f) },
		{ core::vector3df(0.5f, 0.5f, 0.5f), core::vector3df(0.0f, 0.0f, 1.0f), core::vector2df(1.0f, 0.0f) },
		{ core::vector3df(-0.5f, 0.5f, 0.5f), core::vector3df(0.0f, 0.0f, 1.0f), core::vector2df(0.0f, 0.0f) },
		{ core::vector3df(-0.5f, -0.5f, 0.5f), core::vector3df(0.0f, 0.0f, 1.0f), core::vector2df(0.0f, 1.0f) },
		{ core::vector3df(-0.5f, -0.5f, 0.5f), core::vector3df(-1.0f, 0.0f, 0.0f), core::vector2df(1.0f, 1.0f) },
		{ core::vector3df(-0.5f, 0.5f, 0.5f), core::vector3df(-1.0f, 0.0f, 0.0f), core::vector2df(1.0f, 0.0f) },
		{ core::vector3df(-0.5f, 0.5f, -0.5f), core::vector3df(-1.0f, 0.0f, 0.0f), core::vector2df(0.0f, 0.0f) },
		{ core::vector3df(-0.5f, -0.5f, -0.5f), core::vector3df(-1.0f, 0.0f, 0.0f), core::vector2df(0.0f, 1.0f) },
		{ core::vector3df(0.5f, 0.5f, 0.5f), core::vector3df(0.0f, 1.0f, 0.0f), core::vector2df(1.0f, 1.0f) },
		{ core::vector3df(0.5f, 0.5f, -0.5f), core::vector3df(0.0f, 1.0f, 0.0f), core::vector2df(1.0f, 0.0f) },
		{ core::vector3df(-0.5f, 0.5f, -0.5f), core::vector3df(0.0f, 1.0f, 0.0f), core::vector2df(0.0f, 0.0f) },
		{ core::vector3df(-0.5f, 0.5f, 0.5f), core::vector3df(0.0f, 1.0f, 0.0f), core::vector2df(0.0f, 1.0f) },
		{ core::vector3df(-0.5f, -0.5f, -0.5f), core::vector3df(0.0f, -1.0f, 0.0f), core::vector2df(1.0f, 1.0f) },
		{ core::vector3df(0.5f, -0.5f, -0.5f), core::vector3df(0.0f, -1.0f, 0.0f), core::vector2df(1.0f, 0.0f) },
		{ core::vector3df(0.5f, -0.5f, 0.5f), core::vector3df(0.0f, -1.0f, 0.0f), core::vector2df(0.0f, 0.0f) },
		{ core::vector3df(-0.5f, -0.5f, 0.5f), core::vector3df(0.0f, -1.0f, 0.0f), core::vector2df(0.0f, 1.0f) },
	};

	{
		VectorMap positions;
		TexCoordMap texCoords;
		VectorMap normals;
		ColorMap colors;
		mapMeshBuffer(buffer, &positions, &texCoords, &normals, &colors, video::EBMA_4);

		for (unsigned int i = 0; i < 24; ++i)
		{
			positions[i] = Vertices[i].Pos * size;
			setValue(texCoords, i, Vertices[i].TCoords);
			setValue(normals, i, Vertices[i].Normal);
			setValue(colors, i, video::SColor(255, 255, 255, 255));
		}
	}

	boost::intrusive_ptr<CMesh> mesh = new CMesh();
	mesh->addMeshBuffer(buffer, 0, 0);
	mesh->recalculateBoundingBox();
	return mesh;
}

boost::intrusive_ptr<IMesh> createHillPlaneMesh(unsigned int attributes, video::IVideoDriver *driver,
	const core::dimension2df &tileSize, const core::dimension2d<unsigned int> &tc,
	const boost::intrusive_ptr<video::CMaterial> &material,
	const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap,
	float hillHeight, const core::dimension2df &ch, const core::dimension2df &textureRepeatCount)
{
	const core::dimension2d<unsigned int> tileCount = tc;
	core::dimension2df countHills = ch;

	if (countHills.Width < 0.01f)
		countHills.Width = 1.0f;
	if (countHills.Height < 0.01f)
		countHills.Height = 1.0f;

	// center
	const float centerY = (tileSize.Height * tileCount.Height) * 0.5f;
	const float centerX = (tileSize.Width * tileCount.Width) * 0.5f;

	// texture coord step
	const float stepV = textureRepeatCount.Height / tileCount.Height;
	const float stepU = textureRepeatCount.Width / tileCount.Width;

	// one more point in each direction for proper tile count
	const unsigned int columns = tileCount.Width + 1;
	const unsigned int rows = tileCount.Height + 1;
	const unsigned int indexCount = tileCount.Width * tileCount.Height * 6;

	boost::intrusive_ptr<CMeshBuffer> buffer = createMeshBuffer(attributes, driver, columns * rows, indexCount);
	video::CVertexStreams *streams = buffer->m_unk_8.get();

	{
		// create vertices from left-front to right-back
		VectorMap positions;
		TexCoordMap texCoords;
		ColorMap colors;
		mapMeshBuffer(buffer, &positions, &texCoords, 0, &colors, video::EBMA_4);

		unsigned int i = 0;
		float sx = 0.0f, tsx = 0.0f;
		for (unsigned int x = 0; x < columns; ++x)
		{
			float sy = 0.0f, tsy = 0.0f;
			for (unsigned int y = 0; y < rows; ++y)
			{
				core::vector3df pos(sx - centerX, 0.0f, sy - centerY);
				if (hillHeight != 0.0f)
					pos.Y = sinf(pos.X * countHills.Width * core::PI / centerX) *
						cosf(pos.Z * countHills.Height * core::PI / centerY) *
						hillHeight;
				positions[i] = pos;
				if (texCoords.m_unk_4)
					texCoords[i] = core::vector2df(tsx, 1.0f - tsy);
				if (colors.m_unk_4)
					colors[i].set(255, 255, 255, 255);
				++i;
				sy += tileSize.Height;
				tsy += stepV;
			}
			sx += tileSize.Width;
			tsx += stepU;
		}
	}

	{
		// create indices
		IndexMap indices(buffer->m_primitiveStream, video::EBMA_2);
		unsigned int i = 0;
		for (unsigned int x = 0; x < tileCount.Width; ++x)
		{
			for (unsigned int y = 0; y < tileCount.Height; ++y)
			{
				const int current = x * rows + y;

				indices.m_unk_4[i++] = current;
				indices.m_unk_4[i++] = current + 1;
				indices.m_unk_4[i++] = current + rows;

				indices.m_unk_4[i++] = current + 1;
				indices.m_unk_4[i++] = current + 1 + rows;
				indices.m_unk_4[i++] = current + rows;
			}
		}
	}

	if (streams->m_unk_4 & (1 << ATTRIBUTE_NORMAL))
	{
		// recalculate normals
		VectorMap positions;
		VectorMap normals;
		mapMeshBuffer(buffer, &positions, 0, &normals, 0, video::EBMA_3);

		const unsigned short *indices = reinterpret_cast<const unsigned short *>(
			reinterpret_cast<const char *>(buffer->m_primitiveStream.m_buffer->m_vertex) + buffer->m_primitiveStream.m_unk_4);
		for (unsigned int i = 0; i < indexCount; i += 3)
		{
			const core::vector3df normal = core::plane3df(positions[indices[i + 0]], positions[indices[i + 1]], positions[indices[i + 2]]).Normal;

			normals[indices[i + 0]] = normal;
			normals[indices[i + 1]] = normal;
			normals[indices[i + 2]] = normal;
		}
	}

	boost::intrusive_ptr<CMesh> mesh = new CMesh();
	mesh->addMeshBuffer(buffer, material, attributeMap);
	mesh->recalculateBoundingBox();
	return mesh;
}

/*
	a cylinder, a cone and a cross
	point up on (0,1.f, 0.f )
*/
boost::intrusive_ptr<IMesh> createArrowMesh(unsigned int attributes, video::IVideoDriver *driver,
	unsigned int tesselationCylinder, unsigned int tesselationCone, float height, float cylinderHeight,
	float width0, float width1, video::SColor vtxColor0, video::SColor vtxColor1)
{
	boost::intrusive_ptr<CMesh> mesh = static_cast<CMesh *>(
		createCylinderMesh(attributes, driver, width0, cylinderHeight, tesselationCylinder, vtxColor0, false, 0.0f).get());

	boost::intrusive_ptr<IMesh> mesh2 =
		createConeMesh(attributes, driver, width1, height - cylinderHeight, tesselationCone, vtxColor1, vtxColor0, 0.0f);

	for (unsigned int i = 0; i < mesh2->getMeshBufferCount(); ++i)
	{
		boost::intrusive_ptr<CMeshBuffer> buffer = mesh2->getMeshBuffer(i);
		VectorMap positions(buffer->m_unk_8->getStreams()[0], video::EBMA_3);
		for (unsigned int j = 0; j < buffer->getVertexStreams()->m_data; ++j)
		{
			const core::vector3df position = positions[j];
			positions[j].set(position.X, position.Y + cylinderHeight, position.Z);
		}
		mesh->addMeshBuffer(buffer, 0, 0);
	}

	return mesh;
}

/* A sphere with proper normals and texture coords */
boost::intrusive_ptr<IMesh> createSphereMesh(unsigned int attributes, video::IVideoDriver *driver, float radius,
	unsigned int polyCountX, unsigned int polyCountY)
{
	// thanks to Alfaz93 who made his code available for Irrlicht on which
	// this one is based!

	// we are creating the sphere mesh here.

	if (polyCountX < 2)
		polyCountX = 2;
	if (polyCountY < 2)
		polyCountY = 2;
	if (polyCountX * polyCountY > MAX_SPHERE_POLYS)
	{
		if (polyCountX > polyCountY)
			polyCountX = MAX_SPHERE_POLYS / polyCountY - 1;
		else
			polyCountY = MAX_SPHERE_POLYS / (polyCountX + 1);
	}

	const unsigned int polyCountXPitch = polyCountX + 1; // get to same vertex on next level
	boost::intrusive_ptr<CMeshBuffer> buffer = createMeshBuffer(attributes, driver, (polyCountXPitch * polyCountY) + 2, (polyCountX * polyCountY) * 6);
	video::CVertexStreams *streams = buffer->m_unk_8.get();

	IndexMap indices(buffer->m_primitiveStream, video::EBMA_2);

	const video::SColor clr(100, 255, 255, 255);

	unsigned int i = 0;
	unsigned int level = 0;

	for (unsigned int p1 = 0; p1 < polyCountY - 1; ++p1)
	{
		//main quads, top to bottom
		for (unsigned int p2 = 0; p2 < polyCountX - 1; ++p2)
		{
			const unsigned int curr = level + p2;
			indices.m_unk_4[i] = curr + polyCountXPitch;
			indices.m_unk_4[++i] = curr;
			indices.m_unk_4[++i] = curr + 1;
			indices.m_unk_4[++i] = curr + polyCountXPitch;
			indices.m_unk_4[++i] = curr + 1;
			indices.m_unk_4[++i] = curr + 1 + polyCountXPitch;
			++i;
		}

		// the connectors from front to end
		indices.m_unk_4[i] = level + polyCountXPitch + polyCountX - 1;
		indices.m_unk_4[++i] = level + polyCountX - 1;
		indices.m_unk_4[++i] = level + polyCountX;
		++i;

		indices.m_unk_4[i] = level + polyCountXPitch + polyCountX - 1;
		indices.m_unk_4[++i] = level + polyCountX;
		indices.m_unk_4[++i] = level + polyCountXPitch + polyCountX;
		++i;
		level += polyCountXPitch;
	}

	const unsigned int polyCountSq = polyCountXPitch * polyCountY; // top point
	const unsigned int polyCountSq1 = polyCountSq + 1; // bottom point
	const unsigned int polyCountSqM1 = (polyCountY - 1) * polyCountXPitch; // last row's first vertex

	for (unsigned int p2 = 0; p2 < polyCountX - 1; ++p2)
	{
		// create triangles which are at the top of the sphere

		indices.m_unk_4[i] = polyCountSq;
		indices.m_unk_4[++i] = p2 + 1;
		indices.m_unk_4[++i] = p2;
		++i;

		// create triangles which are at the bottom of the sphere

		indices.m_unk_4[i] = polyCountSqM1 + p2;
		indices.m_unk_4[++i] = polyCountSqM1 + p2 + 1;
		indices.m_unk_4[++i] = polyCountSq1;
		++i;
	}

	// create final triangle which is at the top of the sphere

	indices.m_unk_4[i] = polyCountSq;
	indices.m_unk_4[++i] = polyCountX;
	indices.m_unk_4[++i] = polyCountX - 1;
	++i;

	// create final triangle which is at the bottom of the sphere

	indices.m_unk_4[i] = polyCountSqM1 + polyCountX - 1;
	indices.m_unk_4[++i] = polyCountSqM1;
	indices.m_unk_4[++i] = polyCountSq1;

	// calculate the angle which separates all points in a circle
	const double AngleX = 2 * core::PI / polyCountX;
	const double AngleY = core::PI / polyCountY;

	VectorMap positions;
	TexCoordMap texCoords;
	VectorMap normals;
	ColorMap colors;
	mapMeshBuffer(buffer, &positions, &texCoords, &normals, &colors, video::EBMA_5);

	i = 0;
	double axz;

	// we don't start at 0.

	double ay = 0;//AngleY / 2;

	for (unsigned int y = 0; y < polyCountY; ++y)
	{
		ay += AngleY;
		const double sinay = sin(ay);
		axz = 0;

		// calculate the necessary vertices without the doubled one
		for (unsigned int xz = 0; xz < polyCountX; ++xz)
		{
			// calculate points position

			const core::vector3df pos(static_cast<float>(radius * cos(axz) * sinay),
				static_cast<float>(radius * cos(ay)),
				static_cast<float>(radius * sin(axz) * sinay));
			// for spheres the normal is the position
			core::vector3df normal(pos);
			normal.normalize();

			// calculate texture coordinates via sphere mapping
			// tu is the same on each level, so only calculate once
			float tu = 0.5f;
			if (y == 0)
			{
				if (normal.Y != -1.0f && normal.Y != 1.0f)
					tu = static_cast<float>(acos(core::clamp(normal.X / sinay, -1.0, 1.0)) * 0.5 * core::RECIPROCAL_PI64);
				if (normal.Z < 0.0f)
					tu = 1 - tu;
			}
			else if (texCoords.m_unk_4)
				tu = texCoords[i - polyCountXPitch].X;

			positions[i] = pos;
			if (texCoords.m_unk_4)
				texCoords[i] = core::vector2df(tu, static_cast<float>(ay * core::RECIPROCAL_PI64));
			if (normals.m_unk_4)
				normals[i] = normal;
			if (colors.m_unk_4)
				colors[i] = clr;
			++i;
			axz += AngleX;
		}
		// This is the doubled vertex on the initial position
		memcpy(&positions[i], &positions[i - polyCountX], streams->getStreams()[0].m_unk_E);
		if (texCoords.m_unk_4)
			texCoords[i].X = 1.0f;
		++i;
	}

	// the vertex at the top of the sphere
	positions[i] = core::vector3df(0.0f, radius, 0.0f);
	if (texCoords.m_unk_4)
		texCoords[i] = core::vector2df(0.5f, 0.0f);
	if (normals.m_unk_4)
		normals[i] = core::vector3df(0.0f, 1.0f, 0.0f);
	if (colors.m_unk_4)
		colors[i] = clr;

	// the vertex at the bottom of the sphere
	++i;
	positions[i] = core::vector3df(0.0f, -radius, 0.0f);
	if (texCoords.m_unk_4)
		texCoords[i] = core::vector2df(0.5f, 1.0f);
	if (normals.m_unk_4)
		normals[i] = core::vector3df(0.0f, -1.0f, 0.0f);
	if (colors.m_unk_4)
		colors[i] = clr;

	boost::intrusive_ptr<CMesh> mesh = new CMesh();
	mesh->addMeshBuffer(buffer, 0, 0);
	mesh->recalculateBoundingBox();
	return mesh;
}

/* A cylinder with proper normals and texture coords */
boost::intrusive_ptr<IMesh> createCylinderMesh(unsigned int attributes, video::IVideoDriver *driver, float radius, float length,
	unsigned int tesselation, const video::SColor &color, bool closeTop, float oblique)
{
	const unsigned int bottom = tesselation * 4;
	const unsigned int vertexCount = closeTop ? bottom + 2 : bottom + 1;
	boost::intrusive_ptr<CMeshBuffer> buffer = createMeshBuffer(attributes, driver, vertexCount, (tesselation * 2) * (closeTop ? 12 : 9));

	VectorMap positions;
	TexCoordMap texCoords;
	VectorMap normals;
	ColorMap colors;
	mapMeshBuffer(buffer, &positions, &texCoords, &normals, &colors, video::EBMA_5);

	const float recTesselation = core::reciprocal((float)tesselation);
	const float recTesselationHalf = recTesselation * 0.5f;
	const float angleStep = (core::PI * 2.f) * recTesselation;
	const float angleStepHalf = angleStep * 0.5f;

	unsigned int i;
	unsigned int vertex = 0;
	float tcx = 0.f;
	for (i = 0; i != tesselation; ++i)
	{
		const float angle = angleStep * i;
		core::vector3df pos(radius * cosf(angle), 0.0f, radius * sinf(angle));
		positions[vertex] = pos;
		if (texCoords.m_unk_4)
			texCoords[vertex] = core::vector2df(tcx, 0.0f);
		if (normals.m_unk_4)
			{
			core::vector3df normal = pos;
			normal.normalize();
			normals[vertex] = normal;
		}
		if (colors.m_unk_4)
			colors[vertex] = color;
		++vertex;

		pos.X += oblique;
		pos.Y = length;
		positions[vertex] = pos;
		if (texCoords.m_unk_4)
			texCoords[vertex] = core::vector2df(tcx, 1.0f);
		if (normals.m_unk_4)
			{
			core::vector3df normal = pos;
			normal.normalize();
			normals[vertex] = normal;
		}
		if (colors.m_unk_4)
			colors[vertex] = color;
		++vertex;

		pos = core::vector3df(radius * cosf(angle + angleStepHalf), 0.0f, radius * sinf(angle + angleStepHalf));
		positions[vertex] = pos;
		if (texCoords.m_unk_4)
			texCoords[vertex] = core::vector2df(tcx + recTesselationHalf, 0.0f);
		if (normals.m_unk_4)
			{
			core::vector3df normal = pos;
			normal.normalize();
			normals[vertex] = normal;
		}
		if (colors.m_unk_4)
			colors[vertex] = color;
		++vertex;

		pos.X += oblique;
		pos.Y = length;
		positions[vertex] = pos;
		if (texCoords.m_unk_4)
			texCoords[vertex] = core::vector2df(tcx + recTesselationHalf, 1.0f);
		if (normals.m_unk_4)
			{
			core::vector3df normal = pos;
			normal.normalize();
			normals[vertex] = normal;
		}
		if (colors.m_unk_4)
			colors[vertex] = color;
		++vertex;
		tcx += recTesselation;
	}

	// close down
	positions[bottom] = core::vector3df(0.0f, 0.0f, 0.0f);
	if (texCoords.m_unk_4)
		texCoords[bottom] = core::vector2df(1.0f, 1.0f);
	if (normals.m_unk_4)
		normals[bottom] = core::vector3df(0.0f, -1.0f, 0.0f);
	if (colors.m_unk_4)
		colors[bottom] = color;

	if (closeTop)
	{
		// close top
		const unsigned int top = bottom + 1;
		positions[top] = core::vector3df(oblique, length, 0.0f);
		if (texCoords.m_unk_4)
			texCoords[top] = core::vector2df(0.0f, 0.0f);
		if (normals.m_unk_4)
			normals[top] = core::vector3df(0.0f, 1.0f, 0.0f);
		if (colors.m_unk_4)
			colors[top] = color;
	}

	IndexMap indices(buffer->m_primitiveStream, video::EBMA_5);
	unsigned int count = 0;

	const unsigned int nonWrappedSize = bottom - 2;
	for (i = 0; i != nonWrappedSize; i += 2)
	{
		indices.m_unk_4[count++] = i + 2;
		indices.m_unk_4[count++] = i + 0;
		indices.m_unk_4[count++] = i + 1;

		indices.m_unk_4[count++] = i + 2;
		indices.m_unk_4[count++] = i + 1;
		indices.m_unk_4[count++] = i + 3;
	}

	indices.m_unk_4[count++] = 0;
	indices.m_unk_4[count++] = i + 0;
	indices.m_unk_4[count++] = i + 1;

	indices.m_unk_4[count++] = 0;
	indices.m_unk_4[count++] = i + 1;
	indices.m_unk_4[count++] = 1;

	// with a closed top this is the top vertex for both ends
	const unsigned int index = vertexCount - 1;

	for (i = 0; i != nonWrappedSize; i += 2)
	{
		indices.m_unk_4[count++] = index;
		indices.m_unk_4[count++] = i + 0;
		indices.m_unk_4[count++] = i + 2;
	}

	indices.m_unk_4[count++] = index;
	indices.m_unk_4[count++] = i + 0;
	indices.m_unk_4[count++] = 0;

	if (closeTop)
	{
		for (i = 0; i != nonWrappedSize; i += 2)
		{
			indices.m_unk_4[count++] = i + 1;
			indices.m_unk_4[count++] = index;
			indices.m_unk_4[count++] = i + 3;
		}

		indices.m_unk_4[count++] = i + 1;
		indices.m_unk_4[count++] = index;
		indices.m_unk_4[count++] = 1;
	}

	boost::intrusive_ptr<CMesh> mesh = new CMesh();
	mesh->addMeshBuffer(buffer, 0, 0);
	mesh->recalculateBoundingBox();
	return mesh;
}

/* A cone with proper normals */
boost::intrusive_ptr<IMesh> createConeMesh(unsigned int attributes, video::IVideoDriver *driver, float radius, float length,
	unsigned int tesselation, const video::SColor &colorTop, const video::SColor &colorBottom, float oblique)
{
	boost::intrusive_ptr<CMeshBuffer> buffer = createMeshBuffer(attributes, driver, tesselation * 2 + 2, tesselation * 12);

	const float angleStep = (core::PI * 2.f) / tesselation;
	const float angleStepHalf = angleStep * 0.5f;

	VectorMap positions;
	VectorMap normals;
	ColorMap colors;
	mapMeshBuffer(buffer, &positions, 0, &normals, &colors, video::EBMA_5);

	unsigned int i;
	unsigned int vertex = 0;
	for (i = 0; i != tesselation; ++i)
	{
		float angle = angleStep * float(i);

		core::vector3df pos(radius * cosf(angle), 0.0f, radius * sinf(angle));
		positions[vertex] = pos;
		if (normals.m_unk_4)
			{
			core::vector3df normal = pos;
			normal.normalize();
			normals[vertex] = normal;
		}
		if (colors.m_unk_4)
			colors[vertex] = colorTop;
		++vertex;

		angle += angleStepHalf;
		pos = core::vector3df(radius * cosf(angle), 0.0f, radius * sinf(angle));
		positions[vertex] = pos;
		if (normals.m_unk_4)
			{
			core::vector3df normal = pos;
			normal.normalize();
			normals[vertex] = normal;
		}
		if (colors.m_unk_4)
			colors[vertex] = colorTop;
		++vertex;
	}

	// close top
	unsigned int index = tesselation * 2;
	const unsigned int nonWrappedSize = index - 1;
	positions[index] = core::vector3df(oblique, length, 0.0f);
	if (normals.m_unk_4)
		normals[index] = core::vector3df(0.0f, 1.0f, 0.0f);
	if (colors.m_unk_4)
		colors[index] = colorTop;

	// close down
	positions[index + 1] = core::vector3df(0.0f, 0.0f, 0.0f);
	if (normals.m_unk_4)
		normals[index + 1] = core::vector3df(0.0f, -1.0f, 0.0f);
	if (colors.m_unk_4)
		colors[index + 1] = colorBottom;

	IndexMap indices(buffer->m_primitiveStream, video::EBMA_5);
	unsigned int count = 0;

	for (i = 0; i != nonWrappedSize; i += 1)
	{
		indices.m_unk_4[count++] = i + 0;
		indices.m_unk_4[count++] = index;
		indices.m_unk_4[count++] = i + 1;
	}

	indices.m_unk_4[count++] = i + 0;
	indices.m_unk_4[count++] = index;
	indices.m_unk_4[count++] = 0;

	++index;
	for (i = 0; i != nonWrappedSize; i += 1)
	{
		indices.m_unk_4[count++] = index;
		indices.m_unk_4[count++] = i + 0;
		indices.m_unk_4[count++] = i + 1;
	}

	indices.m_unk_4[count++] = index;
	indices.m_unk_4[count++] = i + 0;
	indices.m_unk_4[count++] = 0;

	boost::intrusive_ptr<CMesh> mesh = new CMesh();
	mesh->addMeshBuffer(buffer, 0, 0);
	mesh->recalculateBoundingBox();
	return mesh;
}

namespace
{

void mapMeshBuffer(const boost::intrusive_ptr<CMeshBuffer> &buffer, VectorMap *positions, TexCoordMap *texCoords,
	VectorMap *normals, ColorMap *colors, video::E_BUFFER_MAP_ACCESS access)
{
	video::CVertexStreams *streams = buffer->m_unk_8.get();

	if (positions)
		positions->reset(streams->getStreams()[0], access);
	if (texCoords && (streams->m_unk_4 & (1 << ATTRIBUTE_TEXCOORD0)))
		texCoords->reset(*streams->getStream(static_cast<video::E_VERTEX_ATTRIBUTE>(ATTRIBUTE_TEXCOORD0), &streams->getStreams()[1], streams->m_unk_10), access);
	if (normals && (streams->m_unk_4 & (1 << ATTRIBUTE_NORMAL)))
		normals->reset(*streams->getStream(static_cast<video::E_VERTEX_ATTRIBUTE>(ATTRIBUTE_NORMAL), &streams->getStreams()[1] + streams->m_unk_C, streams->m_unk_10), access);
	if (colors && (streams->m_unk_4 & (1 << ATTRIBUTE_COLOR)))
		colors->reset(*streams->getStream(static_cast<video::E_VERTEX_ATTRIBUTE>(ATTRIBUTE_COLOR), &streams->getStreams()[1] + streams->m_unk_C, streams->m_unk_10), access);
}

boost::intrusive_ptr<CMeshBuffer> createMeshBuffer(unsigned int attributes, video::IVideoDriver *driver, unsigned int vertexCount,
	unsigned int indexCount)
{
	boost::intrusive_ptr<CMeshBuffer> buffer = new CMeshBuffer(attributes,
		video::CPrimitiveStream(driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), video::EBU_4, indexCount * sizeof(unsigned short),
			new unsigned char[indexCount * sizeof(unsigned short)], true),
			0, indexCount, 0, vertexCount, INDEX_TYPE_SHORT, PRIMITIVE_TRIANGLES), false);

	boost::intrusive_ptr<video::IBuffer> vertexBuffer = driver->createBuffer(video::EBT_0, video::EBU_4, 0, 0, true);
	video::CVertexStreams *streams = buffer->m_unk_8.get();
	const unsigned short vertexSize = streams->setupStreams(vertexBuffer, 0xffffffff);
	streams->m_data = vertexCount;
	const unsigned int size = vertexSize * vertexCount;
	vertexBuffer->reset(size, new unsigned char[size], true);

	return buffer;
}

}

boost::intrusive_ptr<IMesh> createTerrainMesh(const boost::intrusive_ptr<video::CImage> &, const boost::intrusive_ptr<video::CImage> &,
	const core::dimension2df &, float, video::IVideoDriver *, const core::dimension2di &, bool)
{
	return 0;
}

}
}
