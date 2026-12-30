#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/scene/IMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/IVideoDriver.h"

void glitch::scene::CBatchSceneNode::setMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &value)
{
}

unsigned int glitch::scene::CBatchSceneNode::getMaterialCount() const
{
    glitch::scene::CBatchMesh *batchMesh = m_batchMesh;
    return batchMesh->getMeshBufferCount();
}

boost::intrusive_ptr<glitch::video::CMaterial> glitch::scene::CBatchSceneNode::getMaterial(unsigned int value) const
{
    return m_batchMesh->getMaterial(value);
}

void glitch::scene::CBatchSceneNode::setup(bool enabled, glitch::video::IVideoDriver *videoDriver)
{
    int number = m_batchMesh->sort(videoDriver);
    m_unk_12C = number;
    m_unk_144 = number;
    m_batchMesh->updateBoundingBox();
    m_batchMesh->initStaticSegmentBoundingBoxes();
    m_batchMesh->init();
    if (enabled) {
        return;
    }
    postCompile();
}
