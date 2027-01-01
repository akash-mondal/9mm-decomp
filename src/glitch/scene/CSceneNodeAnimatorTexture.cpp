// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSceneNodeAnimatorTexture.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace scene {

typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > CMaterialParameters;

static inline CMaterialParameters *getParameters(const boost::intrusive_ptr<video::CMaterial> &material)
{
	return reinterpret_cast<CMaterialParameters *>(material.get());
}

void glitch::scene::CSceneNodeAnimatorTexture::updateTime(unsigned int value)
{
}

ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorTexture::createClone()
{
    glitch::scene::CSceneNodeAnimatorTexture *sceneNodeAnimatorTexture = new glitch::scene::CSceneNodeAnimatorTexture(m_unk_C, m_timePerFrame, m_loop, m_unk_1C);
    return sceneNodeAnimatorTexture;
}

E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorTexture::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(4);
}

CSceneNodeAnimatorTexture::CSceneNodeAnimatorTexture(const std::vector<boost::intrusive_ptr<glitch::video::ITexture>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::ITexture> > > &textures, int timePerFrame, bool loop, unsigned int now)
: m_timePerFrame(timePerFrame), m_unk_1C(now), m_loop(loop)
{

	for (unsigned int i=0; i<textures.size(); ++i)
	{
		m_unk_C.push_back(textures[i]);
	}

	m_unk_20 = now + (timePerFrame * m_unk_C.size());
}

CSceneNodeAnimatorTexture::~CSceneNodeAnimatorTexture()
{
	clearTextures();
}

void CSceneNodeAnimatorTexture::clearTextures()
{
	for (unsigned int i=0; i<m_unk_C.size(); ++i)
		m_unk_C[i] = 0;
}

void CSceneNodeAnimatorTexture::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addInt("TimePerFrame", m_timePerFrame);
	out->addBool("Loop", m_loop);

	// add one texture in addition when serializing for editors
	// to make it easier to add textures quickly

	unsigned int count = m_unk_C.size();
	if ( options && (options->m_unk_0 & io::EARWF_FOR_EDITOR))
		count += 1;

	for (unsigned int i=0; i<count; ++i)
	{
		core::stringc tname = "Texture";
		tname += (int)(i+1);

		out->addTexture(tname.c_str(), i<m_unk_C.size() ? m_unk_C[i] : 0);
	}
}

void CSceneNodeAnimatorTexture::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *)
{
	m_timePerFrame = in->getInt("TimePerFrame");
	m_loop = in->getBool("Loop");

	clearTextures();

	for (int i = 1; ; ++i)
	{
		core::stringc tname = "Texture";
		tname += static_cast<char>(i);

		if (!in->existsAttribute(tname.c_str()))
			break;

		boost::intrusive_ptr<video::ITexture> texture = in->getTexture(tname.c_str());
		if (texture)
			m_unk_C.push_back(texture);
	}
}

void CSceneNodeAnimatorTexture::animateNode(ISceneNode *node, unsigned int timeMs)
{
	const unsigned int count = m_unk_C.size();
	if (count)
	{
		const unsigned int t = timeMs - m_unk_1C;

		unsigned int index;
		if (!m_loop && timeMs >= static_cast<unsigned int>(m_unk_20)) {
			index = count - 1;
		} else {
			index = t / m_timePerFrame % count;
		}

		if (index < count)
		{
			const boost::intrusive_ptr<video::CMaterial> &material = node->getMaterial(0);
			const unsigned short id = read_again(material->m_unk_4)->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(2), 0);
			const boost::intrusive_ptr<video::ITexture> &texture = m_unk_C[index];
			getParameters(material)->setParameter(id, 0, texture);
		}
	}
}


}}
