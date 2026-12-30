#include "glitch/scene/CTextSceneNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CTextSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x74786574);
}

void glitch::scene::CTextSceneNode::setText(const wchar_t *value)
{
    m_unk_11C = value;
}

void glitch::scene::CTextSceneNode::setTextColor(glitch::video::SColor value)
{
    memcpy(&m_textColor.c, &value.c, 4);
}

const glitch::core::aabbox3df &glitch::scene::CTextSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}
