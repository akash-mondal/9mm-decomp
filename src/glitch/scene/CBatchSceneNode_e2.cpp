#include "glitch/scene/CBatchSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/CBatchMesh.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CBatchSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6e736162);
}

bool glitch::scene::CBatchSceneNode::isSegmentVisible(const glitch::scene::CBatchMesh::SSegment &segment)
{
    return segment.m_unk_20;
}

void glitch::scene::CBatchSceneNode::preRegisterSceneNode()
{
}

glitch::scene::CBatchMesh *glitch::scene::CBatchSceneNode::allocateDefaultBatchMesh() const
{
    glitch::scene::CBatchMesh *batchMesh = new glitch::scene::CBatchMesh;
    return batchMesh;
}
