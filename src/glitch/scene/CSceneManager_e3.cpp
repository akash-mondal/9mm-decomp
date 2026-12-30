#include "glitch/scene/CSceneManager.h"
#include "glitch/core/SAllocator.h"
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ISplitSegmentChoiceCallback.h"
#include "glitch/video/CBatchDriver.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CSceneManager::compile(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &vector2, glitch::scene::CBatchSceneNode *batchSceneNode, bool enabled, glitch::scene::ISegmentCompileCallback *segmentCompileCallback, glitch::scene::ISplitSegmentChoiceCallback *splitSegmentChoiceCallback, unsigned int value)
{
    glitch::video::CBatchDriver *batchDriver = m_batchDriver;
    batchDriver->m_unk_234 = value;
    batchDriver->m_unk_238 = 1;
    compileInternal(vector2, batchSceneNode, enabled, segmentCompileCallback, splitSegmentChoiceCallback);
}

void glitch::scene::CSceneManager::compile(glitch::scene::ISceneNode *sceneNode, glitch::scene::CBatchSceneNode *batchSceneNode, bool enabled, glitch::scene::ISegmentCompileCallback *segmentCompileCallback, glitch::scene::ISplitSegmentChoiceCallback *splitSegmentChoiceCallback, unsigned int value)
{
    glitch::video::CBatchDriver *batchDriver = m_batchDriver;
    batchDriver->m_unk_234 = value;
    batchDriver->m_unk_238 = 1;
    compileInternal(sceneNode, batchSceneNode, enabled, segmentCompileCallback, splitSegmentChoiceCallback);
}
