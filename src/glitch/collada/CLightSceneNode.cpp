#include "glitch/ps/PSConstants.h"
#include "glitch/collada/CLightSceneNode.h"
#include "functions.h"
#include "globals.h"



glitch::collada::CLightSceneNode::~CLightSceneNode()
{
}

char *glitch::collada::CLightSceneNode::getUID() const
{
    return const_cast<char *>(m_light->m_unk_0);
}

// place unknown
glitch::collada::CLightSceneNode::CLightSceneNode(const glitch::collada::CColladaDatabase &database, glitch::collada::SLight &light)
    : glitch::scene::CLightSceneNode(true), glitch::collada::IObject(database), m_light(&light)
{
    enum { COLLADA_AMBIENT, COLLADA_POINT, COLLADA_SPOT, COLLADA_DIRECTIONAL };
    enum { POINT_LIGHT, SPOT_LIGHT, DIRECTIONAL_LIGHT, AMBIENT_LIGHT };

    const float scale = light.m_unk_10 / 255.0f;
    const glitch::video::SColorf color(light.m_unk_C * scale, light.m_unk_D * scale, light.m_unk_E * scale, light.m_unk_F * scale);
    m_unk_11C->setSpecularColor(color);

    switch (light.m_unk_8) {
    case COLLADA_POINT:
        m_unk_11C->setType(POINT_LIGHT);
        m_unk_11C->setDiffuseColor(color);
        m_unk_11C->m_unk_34.X = light.m_unk_14[0];
        m_unk_11C->m_unk_34.Y = light.m_unk_14[1];
        m_unk_11C->m_unk_34.Z = light.m_unk_14[2];
        break;
    case COLLADA_SPOT:
        m_unk_11C->setType(SPOT_LIGHT);
        m_unk_11C->setDiffuseColor(color);
        m_unk_11C->m_unk_34.X = light.m_unk_14[0];
        m_unk_11C->m_unk_34.Y = light.m_unk_14[1];
        m_unk_11C->m_unk_34.Z = light.m_unk_14[2];
        m_unk_11C->m_outerConeAngle = light.m_unk_14[3];
        m_unk_11C->m_falloff = light.m_unk_14[4];
        break;
    case COLLADA_DIRECTIONAL:
        m_unk_11C->setType(DIRECTIONAL_LIGHT);
        m_unk_11C->setDiffuseColor(color);
        break;
    case COLLADA_AMBIENT:
        m_unk_11C->setType(AMBIENT_LIGHT);
        m_unk_11C->setAmbientColor(color);
        m_unk_11C->setDiffuseColor(glitch::video::SColorf(0.0f, 0.0f, 0.0f, 0.0f));
        m_unk_11C->setSpecularColor(glitch::video::SColorf(0.0f, 0.0f, 0.0f, 0.0f));
        break;
    }
    doLightRecalc();
}
