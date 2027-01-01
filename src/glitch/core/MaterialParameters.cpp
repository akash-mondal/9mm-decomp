// glitch/core/MaterialParameters.cpp
#include "functions.h"
#include "glitch/core/computeBoundingBox.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/IShader.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/detail/IMaterialParameters.h"

namespace glitch { namespace core {

enum { StageCount = 2 }; // vertex shader, fragment shader

typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > CMaterialParameters;

inline const CMaterialParameters *getParameters(const boost::intrusive_ptr<const video::CMaterial> &material)
{
    return reinterpret_cast<const CMaterialParameters *>(material.get());
}

inline CMaterialParameters *getParameters(const boost::intrusive_ptr<video::CMaterial> &material)
{
    return reinterpret_cast<CMaterialParameters *>(material.get());
}

bool compareParameter(const boost::intrusive_ptr<const video::CMaterial> &first, unsigned short firstId,
    const boost::intrusive_ptr<const video::CMaterial> &second, unsigned short secondId)
{
    const video::SShaderParameterDef *secondDef = second->getParameterDef(secondId);
    const video::SShaderParameterDef *firstDef = first->getParameterDef(firstId);
    if (secondDef->m_arraySize != firstDef->m_arraySize || firstDef->m_valueType != secondDef->m_valueType)
        return false;

    const unsigned int count = secondDef->m_arraySize;
    for (unsigned int i = 0; i != count; ++i) {
        switch (secondDef->getValueType()) {
        case video::ESPVT_INT: {
            int b;
            int a;
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_INT2: {
            vector2d<int> b(0, 0);
            vector2d<int> a(0, 0);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_INT3: {
            vector3d<int> b(0, 0, 0);
            vector3d<int> a(0, 0, 0);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        // the original compares four integers as one, and one float as four integers
        case video::ESPVT_INT4: {
            int b;
            int a;
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_FLOAT: {
            vector4d<int> b(0, 0, 0, 0);
            vector4d<int> a(0, 0, 0, 0);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_FLOAT2: {
            vector2d<float> b(0.0f, 0.0f);
            vector2d<float> a(0.0f, 0.0f);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_FLOAT3: {
            vector3d<float> b(0.0f, 0.0f, 0.0f);
            vector3d<float> a(0.0f, 0.0f, 0.0f);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_FLOAT4: {
            vector4d<float> b(0.0f, 0.0f, 0.0f, 0.0f);
            vector4d<float> a(0.0f, 0.0f, 0.0f, 0.0f);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_FLOAT4X4: {
            matrix4 b(matrix4::EM4CONST_IDENTITY);
            matrix4 a(matrix4::EM4CONST_IDENTITY);
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_SAMPLER2_D:
        case video::ESPVT_SAMPLER3_D:
        case video::ESPVT_SAMPLER_CUBE:
        case video::ESPVT_SAMPLER_RECT: {
            boost::intrusive_ptr<video::ITexture> b;
            boost::intrusive_ptr<video::ITexture> a;
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_COLOR: {
            video::SColor b;
            video::SColor a;
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        case video::ESPVT_COLORF: {
            video::SColorf b;
            video::SColorf a;
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (!a.equals(b, ROUNDING_ERROR_32))
                return false;
            break;
        }
        case video::ESPVT_LIGHT: {
            boost::intrusive_ptr<video::CLight> b;
            boost::intrusive_ptr<video::CLight> a;
            getParameters(second)->getParameter(secondId, i, b);
            getParameters(first)->getParameter(firstId, i, a);
            if (a != b)
                return false;
            break;
        }
        }
    }
    return true;
}

// the ids of the parameters of the shaders in the first pass of the current technique
static inline const unsigned short *getParameterIds(const video::CMaterial *material)
{
    return static_cast<const unsigned short *>(material->m_unk_4->getRenderPass(material->getTechnique(), 0).m_unk_24);
}

void copyMaterialParameters(const boost::intrusive_ptr<video::CMaterial> &target, const boost::intrusive_ptr<const video::CMaterial> &source)
{
    const unsigned short *targetIds = getParameterIds(target.get());
    const unsigned short *sourceIds = getParameterIds(source.get());
    const video::SRenderPass &pass = target->m_unk_4->getRenderPass(target->getTechnique(), 0);
    unsigned short i;

    for (int stage = 0; stage != StageCount; ++stage) {
        unsigned short count = pass.m_shader->m_parameterLists[stage].m_count;
        const unsigned short *tp = targetIds;
        const unsigned short *sp = sourceIds;
        for (i = 0; i != count; ++i, ++tp, ++sp) {
            const unsigned short targetIndex = *tp;
            const video::SShaderParameterDef *targetDef = target->getParameterDef(targetIndex);
            const unsigned short sourceIndex = *sp;
            const video::SShaderParameterDef *sourceDef = source->getParameterDef(sourceIndex);
            if (targetDef && sourceDef)
                copyParameter(target, targetIndex, source, sourceIndex);
        }
        sourceIds += count;
        targetIds += count;
    }
}

bool copyParameter(const boost::intrusive_ptr<video::CMaterial> &target, unsigned short targetId,
    const boost::intrusive_ptr<const video::CMaterial> &source, unsigned short sourceId)
{
    const video::SShaderParameterDef *sourceDef = source->getParameterDef(sourceId);
    unsigned int sourceCount;
    const unsigned int targetCount = target->getParameterDef(targetId)->m_arraySize;
    sourceCount = sourceDef->m_arraySize;
    const unsigned int count = min_(targetCount, sourceCount);

    for (unsigned int i = 0; i != count; ++i) {
        switch (sourceDef->getValueType()) {
        case video::ESPVT_INT: {
            int value;
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_INT2: {
            vector2d<int> value(0, 0);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_INT3: {
            vector3d<int> value(0, 0, 0);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_INT4: {
            vector4d<int> value(0, 0, 0, 0);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_FLOAT: {
            float value;
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_FLOAT2: {
            vector2d<float> value(0.0f, 0.0f);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_FLOAT3: {
            vector3d<float> value(0.0f, 0.0f, 0.0f);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_FLOAT4: {
            vector4d<float> value(0.0f, 0.0f, 0.0f, 0.0f);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_FLOAT4X4: {
            matrix4 value(matrix4::EM4CONST_IDENTITY);
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_SAMPLER2_D:
        case video::ESPVT_SAMPLER3_D:
        case video::ESPVT_SAMPLER_CUBE:
        case video::ESPVT_SAMPLER_RECT: {
            boost::intrusive_ptr<video::ITexture> value;
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_COLOR: {
            video::SColor value;
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_COLORF: {
            video::SColorf value;
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        case video::ESPVT_LIGHT: {
            boost::intrusive_ptr<video::CLight> value;
            getParameters(source)->getParameter(sourceId, i, value);
            getParameters(target)->setParameter(targetId, i, value);
            break;
        }
        }
    }
    return true;
}

namespace {

enum { VerticesPerTriangle = 3 };

// Writes the triangles of a stream without index buffer, returns the end of the written indices.
inline unsigned short *writeTriangles(const video::CPrimitiveStream &source, unsigned short *out, int vertexOffset)
{
    switch (static_cast<video::E_PRIMITIVE_TYPE>(source.m_unk_16)) {
    case video::EPT_TRIANGLE_STRIP: {
        const unsigned int vertexCount = source.m_unk_10 - source.m_unk_C;
        unsigned short vertex = vertexOffset;
        for (unsigned int i = 0; i != vertexCount - 2; ++i, ++vertex) {
            if (i & 1) {
                *out++ = vertex;
                *out++ = vertex + 2;
                *out++ = vertex + 1;
            } else {
                *out++ = vertex;
                *out++ = vertex + 1;
                *out++ = vertex + 2;
            }
        }
        break;
    }
    case video::EPT_TRIANGLE_FAN: {
        const unsigned int vertexCount = source.m_unk_10 - source.m_unk_C;
        const unsigned short center = vertexOffset;
        unsigned short vertex = center + 1;
        for (unsigned int i = 2; i != vertexCount; ++i) {
            *out++ = center;
            *out++ = vertex++;
            *out++ = vertex;
        }
        break;
    }
    case video::EPT_TRIANGLES: {
        const unsigned int triangleCount = (source.m_unk_10 - source.m_unk_C) / VerticesPerTriangle;
        unsigned short vertex = vertexOffset;
        for (unsigned int i = 0; i != triangleCount; ++i, vertex += VerticesPerTriangle) {
            *out++ = vertex;
            *out++ = vertex + 1;
            *out++ = vertex + 2;
        }
        break;
    }
    }
    return out;
}

}

template void computeBoundingBox<float>(const float *, unsigned int, unsigned int, unsigned int, aabbox3d<float> &);

// The result is the number of written bytes, and 0 when the source has an index buffer.
int overridePrimitiveStream(const video::CPrimitiveStream &source, unsigned int begin, unsigned int end, video::CPrimitiveStream &target,
    unsigned int targetTriangle, int vertexOffset)
{
    video::CPrimitiveStream::SMapBuffer<unsigned short> targetIndices(target, video::EBMA_2);
    unsigned short *first = targetIndices.m_unk_4 + targetTriangle * VerticesPerTriangle;
    int written = 0;
    if (source.m_buffer) {
        const unsigned int count = end - begin;
        video::CPrimitiveStream::SMapBuffer<const unsigned short> sourceIndices(source, video::EBRMA_0);
        const unsigned short *indices = sourceIndices.m_unk_4;
        if (vertexOffset == 0 && source.m_unk_16 == video::EPT_TRIANGLES) {
            memcpy(first, indices + begin * VerticesPerTriangle, count * VerticesPerTriangle * sizeof(unsigned short));
        } else {
            unsigned short *out = first;
            switch (static_cast<video::E_PRIMITIVE_TYPE>(source.m_unk_16)) {
            case video::EPT_TRIANGLE_STRIP:
                indices += begin;
                for (unsigned short i = begin; i < end; ++i, ++indices) {
                    if (i & 1) {
                        out[0] = indices[1] + vertexOffset;
                        out[1] = indices[0] + vertexOffset;
                    } else {
                        out[0] = indices[0] + vertexOffset;
                        out[1] = indices[1] + vertexOffset;
                    }
                    out[2] = indices[2] + vertexOffset;
                    out += 3;
                }
                break;
            case video::EPT_TRIANGLE_FAN: {
                const unsigned short center = indices[0] + vertexOffset;
                unsigned short previous = indices[begin + 1] + vertexOffset;
                for (unsigned int i = begin; i < end; ++i) {
                    *out++ = center;
                    *out++ = previous;
                    previous = indices[i + 1] + vertexOffset;
                    *out++ = previous;
                }
                break;
            }
            case video::EPT_TRIANGLES:
                indices += begin * VerticesPerTriangle;
                for (unsigned int i = 0; i != count; ++i) {
                    out[0] = indices[0] + vertexOffset;
                    out[1] = indices[1] + vertexOffset;
                    out[2] = indices[2] + vertexOffset;
                    out += 3;
                    indices += 3;
                }
                break;
            }
        }
    } else {
        written = reinterpret_cast<char *>(writeTriangles(source, first, vertexOffset)) - reinterpret_cast<char *>(first);
    }
    return written;
}

}}
