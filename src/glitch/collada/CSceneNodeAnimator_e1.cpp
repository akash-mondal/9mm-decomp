#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/SAnimation.h"

glitch::scene::ISceneNodeAnimator *glitch::collada::CSceneNodeAnimator::createClone()
{
    return 0;
}

const glitch::collada::CAnimationTrackEx *glitch::collada::CSceneNodeAnimator::getAnimationTrackEx(int value)
{
    return *reinterpret_cast<glitch::collada::CAnimationTrackEx **>(*reinterpret_cast<int *>(value * 0x10 + reinterpret_cast<int>(&*m_unk_44.begin())) + 0x14);
}

void glitch::collada::CSceneNodeAnimator::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
}

void glitch::collada::CSceneNodeAnimator::animateNode(glitch::scene::ISceneNode *sceneNode, unsigned int value)
{
    applyAnimationValues(value);
}

const char *glitch::collada::CSceneNodeAnimator::getBindURI(int value)
{
    return *reinterpret_cast<char **>(*reinterpret_cast<int *>(*reinterpret_cast<int *>(value * 0x10 + reinterpret_cast<int>(&*m_unk_44.begin())) + 0x10) + 4);
}

const glitch::collada::SChannel *glitch::collada::CSceneNodeAnimator::getAnimationTrack(int value)
{
    return *reinterpret_cast<glitch::collada::SChannel **>(*reinterpret_cast<int *>(value * 0x10 + reinterpret_cast<int>(&*m_unk_44.begin())) + 0x10);
}

void glitch::collada::CSceneNodeAnimator::addAnimationTrack(glitch::collada::SAnimation *animation)
{
    glitch::collada::CSceneNodeAnimator::SBinding binding;
    binding.m_unk_8 = 0;
    binding.m_unk_C = 0;
    binding.m_unk_0 = reinterpret_cast<int>(animation);
    binding.m_unk_4 = 0;
    m_unk_44.push_back(binding);
}

int glitch::collada::CSceneNodeAnimator::getTargetSize(int value)
{
    return getAnimationTrackEx(value)->getValueSize();
}
