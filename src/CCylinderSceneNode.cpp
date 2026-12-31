#include "game/CCylinderSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include "game/CLevel.h"
#include "glitch/core/vector3d.h"

typedef glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> SMapBuffer;

enum { FACE_NONE, FACE_FRONT, FACE_BACK, FACE_BOTH };

static inline bool HasFront(int faceType)
{
    return faceType == FACE_FRONT || faceType == FACE_BOTH;
}

static inline bool HasBack(int faceType)
{
    return faceType == FACE_BACK || faceType == FACE_BOTH;
}



const glitch::core::aabbox3df &CCylinderSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

glitch::scene::E_SCENE_NODE_TYPE CCylinderSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x7963766e);
}

void CCylinderSceneNode::Init()
{
    boost::intrusive_ptr<glitch::video::CMaterial> mat0 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
    m_unk_160 = mat0;

    boost::intrusive_ptr<glitch::video::CMaterial> mat1 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(1), true);
    m_unk_164 = mat1;

    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);

    m_unk_168 = glitch::video::CVertexStreams::allocate(0, 0x40000);
    m_unk_16C = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(0),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);

    m_unk_168->setStream(&m_unk_168->getStreams()[0],
        glitch::video::SVertexStreamData(m_unk_16C, 0, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 3, 0x10), false);

    m_unk_168->setStream(&m_unk_168->getStreams()[1],
        glitch::video::SVertexStreamData(m_unk_16C, 0xc, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1), 4, 0x10), false);

    m_unk_170 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);
    m_unk_174 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);

    m_unk_118.Alpha = 0xff;
    m_unk_118.Blue = 0xff;
    m_unk_118.Green = 0;
    m_unk_118.Red = 0;

    m_unk_11C.Alpha = 0xff;
    m_unk_11C.Blue = 0xff;
    m_unk_11C.Green = 0;
    m_unk_11C.Red = 0;

    m_unk_120.Alpha = 0xff;
    m_unk_120.Blue = 0xff;
    m_unk_120.Green = 0;
    m_unk_120.Red = 0xff;

    m_unk_124.Alpha = 0xff;
    m_unk_124.Blue = 0xff;
    m_unk_124.Green = 0xff;
    m_unk_124.Red = 0;

    m_unk_128 = 1;
    m_unk_12C = 1;
    m_unk_130 = 1;
    m_unk_134 = false;
    m_unk_138 = 50.0f;
    m_unk_13C = 100.0f;
    m_unk_140 = 8;
    m_unk_144 = 8;

    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeTopColor(const glitch::video::SColor &color)
{
    m_unk_118 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeBottomColor(const glitch::video::SColor &color)
{
    m_unk_11C = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeEvenFacesColor(const glitch::video::SColor &color)
{
    m_unk_120 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeOddFacesColor(const glitch::video::SColor &color)
{
    m_unk_124 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeRadius(float radius)
{
    m_unk_138 = radius;
    GenerateCylinderVertices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeHeight(float height)
{
    m_unk_13C = height;
    GenerateCylinderVertices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeNoSectors(int sectors)
{
    m_unk_140 = sectors;
    if (sectors < m_unk_144)
        m_unk_144 = sectors;

    m_unk_184 = -1;
    m_unk_188 = -1;
    m_unk_18C = -1;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

struct CylinderVertex
{
    glitch::core::vector3df position;
    glitch::video::SColor color;
};

void CCylinderSceneNode::GenerateCylinderVertices()
{
    const int capVertexCount = m_unk_140 * 2 + 2;
    int vertexCount = capVertexCount + m_unk_140 * 4;
    m_unk_178 = vertexCount;
    if (vertexCount <= 0) {
        return;
    }

    if (m_unk_184 == -1) {
        m_unk_168->m_data = static_cast<unsigned int>(vertexCount);
        void *mem = operator new[](static_cast<unsigned long>(m_unk_178 * 16));
        m_unk_16C->reset(static_cast<unsigned int>(m_unk_178 * 16), mem, true);
        m_unk_184 = m_unk_178;
    }

    glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS,
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> mapBuf(
        m_unk_16C, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    CylinderVertex *vertices = reinterpret_cast<CylinderVertex *>(mapBuf.m_vertex);

    const glitch::core::vector3df topCenter(0.0f, 0.0f, m_unk_13C);
    const float topRadius = m_unk_138;
    vertices[0].position = topCenter;
    vertices[0].color = m_unk_118;
    int index = 1;
    for (int i = 0; i < m_unk_140; i++) {
        glitch::core::vector3df position(topRadius, 0.0f, topCenter.Z);
        position.rotateXYBy(i * 360.0f / m_unk_140, topCenter);
        vertices[index].position = position;
        vertices[index].color = m_unk_118;
        index++;
    }

    const glitch::core::vector3df bottomCenter(0.0f, 0.0f, 0.0f);
    const float bottomRadius = m_unk_138;
    vertices[index].position = bottomCenter;
    vertices[index].color = m_unk_11C;
    index++;
    for (int i = 0; i < m_unk_140; i++) {
        glitch::core::vector3df position(bottomRadius, 0.0f, 0.0f);
        position.rotateXYBy(i * 360.0f / m_unk_140, bottomCenter);
        vertices[index].position = position;
        vertices[index].color = m_unk_11C;
        index++;
    }

    for (int i = 0; i < m_unk_140; i++) {
        vertices[index].position = vertices[i + 1].position;
        vertices[index].color = (i & 1) ? m_unk_124 : m_unk_120;
        index++;
        vertices[index].position = vertices[i == m_unk_140 - 1 ? 1 : i + 2].position;
        vertices[index].color = (i & 1) ? m_unk_124 : m_unk_120;
        index++;
        vertices[index].position = vertices[m_unk_140 + 1 + (i == m_unk_140 - 1 ? 1 : i + 2)].position;
        vertices[index].color = (i & 1) ? m_unk_124 : m_unk_120;
        index++;
        vertices[index].position = vertices[m_unk_140 + 1 + i + 1].position;
        vertices[index].color = (i & 1) ? m_unk_124 : m_unk_120;
        index++;
    }

    mapBuf.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                 static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
}

void CCylinderSceneNode::SetTopFaceType(int faceType)
{
    m_unk_128 = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetBottomFaceType(int faceType)
{
    m_unk_12C = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetSectorsFaceType(int faceType)
{
    m_unk_130 = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetNoSectorsEnabled(int sectors)
{
    if (sectors < 0)
        sectors = 0;
    if (sectors > m_unk_140)
        sectors = m_unk_140;

    m_unk_144 = sectors;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::EnableClosed(bool closed)
{
    m_unk_134 = closed;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::render(void *renderPass)
{
    unsigned int pass = reinterpret_cast<unsigned int>(renderPass);
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver) {
        return;
    }

    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), getAbsoluteTransformation());

    if (pass <= 1 && m_unk_17C > 0) {
        driver->setMaterial(getMaterial(0), NULL);
        driver->draw(m_unk_168, glitch::video::CPrimitiveStream(m_unk_170, 0, m_unk_17C, 0, m_unk_178, 1, 6), NULL);
    }

    if ((pass == 0 || pass == 2) && m_unk_180 > 0) {
        driver->setMaterial(getMaterial(1), NULL);
        driver->draw(m_unk_168, glitch::video::CPrimitiveStream(m_unk_174, 0, m_unk_180, 0, m_unk_178, 1, 6), NULL);
    }
}

bool CCylinderSceneNode::onRegisterSceneNode()
{
    if (!CLevel::s_bDebugCol)
        return false;

    const glitch::scene::E_SCENE_NODE_RENDER_PASS pass =
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3);

    if (m_unk_17C > 0) {
        m_sceneManager->registerNodeForRendering(
            this, getMaterial(0), reinterpret_cast<void *>(1), pass, nullptr, 0x7fffffff);
    }
    if (m_unk_180 > 0) {
        m_sceneManager->registerNodeForRendering(
            this, getMaterial(1), reinterpret_cast<void *>(2), pass, nullptr, 0x7fffffff);
    }

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

CCylinderSceneNode::CCylinderSceneNode(int type)
    : glitch::scene::ISceneNode(
          type,
          glitch::core::vector3df(0.0f, 0.0f, 0.0f),
          glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f)),
      m_boundingBox(-1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f)
{
    m_unk_184 = -1;
    m_unk_188 = -1;
    m_unk_18C = -1;
}

boost::intrusive_ptr<glitch::video::CMaterial> CCylinderSceneNode::getMaterial(unsigned int materialIndex) const
{
    if (materialIndex == 0)
        return m_unk_160;
    return m_unk_164;
}

int CCylinderSceneNode::getMaterialCount()
{
    return 2;
}

void CCylinderSceneNode::UpdateVertexBuffer()
{
    glitch::core::aabbox3df boundingBox;
    const float radius = m_unk_138;
    const float negativeRadius = -radius;
    boundingBox.MinEdge = glitch::core::vector3df(negativeRadius, negativeRadius, -0.0f);
    boundingBox.MaxEdge = glitch::core::vector3df(radius, radius, m_unk_13C);
    setBoundingBox(boundingBox);
}

void CCylinderSceneNode::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}

void CCylinderSceneNode::GenerateCylinderIndices()
{
    const bool isOpen = m_unk_134 && m_unk_144 < m_unk_140 && m_unk_144 > 0;

    const int capTriangles = m_unk_140 * 2;
    const int sideTriangles = m_unk_140 * 4;
    const int indexCount = (capTriangles + m_unk_140) * 4 + (capTriangles + sideTriangles) * 2;
    if (indexCount <= 0)
        return;

    if (m_unk_188 == -1) {
        m_unk_170->reset(indexCount * sizeof(unsigned short), new unsigned short[indexCount], true);
        m_unk_188 = indexCount;
    }
    if (m_unk_18C == -1) {
        m_unk_174->reset(indexCount * sizeof(unsigned short), new unsigned short[indexCount], true);
        m_unk_18C = indexCount;
    }

    SMapBuffer opaqueBuffer(m_unk_170, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    unsigned short *opaqueIndices = reinterpret_cast<unsigned short *>(opaqueBuffer.m_vertex);
    SMapBuffer transparentBuffer(m_unk_174, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    unsigned short *transparentIndices = reinterpret_cast<unsigned short *>(transparentBuffer.m_vertex);
    m_unk_17C = 0;
    m_unk_180 = 0;

    if (m_unk_128 > FACE_NONE) {
        int *count;
        unsigned short *indices;
        if (m_unk_118.Alpha == 0xff) {
            count = &m_unk_17C;
            indices = opaqueIndices;
        } else {
            count = &m_unk_180;
            indices = transparentIndices;
        }
        for (int i = 0; i < m_unk_144; i++) {
            if (HasBack(m_unk_128)) {
                indices[(*count)++] = 0;
                indices[(*count)++] = i == m_unk_140 - 1 ? 1 : i + 2;
                indices[(*count)++] = i + 1;
            }
            if (HasFront(m_unk_128)) {
                indices[(*count)++] = 0;
                indices[(*count)++] = i + 1;
                indices[(*count)++] = i == m_unk_140 - 1 ? 1 : i + 2;
            }
        }
    }

    if (m_unk_12C > FACE_NONE) {
        int *count;
        unsigned short *indices;
        if (m_unk_11C.Alpha == 0xff) {
            count = &m_unk_17C;
            indices = opaqueIndices;
        } else {
            count = &m_unk_180;
            indices = transparentIndices;
        }
        for (int i = 0; i < m_unk_144; i++) {
            if (HasBack(m_unk_12C)) {
                indices[(*count)++] = m_unk_140 + 1;
                indices[(*count)++] = m_unk_140 + 2 + i;
                indices[(*count)++] = i == m_unk_140 - 1 ? m_unk_140 + 2 : m_unk_140 + 3 + i;
            }
            if (HasFront(m_unk_12C)) {
                indices[(*count)++] = m_unk_140 + 1;
                indices[(*count)++] = i == m_unk_140 - 1 ? m_unk_140 + 2 : m_unk_140 + 3 + i;
                indices[(*count)++] = m_unk_140 + 2 + i;
            }
        }
    }

    int vertex = (m_unk_140 + 1) * 2;
    for (int i = 0; i < m_unk_144; i++) {
        const glitch::video::SColor &color = (i & 1) ? m_unk_124 : m_unk_120;
        int *count;
        unsigned short *indices;
        if (color.Alpha == 0xff) {
            count = &m_unk_17C;
            indices = opaqueIndices;
        } else {
            count = &m_unk_180;
            indices = transparentIndices;
        }
        if (HasBack(m_unk_130)) {
            indices[(*count)++] = vertex;
            indices[(*count)++] = vertex + 1;
            indices[(*count)++] = vertex + 2;
        }
        if (HasFront(m_unk_130)) {
            indices[(*count)++] = vertex;
            indices[(*count)++] = vertex + 2;
            indices[(*count)++] = vertex + 1;
        }
        if (HasBack(m_unk_130)) {
            indices[(*count)++] = vertex + 2;
            indices[(*count)++] = vertex + 3;
            indices[(*count)++] = vertex;
        }
        if (HasFront(m_unk_130)) {
            indices[(*count)++] = vertex + 2;
            indices[(*count)++] = vertex;
            indices[(*count)++] = vertex + 3;
        }
        vertex += 4;
    }

    if (isOpen) {
        int *count;
        unsigned short *indices;

        vertex -= 4;
        const glitch::video::SColor &color = (m_unk_144 & 1) ? m_unk_120 : m_unk_124;
        if (m_unk_118.Alpha == 0xff && m_unk_11C.Alpha == 0xff && color.Alpha == 0xff) {
            count = &m_unk_17C;
            indices = opaqueIndices;
        } else {
            count = &m_unk_180;
            indices = transparentIndices;
        }
        if (HasBack(m_unk_130)) {
            indices[(*count)++] = vertex + 1;
            indices[(*count)++] = 0;
            indices[(*count)++] = vertex + 2;
        }
        if (HasFront(m_unk_130)) {
            indices[(*count)++] = vertex + 1;
            indices[(*count)++] = vertex + 2;
            indices[(*count)++] = 0;
        }
        if (HasBack(m_unk_130)) {
            indices[(*count)++] = 0;
            indices[(*count)++] = m_unk_140 + 1;
            indices[(*count)++] = vertex + 2;
        }
        if (HasFront(m_unk_130)) {
            indices[(*count)++] = 0;
            indices[(*count)++] = vertex + 2;
            indices[(*count)++] = m_unk_140 + 1;
        }

        vertex = (m_unk_140 + 1) * 2;
        if (m_unk_118.Alpha == 0xff && m_unk_11C.Alpha == 0xff && m_unk_120.Alpha == 0xff) {
            count = &m_unk_17C;
            indices = opaqueIndices;
        } else {
            count = &m_unk_180;
            indices = transparentIndices;
        }
        if (HasBack(m_unk_130)) {
            indices[(*count)++] = vertex;
            indices[(*count)++] = vertex + 3;
            indices[(*count)++] = 0;
        }
        if (HasFront(m_unk_130)) {
            indices[(*count)++] = vertex;
            indices[(*count)++] = 0;
            indices[(*count)++] = vertex + 3;
        }
        if (HasBack(m_unk_130)) {
            indices[(*count)++] = 0;
            indices[(*count)++] = vertex + 3;
            indices[(*count)++] = m_unk_140 + 1;
        }
        if (HasFront(m_unk_130)) {
            indices[(*count)++] = 0;
            indices[(*count)++] = m_unk_140 + 1;
            indices[(*count)++] = vertex + 3;
        }
    }

    opaqueBuffer.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    transparentBuffer.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
}

CCylinderSceneNode::~CCylinderSceneNode()
{
    m_unk_160 = NULL;
    m_unk_164 = NULL;
}
