// render_handler_glitch.cpp: draws the Flash movies of gameswf with glitch
#include "std.h"
#include <cmath>
#include <algorithm>
#include "fwd.h"
#include "functions.h"
#include "globals.h"
#include "game/render_handler_glitch.h"
#include "game/BufferedRenderer.h"
#include "game/MaterialData.h"
#include "game/bitmap_info_ogl.h"
#include "gameswf/character.h"
#include "gameswf/image_rgb.h"
#include "gameswf/image_rgba.h"
#include "gameswf/membuf.h"
#include "gameswf/render_cache.h"
#include "gameswf/texture_cache.h"
#include "gameswf/tu_string.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/CImage.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/SScopedDriverOption.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"

#pragma GCC visibility push(hidden)
extern unsigned char (*g_00514238)[0x28]; // descriptions of the pixel formats
#pragma GCC visibility pop

// filter of the engine for every filter_mode
static const int s_filter_map[] = { 0, 1, 2, 3, 4, 5 };

static unsigned char s_no_bitmap_data[4 * 4] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

namespace gameswf {
struct vector3df {
    float m_unk_0;
    float m_unk_4;
    float m_unk_8;
};

struct vector2df {
    float m_unk_0;
    float m_unk_4;
};

struct vertex {
    float m_unk_0;
    float m_unk_4;
    gameswf::rgba m_unk_8;
    float m_unk_C;
    float m_unk_10;
    float m_unk_14;
};
}

namespace glitch { namespace core {
template<typename T0> CMatrix4<T0> buildProjectionMatrixOrtho(T0, T0, T0, T0);
}}

enum { FILL_NONE, FILL_COLOR, FILL_BITMAP_REPEAT, FILL_BITMAP_CLAMP };
enum { LINE_STYLE = 2 };
enum { MASK_OFF, MASK_WRITE, MASK_TEST };
enum { WIRE_MATERIAL = 16, MATERIAL_COUNT = 17 };
enum { MASK_BATCH_SIZE = 0x100 };

static const gameswf::blend_mode::id MASK_BLEND_MODE = static_cast<gameswf::blend_mode::id>(15);
static const glitch::video::E_PRIMITIVE_TYPE LINE_STRIP = static_cast<glitch::video::E_PRIMITIVE_TYPE>(1);
static const glitch::video::E_PRIMITIVE_TYPE TRIANGLE_STRIP = static_cast<glitch::video::E_PRIMITIVE_TYPE>(4);
static const glitch::video::E_PRIMITIVE_TYPE TRIANGLE_LIST = static_cast<glitch::video::E_PRIMITIVE_TYPE>(6);
static const glitch::video::E_POLYGON_MODE POLYGON_FILL = static_cast<glitch::video::E_POLYGON_MODE>(0);
static const glitch::video::E_POLYGON_MODE POLYGON_LINE = static_cast<glitch::video::E_POLYGON_MODE>(1);
static const glitch::video::E_TEXTURE_CLAMP WRAP_REPEAT = static_cast<glitch::video::E_TEXTURE_CLAMP>(0);
static const glitch::video::E_TEXTURE_CLAMP WRAP_CLAMP = static_cast<glitch::video::E_TEXTURE_CLAMP>(2);
static const glitch::video::E_COMPARE_FUNC DEPTH_MASK_FUNC = static_cast<glitch::video::E_COMPARE_FUNC>(2);
static const glitch::video::E_COMPARE_FUNC DEPTH_WRITE_FUNC = static_cast<glitch::video::E_COMPARE_FUNC>(3);
static const glitch::video::E_BUFFER_TYPE VERTEX_BUFFER = static_cast<glitch::video::E_BUFFER_TYPE>(0);
static const glitch::video::E_BUFFER_TYPE INDEX_BUFFER = static_cast<glitch::video::E_BUFFER_TYPE>(1);

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

static inline CMaterialParameters *getParameters(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    return reinterpret_cast<CMaterialParameters *>(material.get());
}

static inline float getScaleSum(const gameswf::matrix &matrix)
{
    float xScale = std::sqrt(matrix.m_unk_0 * matrix.m_unk_0 + matrix.m_unk_4 * matrix.m_unk_4);
    if (matrix.m_unk_0 * matrix.m_unk_10 - matrix.m_unk_4 * matrix.m_unk_C < 0.0f)
        xScale = -xScale;
    const float yScale = std::sqrt(matrix.m_unk_10 * matrix.m_unk_10 + matrix.m_unk_C * matrix.m_unk_C);
    return std::fabs(xScale) + std::fabs(yScale);
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver, glitch::video::ITexture *texture)
    : m_unk_C(false), m_unk_D(false), m_unk_10(texture), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(NULL), m_width(texture->m_unk_C.Width, texture->m_unk_C.Height), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver)
    : m_unk_C(false), m_unk_D(false), m_unk_10(NULL), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(NULL), m_width(0, 0), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver, int width, int height,
    const gameswf::membuf *data)
    : m_unk_C(false), m_unk_D(false), m_unk_10(NULL), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(data), m_width(width, height), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver, gameswf::image_rgba *image)
    : m_unk_C(false), m_unk_D(false), m_unk_10(NULL), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(NULL), m_width(image->m_unk_C, image->m_unk_10), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
    m_unk_18 = driver->m_textureManager->createImage(glitch::video::EPF_A8_R8_G8_B8,
        glitch::core::dimension2di(image->m_unk_C, image->m_unk_10));

    unsigned char *destination = reinterpret_cast<unsigned char *>(m_unk_18->m_unk_8);
    const unsigned char *source = image->m_unk_8;
    const int pixelCount = image->m_unk_C * image->m_unk_10;
    for (int i = 0; i < pixelCount; ++i) {
        const unsigned char red = source[i * 4];
        const unsigned char green = source[i * 4 + 1];
        const unsigned char blue = source[i * 4 + 2];
        const unsigned char alpha = source[i * 4 + 3];
        destination[i * 4] = alpha;
        destination[i * 4 + 1] = red;
        destination[i * 4 + 2] = green;
        destination[i * 4 + 3] = blue;
    }
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver, int width, int height,
    unsigned char *data)
    : m_unk_C(false), m_unk_D(false), m_unk_10(NULL), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(NULL), m_width(width, height), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
    m_unk_18 = driver->m_textureManager->createImage(glitch::video::EPF_A8,
        glitch::core::dimension2di(width, height));
    if (data)
        memcpy(m_unk_18->m_unk_8, data, height * width);
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver, gameswf::image_rgb *image)
    : m_unk_C(false), m_unk_D(false), m_unk_10(NULL), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(NULL), m_width(image->m_unk_C, image->m_unk_10), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
    m_unk_18 = driver->m_textureManager->createImage(glitch::video::EPF_A8_R8_G8_B8,
        glitch::core::dimension2di(image->m_unk_C, image->m_unk_10));

    unsigned char *destination = reinterpret_cast<unsigned char *>(m_unk_18->m_unk_8);
    for (int y = 0; y < image->m_unk_10; ++y) {
        const unsigned char *source = reinterpret_cast<const unsigned char *>(gameswf::scanline(image, y));
        for (int x = 0; x < image->m_unk_C; ++x) {
            destination[0] = 0xff;
            destination[1] = source[0];
            destination[2] = source[1];
            destination[3] = source[2];
            destination += 4;
            source += 3;
        }
    }
}

// sets the texture manager's option for tiled textures and puts the old value back at the end
struct ScopedTiling {
    ScopedTiling(glitch::video::CTextureManager *manager, bool enable) : m_manager(manager), m_previous(false)
    {
        if (m_manager) {
            m_previous = get();
            if (enable != m_previous)
                set(enable);
        }
    }
    ~ScopedTiling()
    {
        if (m_manager && get() != m_previous)
            set(m_previous);
    }
    bool get() const { return (m_manager->m_unk_74 >> 4) & 1; }
    void set(bool enable)
    {
        if (enable)
            m_manager->m_unk_74 |= 0x10;
        else
            m_manager->m_unk_74 &= ~0x10;
    }

    glitch::video::CTextureManager *m_manager;
    bool m_previous;
};

static inline bool hasFeature(const glitch::video::IVideoDriver *driver, unsigned int feature)
{
    return (driver->m_unk_74 & feature) != 0;
}

void bitmap_info_ogl::layout()
{
    if (!m_unk_10) {
        char name[64];
        sprintf(name, "bitmap_info_ogl_0x%x", this);

        glitch::video::SScopedDriverOption option(m_videoDriver, glitch::video::EVDO_16, false);

        glitch::video::CTextureManager *textureManager = m_videoDriver->m_textureManager;
        ScopedTiling tiling(textureManager, m_unk_C);

        if (m_unk_18) {
            if (m_unk_C && hasFeature(m_videoDriver, 0x2000) && hasFeature(m_videoDriver, 0x4000)
                && !(g_00514238[m_unk_18->m_unk_20][0] & 8) && !m_unk_18->m_unk_28) {
                m_unk_10 = m_videoDriver->m_textureManager->addTexture(name, m_unk_18, false,
                    glitch::video::ETL_LINEAR_UNIFORM_PITCH);
            } else {
                m_unk_10 = m_videoDriver->m_textureManager->addTexture(name, m_unk_18, false,
                    glitch::video::ETL_LINEAR);
            }
            m_unk_D = true;
            m_unk_10->setMinFilter(s_filter_map[m_unk_2C]);
            m_unk_10->setMagFilter(s_filter_map[m_mag_filter]);
            m_unk_18 = NULL;
        } else if (m_membuf) {
            glitch::io::IReadFile *file = glitch::io::createMemoryReadFile(
                m_membuf->m_unk_8, m_membuf->m_unk_0, name, false);
            m_unk_10 = m_videoDriver->m_textureManager->getTexture(file, NULL, false);
            m_unk_10->setMinFilter(s_filter_map[m_unk_2C]);
            m_unk_10->setMagFilter(s_filter_map[m_mag_filter]);
            m_unk_D = true;
            file->drop();
            gameswf::destruct(m_membuf);
            m_membuf = NULL;
        }
    }
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *driver, int width, int height)
    : m_unk_C(false), m_unk_D(true), m_unk_10(NULL), m_referenceCounted(NULL), m_unk_18(NULL),
      m_membuf(NULL), m_width(width, height), m_videoDriver(driver),
      m_unk_2C(FILTER_MODE_1), m_mag_filter(FILTER_MODE_1)
{
    m_unk_10 = driver->m_textureManager->addTexture(glitch::core::dimension2di(width, height),
        "gameswf_target", glitch::video::EPF_R8_G8_B8_A8, true);
    m_referenceCounted = driver->createRenderTarget(m_unk_10, 0);
}

namespace glitch { namespace video {

void setColorMask(const boost::intrusive_ptr<CMaterial> &material, unsigned char,
    bool red, bool green, bool blue, bool alpha)
{
    material->m_unk_4->m_videoDriver->setColorMask(red, green, blue, alpha);
}

}}

void bitmap_info_ogl::activate()
{
}

void bitmap_info_ogl::set_writable()
{
    m_unk_C = true;
}

int bitmap_info_ogl::get_width() const
{
    return m_width.Width;
}

int bitmap_info_ogl::get_height() const
{
    return m_width.Height;
}

void render_handler_glitch::open()
{
}

int render_handler_glitch::get_orientation()
{
    return 0;
}

void render_handler_glitch::set_antialiased(bool value)
{
}

bool render_handler_glitch::create_video_handler()
{
    return 0;
}

void render_handler_glitch::clear_frame_buffer()
{
}

void render_handler_glitch::read_frame_buffer(int value, int value2, int value3, int value4, unsigned char *values)
{
}

void render_handler_glitch::set_wire_frame(bool value)
{
    m_bufferedRenderer.m_unk_4 = value;
}

void render_handler_glitch::set_context(gameswf::player_context *value)
{
    m_player_context = value;
    m_bufferedRenderer.m_player_context = value;
}

void render_handler_glitch::end_display_callback()
{
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2), *reinterpret_cast<const glitch::core::matrix4 *>(&m_unk_110));
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(0), m_unk_110.m_unk_44);
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), m_unk_110.m_unk_88);
}

void render_handler_glitch::set_matrix(const gameswf::matrix &value)
{
    m_matrix.m_unk_0 = value.m_unk_0;
    m_matrix.m_unk_4 = value.m_unk_4;
    m_matrix.m_unk_8 = value.m_unk_8;
    m_matrix.m_unk_C = value.m_unk_C;
    m_matrix.m_unk_10 = value.m_unk_10;
    m_matrix.m_unk_14 = value.m_unk_14;
}

void render_handler_glitch::set_cxform(const gameswf::cxform &value)
{
    m_cxform.m_unk_0 = value.m_unk_0;
    m_cxform.m_unk_4 = value.m_unk_4;
    m_cxform.m_unk_8 = value.m_unk_8;
    m_cxform.m_unk_C = value.m_unk_C;
    m_cxform.m_unk_10 = value.m_unk_10;
    m_cxform.m_unk_14 = value.m_unk_14;
    m_cxform.m_unk_18 = value.m_unk_18;
    m_cxform.m_unk_1C = value.m_unk_1C;
}

void render_handler_glitch::fill_style_disable(int side)
{
    m_fill_style[side].m_unk_0 = FILL_NONE;
}

void render_handler_glitch::line_style_width(float width)
{
    m_fill_style[LINE_STYLE].m_unk_48 = width;
}

bool render_handler_glitch::is_visible(const gameswf::rect &bound)
{
    gameswf::rect frame;
    frame.m_unk_0 = 0.0f;
    frame.m_unk_4 = m_unk_328;
    frame.m_unk_8 = 0.0f;
    frame.m_unk_C = m_unk_32C;
    if (bound.m_unk_0 > frame.m_unk_4)
        return false;
    if (frame.m_unk_0 > bound.m_unk_4)
        return false;
    if (frame.m_unk_8 > bound.m_unk_C)
        return false;
    if (bound.m_unk_8 > frame.m_unk_C)
        return false;
    return true;
}

void bitmap_info_ogl::unlock()
{
    m_unk_10.get()->unmap();
}

namespace glitch { namespace video {

static inline SRenderPass &getRenderPass(const boost::intrusive_ptr<CMaterial> &material)
{
    const unsigned char technique = material->getTechnique();
    return material->m_unk_4->getRenderPass(technique, 0);
}

static inline void setLineWidth(const boost::intrusive_ptr<CMaterial> &material, float width)
{
    SRenderPass &pass = getRenderPass(material);
    const float previous = pass.m_unk_C;
    pass.m_unk_C = width;
    if (width != previous)
        pass.m_unk_30 = true;
}

}}

MaterialData *BufferedRenderer::getWireMaterial()
{
    MaterialData *data = &m_materials[WIRE_MATERIAL];
    glitch::video::setLineWidth(data->m_material, 1.0f);
    glitch::video::setColorMask(data->m_material, true, true, true, true);
    glitch::video::setBlendEnable(data->m_material, false);
    glitch::video::setDepthTestEnable(data->m_material, false);
    glitch::video::setPolygonModeFront(data->m_material, POLYGON_LINE);
    glitch::video::setPolygonModeBack(data->m_material, POLYGON_LINE);
    return data;
}

void BufferedRenderer::applyMaskState(int state)
{
    const boost::intrusive_ptr<glitch::video::CMaterial> &material = getMaterial()->m_material;
    if (state == MASK_OFF) {
        glitch::video::setDepthTestEnable(material, false);
        glitch::video::setDepthMask(material, false);
        glitch::video::setColorMask(material, true, true, true, true);
    } else if (state == MASK_WRITE) {
        glitch::video::setDepthTestEnable(material, true);
        glitch::video::setDepthFunc(material, DEPTH_WRITE_FUNC);
        glitch::video::setDepthMask(material, true);
        glitch::video::setBlendEnable(material, false);
        glitch::video::setColorMask(material, false, false, false, false);
    } else if (state == MASK_TEST) {
        glitch::video::setDepthTestEnable(material, true);
        glitch::video::setDepthFunc(material, DEPTH_MASK_FUNC);
        glitch::video::setDepthMask(material, false);
        glitch::video::setBlendEnable(material, true);
        glitch::video::setColorMask(material, true, true, true, true);
    }
}

void BufferedRenderer::ensureBufferCapacity(int value)
{
    if (m_unk_C < value) {
        m_unk_3C.resize(value);
        m_vertexStreams->getStreams()[0].m_unk_0->reset(value * 0x18, m_unk_3C.m_unk_0, 0);
        m_unk_4C.resize(value * 2);
        m_unk_C = value;
    }
}

void render_handler_glitch::set_buffer_capacity(gameswf::render_handler::buffer_mode mode, int capacity)
{
    m_bufferedRenderer.m_unk_0 = mode;
    m_bufferedRenderer.ensureBufferCapacity(capacity);
}

void BufferedRenderer::reset()
{
    m_vertexStreams->m_data = 0;
    m_primitiveStream.m_unk_8 = 0;
    m_primitiveStream.m_unk_C = 0;
    m_primitiveStream.m_unk_10 = 0;

    m_unk_8 = 0;
    if (m_unk_2C.size() <= 0)
        m_unk_2C.resize(1);
    Batch &batch = m_unk_2C[m_unk_8];
    batch.m_unk_14 = batch.m_unk_18 = 0;
    batch.m_unk_1C = batch.m_unk_20 = 0;

    const boost::intrusive_ptr<glitch::video::CMaterial> &material = m_materials[0].m_material;
    glitch::video::setColorMask(material, true, true, true, true);
    glitch::video::setBlendEnable(material, true);
    glitch::video::setDepthTestEnable(material, false);
    glitch::video::setPolygonModeFront(material, POLYGON_FILL);
    glitch::video::setPolygonModeBack(material, POLYGON_FILL);
}

static inline void getPosition(const Vertex &vertex, glitch::core::vector2df &position)
{
    position.X = vertex.m_unk_C;
    position.Y = vertex.m_unk_10;
}

static inline void positionTo(const Vertex &v, glitch::core::vector2df &out) { out.X = v.m_unk_C; out.Y = v.m_unk_10; }
bool render_handler_glitch::process_mask_intersection(Vertex *vertices, int vertexCount,
    const unsigned short *indices, int indexCount, glitch::video::E_PRIMITIVE_TYPE primitiveType)
{
    if (m_unk_368 <= 0 || m_bufferedRenderer.m_unk_134 != MASK_BLEND_MODE || vertexCount <= 2)
        return false;

    int triangleCount;
    glitch::core::vector2df a, b, c;
    glitch::core::vector2df la, lb, lc;
    glitch::core::vector2df ia;
    glitch::core::vector2df ea;
    m_unk_380.resize(0);
    if (primitiveType == TRIANGLE_STRIP) {
        positionTo(vertices[0], a);
        m_unk_380.push_back(a);
        positionTo(vertices[1], b);
        m_unk_380.push_back(b);
        positionTo(vertices[2], c);
        m_unk_380.push_back(c);
        for (int i = 3; i != vertexCount; ++i) {
            positionTo(vertices[i - 2], la);
            m_unk_380.push_back(la);
            positionTo(vertices[i - 1], lb);
            m_unk_380.push_back(lb);
            positionTo(vertices[i], lc);
            m_unk_380.push_back(lc);
        }
        triangleCount = vertexCount - 2;
    } else if (indices) {
        for (int i = 0; i < indexCount; ++i) {
            positionTo(vertices[indices[i]], ia);
            m_unk_380.push_back(ia);
        }
        triangleCount = indexCount / 3;
    } else {
        for (int i = 0; i != vertexCount; ++i) {
            positionTo(vertices[i], ea);
            m_unk_380.push_back(ea);
        }
        triangleCount = vertexCount / 3;
    }

    gameswf::array<glitch::core::vector2df> &result = m_unk_370[m_unk_368 - 1];
    if (m_unk_368 >= 2) {
        for (int i = 0; i < triangleCount; ++i) {
            gameswf::point *triangle = reinterpret_cast<gameswf::point *>(&m_unk_380[i * 3]);
            gameswf::array<gameswf::point> points;
            gameswf::array<glitch::core::vector2df> &mask = m_unk_370[m_unk_368 - 2];
            const int maskTriangleCount = mask.size() / 3;
            for (int j = 0; j < maskTriangleCount; ++j) {
                m_triangle_intersector.process(triangle, reinterpret_cast<gameswf::point *>(&mask[j * 3]), points);
                if (points.size() > 0) {
                    result.push_back(reinterpret_cast<const glitch::core::vector2df &>(points[0]));
                    result.push_back(reinterpret_cast<const glitch::core::vector2df &>(points[1]));
                    result.push_back(reinterpret_cast<const glitch::core::vector2df &>(points[2]));
                    for (int k = 3; k < points.size(); ++k) {
                        result.push_back(reinterpret_cast<const glitch::core::vector2df &>(points[k - 2]));
                        result.push_back(reinterpret_cast<const glitch::core::vector2df &>(points[k - 1]));
                        result.push_back(reinterpret_cast<const glitch::core::vector2df &>(points[k]));
                    }
                }
            }
        }
        return true;
    }

    result.append(m_unk_380);
    return false;
}

void render_handler_glitch::fill_style::set_bitmap(gameswf::bitmap_info *bitmap, const gameswf::matrix &matrix,
    gameswf::render_handler::bitmap_wrap_mode wrapMode, const gameswf::cxform &colorTransform)
{
    m_unk_0 = wrapMode == gameswf::render_handler::BITMAP_WRAP_MODE_0 ? FILL_BITMAP_REPEAT : FILL_BITMAP_CLAMP;
    m_bitmap_info = bitmap;
    m_matrix = matrix;
    m_cxform = colorTransform;
    m_cxform.clamp();
    m_unk_4.set(
        static_cast<unsigned char>(m_cxform.m_unk_0 * 255.0f),
        static_cast<unsigned char>(m_cxform.m_unk_8 * 255.0f),
        static_cast<unsigned char>(m_cxform.m_unk_10 * 255.0f),
        static_cast<unsigned char>(m_cxform.m_unk_18 * 255.0f));
    if (m_cxform.m_unk_4 > 1.0f || m_cxform.m_unk_C > 1.0f
        || m_cxform.m_unk_14 > 1.0f || m_cxform.m_unk_1C > 1.0f)
        m_unk_44 = true;
    else
        m_unk_44 = false;
}

void render_handler_glitch::fill_style_bitmap(int side, gameswf::bitmap_info *bitmap,
    const gameswf::matrix &matrix, gameswf::render_handler::bitmap_wrap_mode wrapMode)
{
    m_fill_style[side].set_bitmap(bitmap, matrix, wrapMode, m_cxform);
}

render_handler_glitch::TransformState::TransformState()
    : glitch::core::matrix4(glitch::core::matrix4::E_CONSTRUCTOR_2),
      m_unk_44(glitch::core::matrix4::E_CONSTRUCTOR_2),
      m_unk_88(glitch::core::matrix4::E_CONSTRUCTOR_2),
      m_unk_CC(0, 0, 0, 0)
{
}

glitch::core::matrix4 render_handler_glitch::get_matrix(const gameswf::matrix &matrix)
{
    float elements[16];
    memset(elements, 0, sizeof(elements));
    elements[0] = matrix.m_unk_0;
    elements[1] = matrix.m_unk_C;
    elements[4] = matrix.m_unk_4;
    elements[5] = matrix.m_unk_10;
    elements[10] = 1.0f;
    elements[12] = matrix.m_unk_8;
    elements[13] = matrix.m_unk_14;
    elements[15] = 1.0f;

    glitch::core::matrix4 result(glitch::core::matrix4::E_CONSTRUCTOR_2);
    result.setM(elements);
    return result;
}

void render_handler_glitch::ensureBufferCapacity(int vertexCount)
{
    if (vertexCount <= m_unk_394)
        return;

    m_unk_398 = new Vertex[vertexCount];
    m_unk_39C->getStreams()[0].m_unk_0->reset(vertexCount * sizeof(Vertex), m_unk_398, true);
    m_unk_394 = vertexCount;
}

int bitmap_info_ogl::lock()
{
    layout();
    return m_unk_10.get()->map(glitch::video::EBMA_5,
                               glitch::video::ETCMF_0,
                               0);
}

void bitmap_info_ogl::set_min_filter(gameswf::bitmap_info::filter_mode mode)
{
    m_unk_2C = mode;
    if (m_unk_10)
        m_unk_10->setMinFilter(s_filter_map[mode]);
}

int bitmap_info_ogl::get_internal_width() const
{
    glitch::video::ITexture *texture = m_unk_10.get();
    if (texture) {
        return texture->m_unk_C.Width;
    }
    glitch::video::CImage *image = m_unk_18.get();
    if (image) {
        return image->m_unk_10.Width;
    }
    return m_width.Width;
}

bool bitmap_info_ogl::is_layout() const
{
    return m_unk_10;
}

void render_handler_glitch::line_style_color(gameswf::rgba color)
{
    m_fill_style[LINE_STYLE].set_color(m_cxform.transform(color));
}

int bitmap_info_ogl::get_internal_height() const
{
    glitch::video::ITexture *texture = m_unk_10.get();
    if (texture) {
        return texture->m_unk_C.Height;
    }
    glitch::video::CImage *image = m_unk_18.get();
    if (image) {
        return image->m_unk_10.Height;
    }
    return m_width.Height;
}

void render_handler_glitch::line_style_disable()
{
    m_fill_style[LINE_STYLE].m_unk_0 = FILL_NONE;
}

void bitmap_info_ogl::set_mag_filter(gameswf::bitmap_info::filter_mode mode)
{
    m_mag_filter = mode;
    if (m_unk_10)
        m_unk_10->setMagFilter(s_filter_map[mode]);
}

gameswf::tu_string bitmap_info_ogl::get_name() const
{
    if (m_unk_10)
        return gameswf::tu_string(m_unk_10->m_unk_8.c_str());
    return gameswf::tu_string("");
}

void render_handler_glitch::setOrtho(float left, float right, float bottom, float top,
    float zNear, float zFar, glitch::core::matrix4 &result)
{
    float elements[16];
    elements[0] = 2.0f / (right - left);
    elements[1] = 0.0f;
    elements[2] = 0.0f;
    elements[3] = 0.0f;
    elements[4] = 0.0f;
    elements[5] = 2.0f / (top - bottom);
    elements[6] = 0.0f;
    elements[7] = 0.0f;
    elements[8] = 0.0f;
    elements[9] = 0.0f;
    elements[10] = -2.0f / (zFar - zNear);
    elements[11] = 0.0f;
    elements[12] = -(right + left) / (right - left);
    elements[13] = -(top + bottom) / (top - bottom);
    elements[14] = -(zFar + zNear) / (zFar - zNear);
    elements[15] = 1.0f;
    memcpy(result.M, elements, sizeof(elements));
    result.definitelyIdentityMatrix = false;
}

void render_handler_glitch::begin_display(gameswf::rgba, int x, int y,
    int width, int height, float minX, float maxX, float minY, float maxY)
{
    m_unk_328 = std::fabs(maxX - minX);
    m_unk_32C = std::fabs(maxY - minY);

    static_cast<glitch::core::matrix4 &>(m_unk_34) =
        *m_videoDriver->getTransform(glitch::video::ETS_2);
    m_unk_34.m_unk_44 = *m_videoDriver->getTransform(glitch::video::ETS_0);
    m_unk_34.m_unk_88 = *m_videoDriver->getTransform(
        static_cast<glitch::video::E_TRANSFORMATION_STATE>(1));

    glitch::video::IRenderTarget *renderTarget = m_videoDriver->m_unk_A0.back().get();
    m_unk_34.m_unk_CC.UpperLeftCorner.X = renderTarget->m_unk_14.X;
    m_unk_34.m_unk_CC.UpperLeftCorner.Y = renderTarget->m_unk_14.Y;
    m_unk_34.m_unk_CC.LowerRightCorner.X = renderTarget->m_unk_1C.UpperLeftCorner.X;
    m_unk_34.m_unk_CC.LowerRightCorner.Y = renderTarget->m_unk_1C.UpperLeftCorner.Y;
    m_unk_325 = ((m_videoDriver->m_unk_60 >> 8) & 1) != 0;
    m_videoDriver->getRenderState(m_renderState);

    glitch::core::recti viewport(x, y, x + width, y + height);
    m_videoDriver->setViewport(viewport);
    m_bufferedRenderer.reset();
    m_videoDriver->setOption(0x100, false);
    m_videoDriver->clearBuffers(2);

    m_unk_368 = 0;
    m_unk_36C = 0.0f;
    for (int i = 0; i < m_unk_370.m_unk_4; ++i)
        m_unk_370.m_unk_0[i].resize(0);

    static_cast<glitch::core::matrix4 &>(m_unk_110) = glitch::core::buildProjectionMatrixOrtho(2.0f, -2.0f, -1.0f, 1.0f);
    m_videoDriver->setTransform(glitch::video::ETS_2, m_unk_110);

    m_unk_110.m_unk_44 = glitch::core::IdentityMatrix;
    setOrtho(minX, maxX, minY, maxY, -1.0f, 1.0f, m_unk_110.m_unk_44);
    m_videoDriver->setTransform(glitch::video::ETS_0, m_unk_110.m_unk_44);

    m_unk_110.m_unk_88 = glitch::core::IdentityMatrix;
    m_videoDriver->setTransform(
        static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), m_unk_110.m_unk_88);
}

void BufferedRenderer::flush()
{
    Batch &batch = m_unk_2C[m_unk_8];
    if (batch.m_unk_1C <= 0)
        return;

    gameswf::texture_cache::unlock_all(m_player_context);

    m_vertexStreams->m_data = batch.m_unk_1C;
    m_vertexStreams->addOffset(batch.m_unk_14 * sizeof(Vertex));
    m_primitiveStream.m_buffer->reset(batch.m_unk_20 * sizeof(unsigned short), &m_unk_4C[batch.m_unk_18], false);
    const int vertexCount = batch.m_unk_1C;
    m_primitiveStream.m_unk_8 = batch.m_unk_20;
    m_primitiveStream.m_unk_C = 0;
    m_primitiveStream.m_unk_10 = vertexCount;
    m_primitiveStream.m_unk_16 = batch.m_unk_10;

    MaterialData *material = m_unk_4 ? getWireMaterial() : getMaterial();
    getParameters(material->m_material)->setParameter(material->m_unk_8, 0, m_unk_130);
    if (material->m_unk_A != 0xffff && m_unk_130) {
        // textures that have only alpha take their colour from the vertices
        const glitch::video::SColorf white(1.0f, 1.0f, 1.0f, 0.0f);
        const glitch::video::SColorf black(0.0f, 0.0f, 0.0f, 0.0f);
        getParameters(material->m_material)->setParameterCvt(material->m_unk_A, 0,
            ((m_unk_130->m_unk_24 >> 4) & 0x3f) == 2 ? white : black);
    }
    m_videoDriver->setMaterial(material->m_material, NULL);
    m_videoDriver->draw(m_vertexStreams, m_primitiveStream, NULL);
    m_vertexStreams->addOffset(-batch.m_unk_14 * static_cast<int>(sizeof(Vertex)));

    if (m_unk_0 == gameswf::render_handler::BUFFER_MODE_1) {
        const int nextIndex = ++m_unk_8;
        if (nextIndex >= m_unk_2C.size())
            m_unk_2C.resize(nextIndex + 1);
        Batch &next = m_unk_2C[m_unk_8];
        const Batch &previous = m_unk_2C[m_unk_8 - 1];
        next.m_unk_14 = previous.m_unk_14 + previous.m_unk_1C;
        next.m_unk_18 = previous.m_unk_18 + previous.m_unk_20;
        next.m_unk_1C = next.m_unk_20 = 0;
    } else {
        m_unk_8 = 0;
        Batch &first = m_unk_2C[0];
        first.m_unk_14 = first.m_unk_18 = 0;
        first.m_unk_1C = first.m_unk_20 = 0;
    }
}

void render_handler_glitch::flush()
{
    m_bufferedRenderer.flush();
}

void render_handler_glitch::begin_display_callback()
{
    m_bufferedRenderer.flush();
}

void render_handler_glitch::end_display()
{
    m_bufferedRenderer.flush();
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2), *reinterpret_cast<const glitch::core::matrix4 *>(&m_unk_34));
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(0), m_unk_34.m_unk_44);
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), m_unk_34.m_unk_88);
    m_videoDriver->setViewport(m_unk_34.m_unk_CC);
    m_videoDriver->setOption(0x100, m_unk_325);
    m_videoDriver->setRenderState(m_renderState);
}

static inline int imax(int a, int b)
{
    return a < b ? b : a;
}

void BufferedRenderer::queueIndexedTriangles(const Vertex *vertices, int vertexCount,
    const unsigned short *indices, int indexCount)
{
    if (m_unk_2C[m_unk_8].m_unk_14 + m_unk_2C[m_unk_8].m_unk_1C + vertexCount >= m_unk_C
        || m_unk_2C[m_unk_8].m_unk_18 + m_unk_2C[m_unk_8].m_unk_20 + indexCount > m_unk_C
        || m_unk_2C[m_unk_8].m_unk_10 != TRIANGLE_LIST) {
        flush();
        m_unk_2C[m_unk_8].m_unk_10 = TRIANGLE_LIST;
    }

    Batch &batch = m_unk_2C[m_unk_8];
    ensureBufferCapacity(imax(batch.m_unk_14 + batch.m_unk_1C + vertexCount,
        batch.m_unk_18 + batch.m_unk_20 + indexCount));

    Vertex *vertexBuffer = &m_unk_3C[batch.m_unk_14];
    const int firstVertex = batch.m_unk_1C;
    unsigned short *indexBuffer = &m_unk_4C[batch.m_unk_18] + batch.m_unk_20;
    for (int i = 0; i < indexCount; ++i)
        indexBuffer[i] = indices[i] + firstVertex;
    memcpy(&vertexBuffer[batch.m_unk_1C], vertices, vertexCount * sizeof(Vertex));
    batch.m_unk_1C += vertexCount;
    batch.m_unk_20 += indexCount;
}

void BufferedRenderer::queueBuffer(const boost::intrusive_ptr<glitch::video::CVertexStreams> &streams,
    glitch::video::E_PRIMITIVE_TYPE primitiveType)
{
    // a strip is joined to the one before it with two more vertices
    if (m_unk_2C[m_unk_8].m_unk_14 + m_unk_2C[m_unk_8].m_unk_1C + streams->m_data + 2 >= static_cast<unsigned int>(m_unk_C)
        || m_unk_2C[m_unk_8].m_unk_10 != primitiveType) {
        flush();
        m_unk_2C[m_unk_8].m_unk_10 = primitiveType;
    }

    Batch &batch = m_unk_2C[m_unk_8];
    ensureBufferCapacity(batch.m_unk_14 + batch.m_unk_1C + streams->m_data + 2);

    const Vertex *vertices = streams->getStreams()[0].m_unk_0->m_vertex;
    Vertex *vertexBuffer = &m_unk_3C[batch.m_unk_14];
    unsigned short *indexBuffer = &m_unk_4C[batch.m_unk_18];
    int vertexCount = batch.m_unk_1C;
    int indexCount = batch.m_unk_20;

    if (vertexCount > 0 && batch.m_unk_10 == TRIANGLE_STRIP) {
        vertexBuffer[vertexCount] = vertices[0];
        indexBuffer[indexCount] = vertexCount;
        ++vertexCount;
        ++indexCount;
    }

    const int count = streams->m_data;
    for (int i = 0; i < count; ++i)
        indexBuffer[indexCount++] = vertexCount + i;
    memcpy(&vertexBuffer[vertexCount], vertices, streams->m_data * sizeof(Vertex));
    vertexCount += streams->m_data;

    if (batch.m_unk_10 == TRIANGLE_STRIP) {
        vertexBuffer[vertexCount] = vertices[streams->m_data - 1];
        indexBuffer[vertexCount] = vertexCount;
        ++vertexCount;
        ++indexCount;
    }
    batch.m_unk_1C = vertexCount;
    batch.m_unk_20 = indexCount;
}

void render_handler_glitch::begin_submit_mask()
{
    m_bufferedRenderer.flush();
    m_bufferedRenderer.setBlendMode(MASK_BLEND_MODE);

    ++m_unk_368;
    m_unk_36C += 0.001f;
    if (m_unk_370.size() < m_unk_368)
        m_unk_370.push_back(gameswf::array<glitch::core::vector2df>());
    m_bufferedRenderer.applyMaskState(MASK_WRITE);
}

void render_handler_glitch::set_blend_mode(gameswf::blend_mode::id mode)
{
    if (m_bufferedRenderer.m_unk_134 == MASK_BLEND_MODE)
        return;

    if (m_unk_368 > 0) {
        m_bufferedRenderer.flush();
        m_bufferedRenderer.applyMaskState(MASK_OFF);
    }
    m_bufferedRenderer.setBlendMode(mode);
    if (m_unk_368 > 0)
        m_bufferedRenderer.applyMaskState(MASK_TEST);
}

void render_handler_glitch::set_target(gameswf::bitmap_info *target)
{
    if (target)
        m_videoDriver->pushRenderTarget(static_cast<bitmap_info_ogl *>(target)->m_referenceCounted);
    else
        m_videoDriver->popRenderTarget();
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_empty()
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_rgba(gameswf::image_rgba *a_image_rgba)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, a_image_rgba);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_alpha(int value, int value2, unsigned char *values)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, value, value2, values);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_rgb(gameswf::image_rgb *a_image_rgb)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, a_image_rgb);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_texture(glitch::video::ITexture *texture)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, texture);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_native(int value, int value2, const gameswf::membuf *a_membuf)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, value, value2, a_membuf);
    return a_bitmap_info_ogl;
}

MaterialData::~MaterialData()
{
}

void MaterialData::setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    m_material = material;
    m_materialRenderer = material->m_unk_4;
    m_unk_8 = m_materialRenderer->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(2), 0);
    m_unk_A = m_materialRenderer->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);
}

void BufferedRenderer::createBlendModeMaterial(boost::intrusive_ptr<glitch::video::CMaterialRenderer> renderer,
    int blendMode, const char *technique)
{
    m_materials[blendMode].setMaterial(glitch::video::CMaterial::allocate(renderer, NULL, 0));
    const unsigned char id = renderer->getTechniqueID(technique);
    if (id == 0xff)
        gameswf::log_msg("unsupported blend mode technique: %s\n", technique);
    else
        m_materials[blendMode].m_material->m_stateWithoutRenderState.m_unk_0 = id;
}

void bitmap_info_ogl::release()
{
    if (m_unk_10) {
        if (m_unk_D)
            m_videoDriver->m_textureManager->removeTexture(m_unk_10);
        m_unk_10 = NULL;
    }
    if (m_unk_18)
        m_unk_18 = NULL;
    if (m_membuf) {
        gameswf::destruct(m_membuf);
        m_membuf = NULL;
    }
}

bitmap_info_ogl::~bitmap_info_ogl()
{
    release();
}

void bitmap_info_ogl::set_texture(glitch::video::ITexture *texture, int width, int height)
{
    release();
    m_unk_10 = texture;
    m_width.Width = width;
    m_width.Height = height;
}

void bitmap_info_ogl::unlayout()
{
    release();
}

void BufferedRenderer::setTexture(boost::intrusive_ptr<glitch::video::ITexture> &texture)
{
    if (m_unk_130 != texture)
        flush();
    m_unk_130 = texture;
}

void render_handler_glitch::render_mask_intersection()
{
    m_bufferedRenderer.setTexture(m_bitmap_info_ogl.m_unk_10);

    const gameswf::array<glitch::core::vector2df> &points = m_unk_370[m_unk_368 - 1];
    const int pointCount = points.size();
    ensureBufferCapacity(MASK_BATCH_SIZE);

    int vertexCount = 0;
    for (int i = 0; i < pointCount; ++i) {
        Vertex &vertex = m_unk_398[vertexCount++];
        vertex.m_unk_8.set(0xff, 0xff, 0xff, 0xff);
        vertex.setPosition(points[i].X, points[i].Y, m_unk_36C);
        if (vertexCount >= MASK_BATCH_SIZE || vertexCount == pointCount) {
            m_unk_39C->m_data = vertexCount;
            m_bufferedRenderer.queueBuffer(m_unk_39C, TRIANGLE_LIST);
            vertexCount = 0;
        }
    }
    m_bufferedRenderer.flush();
}

void render_handler_glitch::disable_mask()
{
    m_bufferedRenderer.flush();
    --m_unk_368;
    m_bufferedRenderer.applyMaskState(MASK_OFF);
    m_unk_370[m_unk_368].resize(0);
    if (m_unk_368 <= 0)
        return;

    // draw the mask that is left once more
    const boost::intrusive_ptr<glitch::video::CMaterial> &material = m_bufferedRenderer.getMaterial()->m_material;
    glitch::video::setDepthTestEnable(material, true);
    glitch::video::setDepthFunc(material, DEPTH_WRITE_FUNC);
    glitch::video::setDepthMask(material, true);
    glitch::video::setBlendEnable(material, false);
    glitch::video::setColorMask(material, false, false, false, false);
    render_mask_intersection();
    glitch::video::setBlendEnable(material, true);
    glitch::video::setDepthFunc(material, DEPTH_MASK_FUNC);
    glitch::video::setDepthMask(material, false);
    glitch::video::setColorMask(material, true, true, true, true);
}

void render_handler_glitch::end_submit_mask()
{
    if (m_unk_368 >= 2)
        render_mask_intersection();
    m_bufferedRenderer.flush();
    m_bufferedRenderer.setBlendMode(gameswf::blend_mode::ID_0);
    m_bufferedRenderer.applyMaskState(MASK_TEST);
}

// the wire frame view of a device with fewer pixels
static inline void snapToGrid(float &value)
{
    value = static_cast<float>((static_cast<int>(value) + 10) / 20 * 20);
}

void render_handler_glitch::draw_bitmap(const gameswf::matrix &matrix, gameswf::bitmap_info *bitmapInfo,
    const gameswf::rect &coords, const gameswf::rect &textureCoords, gameswf::rgba color)
{
    bitmap_info_ogl *bitmap = static_cast<bitmap_info_ogl *>(bitmapInfo);
    gameswf::point a, b, c, d;
    matrix.transform(&a, gameswf::point(coords.m_unk_0, coords.m_unk_8));
    matrix.transform(&b, gameswf::point(coords.m_unk_4, coords.m_unk_8));
    matrix.transform(&c, gameswf::point(coords.m_unk_0, coords.m_unk_C));
    d.m_unk_0 = b.m_unk_0 + c.m_unk_0 - a.m_unk_0;
    d.m_unk_4 = b.m_unk_4 + c.m_unk_4 - a.m_unk_4;

    bitmap->layout();
    if (bitmap->m_unk_10)
        bitmap->m_unk_10->setWrap(glitch::video::ETC_1);
    m_bufferedRenderer.setTexture(bitmap->m_unk_10);

    m_unk_398[0].setPosition(a.m_unk_0, a.m_unk_4, m_unk_36C);
    m_unk_398[1].setPosition(b.m_unk_0, b.m_unk_4, m_unk_36C);
    m_unk_398[2].setPosition(c.m_unk_0, c.m_unk_4, m_unk_36C);
    m_unk_398[3].setPosition(d.m_unk_0, d.m_unk_4, m_unk_36C);
    m_unk_398[0].setTextureCoords(textureCoords.m_unk_0, textureCoords.m_unk_8);
    m_unk_398[1].setTextureCoords(textureCoords.m_unk_4, textureCoords.m_unk_8);
    m_unk_398[2].setTextureCoords(textureCoords.m_unk_0, textureCoords.m_unk_C);
    m_unk_398[3].setTextureCoords(textureCoords.m_unk_4, textureCoords.m_unk_C);

    for (int i = 0; i < 4; ++i) {
        m_unk_398[i].m_unk_8.set(color.pad_0[3], color.pad_0[0], color.pad_0[1], color.pad_0[2]);
        if (m_unk_4) {
            snapToGrid(m_unk_398[i].m_unk_C);
            snapToGrid(m_unk_398[i].m_unk_10);
        }
    }

    m_unk_39C->m_data = 4;
    unsigned short indices[6];
    indices[0] = 0;
    indices[1] = 1;
    indices[2] = 2;
    indices[3] = 1;
    indices[4] = 2;
    indices[5] = 3;
    if (!process_mask_intersection(m_unk_398, 4, indices, 6, TRIANGLE_LIST)) {
        m_bufferedRenderer.queueIndexedTriangles(m_unk_39C->getStreams()[0].m_unk_0->m_vertex,
            m_unk_39C->m_data, indices, 6);
    }
}

void render_handler_glitch::draw(gameswf::render_cache *cache, gameswf::character *character)
{
    const int vertexCount = cache->m_unk_10.size();
    if (cache->m_unk_30.size() != cache->m_unk_10.size()) {
        cache->m_unk_30.resize(vertexCount);
        for (int i = 0; i < cache->m_unk_20.size(); ++i)
            *reinterpret_cast<gameswf::vector2df *>(&cache->m_unk_30[i].m_unk_0) = cache->m_unk_20[i];
    }

    if (cache->m_unk_61) {
        const gameswf::matrix matrix = character->m_unk_78;
        for (int i = 0; i < cache->m_unk_10.size(); ++i) {
            const gameswf::vector3df &position = cache->m_unk_10[i];
            matrix.transform(reinterpret_cast<gameswf::vector2df *>(&cache->m_unk_30[i].m_unk_C), position);
            if (m_unk_4) {
                snapToGrid(cache->m_unk_30[i].m_unk_C);
                snapToGrid(cache->m_unk_30[i].m_unk_10);
            }
            cache->m_unk_30[i].m_unk_14 = 0.0f;
        }
        cache->m_unk_61 = false;
    }

    if (cache->m_unk_62) {
        const gameswf::cxform transform = character->m_unk_58;
        for (int i = 0; i < cache->m_unk_4; ++i) {
            gameswf::render_cache::entry &entry = cache->m_unk_0[i];
            entry.m_unk_8 = transform.transform(entry.m_unk_4);
            const int start = entry.m_unk_C;
            const int end = entry.m_unk_C + entry.m_unk_10;
            const unsigned char blue = entry.m_unk_8.pad_0[2];
            const unsigned char green = entry.m_unk_8.pad_0[1];
            const unsigned char red = entry.m_unk_8.pad_0[0];
            const unsigned char alpha = entry.m_unk_8.pad_0[3];
            for (int j = start; j < end; ++j)
                cache->m_unk_30[j].m_unk_8.set(red, green, blue, alpha);
        }
        cache->m_unk_62 = false;
    }

    if (cache->m_unk_30.size() == 0)
        return;

    const int maskLevel = m_unk_368;
    for (int i = 0; i < cache->m_unk_4; ++i) {
        gameswf::render_cache::entry &entry = cache->m_unk_0[i];
        m_bufferedRenderer.setTexture(static_cast<bitmap_info_ogl *>(entry.m_unk_0)->m_unk_10);
        if (maskLevel > 0) {
            const int end = entry.m_unk_C + entry.m_unk_10;
            for (int j = entry.m_unk_C; j < end; ++j)
                cache->m_unk_30[j].m_unk_14 = m_unk_36C;
        }

        const unsigned short *indices = &cache->m_unk_50[entry.m_unk_14];
        Vertex *vertices = reinterpret_cast<Vertex *>(&cache->m_unk_30[entry.m_unk_C]);
        if (!process_mask_intersection(vertices, entry.m_unk_10, indices, entry.m_unk_18, TRIANGLE_LIST))
            m_bufferedRenderer.queueIndexedTriangles(vertices, entry.m_unk_10, indices, entry.m_unk_18);
    }
}

static inline unsigned char rgba_byte(const gameswf::rgba &c, int k)
{
    return c.pad_0[k];
}

void render_handler_glitch::fill_style::apply(glitch::video::IVideoDriver *, BufferedRenderer &renderer,
    const gameswf::matrix &matrix, float z, const gameswf::point *coords, Vertex *vertices, int count) const
{
    bitmap_info_ogl *bitmap = static_cast<bitmap_info_ogl *>(m_bitmap_info);
    const unsigned char alpha = rgba_byte(m_unk_4, 3);
    const unsigned char blue = rgba_byte(m_unk_4, 2);
    const unsigned char green = rgba_byte(m_unk_4, 1);
    const unsigned char red = rgba_byte(m_unk_4, 0);

    if (m_unk_0 == FILL_COLOR) {
        bitmap->layout();
        renderer.setTexture(bitmap->m_unk_10);
        for (int i = 0; i < count; ++i, ++vertices) {
            vertices->m_unk_C = matrix.m_unk_0 * coords[i].m_unk_0 + matrix.m_unk_4 * coords[i].m_unk_4 + matrix.m_unk_8;
            vertices->m_unk_10 = matrix.m_unk_C * coords[i].m_unk_0 + matrix.m_unk_10 * coords[i].m_unk_4 + matrix.m_unk_14;
            vertices->m_unk_14 = z;
            vertices->setTextureCoords(0.0f, 0.0f);
            vertices->m_unk_8.set(alpha, red, green, blue);
        }
    } else if (m_unk_0 == FILL_BITMAP_REPEAT || m_unk_0 == FILL_BITMAP_CLAMP) {
        bitmap->layout();
        renderer.setTexture(bitmap->m_unk_10);
        if (bitmap->m_unk_10)
            bitmap->m_unk_10->setWrap(m_unk_0 == FILL_BITMAP_REPEAT ? WRAP_REPEAT : WRAP_CLAMP);

        const float inverseWidth = 1.0f / m_bitmap_info->get_width();
        const float inverseHeight = 1.0f / m_bitmap_info->get_height();
        const float ux = m_matrix.m_unk_0 * inverseWidth;
        const float uy = m_matrix.m_unk_4 * inverseWidth;
        const float u0 = m_matrix.m_unk_8 * inverseWidth;
        const float vx = m_matrix.m_unk_C * inverseHeight;
        const float vy = m_matrix.m_unk_10 * inverseHeight;
        const float v0 = m_matrix.m_unk_14 * inverseHeight;
        Vertex *v = vertices;
        const gameswf::point *c = coords;
        for (int i = 0; i < count; ++i, ++v, ++c) {
            v->m_unk_C = matrix.m_unk_0 * c->m_unk_0 + matrix.m_unk_4 * c->m_unk_4 + matrix.m_unk_8;
            v->m_unk_10 = matrix.m_unk_C * c->m_unk_0 + matrix.m_unk_10 * c->m_unk_4 + matrix.m_unk_14;
            v->m_unk_14 = z;
            v->setTextureCoords(
                ux * c->m_unk_0 + uy * c->m_unk_4 + u0,
                vx * c->m_unk_0 + vy * c->m_unk_4 + v0);
            v->m_unk_8.set(alpha, red, green, blue);
        }
    }
}

void render_handler_glitch::draw_mesh_primitive(int primitiveType, const void *coords, int vertexCount,
    const unsigned short *indices, int indexCount)
{
    if (m_fill_style[0].m_unk_4.pad_0[3] == 0)
        return;

    ensureBufferCapacity(vertexCount + 2);
    const gameswf::matrix matrix = m_matrix;
    m_fill_style[0].apply(m_videoDriver, m_bufferedRenderer, matrix, m_unk_36C,
        static_cast<const gameswf::point *>(coords), m_unk_398, vertexCount);
    m_unk_39C->m_data = vertexCount;
    if (process_mask_intersection(m_unk_398, vertexCount, indices, indexCount,
            static_cast<glitch::video::E_PRIMITIVE_TYPE>(primitiveType)))
        return;

    if (!indices || !indexCount)
        m_bufferedRenderer.queueBuffer(m_unk_39C, static_cast<glitch::video::E_PRIMITIVE_TYPE>(primitiveType));
    else
        m_bufferedRenderer.queueIndexedTriangles(m_unk_39C->getStreams()[0].m_unk_0->m_vertex, m_unk_39C->m_data, indices, indexCount);
}

void render_handler_glitch::draw_triangle_list(const void *data, int value, const unsigned short *values, int value2)
{
    draw_mesh_primitive(6, data, value, values, value2);
}

void render_handler_glitch::draw_mesh_strip(const void *data, int value)
{
    draw_mesh_primitive(4, data, value, 0, 0);
}

void BufferedRenderer::clearTextures()
{
    boost::intrusive_ptr<glitch::video::ITexture> none;
    setTexture(none);
    for (int i = 0; i < MATERIAL_COUNT; ++i) {
        if (m_materials[i].m_material)
            getParameters(m_materials[i].m_material)->setParameter(m_materials[i].m_unk_8, 0, none);
    }
}

void render_handler_glitch::reset()
{
    MaterialData none;
    m_videoDriver->setMaterial(none.m_material, NULL);
    m_bufferedRenderer.clearTextures();
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_target(int value, int value2)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, value, value2);
    return a_bitmap_info_ogl;
}

void render_handler_glitch::draw_line_strip(const void *coords, int count)
{
    m_bufferedRenderer.flush();

    // the width follows the average scale of the movie
    const float width = getScaleSum(m_matrix) * m_fill_style[LINE_STYLE].m_unk_48 * 0.5f / 20.0f;
    MaterialData *material = m_bufferedRenderer.getMaterial();
    glitch::video::setLineWidth(material->m_material, width <= 1.0f ? 1.0f : width);
    getParameters(material->m_material)->setParameter(material->m_unk_8, 0, m_bitmap_info_ogl.m_unk_10);
    m_videoDriver->setMaterial(material->m_material, NULL);

    const gameswf::rgba &color = m_fill_style[LINE_STYLE].m_unk_4;
    const unsigned char blue = color.pad_0[2];
    const unsigned char green = color.pad_0[1];
    const unsigned char red = color.pad_0[0];
    const unsigned char alpha = color.pad_0[3];
    ensureBufferCapacity(count);
    const glitch::core::matrix4 matrix = get_matrix(m_matrix);

    const float *coordinates = static_cast<const float *>(coords);
    Vertex *const end = m_unk_398 + count;
    for (Vertex *vertex = m_unk_398; vertex != end; ++vertex) {
        const float y = coordinates[1];
        const float z = m_unk_36C;
        const float x = coordinates[0];
        vertex->m_unk_C = matrix.M[0] * x + matrix.M[4] * y + matrix.M[8] * z + matrix.M[12];
        vertex->m_unk_10 = matrix.M[1] * x + matrix.M[5] * y + matrix.M[9] * z + matrix.M[13];
        vertex->m_unk_14 = matrix.M[2] * x + matrix.M[6] * y + matrix.M[10] * z + matrix.M[14];
        vertex->m_unk_8.set(alpha, red, green, blue);
        vertex->setTextureCoords(0.0f, 0.0f);
        coordinates += 2;
    }

    m_unk_39C->m_data = count;
    const glitch::video::CPrimitiveStream primitives(NULL, 0, count, 0, count, 0xff, LINE_STRIP);
    m_videoDriver->draw(m_unk_39C, primitives, NULL);
}

BufferedRenderer::~BufferedRenderer()
{
}

render_handler_glitch::~render_handler_glitch()
{
    m_unk_398 = NULL;
    m_unk_39C = NULL;
    if (m_videoDriver) {
        m_videoDriver->drop();
        m_videoDriver = NULL;
    }
}

BufferedRenderer::BufferedRenderer(glitch::video::IVideoDriver *driver)
    : m_unk_0(gameswf::render_handler::BUFFER_MODE_0), m_unk_4(false), m_unk_8(0), m_unk_C(0),
      m_vertexStreams(glitch::video::CVertexStreams::allocate(1, 0x40000)),
      m_primitiveStream(!driver ? boost::intrusive_ptr<glitch::video::IBuffer>()
          : driver->createBuffer(INDEX_BUFFER, glitch::video::EBU_4, 0, NULL, true), 0, 0, 0, 0, 1, 4),
      m_videoDriver(driver), m_player_context(NULL), m_unk_134(gameswf::blend_mode::ID_0)
{
    boost::intrusive_ptr<glitch::video::IBuffer> buffer;
    if (driver)
        buffer = driver->createBuffer(VERTEX_BUFFER, glitch::video::EBU_4, 0, NULL, true);
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[0],
        glitch::video::SVertexStreamData(buffer, 0xc, glitch::video::EVAVT_6, 3, sizeof(Vertex)), true); // position
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[1],
        glitch::video::SVertexStreamData(buffer, 0, glitch::video::EVAVT_6, 2, sizeof(Vertex)), true); // texture
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[2],
        glitch::video::SVertexStreamData(buffer, 8, glitch::video::EVAVT_1, 4, sizeof(Vertex)), false); // colour
    ensureBufferCapacity(0x400);
}

void render_handler_glitch::fill_style_color(int side, const gameswf::rgba &color)
{
    m_fill_style[side].set_bitmap(&m_bitmap_info_ogl, gameswf::matrix(),
        gameswf::render_handler::BITMAP_WRAP_MODE_0, m_cxform);
    m_fill_style[side].set_color(m_cxform.transform(color));
}

render_handler_glitch::render_handler_glitch(glitch::video::IVideoDriver *driver)
    : m_player_context(NULL), m_videoDriver(driver), m_bufferedRenderer(driver), m_unk_324(false), m_unk_325(false), m_unk_328(0.0f), m_unk_32C(0.0f),
      m_unk_368(0), m_unk_36C(0.0f), m_unk_394(0), m_unk_398(NULL),
      m_unk_39C(glitch::video::CVertexStreams::allocate(1, 0x40000)),
      m_bitmap_info_ogl(driver, 4, 4, s_no_bitmap_data)
{
    if (m_videoDriver) {
        m_videoDriver->grab();
        boost::intrusive_ptr<glitch::video::IBuffer> buffer = m_videoDriver->createBuffer(
            VERTEX_BUFFER, glitch::video::EBU_4, 0, NULL, true);
        m_unk_39C->setStream(&m_unk_39C->getStreams()[0],
            glitch::video::SVertexStreamData(buffer, 0xc, glitch::video::EVAVT_6, 3, sizeof(Vertex)), true); // position
        m_unk_39C->setStream(&m_unk_39C->getStreams()[1],
            glitch::video::SVertexStreamData(buffer, 0, glitch::video::EVAVT_6, 2, sizeof(Vertex)), true); // texture
        m_unk_39C->setStream(&m_unk_39C->getStreams()[2],
            glitch::video::SVertexStreamData(buffer, 8, glitch::video::EVAVT_1, 4, sizeof(Vertex)), false); // colour
    }
    ensureBufferCapacity(0x100);

    glitch::collada::CColladaDatabase database("gameswf_effects.bdae", &glitch::collada::CColladaDatabase::DefaultFactory);
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> effect =
        database.constructEffect(m_videoDriver, "_1_-_Default-fx", NULL);
    m_bufferedRenderer.createBlendModeMaterial(effect, 0, "default");
    m_bufferedRenderer.createBlendModeMaterial(effect, 1, "default");
    m_bufferedRenderer.createBlendModeMaterial(effect, 3, "multiply");
    m_bufferedRenderer.createBlendModeMaterial(effect, 4, "screen");
    m_bufferedRenderer.createBlendModeMaterial(effect, 13, "overlay");
    m_bufferedRenderer.createBlendModeMaterial(effect, MASK_BLEND_MODE, "default");
    m_bufferedRenderer.createBlendModeMaterial(effect, WIRE_MATERIAL, "default");
}
