#include "game/BufferedRenderer.h"
#include "game/MaterialData.h"
#include "gameswf/texture_cache.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"

struct BufferedRenderer::Batch {
    char pad_0[0x10];
    int m_unk_10;
    int m_unk_14;
    int m_unk_18;
    int m_unk_1C;
    int m_unk_20;
};

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>
> CMaterialParameters;

void BufferedRenderer::flush()
{
    Batch &batch = m_unk_2C.m_unk_0[m_unk_8];
    if (batch.m_unk_1C <= 0)
        return;

    gameswf::texture_cache::unlock_all(m_player_context);
    m_vertexStreams.get()->m_data = batch.m_unk_1C;
    m_vertexStreams.get()->addOffset(batch.m_unk_14 * 0x18);
    m_primitiveStream.m_buffer->reset(
        batch.m_unk_20 * 2,
        &m_unk_4C.m_unk_0[batch.m_unk_18],
        false);

    unsigned int vertexCount = batch.m_unk_1C;
    m_primitiveStream.m_unk_8 = batch.m_unk_20;
    m_primitiveStream.m_unk_C = 0;
    m_primitiveStream.m_unk_10 = vertexCount;
    m_primitiveStream.m_unk_16 = static_cast<unsigned short>(batch.m_unk_10);

    MaterialData *material;
    if (m_unk_4) {
        material = getWireMaterial();
    } else {
        material = &m_materials[m_unk_134];
        if (!material->m_material.get())
            material = &m_materials[0];
    }

    reinterpret_cast<CMaterialParameters *>(material->m_material.get())
        ->setParameter(material->m_unk_8, 0, m_unk_130);
    if (material->m_unk_A != 0xffff && m_unk_130.get()) {
        glitch::video::SColorf white = {1.0f, 1.0f, 1.0f, 0.0f};
        glitch::video::SColorf black = {0.0f, 0.0f, 0.0f, 0.0f};
        const glitch::video::SColorf &color =
            ((m_unk_130.get()->m_unk_24 >> 4) & 0x3f) == 2 ? white : black;
        reinterpret_cast<CMaterialParameters *>(material->m_material.get())
            ->setParameterCvt(material->m_unk_A, 0, color);
    }

    m_videoDriver->setMaterial(
        material->m_material,
        static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    {
        boost::intrusive_ptr<const glitch::video::CVertexStreams> streams = m_vertexStreams;
        m_videoDriver->draw(streams, m_primitiveStream, NULL);
    }

    m_vertexStreams.get()->addOffset(batch.m_unk_14 * -0x18);

    if (static_cast<int>(m_unk_0) == 1) {
        int previousIndex = m_unk_8;
        int currentIndex = ++m_unk_8;
        if (m_unk_2C.m_unk_4 <= currentIndex)
            m_unk_2C.resize(currentIndex + 1);

        Batch *current = &m_unk_2C.m_unk_0[currentIndex];
        Batch *previous = &m_unk_2C.m_unk_0[previousIndex];
        current->m_unk_14 = previous->m_unk_14 + previous->m_unk_1C;
        current->m_unk_18 = previous->m_unk_18 + previous->m_unk_20;
        current->m_unk_20 = 0;
        current->m_unk_1C = 0;
        return;
    }

    m_unk_8 = 0;
    Batch *first = &m_unk_2C.m_unk_0[0];
    first->m_unk_18 = 0;
    first->m_unk_14 = 0;
    first->m_unk_20 = 0;
    first->m_unk_1C = 0;
}

BufferedRenderer::BufferedRenderer(glitch::video::IVideoDriver *driver)
{
    m_unk_0 = gameswf::render_handler::BUFFER_MODE_0;
    m_unk_4 = false;
    m_unk_8 = 0;
    m_unk_C = 0;

    m_vertexStreams = glitch::video::CVertexStreams::allocate(1, 0x40000);

    if (driver) {
        boost::intrusive_ptr<glitch::video::IBuffer> buffer = driver->createBuffer(
            static_cast<glitch::video::E_BUFFER_TYPE>(1),
            glitch::video::EBU_4,
            0,
            NULL,
            true);
        m_primitiveStream.m_buffer = buffer.get();
        if (m_primitiveStream.m_buffer)
            m_primitiveStream.m_buffer->grab();
        m_primitiveStream.m_unk_4 = 0;
        m_primitiveStream.m_unk_8 = 0;
        m_primitiveStream.m_unk_C = 0;
        m_primitiveStream.m_unk_10 = 0;
        m_primitiveStream.m_unk_14 = 1;
        m_primitiveStream.m_unk_16 = 4;
    } else {
        m_primitiveStream.m_buffer = NULL;
        m_primitiveStream.m_unk_4 = 0;
        m_primitiveStream.m_unk_8 = 0;
        m_primitiveStream.m_unk_C = 0;
        m_primitiveStream.m_unk_10 = 0;
        m_primitiveStream.m_unk_14 = 1;
        m_primitiveStream.m_unk_16 = 4;
    }

    m_unk_2C.m_unk_0 = NULL;
    m_unk_2C.m_unk_4 = 0;
    m_unk_2C.m_unk_8 = 0;
    m_unk_2C.m_unk_C = false;
    m_unk_3C.m_unk_0 = NULL;
    m_unk_3C.m_unk_4 = 0;
    m_unk_3C.m_unk_8 = 0;
    m_unk_3C.m_unk_C = false;
    m_unk_4C.m_unk_0 = NULL;
    m_unk_4C.m_unk_4 = 0;
    m_unk_4C.m_unk_8 = 0;
    m_unk_4C.m_unk_C = false;

    m_videoDriver = driver;
    m_player_context = NULL;

    for (int i = 0; i < 17; ++i) {
        m_materials[i].m_materialRenderer.reset();
        m_materials[i].m_material.reset();
        m_materials[i].m_unk_8 = 0xffff;
        m_materials[i].m_unk_A = 0xffff;
    }
    m_unk_130.reset();
    m_unk_134 = gameswf::blend_mode::ID_0;

    boost::intrusive_ptr<glitch::video::IBuffer> buffer;
    if (driver) {
        buffer = driver->createBuffer(
            glitch::video::EBT_0,
            glitch::video::EBU_4,
            0,
            NULL,
            true);
    }

    {
        glitch::video::SVertexStreamData data;
        data.m_referenceCounted = buffer;
        data.m_buffer = 0xc;
        data.m_unk_8 = glitch::video::EVAVT_6;
        data.m_unk_C = 3;
        data.m_unk_E = 0x18;
        m_vertexStreams->setStream(&m_vertexStreams->m_unk_14, data, true);
    }

    {
        glitch::video::SVertexStreamData data;
        data.m_referenceCounted = buffer;
        data.m_buffer = 0;
        data.m_unk_8 = glitch::video::EVAVT_6;
        data.m_unk_C = 2;
        data.m_unk_E = 0x18;
        m_vertexStreams->setStream(&m_vertexStreams->m_unk_24, data, true);
    }

    {
        glitch::video::SVertexStreamData data;
        data.m_referenceCounted = buffer;
        data.m_buffer = 8;
        data.m_unk_8 = glitch::video::EVAVT_1;
        data.m_unk_C = 4;
        data.m_unk_E = 0x18;
        m_vertexStreams->setStream(&m_vertexStreams->m_unk_34, data, false);
    }

    ensureBufferCapacity(0x400);
}
