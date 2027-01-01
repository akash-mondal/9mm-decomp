// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSkyBoxSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector2d.h"
#include "glitch/irrEnums.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SMapBufferBase.h"

namespace glitch { namespace scene {

namespace {

enum { SideCount = 6, VerticesPerSide = 4, IndexTypeNone = 0xff, NoParameter = 0xffff };

struct SSkyBoxVertex
{
	SSkyBoxVertex(float x, float y, float z, float u, float v) : m_textureCoordinates(u, v), m_position(x, y, z) {}

	core::vector2df m_textureCoordinates;
	core::vector3df m_position;
};

typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > CMaterialParameters;

inline CMaterialParameters *getParameters(const boost::intrusive_ptr<video::CMaterial> &material)
{
	return reinterpret_cast<CMaterialParameters *>(material.get());
}

}

//! constructor
CSkyBoxSceneNode::CSkyBoxSceneNode(video::IVideoDriver *driver, const boost::intrusive_ptr<video::ITexture> &top,
	const boost::intrusive_ptr<video::ITexture> &bottom, const boost::intrusive_ptr<video::ITexture> &left,
	const boost::intrusive_ptr<video::ITexture> &right, const boost::intrusive_ptr<video::ITexture> &front,
	const boost::intrusive_ptr<video::ITexture> &back, int id)
	: ISceneNode(id, core::vector3df(0.0f, 0.0f, 0.0f), core::quaternion(0.0f, 0.0f, 0.0f, 1.0f), core::vector3df(1.0f, 1.0f, 1.0f)),
	m_unk_150(NoParameter)
{
	setAutomaticCulling(ECT_FALSE);
	m_boundingBox.MaxEdge.set(0, 0, 0);
	m_boundingBox.MinEdge.set(0, 0, 0);

	// create material

	video::CMaterialRendererManager *manager = driver->m_unk_B4;
	const boost::intrusive_ptr<video::CMaterialRenderer> renderer
		= manager->getMaterialRenderer(manager->createMaterialRenderer(video::EMT_UNLIT_TEXTURED_NO_DEPTH));
	m_unk_150 = renderer->getParameterID(video::ESPT_TEXTURE, 0);
	const unsigned short diffuseColor = renderer->getParameterID(video::ESPT_DIFFUSE_COLOR, 0);

	{
		const boost::intrusive_ptr<video::ITexture> textures[SideCount] = { front, left, back, right, top, bottom };
		for (int i = 0; i < SideCount; ++i)
		{
			m_unk_134[i] = manager->createMaterialInstance(video::EMT_UNLIT_TEXTURED_NO_DEPTH);
			if (textures[i])
			{
				textures[i]->setWrap(video::ETC_2);
				getParameters(m_unk_134[i])->setParameter(m_unk_150, 0, textures[i]);
				if (diffuseColor != NoParameter)
					getParameters(m_unk_134[i])->setParameterCvt(diffuseColor, 0, video::SColor(255, 255, 255, 255));
			}
		}
	}

	/* Hey, I am no artist, but look at that
	   cool ASCII art I made! ;)

       -111         111
          /6--------/5        y
         /  |      / |        ^  z
        /   |   11-1 |        | /
  -11-1 3---------2  |        |/
        |   7- - -| -4 1-11    *---->x
        | -1-11   |  /       3-------|2
        |/        | /         |    //|
        0---------1/          |  //  |
     -1-1-1     1-1-1         |//    |
	                     0--------1
	*/

	m_vertexStreams = video::CVertexStreams::allocate(1, 0);
	boost::intrusive_ptr<video::IBuffer> buffer
		= driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(0), static_cast<video::E_BUFFER_USAGE>(0), 0, 0, true);
	const video::E_VERTEX_ATTRIBUTE_VALUE_TYPE FLOAT_VALUES = static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6);
	m_vertexStreams->setStream(m_vertexStreams->getStreams(),
		video::SVertexStreamData(buffer, sizeof(core::vector2df), FLOAT_VALUES, 3, sizeof(SSkyBoxVertex)), false);
	m_vertexStreams->setStream(m_vertexStreams->getStreams() + 1,
		video::SVertexStreamData(buffer, 0, FLOAT_VALUES, 2, sizeof(SSkyBoxVertex)), false);
	m_vertexStreams->m_data = SideCount * VerticesPerSide;
	const unsigned int size = SideCount * VerticesPerSide * sizeof(SSkyBoxVertex);
	buffer->reset(size, new unsigned char[size], true);

	video::detail::SMapBufferBase<video::E_BUFFER_MAP_ACCESS, video::EBMA_4> map(buffer.get(), video::EBMA_4);
	SSkyBoxVertex *vertices = reinterpret_cast<SSkyBoxVertex *>(map.m_vertex);
	m_unk_14C = video::CMaterialVertexAttributeMap::allocate(renderer, m_vertexStreams);

	const float l = 10.0f;
	const float t = 1.0f;
	const float o = 0.0f;

	// create front side

	vertices[0] = SSkyBoxVertex(-l,-l,-l, t, t);
	vertices[1] = SSkyBoxVertex( l,-l,-l, o, t);
	vertices[2] = SSkyBoxVertex( l, l,-l, o, o);
	vertices[3] = SSkyBoxVertex(-l, l,-l, t, o);

	// create left side

	vertices[4] = SSkyBoxVertex( l,-l,-l, t, t);
	vertices[5] = SSkyBoxVertex( l,-l, l, o, t);
	vertices[6] = SSkyBoxVertex( l, l, l, o, o);
	vertices[7] = SSkyBoxVertex( l, l,-l, t, o);

	// create back side

	vertices[8] = SSkyBoxVertex( l,-l, l, t, t);
	vertices[9] = SSkyBoxVertex(-l,-l, l, o, t);
	vertices[10] = SSkyBoxVertex(-l, l, l, o, o);
	vertices[11] = SSkyBoxVertex( l, l, l, t, o);

	// create right side

	vertices[12] = SSkyBoxVertex(-l,-l, l, t, t);
	vertices[13] = SSkyBoxVertex(-l,-l,-l, o, t);
	vertices[14] = SSkyBoxVertex(-l, l,-l, o, o);
	vertices[15] = SSkyBoxVertex(-l, l, l, t, o);

	// create top side

	vertices[16] = SSkyBoxVertex( l, l,-l, t, t);
	vertices[17] = SSkyBoxVertex( l, l, l, o, t);
	vertices[18] = SSkyBoxVertex(-l, l, l, o, o);
	vertices[19] = SSkyBoxVertex(-l, l,-l, t, o);

	// create bottom side

	vertices[20] = SSkyBoxVertex( l,-l, l, o, o);
	vertices[21] = SSkyBoxVertex( l,-l,-l, t, o);
	vertices[22] = SSkyBoxVertex(-l,-l,-l, t, t);
	vertices[23] = SSkyBoxVertex(-l,-l, l, o, t);

	map.reset(0, video::EBMA_4);
	buffer->bind(true);
	m_vertexStreams->updateStates(false);
}

CSkyBoxSceneNode::~CSkyBoxSceneNode()
{
}

//! Creates a clone of this scene node and its children.
CSkyBoxSceneNode *CSkyBoxSceneNode::clone(ISceneNode *newParent, CSceneManager *newManager)
{
	if (!newManager)
		newManager = m_sceneManager;

	video::IVideoDriver *driver = newManager->m_unk_14;
	CSkyBoxSceneNode *nb = new CSkyBoxSceneNode(driver, 0, 0, 0, 0, 0, 0, m_id);

	nb->cloneMembers(this);

	for (int i = 0; i < SideCount; ++i)
		nb->m_unk_134[i] = m_unk_134[i];

	return nb;
}

//! renders the node.
static inline bool isLargest(float value, float other1, float other2) { return value >= other1 && value >= other2; }

void CSkyBoxSceneNode::render(void *)
{
	video::IVideoDriver *driver = m_sceneManager->m_unk_14;
	CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;

	if (!camera || !driver)
		return;

	if (!camera->isOrthogonal())
	{
		// draw perspective skybox

		core::matrix4 translate(m_absoluteTransformation, core::matrix4::EM4CONST_COPY);
		translate.setTranslation(camera->getAbsolutePosition());
		driver->setTransform(video::ETS_WORLD, translate);

		unsigned int firstVertex = 0;
		unsigned int endVertex = VerticesPerSide;
		for (unsigned int i = 0; i < SideCount; ++i)
		{
			boost::intrusive_ptr<video::ITexture> texture;
			if (getParameters(m_unk_134[i])->getParameter(m_unk_150, 0, texture) && texture)
			{
				driver->setMaterial(m_unk_134[i], m_unk_14C);
				driver->draw(m_vertexStreams, video::CPrimitiveStream(0, endVertex - firstVertex, firstVertex, endVertex,
					IndexTypeNone, video::EPT_TRIANGLE_FAN), 0);
			}
			firstVertex = endVertex;
			endVertex += VerticesPerSide;
		}
	}
	else
	{
		// draw orthogonal skybox,
		// simply choose one texture and draw it as 2d picture.
		// there could be better ways to do this, but currently I think this is ok.

		core::vector3df lookVect = camera->getTarget() - camera->getAbsolutePosition();
		lookVect.normalize();
		core::vector3df absVect(core::abs_(lookVect.X),
			core::abs_(lookVect.Y),
			core::abs_(lookVect.Z));

		int idx = 0;

		if (isLargest(absVect.X, absVect.Y, absVect.Z))
		{
			// x direction
			idx = lookVect.X > 0 ? 0 : 2;
		}
		else if (isLargest(absVect.Y, absVect.X, absVect.Z))
		{
			// y direction
			idx = lookVect.Y > 0 ? 4 : 5;
		}
		else if (isLargest(absVect.Z, absVect.X, absVect.Y))
		{
			// z direction
			idx = lookVect.Z > 0 ? 1 : 3;
		}

		boost::intrusive_ptr<video::ITexture> tex;
		if (getParameters(m_unk_134[idx])->getParameter(m_unk_150, 0, tex) && tex)
		{
			core::recti rctDest(core::position2d<int>(-1, 0), driver->m_unk_A0.back()->m_unk_C);
			core::recti rctSrc(core::position2d<int>(0, 0), tex->m_unk_C);

			video::C2DDriver::draw2DImage(driver, tex, rctDest, rctSrc, 0, 0, false);
		}
	}
}

bool CSkyBoxSceneNode::onRegisterSceneNode()
{
	m_sceneManager->registerNodeForRendering(this, 0, 0, ESNRP_2, 0, 0x7fffffff);
	return true;
}

boost::intrusive_ptr<video::CMaterial> CSkyBoxSceneNode::getMaterial(unsigned int i) const
{
	return m_unk_134[i];
}

unsigned int CSkyBoxSceneNode::getMaterialCount() const
{
	return SideCount;
}

const core::aabbox3df &CSkyBoxSceneNode::getBoundingBox() const
{
	return m_boundingBox;
}

E_SCENE_NODE_TYPE CSkyBoxSceneNode::getType() const
{
	return static_cast<E_SCENE_NODE_TYPE>(0x5f796b73); // MAKE_IRR_ID('s','k','y','_')
}

}}

namespace glitch
{
namespace video
{

namespace
{

enum ETextureDirtyFlag
{
	ETDF_WRAP_U = 0x10,
	ETDF_WRAP_V = 0x20,
	ETDF_WRAP_W = 0x40
};

}

// the third comparison looks at the V mode again, not at the W mode
void ITexture::setWrap(E_TEXTURE_CLAMP mode)
{
	const unsigned int value = static_cast<unsigned int>(mode) & 7u;
	if (static_cast<int>(value) != static_cast<int>((m_unk_24 >> 18) & 7)) {
		m_unk_24 = (m_unk_24 & ~0x1c0000u) | (value << 18);
		m_unk_2C |= ETDF_WRAP_U;
	}
	if (static_cast<int>(value) != static_cast<int>((m_unk_24 >> 21) & 7)) {
		m_unk_24 = (m_unk_24 & ~0xe00000u) | (value << 21);
		m_unk_2C |= ETDF_WRAP_V;
	}
	if (static_cast<int>(value) != static_cast<int>((m_unk_24 >> 21) & 7)) {
		m_unk_24 = (m_unk_24 & ~0x7000000u) | (value << 24);
		m_unk_2C |= ETDF_WRAP_W;
	}
}

}
}
