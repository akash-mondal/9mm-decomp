// glitch/video/IVideoDriver.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/CAppendMeshBuffer.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CGLSLShader.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IShaderManager.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include "glitch/video/detail/SNewBufferAllocator.h"
#include "glitch/video/detail/SProcessBufferHeapBufferAllocator.h"
#include "glitch/video/pixel_format/detail.h"
#include <algorithm>
#include <cstdio>

namespace glitch { namespace video {

namespace {

enum E_DRIVER_FEATURES {
    EDF_NON_SQUARE_TEXTURES = 0x10,
    EDF_NON_POWER_OF_TWO_TEXTURES = 0x20,
    EDF_FIRST_TEXTURE_TYPE = 0x40, // one bit for every texture type
    EDF_QUAD_EXPANSION = 0x1000000
};

enum E_DRIVER_OPTIONS {
    EDO_BATCHING = 0x100,
    EDO_BATCHING_INSIDE = 0x200, // a batch may be interrupted by a direct draw
    EDO_QUAD_EXPANSION = 0x2000
};

enum E_DRIVER_STATE {
    EDS_CHANGING_TARGET = 4,
    EDS_BATCH_LAYOUT_CHANGED = 8,
    EDS_OWNS_MATERIAL_RENDERERS = 0x10,
    EDS_OWNS_MANAGERS = 0x20
};

enum E_ALLOCATION {
    EA_DONE = 4,
    EA_SHARED = 5,
    EA_FAILED = 8,
    EA_OTHER_RANGE = 9,
    EA_ALREADY_THERE = 0x10
};

enum { NoParameter = 0xffff, NoTechnique = 0xff, FogCount = 4 };

const E_BUFFER_TYPE IndexBuffer = static_cast<E_BUFFER_TYPE>(1);
const unsigned short NoIndices = 0xff;
const unsigned short ShortIndices = 1;
const unsigned short Lines = 3;
const unsigned short TriangleStrip = 4;

typedef detail::IMaterialParameters<CGlobalMaterialParameterManager, detail::globalmaterialparametermanager::SEmptyBase> GlobalParameters;

inline GlobalParameters *parameters(CGlobalMaterialParameterManager *manager)
{
    return reinterpret_cast<GlobalParameters *>(manager);
}

// a point of the lines and quads that the driver draws by itself
struct SPoint {
    SPoint() {}
    SPoint(const core::vector3df &position, SColor color) : m_color(color), m_position(position) {}

    SColor m_color;
    core::vector3df m_position;
};

inline const char *getName(E_TEXTURE_TYPE type)
{
    return static_cast<unsigned short>(type) == 0xff ? "unknown" : getStringsInternal(static_cast<E_TEXTURE_TYPE *>(0))[type];
}

inline const char *getName(E_PIXEL_FORMAT format)
{
    return static_cast<unsigned short>(format) == EPF_36 ? "unknown" : getStringsInternal(static_cast<E_PIXEL_FORMAT *>(0))[format];
}

inline bool isSideways(E_ORIENTATION orientation)
{
    return orientation & 1;
}

inline bool isChanged(const CMaterial &material)
{
    const int technique = material.getTechnique();
    return (material.m_stateWithoutRenderState.m_unk_1 >> technique) & 1;
}

inline unsigned char getBlockWidth(E_PIXEL_FORMAT format)
{
    return pixel_format::detail::PFDTable[format].BlockWidth;
}

inline unsigned char getBlockHeight(E_PIXEL_FORMAT format)
{
    return pixel_format::detail::PFDTable[format].BlockHeight;
}

inline unsigned char getBlockDepth(E_PIXEL_FORMAT format)
{
    return pixel_format::detail::PFDTable[format].BlockDepth;
}

inline bool isPowerOfTwo(unsigned int size)
{
    return ((size - 1) & size) == 0;
}

} // namespace

namespace detail {

struct SReuseBufferAllocator {
    explicit SReuseBufferAllocator(const boost::intrusive_ptr<IBuffer> &buffer) : m_buffer(buffer) {}
    const boost::intrusive_ptr<IBuffer> &allocate(unsigned int) const { return m_buffer; }

    boost::intrusive_ptr<IBuffer> m_buffer;
};

template<typename Driver> inline SNewBufferAllocator<Driver>::SNewBufferAllocator(Driver *driver, const boost::intrusive_ptr<IBuffer> &buffer)
    : m_buffer(buffer ? buffer : driver->createBuffer(EBT_0, EBU_4, 0, 0, true))
{
}

template<typename Driver> inline boost::intrusive_ptr<IBuffer> SNewBufferAllocator<Driver>::allocate(unsigned int size) const
{
    m_buffer->reset(size, new unsigned char[size], true);
    return m_buffer;
}

inline const boost::intrusive_ptr<IBuffer> &SProcessBufferHeapBufferAllocator::allocate(unsigned int size) const
{
    m_buffer->reset(size, core::allocProcessBuffer(size), false);
    return m_buffer;
}

inline void SProcessBufferHeapBufferAllocator::release(const boost::intrusive_ptr<IBuffer> &buffer) const
{
    {
        SMapBufferBase<E_BUFFER_MAP_ACCESS, EBMA_4> data(buffer, EBMA_4);
        core::releaseProcessBuffer(reinterpret_cast<void *>(data.m_vertex));
    }
    buffer->reset(0, 0, true);
}

} // namespace detail

template<typename Allocator> boost::intrusive_ptr<IBuffer> allocateProcessBuffer(unsigned int first, unsigned int last, unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams, Allocator allocator, unsigned short &stride)
{
    if (attributes == 0 || last == first)
        return boost::intrusive_ptr<IBuffer>();

    stride = detail::getStrides(attributes, streams);
    boost::intrusive_ptr<IBuffer> buffer = allocator.allocate(stride * (last - first));
    if (buffer)
        detail::assignBuffer(buffer, stride, -static_cast<int>(first * stride), attributes, streams);
    return buffer;
}

inline void releaseBuffer(const detail::SNewBufferAllocator<IVideoDriver> &, const boost::intrusive_ptr<IBuffer> &buffer)
{
    buffer->reset(0, 0, true);
}

inline void releaseBuffer(const detail::SProcessBufferHeapBufferAllocator &allocator, const boost::intrusive_ptr<IBuffer> &buffer)
{
    allocator.release(buffer);
}

template<typename Allocator> boost::intrusive_ptr<IBuffer> releaseProcessBuffer(unsigned int count, unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams, Allocator allocator)
{
    if (!attributes)
        return boost::intrusive_ptr<IBuffer>();

    boost::intrusive_ptr<IBuffer> buffer = detail::clearBuffer(count, attributes, streams);
    releaseBuffer(allocator, buffer);
    return buffer;
}

unsigned char *makeDefaultAttributeMap(const CVertexStreams *streams, unsigned char *map)
{
    memset(map, 0xff, 30);
    const SVertexStream *const end = streams->m_unk_10;
    for (const SVertexStream *stream = streams->getStreams(); stream != end; ++stream)
        map[stream->m_unk_8] = stream - streams->getStreams();
    return map;
}

template<typename Driver> E_DRIVER_ALLOCATION_RESULT CDriverBinding::getProcessBuffer(Driver *driver, unsigned int first, unsigned int last, unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams, bool create)
{
    bool same = first == m_unk_8 && last == m_unk_C && attributes == m_unk_10;
    E_ALLOCATION result = EA_DONE;
    if (!m_buffer || !m_buffer->m_vertex || !same) {
        if (create) {
            m_buffer = allocateProcessBuffer(first, last, attributes, streams, detail::SNewBufferAllocator<Driver>(driver, m_buffer), m_unk_14);
            result = m_buffer && m_buffer->m_vertex ? EA_DONE : EA_FAILED;
            m_unk_8 = first;
            m_unk_C = last;
            m_unk_10 = attributes;
            same = true;
        }
        if (!m_buffer || !m_buffer->m_vertex)
            result = EA_ALREADY_THERE;
        else if (!same)
            result = EA_OTHER_RANGE;
    } else {
        allocateProcessBuffer(first, last, attributes, streams, detail::SReuseBufferAllocator(m_buffer), m_unk_14);
    }
    return static_cast<E_DRIVER_ALLOCATION_RESULT>(result);
}

inline void CVertexStreams::setStream(SVertexStream *stream, const SVertexStream &source, int offset, bool update)
{
    stream->m_unk_0 = source.m_unk_0;
    stream->m_unk_4 = source.m_unk_4;
    stream->m_unk_A = source.m_unk_A;
    stream->m_unk_C = source.m_unk_C;
    stream->m_unk_E = source.m_unk_E;
    stream->m_unk_4 += offset;
    updateHomogeneityInternal(update);
}

inline void CMaterial::unsetParametersDirty(unsigned char technique)
{
    const unsigned char bit = 1 << technique;
    if (m_stateWithoutRenderState.m_unk_1 & bit) {
        m_stateWithoutRenderState.m_unk_1 &= ~bit;
        if (m_stateWithoutRenderState.m_unk_2 & bit) {
            const unsigned int current = getTechnique();
            if (m_unk_4->m_unk_18[current].m_unk_4 == 1)
                updateParametersHashCode(technique);
        }
    }
}

unsigned char IVideoDriver::DefaultAttribMap[32];

void IVideoDriver::initImplementationDependentData()
{
    m_unk_94.push_back(createBuffer(EBT_0, EBU_4, 0, 0, true));
    m_unk_88 = createBuffer(EBT_0, EBU_4, 0, 0, true);
    m_unk_8C = createBuffer(EBT_0, EBU_4, 0, 0, true);
    m_unk_90 = createBuffer(IndexBuffer, EBU_4, 0, 0, true);

    if (m_unk_74 & EDF_QUAD_EXPANSION) {
        core::vector3df *zero = new core::vector3df[1];
        boost::intrusive_ptr<IBuffer> buffer = createBuffer(EBT_0, EBU_0, sizeof(core::vector3df), zero, true);
        buffer->bind(true);
        m_unk_118 = CVertexStreams::allocate(0);
        m_unk_118->setupStreams(buffer, 0xffffffff);
        m_unk_118->m_data = 1;

        const unsigned char map[4] = { 0, 0, 1, 0 };
        m_vertexAttributeMap[0] = new CVertexAttributeMap(m_unk_118, 2, map, true);
        for (int i = 1; i < 4; ++i)
            m_vertexAttributeMap[i] = m_vertexAttributeMap[0];
        setOption(EDO_QUAD_EXPANSION, true);
    }

    const unsigned int colors = 0x40000;
    m_unk_7C = CVertexStreams::allocate(static_cast<unsigned char>(0), colors);
    m_unk_7C->setStream(&m_unk_7C->getStreams()[0], SVertexStreamData(m_unk_88, 4, EVAVT_6, 3, sizeof(SPoint)), false);
    m_unk_7C->setStream(&m_unk_7C->getStreams()[1], SVertexStreamData(m_unk_88, 0, EVAVT_1, 4, sizeof(SPoint)), false);

    m_unk_80 = CVertexStreams::allocate(static_cast<unsigned char>(0), colors);
    m_unk_80->setStream(&m_unk_80->getStreams()[0], SVertexStreamData(m_unk_88, 0, EVAVT_6, 3, sizeof(core::vector3df)), false);
    m_unk_80->setStream(&m_unk_80->getStreams()[1], SVertexStreamData(m_unk_8C, 0, EVAVT_1, 4, sizeof(SColor)), false);

    m_unk_84 = CVertexStreams::allocate(static_cast<unsigned char>(1), colors);
    m_unk_84->setStream(&m_unk_84->getStreams()[0], SVertexStreamData(m_unk_88, 12, EVAVT_6, 3, 24), false);
    m_unk_84->setStream(&m_unk_84->getStreams()[1], SVertexStreamData(m_unk_88, 0, EVAVT_6, 2, 24), false);
    m_unk_84->setStream(&m_unk_84->getStreams()[2], SVertexStreamData(m_unk_88, 8, EVAVT_1, 4, 24), false);

    unsigned int vertexBytes = m_device->m_creationParameters.m_unk_48;
    unsigned int indexBytes = m_device->m_creationParameters.m_unk_4C;
    m_unk_E8.push_back(new scene::CAppendMeshBuffer(vertexBytes, indexBytes, this, EBU_4, 0xffffffff));
    vertexBytes = m_device->m_creationParameters.m_unk_48;
    indexBytes = m_device->m_creationParameters.m_unk_4C;
    m_unk_E8.push_back(new scene::CAppendMeshBuffer(vertexBytes, indexBytes, this, EBU_4, 0xffffffff));
    m_unk_F4 = 0;
    m_appendMeshBuffer = m_unk_E8[0].get();
}

E_DRIVER_ALLOCATION_RESULT IVideoDriver::getProcessBuffer(E_PROCESS_BUFFER_TYPE type, unsigned int first, unsigned int last, unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams, CDriverBinding **binding, bool create)
{
    switch (type) {
    case EPBT_0:
        if (binding && *binding && (((*binding)->m_buffer && (*binding)->m_buffer->m_vertex) || (*binding)->m_unk_18)) {
            return static_cast<E_DRIVER_ALLOCATION_RESULT>(EA_ALREADY_THERE);
        } else {
            unsigned short stride = 0;
            if (m_unk_94.empty())
                m_unk_94.push_back(createBuffer(EBT_0, EBU_4, 0, 0, true));
            const boost::intrusive_ptr<IBuffer> buffer = allocateProcessBuffer(first, last, attributes, streams, detail::SProcessBufferHeapBufferAllocator(m_unk_94.back()), stride);
            if (!buffer)
                return static_cast<E_DRIVER_ALLOCATION_RESULT>(EA_FAILED);
            m_unk_94.pop_back();
        }
        break;
    case EPBT_1: {
        if (!*binding)
            *binding = createBinding();
        CDriverBinding *driverBinding = *binding;
        if (driverBinding->m_unk_18) {
            if (driverBinding->m_buffer)
                driverBinding->m_buffer.reset();
            driverBinding->m_unk_8 = 0;
            driverBinding->m_unk_C = 0;
            driverBinding->m_unk_10 = 0;
            driverBinding->m_unk_14 = 0;

            const boost::intrusive_ptr<scene::CMeshBuffer> source = driverBinding->m_unk_18->getSegmentBuffer(driverBinding->m_unk_1C);
            const unsigned short sourceFirst = driverBinding->m_unk_18->getSegment(driverBinding->m_unk_1C).m_unk_24;
            const boost::intrusive_ptr<CVertexStreams> sourceStreams = source->m_unk_8;
            const int offset = (sourceFirst - first) * sourceStreams->getStreams()[0].m_unk_E;
            switch (attributes) {
            case 0x20001:
                streams->setStream(&streams->getStreams()[streams->m_unk_C + 1], sourceStreams->getStreams()[static_cast<unsigned char>(sourceStreams->m_unk_C + 1)], offset, true);
                // fall through
            case 1:
                streams->setStream(streams->getStreams(), sourceStreams->getStreams()[0], offset, true);
                break;
            default:
                streams->setStreams(sourceStreams, attributes, offset, true);
                break;
            }
            return static_cast<E_DRIVER_ALLOCATION_RESULT>(EA_SHARED);
        } else {
            return driverBinding->getProcessBuffer(this, first, last, attributes, streams, create);
        }
    }
    default:
        break;
    }
    return static_cast<E_DRIVER_ALLOCATION_RESULT>(EA_DONE);
}

void IVideoDriver::releaseProcessBuffer(E_PROCESS_BUFFER_TYPE type, const boost::intrusive_ptr<CVertexStreams> &streams, unsigned int count, unsigned int attributes, CDriverBinding *binding)
{
    switch (type) {
    case EPBT_0: {
        boost::intrusive_ptr<IBuffer> buffer = video::releaseProcessBuffer(count, attributes, streams, detail::SProcessBufferHeapBufferAllocator());
        m_unk_94.push_back(buffer);
        break;
    }
    case EPBT_1:
        if (streams) {
            video::releaseProcessBuffer(count, attributes, streams, detail::SNewBufferAllocator<IVideoDriver>(this, binding->m_buffer));
        } else {
            detail::SNewBufferAllocator<IVideoDriver> allocator(this, binding->m_buffer);
            binding->m_buffer->reset(0, 0, true);
        }
        break;
    default:
        break;
    }
}

void IVideoDriver::clearImplementationDependentData()
{
    m_unk_118 = 0;
    for (int i = 0; i != 4; ++i)
        m_vertexAttributeMap[i].reset();
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_unk_84 = 0;
    m_unk_88 = 0;
    m_unk_8C = 0;
    m_unk_90 = 0;
    m_unk_E8.clear();
    m_unk_FC = 0;
    if (m_unk_104) {
        m_unk_104->~CMaterial();
        core::releaseProcessBuffer(m_unk_104);
        m_unk_104 = 0;
        m_unk_108 = 0;
    }

    if ((m_unk_110 & EDS_OWNS_MANAGERS) && m_unk_10 != NoParameter) {
        unsigned short id = m_unk_10;
        for (unsigned short end = id + m_unk_14; id < end; ++id)
            m_globalMaterialParameterManager->dropInternal(id);
        m_unk_10 = NoParameter;
        m_globalMaterialParameterManager->dropInternal(m_unk_10E);
        m_unk_10E = NoParameter;
        for (int i = 0; i < FogCount; ++i) {
            m_globalMaterialParameterManager->dropInternal(m_unk_D2[i]);
            m_globalMaterialParameterManager->dropInternal(m_unk_D2[i] + 1);
            m_globalMaterialParameterManager->dropInternal(m_unk_D2[i] + 2);
            m_unk_D2[i] = NoParameter;
        }
        m_globalMaterialParameterManager->clearParameters();
    }
    if (static_cast<unsigned int>(m_unk_110) & EDS_OWNS_MANAGERS)
        m_textureManager->clearDriverSpecificResources();
    m_shaderManager->clearDriverSpecificResources();
}

void IVideoDriver::draw3DLine(const core::vector3df &start, const core::vector3df &end, SColor color)
{
    SPoint points[2] = { SPoint(start, color), SPoint(end, color) };
    m_unk_88->reset(sizeof(points), points, false);
    m_unk_88->markChanged();
    m_unk_7C->m_data = 2;
    draw(m_unk_7C, CPrimitiveStream(0, 2, 0, 2, NoIndices, Lines), 0);
}

void IVideoDriver::draw3DLines(core::vector3df *positions, unsigned short *indices, SColor *colors, unsigned int pointCount, unsigned int lineCount)
{
    m_unk_88->reset(pointCount * sizeof(core::vector3df), positions, false);
    m_unk_88->markChanged();
    m_unk_8C->reset(pointCount * sizeof(SColor), colors, false);
    m_unk_8C->markChanged();
    m_unk_90->reset(lineCount * 2 * sizeof(unsigned short), indices, false);
    m_unk_90->markChanged();
    m_unk_80->m_data = pointCount;
    draw(m_unk_80, CPrimitiveStream(m_unk_90, 0, lineCount * 2, 0, pointCount, ShortIndices, Lines), 0);
}

void IVideoDriver::drawFullScreenQuad(const SColor *colors)
{
    const core::matrix4 world(*getTransform(ETS_WORLD));
    const core::matrix4 view(*getTransform(ETS_VIEW));
    const core::matrix4 projection(*getTransform(ETS_PROJECTION));
    setTransform(ETS_WORLD, core::IdentityMatrix);
    setTransform(ETS_VIEW, core::IdentityMatrix);
    setTransform(ETS_PROJECTION, core::IdentityMatrix);

    SPoint points[4] = {
        SPoint(core::vector3df(-1.0f, -1.0f, 0.0f), colors[0]),
        SPoint(core::vector3df(-1.0f, 1.0f, 0.0f), colors[1]),
        SPoint(core::vector3df(1.0f, -1.0f, 0.0f), colors[2]),
        SPoint(core::vector3df(1.0f, 1.0f, 0.0f), colors[3])
    };
    m_unk_88->reset(sizeof(points), points, false);
    m_unk_88->markChanged();
    m_unk_7C->m_data = 4;
    draw(m_unk_7C, CPrimitiveStream(0, 4, 0, 4, NoIndices, TriangleStrip), 0);

    setTransform(ETS_WORLD, world);
    setTransform(ETS_VIEW, view);
    setTransform(ETS_PROJECTION, projection);
}

void IVideoDriver::draw2DLine(const core::position2d<int> &start, const core::position2d<int> &end, SColor color)
{
    SPoint points[2] = { SPoint(core::vector3df(start.X, start.Y, 0.0f), color), SPoint(core::vector3df(end.X, end.Y, 0.0f), color) };
    m_unk_88->reset(sizeof(points), points, false);
    m_unk_88->markChanged();
    m_unk_7C->m_data = 2;
    draw(m_unk_7C, CPrimitiveStream(0, 2, 0, 2, NoIndices, Lines), 0);
}

IVideoDriver::~IVideoDriver()
{
    if (m_unk_110 & EDS_OWNS_MATERIAL_RENDERERS)
        delete m_unk_B4;
    if (m_unk_110 & EDS_OWNS_MANAGERS)
        delete m_textureManager;
    if (static_cast<unsigned int>(m_unk_110) & EDS_OWNS_MANAGERS)
        delete m_globalMaterialParameterManager;
}

void IVideoDriver::draw2DLines(core::position2d<int> *positions, unsigned short *indices, SColor *colors, unsigned int pointCount, unsigned int lineCount)
{
    core::vector3df *points = static_cast<core::vector3df *>(core::allocProcessBuffer(pointCount * sizeof(core::vector3df)));
    for (unsigned int i = 0; i < pointCount; ++i)
        points[i] = core::vector3df(positions[i].X, positions[i].Y, 0.0f);

    m_unk_88->reset(pointCount * sizeof(core::vector3df), points, false);
    m_unk_88->markChanged();
    m_unk_8C->reset(pointCount * sizeof(SColor), colors, false);
    m_unk_8C->markChanged();
    m_unk_90->reset(lineCount * 2 * sizeof(unsigned short), indices, false);
    m_unk_90->markChanged();
    m_unk_80->m_data = lineCount * 2;
    draw(m_unk_80, CPrimitiveStream(m_unk_90, 0, lineCount * 2, 0, lineCount * 2, ShortIndices, Lines), 0);
    core::releaseProcessBuffer(points);
}

void IVideoDriver::setMaterial(const boost::intrusive_ptr<CMaterial> &material, unsigned char technique, const boost::intrusive_ptr<CVertexAttributeMap> *attributeMap)
{
    CMaterial *used = material.get();
    if (m_unk_60 & EDO_BATCHING) {
        bool same;
        if (used && used == m_unk_108 && !isChanged(*used) && m_unk_D0 == technique)
            same = true;
        else
            same = false;
        if (!m_referenceCounted) {
            resetBatchMaterial(material, technique);
        } else if (!same && !m_referenceCounted->isCompatible(material, technique)) {
            flush();
            resetBatchMaterial(material, technique);
            same = false;
        } else if (m_unk_110 & EDS_BATCH_LAYOUT_CHANGED) {
            m_referenceCounted->configureAppendBuffer(m_appendMeshBuffer);
        }
        if (!same) {
            if (m_unk_104) {
                m_unk_104->~CMaterial();
        core::releaseProcessBuffer(m_unk_104);
                m_unk_104 = 0;
                m_unk_108 = 0;
                m_unk_10C = NoTechnique;
            }
            if (material) {
                m_unk_104 = material->cloneHeap(0);
                m_unk_108 = material.get();
                m_unk_10C = technique;
                material->unsetParametersDirty(technique);
            }
        }
        m_unk_110 &= ~EDS_BATCH_LAYOUT_CHANGED;
        used = m_unk_FC.get();
        technique = 0;
    } else {
        m_referenceCounted = 0;
    }

    if (!used) {
        m_unk_C4 = 0;
        m_unk_D0 = NoTechnique;
        m_unk_C0 = attributeMap;
    } else {
        setMaterialInternal(used, technique, attributeMap);
    }
}

void IVideoDriver::draw(const boost::intrusive_ptr<const CVertexStreams> &intrusive_ptr2, const CPrimitiveStream &primitiveStream, CDriverBinding **driverBinding, const boost::intrusive_ptr<const scene::CMeshBuffer> &intrusive_ptr3)
{
    if (primitiveStream.m_unk_8) {
        if (m_unk_60 & 0x100) {
            appendBatch(intrusive_ptr2, primitiveStream, driverBinding);
            return;
        }
        drawImpl(intrusive_ptr2, primitiveStream, driverBinding);
    }
}

bool IVideoDriver::appendBatch(const boost::intrusive_ptr<const CVertexStreams> &streams, const CPrimitiveStream &primitives, CDriverBinding **binding)
{
    if (m_appendMeshBuffer->getMaxVertexCount() >= primitives.m_unk_10 - primitives.m_unk_C
        && m_appendMeshBuffer->getMaxIndexCount() >= primitives.getPrimitiveCount() * 3
        && primitives.m_unk_10 - primitives.m_unk_C <= static_cast<unsigned int>(m_unk_E4)
        && primitives.getPrimitiveType() > EPT_LINES
        && (primitives.m_unk_14 == ShortIndices || !primitives.m_buffer)) {
        if (!m_appendMeshBuffer->hasEnoughSpace(primitives.m_unk_10 - primitives.m_unk_C, primitives.getPrimitiveCount() * 3)) {
            drawPendingBatch();
            if (m_unk_110 & EDS_BATCH_LAYOUT_CHANGED) {
                m_unk_110 &= ~EDS_BATCH_LAYOUT_CHANGED;
                m_referenceCounted->configureAppendBuffer(m_appendMeshBuffer);
            }
        }
        m_appendMeshBuffer->beginAppend();

        const CVertexStreams *vertexStreams = streams.get();
        const unsigned char *attributeMap = !m_unk_C0 ? makeDefaultAttributeMap(vertexStreams, DefaultAttribMap) : (*m_unk_C0)->m_unk_4;
        m_referenceCounted->bake(streams, primitives, m_unk_104, m_unk_10C, attributeMap, m_appendMeshBuffer->m_unk_8, m_appendMeshBuffer->m_primitiveStream,
            m_unk_FC.get(), m_referenceCounted->getVertexAttributeMap()->m_unk_4, this, primitives.m_unk_C, primitives.m_unk_10, 0, primitives.getPrimitiveCount(),
            m_appendMeshBuffer->getVertexCount(), m_appendMeshBuffer->getIndexCount() / 3, 0xffffffff);

        const unsigned short usedVertices = m_appendMeshBuffer->getVertexCount();
        const unsigned short newVertices = primitives.m_unk_10 - primitives.m_unk_C;
        m_appendMeshBuffer->setVertexCount(newVertices + usedVertices);
        const unsigned int newIndices = primitives.getPrimitiveCount() * 3;
        const unsigned int usedIndices = m_appendMeshBuffer->getIndexCount() / 3 * 3;
        m_appendMeshBuffer->setIndexCount(newIndices + usedIndices);
    } else {
        if (!(m_unk_60 & EDO_BATCHING_INSIDE)) {
            drawPendingBatch();
            if (m_unk_110 & EDS_BATCH_LAYOUT_CHANGED) {
                m_unk_110 &= ~EDS_BATCH_LAYOUT_CHANGED;
                m_referenceCounted->configureAppendBuffer(m_appendMeshBuffer);
            }
        }
        setMaterialInternal(m_unk_104, m_unk_10C, m_unk_C0);
        drawImpl(streams, primitives, binding);
        if (m_unk_60 & EDO_BATCHING_INSIDE)
            setMaterialInternal(m_unk_FC.get(), 0, m_unk_C0);
    }
    return true;
}

void IVideoDriver::flush()
{
    drawPendingBatch();
}

void IVideoDriver::pushRenderTarget(const boost::intrusive_ptr<IRenderTarget> &intrusive_ptr2)
{
    m_unk_110 = m_unk_110 | 4;
    m_unk_A0.push_back(intrusive_ptr2);
    intrusive_ptr2.get()->bind();
    m_unk_110 = m_unk_110 & 0xfffffffb;
}

boost::intrusive_ptr<IRenderTarget> IVideoDriver::popRenderTarget()
{
    if (m_unk_A0.empty())
        return boost::intrusive_ptr<IRenderTarget>();

    boost::intrusive_ptr<IRenderTarget> target = m_unk_A0.back();
    if (m_unk_A0.size() > 1) {
        target->unbind();
        m_unk_A0.pop_back();
        m_unk_A0.back()->bind();
    }
    return target;
}

void IVideoDriver::setOrientation(E_ORIENTATION orientation)
{
    if (m_unk_114 == orientation)
        return;

    IFramebuffer *framebuffer = static_cast<IFramebuffer *>(m_unk_A0.front().get());
    core::recti viewport(framebuffer->m_unk_1C);
    screen2Device(viewport);

    const IFramebuffer *current = static_cast<const IFramebuffer *>(m_unk_A0.front().get());
    core::recti screen(current->m_unk_2C, current->m_unk_C);
    setFramebufferScreenInternal(core::recti(0, 0, framebuffer->m_unk_C.Width + framebuffer->m_unk_34.Width, framebuffer->m_unk_C.Height + framebuffer->m_unk_34.Height));
    screen2Device(screen);
    if (isSideways(orientation) != isSideways(m_unk_114))
        std::swap(framebuffer->m_unk_C.Height, framebuffer->m_unk_C.Width);
    m_unk_114 = orientation;
    device2Screen(screen);
    setFramebufferScreenInternal(screen);
    device2Screen(viewport);
    framebuffer->setViewport(viewport);
}

void IVideoDriver::init(unsigned short value, unsigned short maxLights, unsigned char flag)
{
    m_unk_10D = flag;
    m_unk_16 = value;
    m_unk_14 = maxLights;

    char name[32];
    CGlobalMaterialParameterManager *manager = m_globalMaterialParameterManager;
    if (maxLights) {
        sprintf(name, "%s0", "DynamicLight");
        m_unk_10 = manager->addParameter(name, ESPT_LIGHT, ESPVT_LIGHT, 1, 0);
        manager->grabInternal(m_unk_10);
        parameters(manager)->setParameter(m_unk_10, 0, getEmptyLight());
        for (unsigned short i = 1; i != maxLights; ++i) {
            sprintf(name, "%s%u", "DynamicLight", i);
            const unsigned short id = manager->addParameter(name, ESPT_LIGHT, ESPVT_LIGHT, 1, i);
            manager->grabInternal(id);
            parameters(manager)->setParameter(id, 0, m_unk_18);
        }
    }

    m_unk_10E = manager->addParameter("SceneAmbientLight", ESPT_SCENE_AMBIENT_LIGHT, ESPVT_COLORF, 1, 0xff);
    manager->grabInternal(m_unk_10E);

    for (int i = 0; i < FogCount; ++i) {
        sprintf(name, "%s%u", "FogColor", i);
        m_unk_D2[i] = manager->addParameter(name, ESPT_FOG_COLOR, ESPVT_COLOR, 1, 0xff);
        manager->grabInternal(m_unk_D2[i]);
        parameters(manager)->setParameter(m_unk_D2[i], 0, SColor(0xff, 0xff, 0, 0x80));

        sprintf(name, "%s%u", "FogDensity", i);
        unsigned short id = manager->addParameter(name, ESPT_FOG_DENSITY, ESPVT_FLOAT, 1, 0xff);
        parameters(manager)->setParameter(id, 0, 1.0f);
        manager->grabInternal(id);

        sprintf(name, "%s%u", "FogStartEnd", i);
        id = manager->addParameter(name, ESPT_FOG_START_END, ESPVT_FLOAT2, 1, 0xff);
        parameters(manager)->setParameter(id, 0, core::vector2d<float>(0.0f, 1.0f));
        manager->grabInternal(id);
    }
}


void IVideoDriver::deleteAllDynamicLights()
{
    unsigned short id = m_unk_10;
    for (unsigned short end = id + m_unk_12; id < end; ++id)
        parameters(m_globalMaterialParameterManager)->setParameter(id, 0, m_unk_18);
    m_unk_12 = 0;
}

void IVideoDriver::onResize(const core::dimension2di &size)
{
    IFramebuffer *framebuffer = static_cast<IFramebuffer *>(m_unk_A0.front().get());
    int width;
    int height;
    if (isSideways(m_unk_114)) {
        width = size.Height;
        height = size.Width;
    } else {
        height = size.Height;
        width = size.Width;
    }

    if (framebuffer->m_unk_34.Width != 0 || framebuffer->m_unk_34.Height != 0) {
        core::recti area(framebuffer->m_unk_2C, framebuffer->m_unk_C);
        area.clipAgainst(core::recti(0, 0, width, height));
        framebuffer->m_unk_2C.X = area.UpperLeftCorner.X;
        framebuffer->m_unk_2C.Y = area.UpperLeftCorner.Y;
        framebuffer->m_unk_34.Height = height - area.getHeight();
        framebuffer->m_unk_34.Width = width - area.getWidth();
    }
    width -= framebuffer->m_unk_34.Width;
    height -= framebuffer->m_unk_34.Height;

    const core::recti viewport(framebuffer->m_unk_1C);
    if (viewport.getWidth() == framebuffer->m_unk_C.Width && viewport.getHeight() == framebuffer->m_unk_C.Height) {
        framebuffer->m_unk_C = core::dimension2di(width, height);
        framebuffer->setViewport(core::recti(0, 0, framebuffer->m_unk_C.Width, framebuffer->m_unk_C.Height));
    } else {
        framebuffer->m_unk_C = core::dimension2di(width, height);
        framebuffer->setViewport(viewport);
    }
}

boost::intrusive_ptr<ITexture> IVideoDriver::createTexture(const char *name, const STextureDesc &desc)
{
    const E_TEXTURE_TYPE type = static_cast<E_TEXTURE_TYPE>(desc.m_unk_0);
    if (!queryFeature(1 << ((type + 6) & 0x1f))) {
        os::Printer::logf(ELOGL_3, "adding texture %s: %s type not supported", name, getName(type));
        return boost::intrusive_ptr<ITexture>();
    }
    const unsigned int width = desc.m_unk_10;
    const unsigned int height = desc.m_unk_14;
    const unsigned int depth = desc.m_unk_18;
    if (width == 0 || height == 0 || depth == 0) {
        os::Printer::logf(ELOGL_3, "adding texture %s: null dimension not supported (provided: %dx%dx%u)", name, width, height, depth);
        return boost::intrusive_ptr<ITexture>();
    }
    if (!queryFeature(EDF_NON_SQUARE_TEXTURES) && (width != height || (type == ETT_3_D && depth != width))) {
        os::Printer::logf(ELOGL_3, "adding texture %s: non square dimension not supported (provided: %dx%dx%u)", name, width, height, depth);
        return boost::intrusive_ptr<ITexture>();
    }
    if (type != ETT_RECTANGLE && !queryFeature(EDF_NON_POWER_OF_TWO_TEXTURES)
        && (!isPowerOfTwo(width) || !isPowerOfTwo(height) || (type == ETT_3_D && !isPowerOfTwo(depth)))) {
        os::Printer::logf(ELOGL_3, "adding texture %s: non power-of-two dimension not supported (provided: %dx%dx%u)", name, width, height, depth);
        return boost::intrusive_ptr<ITexture>();
    }

    const E_PIXEL_FORMAT format = desc.m_unk_4;
    const pixel_format::detail::SPixelFormatDescription &row = pixel_format::detail::PFDTable[format];
    if (width % row.BlockWidth) {
        os::Printer::logf(ELOGL_3, "adding texture %s: texture size is not a multiple of its pixel format's (%s) block size (%ux%ux%u)", name, getName(format), row.BlockWidth, row.BlockHeight, row.BlockDepth);
        return boost::intrusive_ptr<ITexture>();
    }
    if (height % row.BlockHeight || depth % row.BlockDepth) {
        os::Printer::logf(ELOGL_3, "adding texture %s: texture size is not a multiple of its pixel format's (%s) block size (%ux%ux%u)", name, getName(format), row.BlockWidth, row.BlockHeight, row.BlockDepth);
        return boost::intrusive_ptr<ITexture>();
    }
    return createTextureImpl(name, desc);
}

void IVideoDriver::removeUnused()
{
    m_device->m_c2DDriver->freeTextures();
    m_unk_B4->removeAllBatchBaker();
    m_unk_B4->removeUnused();
    m_textureManager->removeUnused();
}

bool IVideoDriver::clip(core::recti &target, core::rectf &texture, const core::recti &clipRect, SColor *colors)
{
    if (target.UpperLeftCorner.X > clipRect.LowerRightCorner.X || target.UpperLeftCorner.Y > clipRect.LowerRightCorner.Y || target.LowerRightCorner.X < clipRect.UpperLeftCorner.X || target.LowerRightCorner.Y < clipRect.UpperLeftCorner.Y)
        return false;

    if (clipRect.LowerRightCorner.X < target.LowerRightCorner.X) {
        const float t = static_cast<float>(target.LowerRightCorner.X - clipRect.LowerRightCorner.X) / static_cast<float>(target.getWidth());
        texture.LowerRightCorner.X += (texture.UpperLeftCorner.X - texture.LowerRightCorner.X) * t;
        if (colors) {
            colors[3] = colors[0].getInterpolated(colors[3], t);
            colors[2] = colors[1].getInterpolated(colors[2], t);
        }
        target.LowerRightCorner.X = clipRect.LowerRightCorner.X;
    }
    if (clipRect.LowerRightCorner.Y < target.LowerRightCorner.Y) {
        const float t = static_cast<float>(target.LowerRightCorner.Y - clipRect.LowerRightCorner.Y) / static_cast<float>(target.getHeight());
        texture.LowerRightCorner.Y += (texture.UpperLeftCorner.Y - texture.LowerRightCorner.Y) * t;
        if (colors) {
            colors[1] = colors[0].getInterpolated(colors[1], t);
            colors[2] = colors[3].getInterpolated(colors[2], t);
        }
        target.LowerRightCorner.Y = clipRect.LowerRightCorner.Y;
    }
    if (clipRect.UpperLeftCorner.X > target.UpperLeftCorner.X) {
        const float t = static_cast<float>(clipRect.UpperLeftCorner.X - target.UpperLeftCorner.X) / static_cast<float>(target.getWidth());
        texture.UpperLeftCorner.X += (texture.LowerRightCorner.X - texture.UpperLeftCorner.X) * t;
        if (colors) {
            colors[0] = colors[3].getInterpolated(colors[0], t);
            colors[1] = colors[2].getInterpolated(colors[1], t);
        }
        target.UpperLeftCorner.X = clipRect.UpperLeftCorner.X;
    }
    if (clipRect.UpperLeftCorner.Y > target.UpperLeftCorner.Y) {
        const float t = static_cast<float>(clipRect.UpperLeftCorner.Y - target.UpperLeftCorner.Y) / static_cast<float>(target.getHeight());
        texture.UpperLeftCorner.Y += (texture.LowerRightCorner.Y - texture.UpperLeftCorner.Y) * t;
        if (colors) {
            colors[0] = colors[1].getInterpolated(colors[0], t);
            colors[3] = colors[2].getInterpolated(colors[3], t);
        }
        target.UpperLeftCorner.Y = clipRect.UpperLeftCorner.Y;
    }
    return true;
}

void IVideoDriver::onMaterialDestroyed(CMaterial *material)
{
    if (m_unk_C4 == material) {
        m_unk_C4 = 0;
        m_unk_D0 = 0xff;
        m_unk_C0 = 0;
    }
    CMaterial* tmp0 = material;
    if (m_unk_C8 == tmp0) {
        m_unk_C8 = 0;
        m_unk_D1 = 0xff;
    }
}

void IVideoDriver::fixUpProjectionMatrixOrientation(core::matrix4 &matrix42) const
{
    unsigned int number;
    if (static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_A0.end()) - reinterpret_cast<int>(&*m_unk_A0.begin())) >> 2) <= 1 && (number = m_unk_114) != 0) {
        if (number == 1 || number == 3) {
            float amount = matrix42.M[0];
            matrix42.M[0] = matrix42.M[1];
            matrix42.M[1] = amount;
            float amount2 = matrix42.M[4];
            matrix42.M[4] = matrix42.M[5];
            matrix42.M[5] = amount2;
            float amount3 = matrix42.M[8];
            matrix42.M[8] = matrix42.M[9];
            matrix42.M[9] = amount3;
            matrix42.definitelyIdentityMatrix = 0;
            float amount4 = matrix42.M[0xc];
            matrix42.M[0xc] = matrix42.M[0xd];
            matrix42.M[0xd] = amount4;
        }
        if ((number - 2U) <= 1) {
            matrix42.M[1] = -matrix42.M[1];
            matrix42.M[5] = -matrix42.M[5];
            matrix42.M[9] = -matrix42.M[9];
            matrix42.definitelyIdentityMatrix = 0;
            matrix42.M[0xd] = -matrix42.M[0xd];
        }
        if ((number - 1U) <= 1) {
            matrix42.M[0] = -matrix42.M[0];
            matrix42.M[4] = -matrix42.M[4];
            matrix42.M[8] = -matrix42.M[8];
            matrix42.definitelyIdentityMatrix = 0;
            matrix42.M[0xc] = -matrix42.M[0xc];
        }
    }
}

template<typename T> typename boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<T>, void>::type IVideoDriver::screen2DevicePos(T &x, T &y) const
{
    const IFramebuffer *framebuffer = static_cast<const IFramebuffer *>(m_unk_A0.front().get());
    if (m_unk_114 == EO_0 && framebuffer->m_unk_34.Width == 0 && framebuffer->m_unk_34.Height == 0)
        return;

    const core::dimension2d<T> device(framebuffer->m_unk_C.Width + framebuffer->m_unk_34.Width, framebuffer->m_unk_C.Height + framebuffer->m_unk_34.Height);
    x += framebuffer->m_unk_2C.X;
    y += framebuffer->m_unk_2C.Y;
    switch (m_unk_114) {
    case EO_1: {
        const T old = y;
        y = device.Width - x;
        x = old;
        break;
    }
    case EO_2:
        y = device.Height - y;
        x = device.Width - x;
        break;
    case EO_3: {
        const T old = y;
        y = x;
        x = device.Height - old;
        break;
    }
    default:
        break;
    }
}

template<typename T> typename boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<T>, void>::type IVideoDriver::device2ScreenPos(T &x, T &y) const
{
    const IFramebuffer *framebuffer = static_cast<const IFramebuffer *>(m_unk_A0.front().get());
    if (m_unk_114 == EO_0 && framebuffer->m_unk_34.Width == 0 && framebuffer->m_unk_34.Height == 0)
        return;

    const core::dimension2d<T> device(framebuffer->m_unk_C.Width + framebuffer->m_unk_34.Width, framebuffer->m_unk_C.Height + framebuffer->m_unk_34.Height);
    switch (m_unk_114) {
    case EO_1: {
        const T old = x;
        x = device.Width - y;
        y = old;
        break;
    }
    case EO_2:
        y = device.Height - y;
        x = device.Width - x;
        break;
    case EO_3: {
        const T old = x;
        x = y;
        y = device.Height - old;
        break;
    }
    default:
        break;
    }
    x -= framebuffer->m_unk_2C.X;
    y -= framebuffer->m_unk_2C.Y;
}

template<typename T> typename boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<T>, void>::type IVideoDriver::screen2Device(core::rect<T> &area) const
{
    if (m_unk_114 != EO_0 || static_cast<const IFramebuffer *>(m_unk_A0.front().get())->m_unk_34.Width != 0 || static_cast<const IFramebuffer *>(m_unk_A0.front().get())->m_unk_34.Height != 0) {
        T x = area.UpperLeftCorner.X;
        T y = area.UpperLeftCorner.Y;
        screen2DevicePos(x, y);
        area.UpperLeftCorner.X = x;
        area.UpperLeftCorner.Y = y;
        y = area.LowerRightCorner.X;
        x = area.LowerRightCorner.Y;
        screen2DevicePos(y, x);
        const T bottom = x;
        const T right = y;
        area.LowerRightCorner.X = right;
        area.LowerRightCorner.Y = bottom;
        switch (m_unk_114) {
        case EO_1:
            std::swap(area.UpperLeftCorner.Y, area.LowerRightCorner.Y);
            break;
        case EO_2:
            std::swap(area.UpperLeftCorner.X, area.LowerRightCorner.X);
            std::swap(area.UpperLeftCorner.Y, area.LowerRightCorner.Y);
            break;
        case EO_3:
            std::swap(area.UpperLeftCorner.X, area.LowerRightCorner.X);
            break;
        default:
            break;
        }
    }
}

template<typename T> typename boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<T>, void>::type IVideoDriver::device2Screen(core::rect<T> &area) const
{
    if (m_unk_114 != EO_0 || static_cast<const IFramebuffer *>(m_unk_A0.front().get())->m_unk_34.Width != 0 || static_cast<const IFramebuffer *>(m_unk_A0.front().get())->m_unk_34.Height != 0) {
        T x = area.UpperLeftCorner.X;
        T y = area.UpperLeftCorner.Y;
        device2ScreenPos(x, y);
        area.UpperLeftCorner.X = x;
        area.UpperLeftCorner.Y = y;
        y = area.LowerRightCorner.X;
        x = area.LowerRightCorner.Y;
        device2ScreenPos(y, x);
        const T bottom = x;
        const T right = y;
        area.LowerRightCorner.X = right;
        area.LowerRightCorner.Y = bottom;
        switch (m_unk_114) {
        case EO_1:
            std::swap(area.UpperLeftCorner.X, area.LowerRightCorner.X);
            break;
        case EO_2:
            std::swap(area.UpperLeftCorner.X, area.LowerRightCorner.X);
            std::swap(area.UpperLeftCorner.Y, area.LowerRightCorner.Y);
            break;
        case EO_3:
            std::swap(area.UpperLeftCorner.Y, area.LowerRightCorner.Y);
            break;
        default:
            break;
        }
    }
}

template boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<int>, void>::type IVideoDriver::screen2DevicePos<int>(int &, int &) const;
template boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<int>, void>::type IVideoDriver::device2ScreenPos<int>(int &, int &) const;
template boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<int>, void>::type IVideoDriver::screen2Device<int>(core::rect<int> &) const;
template boost::enable_if<IVideoDriver::SIdValidScreenPosCoordType<int>, void>::type IVideoDriver::device2Screen<int>(core::rect<int> &) const;

void IVideoDriver::addDynamicLight(const boost::intrusive_ptr<CLight> &light)
{
    if (m_unk_12 < m_unk_14) {
        parameters(m_globalMaterialParameterManager)->setParameter(m_unk_10 + m_unk_12, 0, light);
        ++m_unk_12;
    }
}

#ifndef __clang__
// inline in the header; the original has its copy in this file
const boost::intrusive_ptr<CLight> &(IVideoDriver::*const g_getDynamicLight)(unsigned short) const __attribute__((used)) = &IVideoDriver::getDynamicLight;
#else
const boost::intrusive_ptr<CLight> &IVideoDriver::getDynamicLight(unsigned short index) const
{
    static const boost::intrusive_ptr<CLight> nullLight;
    if (m_unk_12 <= index)
        return nullLight;

    const char *values = m_globalMaterialParameterManager->getParameterBlock();
    return reinterpret_cast<const boost::intrusive_ptr<CLight> *>(values + m_globalMaterialParameterManager->getParameterDef(m_unk_10)->m_index)[index];
}
#endif

void IVideoDriver::draw3DTriangle(const core::triangle3df &triangle, SColor color)
{
    core::vector3df positions[3] = { triangle.pointA, triangle.pointB, triangle.pointC };
    unsigned short indices[6] = { 0, 1, 1, 2, 2, 0 };
    SColor colors[3] = { color, color, color };
    draw3DLines(positions, indices, colors, 3, 3);
}

IVideoDriver::IVideoDriver(IDevice *device, IShaderManager *shaderManager, CMaterialRendererManager *materialRendererManager, CTextureManager *textureManager, CGlobalMaterialParameterManager *globalParameters, const boost::intrusive_ptr<CLight> &defaultLight)
    : m_unk_10(NoParameter)
    , m_unk_12(0)
    , m_unk_14(0)
    , m_unk_16(0)
    , m_unk_18(defaultLight)
    , m_maxTextureSize(0, 0)
    , m_unk_24(8)
    , m_unk_50(0)
    , m_unk_54(0)
    , m_unk_58(0)
    , m_unk_5C(0)
    , m_unk_60(EVDO_16)
    , m_unk_74(0)
    , m_unk_78(0)
    , m_device(device)
    , m_shaderManager(shaderManager)
    , m_unk_B4(materialRendererManager)
    , m_textureManager(textureManager)
    , m_globalMaterialParameterManager(globalParameters)
    , m_unk_C0(0)
    , m_unk_C4(0)
    , m_unk_C8(0)
    , m_cglslShader(0)
    , m_unk_D0(NoTechnique)
    , m_unk_D1(NoTechnique)
    , m_unk_DC(0)
    , m_unk_E0(0)
    , m_unk_E4(0x40)
    , m_appendMeshBuffer(0)
    , m_unk_104(0)
    , m_unk_108(0)
    , m_unk_10D(0)
    , m_unk_10E(NoParameter)
    , m_unk_110(0)
    , m_unk_114(EO_0)
{
    m_unk_74 |= EDF_FIRST_TEXTURE_TYPE << ETT_2_D;
    m_shaderManager->init(this, true);
    memset(m_unk_D2, 0xff, sizeof(m_unk_D2));

    if (!m_unk_18) {
        m_unk_18 = CLight::allocate(0);
        resetDefaultDynamicLight();
    }
    if (!m_unk_B4) {
        m_unk_B4 = new CMaterialRendererManager(this);
        m_unk_110 |= EDS_OWNS_MATERIAL_RENDERERS;
    }
    if (!m_textureManager) {
        m_textureManager = new CTextureManager(this);
        m_unk_110 |= EDS_OWNS_MANAGERS;
    }
    if (!m_globalMaterialParameterManager) {
        m_globalMaterialParameterManager = new CGlobalMaterialParameterManager(this);
        m_unk_110 |= EDS_OWNS_MANAGERS;
    } else {
        char name[256];
        sprintf(name, "%s0", "DynamicLight");
        m_unk_10 = m_globalMaterialParameterManager->getId(name);
        if (m_unk_10 != NoParameter) {
            for (int i = 0; i < FogCount; ++i) {
                sprintf(name, "%s%u", "FogColor", i);
                m_unk_D2[i] = m_globalMaterialParameterManager->getId(name);
            }
            m_unk_10E = m_globalMaterialParameterManager->getId("SceneAmbientLight");
        }
    }
    CMaterialRendererManager *const manager = m_unk_B4;
    m_unk_E0 = 0;
    m_unk_DC = manager;
}

bool IVideoDriver::endScene()
{
    unsigned int number = m_unk_5C;
    unsigned int number2 = m_unk_58;
    unsigned int number3 = m_unk_54;
    unsigned int number4 = m_unk_50;
    m_cfpsCounter.registerFrame(os::Timer::getRealTime(), number4, number3, number2, number);
    return 1;
}

int IVideoDriver::getFPS() const
{
    return m_cfpsCounter.getFPS();
}

unsigned int IVideoDriver::getPrimitiveCountDrawn(unsigned int value) const
{
    if (!value) {
        return m_cfpsCounter.getPrimitive();
    }
    if (value == 1) {
        return m_cfpsCounter.getPrimitiveAverage();
    }
    return m_cfpsCounter.getPrimitiveTotal();
}

int IVideoDriver::getDrawCallCount() const
{
    return m_cfpsCounter.getDrawCalls();
}

int IVideoDriver::getDrawCall2DCount() const
{
    return m_cfpsCounter.getDrawCalls2D();
}

int IVideoDriver::getTextureBindingCount() const
{
    return m_cfpsCounter.getTextureBindings();
}

CDriverBinding *IVideoDriver::createBinding()
{
    return new CDriverBinding(this);
}

void IVideoDriver::draw3DBox(const core::aabbox3df &box, SColor color)
{
    core::vector3df corners[8];
    box.getEdges(corners);
    unsigned short indices[24] = { 5, 1, 1, 3, 3, 7, 7, 5, 0, 2, 2, 6, 6, 4, 4, 0, 1, 0, 3, 2, 7, 6, 5, 4 };
    SColor colors[8] = { color, color, color, color, color, color, color, color };
    draw3DLines(corners, indices, colors, 8, 12);
}

unsigned int IVideoDriver::getMaximalPrimitiveCount() const
{
    return 0xffffffff;
}

void IVideoDriver::setOption(unsigned int value, bool enabled)
{
    if (enabled) {
        m_unk_60 = m_unk_60 | value;
        return;
    }
    m_unk_60 = m_unk_60 & ~value;
    if (value & 0x100) {
        flush();
    }
}

void IVideoDriver::setMaxTextureSize(const core::dimension2di &value)
{
    int number = value.Width;
    m_maxTextureSize.Height = value.Height;
    m_maxTextureSize.Width = number;
}

template<typename T, typename U> inline __typeof__(T() + U()) hPlusRef(const T &a, const U &b) { return a + b; }

core::dimension2di IVideoDriver::setFramebufferScreenInternal(const core::recti &screen)
{
    IFramebuffer *framebuffer = static_cast<IFramebuffer *>(m_unk_A0.front().get());
    const core::dimension2di previous = framebuffer->m_unk_C;
    const core::dimension2di device = hPlusRef(framebuffer->m_unk_C, framebuffer->m_unk_34);
    core::recti area(screen);
    area.clipAgainst(core::recti(0, 0, device.Width, device.Height));
    framebuffer->m_unk_2C.X = area.UpperLeftCorner.X;
    framebuffer->m_unk_2C.Y = area.UpperLeftCorner.Y;
    const core::dimension2di size(area.getSize());
    framebuffer->m_unk_34.Width = device.Width - size.Width;
    framebuffer->m_unk_34.Height = device.Height - size.Height;
    framebuffer->m_unk_C = size;
    return previous;
}

bool IVideoDriver::checkDriverReset()
{
    return 0;
}

void IVideoDriver::onShaderDestroyed(IShader *shader)
{
    if (m_cglslShader == static_cast<CGLSLShader *>(shader)) {
        m_cglslShader = 0;
    }
}

bool IVideoDriver::drawPendingBatch()
{
    if (!m_appendMeshBuffer)
        return true;
    m_appendMeshBuffer->endAppend();
    if (m_appendMeshBuffer->getVertexCount() && m_appendMeshBuffer->getIndexCount()) {
        m_appendMeshBuffer->setup();
        const core::matrix4 world(*getTransform(ETS_WORLD));
        bool restoreWorld = false;
        if (!world.getDefinitelyIdentityMatrix()) {
            setTransform(ETS_WORLD, core::matrix4());
            restoreWorld = true;
        }
        const boost::intrusive_ptr<CVertexAttributeMap> *attributeMap = m_unk_C0;
        m_unk_C0 = &m_referenceCounted->getVertexAttributeMap();
        drawImpl(m_appendMeshBuffer->m_unk_8, m_appendMeshBuffer->m_primitiveStream, 0);
        m_unk_C0 = attributeMap;
        if (restoreWorld)
            setTransform(ETS_WORLD, world);

        m_appendMeshBuffer->clear();
        m_unk_F4 = (m_unk_F4 + 1U) % m_unk_E8.size();
        scene::CAppendMeshBuffer *next = m_unk_E8[m_unk_F4].get();
        if (!m_appendMeshBuffer->compareUsedStreams(next))
            m_unk_110 |= EDS_BATCH_LAYOUT_CHANGED;
        m_appendMeshBuffer = next;
    }
    return true;
}

bool IVideoDriver::beginScene()
{
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    return 1;
}

void IVideoDriver::resetDefaultDynamicLight()
{
    m_unk_18->setAmbientColor(SColorf(0.0f, 0.0f, 0.0f, 0.0f));
    m_unk_18->setDiffuseColor(SColorf(0.0f, 0.0f, 0.0f, 0.0f));
    m_unk_18->setSpecularColor(SColorf(0.0f, 0.0f, 0.0f, 0.0f));
    m_unk_18->setAttenuation(core::vector3df(1.0f, 0.0f, 0.0f));
    m_unk_18->setRadius(0.0f);
    m_unk_18->setConeAngles(0.0f, 0.0f);
    m_unk_18->setFalloff(0.0f);
    m_unk_18->setType(3);
    m_unk_18->setCastShadows(false);
}

template<typename T, typename U> inline bool hIsDifferent(T a, U b) { return a != b; }

inline void IVideoDriver::setMaterialInternal(CMaterial *material, unsigned char technique, const boost::intrusive_ptr<CVertexAttributeMap> *attributeMap)
{
    CMaterial *committed = m_unk_C8;
    m_unk_C4 = material;
    m_unk_D0 = technique;
    m_unk_C0 = attributeMap;
    if (committed != material || isChanged(*committed) || hIsDifferent(technique, m_unk_D1)) {
        commitCurrentMaterial();
        m_unk_C8 = material;
        m_unk_D1 = technique;
        m_unk_C4->unsetParametersDirty(m_unk_D0);
    } else {
        const STechnique &current = committed->m_unk_4->m_unk_18[technique];
        if (current.m_unk_4 > 1 || current.m_renderPass->m_unk_30)
            commitMaterialRenderer(committed->m_unk_4.get());
    }
}

inline void IVideoDriver::resetBatchMaterial(const boost::intrusive_ptr<CMaterial> &material, unsigned char technique)
{
    if (material) {
        m_referenceCounted = material->m_unk_4->m_unk_18[technique].m_renderPass->m_shader->getBatchBaker();
        m_unk_FC = m_referenceCounted->getBatchMaterial(material, technique);
        m_referenceCounted->configureAppendBuffer(m_appendMeshBuffer);
    } else {
        m_referenceCounted = 0;
        m_unk_FC = 0;
    }
}

}}
