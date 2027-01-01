// Gameplay/Core/Components/DebugDrawComponent.cpp
#include "glitch/ps/PSConstants.h"
#include "game/CDebugDrawComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CCollisionBody.h"
#include "game/CComponentDebugDraw.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CTargetableComponent.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/line3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/detail/IMaterialParameters.h"

extern glitch::IDevice *g_device;

void DebugRenderTriangle(const glitch::core::triangle3df &triangle, const glitch::video::SColor &color);
void DebugRenderLine(const glitch::core::line3df &line, const glitch::video::SColor &color, bool depthTest);

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > MaterialParameters;

static const float DEGREES_TO_RADIANS = 0.017453292f;

CDebugDrawComponent::CDebugDrawComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}

void CDebugDrawComponent::SetVisiblityCircle(float radius, float angle)
{
    m_unk_14.m_unk_24 = radius;
    m_unk_14.m_unk_28 = radius + radius;
    m_unk_14.m_unk_2C = angle * DEGREES_TO_RADIANS;
}

void CDebugDrawComponent::SetMeleeCircle(float radius, float angle)
{
    m_unk_44.m_unk_24 = radius;
    m_unk_44.m_unk_2C = angle * DEGREES_TO_RADIANS;
}

void CDebugDrawComponent::OnEvent(int, const void *)
{
}

CDebugDrawComponent::~CDebugDrawComponent()
{
    if (m_componentDebugDraw && m_componentDebugDraw != m_unk_8) {
        delete m_componentDebugDraw;
    }
}

void CDebugDrawComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        CComponentDebugDraw *data = new CComponentDebugDraw;
        m_componentDebugDraw = data;
        data->m_unk_4 = stream->ReadInt();
    } else {
        m_componentDebugDraw = static_cast<CComponentDebugDraw *>(m_unk_8);
    }
}

void CDebugDrawComponent::Update(int)
{
    m_unk_14.m_unk_0 = m_gameObject->m_unk_58;
    m_unk_44.m_unk_0 = m_gameObject->m_unk_58;
    m_unk_14.m_unk_18 = m_gameObject->m_unk_A8;

    if (m_gameObject->m_targetableComponent) {
        for (int i = 0; i < m_unk_74.size(); ++i) {
            DebugCapsule &capsule = m_unk_74[i];
            capsule.m_unk_0.m_unk_0 = m_gameObject->m_unk_58;
            capsule.m_unk_30.m_unk_0 = m_gameObject->m_unk_58;
            capsule.m_unk_60.m_unk_0 = m_gameObject->m_unk_58;
        }
    }
}

void CDebugDrawComponent::Draw()
{
    glitch::video::IVideoDriver *driver = reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver);
    glitch::core::matrix4 identity;
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), identity);
    driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> material = driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(2), true);
    glitch::core::vector4d<float> green(0.0f, 1.0f, 0.0f, 1.0f);
    unsigned short colorId = material->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);
    reinterpret_cast<MaterialParameters *>(material.get())->setParameterCvt(colorId, 0, green);
    driver->setMaterial(material, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    glitch::core::vector3df direction = m_unk_14.m_unk_18;
    glitch::core::matrix4 rotation;
    rotation.setRotationRadians(glitch::core::vector3df(0.0f, 0.0f, m_unk_14.m_unk_2C * -0.5f));
    rotation.transformVect(direction);
    m_unk_14.Draw(direction, m_unk_14.m_unk_2C);

    glitch::core::vector4d<float> red(1.0f, 0.0f, 0.0f, 1.0f);
    reinterpret_cast<MaterialParameters *>(material.get())->setParameterCvt(colorId, 0, red);
    driver->setMaterial(material, static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));
    m_unk_44.Draw(glitch::core::vector3df(1.0f, 0.0f, 0.0f), m_unk_44.m_unk_2C);

    if (m_gameObject->m_awarenessComponent) {
        const glitch::video::SColor white(0xff, 0xff, 0xff, 0xff);
        DebugRenderTriangle(m_gameObject->m_awarenessComponent->m_unk_10, white);
        const glitch::video::SColor magenta(0xff, 0xff, 0, 0xff);
        DebugRenderLine(m_gameObject->m_awarenessComponent->m_unk_34, magenta, false);
    }

    for (unsigned int i = 0; i < m_unk_80.size(); ++i) {
        const glitch::video::SColor cyan(0xff, 0, 0xff, 0xff);
        DebugRenderLine(m_unk_80[i], cyan, false);
    }
}

// Never called, so the linker dropped it. It is written here because the vector<line3d> templates
// stand in this file in the original and nothing else in the file uses them.
void CDebugDrawComponent::AddLine(const glitch::core::line3df &line)
{
    m_unk_80.push_back(line);
}

void CDebugDrawComponent::Init()
{
    m_unk_14.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, 1.0f);
    m_unk_44.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, 1.0f);

    CTargetableComponent *targetable = m_gameObject->m_targetableComponent;
    if (!targetable) {
        return;
    }

    int count = targetable->m_unk_18.size();
    m_unk_74.resize(count);
    for (int i = 0; i < count; ++i) {
        CCollisionBody *body = targetable->m_unk_18[i];
        DebugCapsule &capsule = m_unk_74[i];
        float radius = body->GetRadius();
        float height = body->GetHeight();

        capsule.m_unk_0.m_unk_C = glitch::core::vector3df(1.0f, 0.0f, 0.0f);
        capsule.m_unk_0.m_unk_24 = radius;
        capsule.m_unk_0.m_unk_28 = radius;
        capsule.m_unk_0.m_unk_2C = 360.0f;

        capsule.m_unk_30.m_unk_C = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
        capsule.m_unk_30.m_unk_24 = height;
        capsule.m_unk_30.m_unk_28 = height;

        capsule.m_unk_60.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, 1.0f);
        capsule.m_unk_60.m_unk_24 = radius;
        capsule.m_unk_60.m_unk_28 = height;
        capsule.m_unk_60.m_unk_2C = 360.0f;
    }
}

int CDebugDrawComponent::GetType() const
{
    return 0x24;
}
