#include "glitch/collada/CRootSceneNode.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::CRootSceneNode::onPostLoad()
{
    attachSkin();
    attachCameras();
    attachParticleSystems();
    updateAbsolutePosition(1);
    computeBoundingBox();
    m_unk_108 = m_unk_108 | 0x100;
    m_unk_190 = 1;
}
