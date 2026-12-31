// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/STransformNormalComponent.h"
#include "glitch/core/STransformPositionComponent.h"
#include "glitch/core/STransformTexCoordComponent.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/SShaderVertexAttributeDef.h"
#include "glitch/video/detail/IMaterialParameters.h"

// Copy one vertex attribute from stream to stream, transform it and expand compressed values to floats
namespace glitch { namespace core {

template<typename T> FORCE_INLINE T *advance(T *element, unsigned int stride)
{
    return reinterpret_cast<T *>(reinterpret_cast<char *>(element) + stride);
}
template<typename T> FORCE_INLINE const T *advance(const T *element, unsigned int stride)
{
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(element) + stride);
}

// helpers with one user each
FORCE_INLINE const vector3df &toFloats(const vector3df &source) { return source; }
FORCE_INLINE const vector2df &toFloats(const vector2df &source) { return source; }
template<typename T> static inline vector3df toFloats(const vector3d<T> &source)
{
    vector3df result;
    result.X = source.X;
    result.Y = source.Y;
    result.Z = source.Z;
    return result;
}
template<typename T> static inline vector2df toFloats(const vector2d<T> &source)
{
    vector2df result;
    result.X = source.X;
    result.Y = source.Y;
    return result;
}

template<typename T> static inline void transformComponent(vector3df &target, const vector3df &source, const STransformPositionComponent &component)
{
    const float *m = component.M;
    target.X = source.X * m[0] + source.Y * m[4] + source.Z * m[8] + m[12];
    target.Y = source.X * m[1] + source.Y * m[5] + source.Z * m[9] + m[13];
    target.Z = source.X * m[2] + source.Y * m[6] + source.Z * m[10] + m[14];
}
template<typename T> static inline void transformComponent(vector3df &target, const vector3df &source, const STransformNormalComponent &component)
{
    const float *m = component.M;
    target.X = source.X * m[0] + source.Y * m[4] + source.Z * m[8];
    target.Y = source.X * m[1] + source.Y * m[5] + source.Z * m[9];
    target.Z = source.X * m[2] + source.Y * m[6] + source.Z * m[10];
}
template<typename T> static inline void transformComponent(vector2df &target, const vector2df &source, const STransformTexCoordComponent &component)
{
    const float *m = component.M;
    target.X = source.X * m[0] + source.Y * m[4] + m[8];
    target.Y = source.X * m[1] + source.Y * m[5] + m[9];
}

// the largest value of a compressed normal
template<typename T> struct SNormalRange;
template<> struct SNormalRange<char> { static float getScale() { return 1.0f / 127.0f; } };
template<> struct SNormalRange<short> { static float getScale() { return 1.0f / 32767.0f; } };

template<typename T> static inline vector3df *expandComponents(vector3df *target, unsigned int targetStride, const vector3d<T> *source, unsigned int sourceStride, unsigned short count, const STransformNormalComponent &)
{
    while (count-- != 0) {
        *target = vector3df(source->X * SNormalRange<T>::getScale(), source->Y * SNormalRange<T>::getScale(), source->Z * SNormalRange<T>::getScale());
        target = advance(target, targetStride);
        source = advance(source, sourceStride);
    }
    return target;
}
template<typename T> static inline vector3df *expandComponents(vector3df *target, unsigned int targetStride, const vector3d<T> *source, unsigned int sourceStride, unsigned short count, const STransformPositionComponent &component)
{
    if (!component.m_scale && !component.m_offset) {
        while (count-- != 0) {
            *target = toFloats(*source);
            target = advance(target, targetStride);
            source = advance(source, sourceStride);
        }
    } else {
        while (count-- != 0) {
            const vector3df &offset = *component.m_offset;
            const vector3df &scale = *component.m_scale;
            *target = vector3df(source->X * scale.X + offset.X, source->Y * scale.Y + offset.Y, source->Z * scale.Z + offset.Z);
            target = advance(target, targetStride);
            source = advance(source, sourceStride);
        }
    }
    return target;
}
template<typename T> static inline vector2df *expandComponents(vector2df *target, unsigned int targetStride, const vector2d<T> *source, unsigned int sourceStride, unsigned short count, const STransformTexCoordComponent &component)
{
    while (count-- != 0) {
        target->X = source->X * component.m_scale->X + component.m_offset->X;
        target->Y = source->Y * component.m_scale->Y + component.m_offset->Y;
        target = advance(target, targetStride);
        source = advance(source, sourceStride);
    }
    return target;
}

template<typename T> static inline vector3df *transformComponents(vector3df *target, unsigned int targetStride, const vector3d<T> *source, unsigned int sourceStride, unsigned short count, const STransformPositionComponent &component)
{
    while (count-- != 0) {
        transformComponent<T>(*target, toFloats(*source), component);
        target = advance(target, targetStride);
        source = advance(source, sourceStride);
    }
    return target;
}
template<typename T> static inline vector3df *transformComponents(vector3df *target, unsigned int targetStride, const vector3d<T> *source, unsigned int sourceStride, unsigned short count, const STransformNormalComponent &component)
{
    while (count-- != 0) {
        transformComponent<T>(*target, toFloats(*source), component);
        target = advance(target, targetStride);
        source = advance(source, sourceStride);
    }
    return target;
}
template<typename T> static inline vector2df *transformComponents(vector2df *target, unsigned int targetStride, const vector2d<T> *source, unsigned int sourceStride, unsigned short count, const STransformTexCoordComponent &component)
{
    while (count-- != 0) {
        transformComponent<T>(*target, toFloats(*source), component);
        target = advance(target, targetStride);
        source = advance(source, sourceStride);
    }
    return target;
}

template<typename T> static inline T *copyElements(T *target, unsigned int targetStride, const T *source, unsigned int sourceStride, unsigned int count)
{
    while (count-- != 0) {
        *target = *source;
        target = advance(target, targetStride);
        source = advance(source, sourceStride);
    }
    return target;
}
template<typename T> static inline void fillElements(T *target, unsigned int targetStride, T value, unsigned int count)
{
    while (count-- != 0) {
        *target = value;
        target = advance(target, targetStride);
    }
}

// 0x3addba, 0x3adfeb, 0x3ae10e, 0x3ae3e2: from compressed values
template<typename M0, typename M1, typename M2> HEADER_INLINE M0 *copyComponent(M0 *target, unsigned int targetStride, const M1 *source, unsigned int sourceStride, unsigned short count, const M2 &component)
{
    if (!component.definitelyIdentityMatrix)
        return transformComponents(target, targetStride, source, sourceStride, count, component);
    return expandComponents(target, targetStride, source, sourceStride, count, component);
}

// 0x3ade98, 0x3ae2fc, 0x3ae5f0: from floats
template<typename M0, typename M1> HEADER_INLINE M0 *copyComponent(M0 *target, unsigned int targetStride, const M0 *source, unsigned int sourceStride, unsigned short count, const M1 &component)
{
    if (!component.definitelyIdentityMatrix)
        return transformComponents(target, targetStride, source, sourceStride, count, component);
    return copyElements(target, targetStride, source, sourceStride, count);
}

enum { VALUE_CHAR = 0, VALUE_SHORT = 2, VALUE_FLOAT = 6 };

template<typename T> struct SShortVector;
template<> struct SShortVector<vector2df> { typedef vector2d<short> Type; };
template<> struct SShortVector<vector3df> { typedef vector3d<short> Type; };

// 0x3adf3a, 0x3ae6e7: shorts or floats
template<typename M0, typename M1> HEADER_INLINE M0 *copyComponentSF(M0 *target, unsigned int targetStride, const unsigned char *source, unsigned int sourceStride, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE valueType, unsigned short count, M1 &component)
{
    typedef typename SShortVector<M0>::Type ShortVector;
    switch (static_cast<int>(valueType)) {
    case VALUE_SHORT:
        component.setConvertType(0);
        return copyComponent<M0, ShortVector, M1>(target, targetStride, reinterpret_cast<const ShortVector *>(source), sourceStride, count, component);
    case VALUE_FLOAT:
        return copyComponent<M0, M1>(target, targetStride, reinterpret_cast<const M0 *>(source), sourceStride, count, component);
    }
    return target;
}

// 0x3ae4f9: bytes, shorts or floats
template<typename M0, typename M1> HEADER_INLINE M0 *copyComponentBSF(M0 *target, unsigned int targetStride, const unsigned char *source, unsigned int sourceStride, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE valueType, unsigned short count, M1 &component)
{
    switch (static_cast<int>(valueType)) {
    case VALUE_CHAR: {
        const float scale = SNormalRange<char>::getScale();
        component.postScale(vector3df(scale, scale, scale));
        target = copyComponent<M0, vector3d<char>, M1>(target, targetStride, reinterpret_cast<const vector3d<char> *>(source), sourceStride, count, component);
        break;
    }
    case VALUE_SHORT: {
        const float scale = SNormalRange<short>::getScale();
        component.postScale(vector3df(scale, scale, scale));
        target = copyComponent<M0, vector3d<short>, M1>(target, targetStride, reinterpret_cast<const vector3d<short> *>(source), sourceStride, count, component);
        break;
    }
    case VALUE_FLOAT:
        target = copyComponent<M0, M1>(target, targetStride, reinterpret_cast<const M0 *>(source), sourceStride, count, component);
        break;
    }
    return target;
}

enum E_VERTEX_ATTRIBUTE_INDEX {
    ATTRIBUTE_POSITION = 0, ATTRIBUTE_TEXCOORD0 = 1, ATTRIBUTE_TEXCOORD7 = 8, ATTRIBUTE_NORMAL = 17, ATTRIBUTE_COLOR = 18, ATTRIBUTE_TANGENT0 = 20, ATTRIBUTE_BINORMAL3 = 27,
    NO_STREAM = 0xff, NO_PARAMETER = 0xffff, PARAMETER_COLOR = 6
};
enum { STREAMS_COMPRESSED_POSITION = 4, STREAMS_COMPRESSED_TEXCOORD0 = 8 };

// 0x3ae87d: writes the vertices from first to last behind the ones that the target buffer has
template<bool M0, bool M1, bool M2> HEADER_INLINE void overrideVertexStreams(const unsigned char *sourceMap, const boost::intrusive_ptr<const glitch::video::CVertexStreams> &source, unsigned short first, unsigned short last, const unsigned char *targetMap, const boost::intrusive_ptr<glitch::video::CVertexStreams> &target, const glitch::video::CMaterial *material, unsigned char technique, const glitch::video::IVideoDriver *driver, unsigned short targetFirst, unsigned int attributeMask)
{
    const boost::intrusive_ptr<const video::IShader> shader = material->m_unk_4->m_unk_18[technique].m_renderPass->m_shader;
    const unsigned int shaderAttributes = shader->m_unk_24;
    const unsigned int targetAttributes = target->m_unk_4;
    const unsigned char attributeCount = shader->m_unk_28;
    video::SVertexStream::SMapBuffer<const void> sourceBuffers[30];
    video::SVertexStream::SMapBuffer<void> targetBuffers[30];
    const unsigned short count = last - first;
    video::SColor color(0xff, 0xff, 0xff, 0xff);
    bool hasColor = false;

    for (unsigned int i = 0; i != attributeCount; ++i) {
        const video::E_VERTEX_ATTRIBUTE attribute = static_cast<video::E_VERTEX_ATTRIBUTE>(shader->m_unk_10[i].m_type);
        const unsigned int attributeBit = 1 << attribute;
        if (!(attributeMask & (targetAttributes & shaderAttributes & attributeBit)))
            continue;

        const unsigned char sourceIndex = sourceMap[attribute];
        const unsigned char targetIndex = targetMap[attribute];
        if (sourceIndex == NO_STREAM || !source->getStreams()[sourceIndex].m_unk_0) {
            if (targetIndex == NO_STREAM)
                continue;
            video::SVertexStream &targetStream = target->getStreams()[targetIndex];
            if (!targetStream.m_unk_0)
                continue;
            if (!targetBuffers[targetIndex].m_unk_4)
                targetBuffers[targetIndex].reset(targetStream, video::EBMA_4);
            unsigned char *to = targetBuffers[targetIndex].m_unk_4 + targetFirst * targetStream.m_unk_E;

            // the source has no such attribute: write a default
            switch (attribute) {
            case ATTRIBUTE_TEXCOORD0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case ATTRIBUTE_TEXCOORD7:
                fillElements(reinterpret_cast<vector2df *>(to), targetStream.m_unk_E, vector2df(0.0f, 0.0f), count);
                break;
            case ATTRIBUTE_NORMAL:
            case ATTRIBUTE_TANGENT0:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case ATTRIBUTE_BINORMAL3:
                fillElements(reinterpret_cast<vector3df *>(to), targetStream.m_unk_E, vector3df(0.0f, 1.0f, 0.0f), count);
                break;
            case ATTRIBUTE_COLOR:
                if (!hasColor) {
                    const unsigned short id = material->m_unk_4->getParameterID(static_cast<video::E_SHADER_PARAMETER_TYPE>(PARAMETER_COLOR), 0);
                    if (id != NO_PARAMETER)
                        reinterpret_cast<const video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > *>(material)->getParameter(id, 0, color);
                    hasColor = true;
                }
                fillElements(reinterpret_cast<video::SColor *>(to), targetStream.m_unk_E, color, count);
                break;
            }
            continue;
        }

        const video::SVertexStream &sourceStream = source->getStreams()[sourceIndex];
        video::SVertexStream &targetStream = target->getStreams()[targetIndex];
        if (!targetBuffers[targetIndex].m_unk_4)
            targetBuffers[targetIndex].reset(targetStream, video::EBMA_4);
        if (!sourceBuffers[sourceIndex].m_unk_4)
            sourceBuffers[sourceIndex].reset(sourceStream, video::EBRMA_1);
        const unsigned char *from = sourceBuffers[sourceIndex].m_unk_4 + sourceStream.m_unk_E * first;
        unsigned char *to = targetBuffers[targetIndex].m_unk_4 + targetFirst * targetStream.m_unk_E;

        switch (attribute) {
        case ATTRIBUTE_POSITION: {
            const vector3df *scale = 0;
            const vector3df *offset = 0;
            if (source->m_unk_E & STREAMS_COMPRESSED_POSITION) {
                offset = reinterpret_cast<const vector3df *>(source->m_unk_10);
                scale = offset;
            }
            STransformPositionComponent component(matrix4(*driver->getTransform(video::ETS_WORLD)), scale, offset);
            copyComponentSF<vector3df, STransformPositionComponent>(reinterpret_cast<vector3df *>(to), targetStream.m_unk_E, from, sourceStream.m_unk_E, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(sourceStream.m_unk_A), count, component);
            break;
        }
        case ATTRIBUTE_TEXCOORD0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case ATTRIBUTE_TEXCOORD7: {
            const unsigned char set = sourceStream.m_unk_8 - ATTRIBUTE_TEXCOORD0;
            const matrix4 identity;
            const vector3df *scale = 0;
            const vector3df *offset = 0;
            if (source->m_unk_E & (STREAMS_COMPRESSED_TEXCOORD0 << set)) {
                const vector3df *compression = reinterpret_cast<const vector3df *>(source->m_unk_10); // scale and offset of the position, then of every set
                offset = &compression[set * 2 + 3];
                scale = &compression[(set + 1) * 2];
            }
            STransformTexCoordComponent component(identity, scale, offset);
            copyComponentSF<vector2df, STransformTexCoordComponent>(reinterpret_cast<vector2df *>(to), targetStream.m_unk_E, from, sourceStream.m_unk_E, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(sourceStream.m_unk_A), count, component);
            break;
        }
        case ATTRIBUTE_NORMAL:
        case ATTRIBUTE_TANGENT0:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case ATTRIBUTE_BINORMAL3: {
            STransformNormalComponent component(matrix4(*driver->getTransform(video::ETS_WORLD)));
            copyComponentBSF<vector3df, STransformNormalComponent>(reinterpret_cast<vector3df *>(to), targetStream.m_unk_E, from, sourceStream.m_unk_E, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(sourceStream.m_unk_A), count, component);
            break;
        }
        case ATTRIBUTE_COLOR: {
            const unsigned char *sourceColor = from;
            unsigned char *targetColor = to;
            unsigned short vertex = 0;
            while (vertex++ < count) {
                *reinterpret_cast<video::SColor *>(targetColor) = *reinterpret_cast<const video::SColor *>(sourceColor);
                sourceColor += sourceStream.m_unk_E;
                targetColor += targetStream.m_unk_E;
            }
            break;
        }
        }
    }
}

}}
