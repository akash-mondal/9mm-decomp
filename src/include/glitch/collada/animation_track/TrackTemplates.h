#pragma once
// The templates behind the key based animation tracks.
// CInputReader reads (and unpacks) keys, CInterpreter makes a value from one or two of them, CBlender mixes several values,
// a mixin adds the target of the track, CApplyValueEx applies the result, CVirtualEx is the track object with the virtual functions.
#include "std.h"
#include "fwd.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CMaterialApplicatorInfo.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/SColor.h"
#include "glitch/video/detail/IMaterialParameters.h"

namespace glitch { namespace collada { namespace animation_track {

// ---- reading of keys

// Packed keys: value = key * scale + offset, with a scale and an offset for each component.
template<typename InT, typename OutT, int Size> struct CInputReader {
    struct Key {
        OutT m_values[Size];
    };
    struct Cookie {
        Key m_keys[2];
    };

    HEADER_INLINE CInputReader(const SAnimationAccessor &accessor)
        : m_output(&accessor.getOutput(0)), m_scales(accessor.getScales()), m_offsets(accessor.getOffsets())
    {
    }

    const OutT *get(int key, Key *value) const
    {
        const InT *in = static_cast<const InT *>(m_output->m_data) + key * Size;
        OutT *out = value->m_values;
        for (int i = 0; i < Size; ++i)
            *out++ = in[i] * m_scales[i] + m_offsets[i];
        return value->m_values;
    }

    // Both keys around a moment, for interpolation. Forbidden to inline in the original: it is called there although every
    // instance has one caller and is small enough for GCC to always inline it.
    HEADER_INLINE __attribute__((__noinline__)) const OutT *get(int key, int nextKey, Cookie *cookie)
    {
        typedef const float Factors[Size];
        const InT *in = static_cast<const InT *>(m_output->m_data) + key * Size;
        const InT *nextIn = static_cast<const InT *>(m_output->m_data) + nextKey * Size;
        for (int i = 0; i < Size; ++i) {
            cookie->m_keys[0].m_values[i] = in[i] * (*reinterpret_cast<Factors *>(m_scales))[i] + (*reinterpret_cast<Factors *>(m_offsets))[i];
            cookie->m_keys[1].m_values[i] = nextIn[i] * (*reinterpret_cast<Factors *>(m_scales))[i] + (*reinterpret_cast<Factors *>(m_offsets))[i];
        }
        return cookie->m_keys[0].m_values;
    }

    const SAnimationAccessor::SOutput *m_output;
    const float *m_scales;
    const float *m_offsets;
};

// Keys that are stored as they are: they are used in place, neighbouring keys too.
template<typename T, int Size> struct CInputReader<T, T, Size> {
    struct Key {
    };
    struct Cookie {
    };

    CInputReader(const SAnimationAccessor &accessor) : m_output(&accessor.getOutput(0)) {}
    const T *get(int key, Key *) const { return static_cast<const T *>(m_output->m_data) + key * Size; }
    const T *get(int key, int, Cookie *) const { return static_cast<const T *>(m_output->m_data) + key * Size; }

    const SAnimationAccessor::SOutput *m_output;
};

// ---- mixing of values

struct SUseDefaultBlender;

template<typename T, int Size, typename Blender> struct CBlender;

template<int Size> struct CBlender<float, Size, SUseDefaultBlender> {
    typedef float Values[Size];

    HEADER_INLINE static void getBlendedValueEx(void *values, float *weights, int count, void *result)
    {
        const float *in = static_cast<const float *>(values);
        float *out = static_cast<float *>(result);
        if (count == 1) {
            for (int i = 0; i < Size; ++i)
                (*static_cast<Values *>(result))[i] = (*static_cast<const Values *>(values))[i];
        } else {
            float sum[Size];
            for (int i = 0; i < Size; ++i)
                sum[i] = 0.0f;
            for (; count; --count, ++weights) {
                for (int i = 0; i < Size; ++i)
                    sum[i] += *in++ * *weights;
            }
            for (int i = 0; i < Size; ++i)
                *out++ = sum[i];
        }
    }
    static void getAddedValueEx(void *values, float *weights, int count, void *result) { getBlendedValueEx(values, weights, count, result); }
};

template<int Size> struct CBlender<unsigned char, Size, SUseDefaultBlender> {
    typedef unsigned char Values[Size];

    HEADER_INLINE static void getBlendedValueEx(void *values, float *weights, int count, void *result)
    {
        const unsigned char *in = static_cast<const unsigned char *>(values);
        unsigned char *out = static_cast<unsigned char *>(result);
        if (count == 1) {
            for (int i = 0; i < Size; ++i)
                out[i] = (*static_cast<const Values *>(values))[i];
        } else {
            float sum[Size];
            for (int i = 0; i < Size; ++i)
                sum[i] = 0.0f;
            for (; count; --count, ++weights) {
                for (int i = 0; i < Size; ++i)
                    sum[i] += *in++ * *weights;
            }
            for (int i = 0; i < Size; ++i)
                *out++ = static_cast<unsigned char>(sum[i]);
        }
    }
    static void getAddedValueEx(void *values, float *weights, int count, void *result) { getBlendedValueEx(values, weights, count, result); }
};

template<> struct CBlender<core::quaternion, 1, core::quaternion> {
    // sum of rotations: each is weighted from the identity, a negative weight turns the other way
    HEADER_INLINE static void getAddedValueEx(void *values, float *weights, int count, void *result)
    {
        const core::quaternion *in = static_cast<const core::quaternion *>(values);
        core::quaternion identity;
        core::quaternion sum;
        for (int i = 0; i < count; ++i) {
            const float weight = weights[i];
            if (weight > 0.0f) {
                core::quaternion part;
                part.slerp(identity, in[i], weight);
                sum = sum * part;
            } else if (weight < 0.0f) {
                core::quaternion inverse(in[i]);
                inverse.makeInverse();
                core::quaternion part;
                part.slerp(identity, inverse, -weight);
                sum = sum * part;
            }
        }
        *static_cast<core::quaternion *>(result) = sum;
    }
    HEADER_INLINE static void getBlendedValueEx(void *values, float *weights, int count, void *result)
    {
        const core::quaternion *in = static_cast<const core::quaternion *>(values);
        core::quaternion mixed;
        float total = 0.0f;
        int i;
        for (i = 0; i < count; ++i) {
            if (weights[i] != 0.0f) {
                mixed = in[i];
                total = weights[i];
                if (total == 1.0f) {
                    *static_cast<core::quaternion *>(result) = mixed;
                    return;
                }
                break;
            }
        }
        for (++i; i < count; ++i) {
            if (weights[i] != 0.0f) {
                total += weights[i];
                mixed.slerp(mixed, in[i], weights[i] / total);
            }
        }
        *static_cast<core::quaternion *>(result) = mixed;
    }
};

// ---- values from keys

template<typename T> inline T interpolate(T a, T b, float ratio) { return static_cast<T>(a + (b - a) * ratio); }

// all components are animated
template<typename InT> struct SUseDefaultLerp;
// only one component is animated, the others come from the default value of the channel
template<int Component, typename InT> struct SUseDefaultValues;

template<typename Mixin, typename T, int Size, typename Values> struct CInterpreter;

template<typename Mixin, typename T, int Size, typename InT> struct CInterpreter<Mixin, T, Size, SUseDefaultLerp<InT> > {
    typedef CInputReader<InT, T, Size> Reader;

    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key valueBuffer;
        const T (&value)[Size] = *reinterpret_cast<const T (*)[Size]>(reader.get(key, &valueBuffer));
        T (&out)[Size] = *static_cast<T (*)[Size]>(result);
        for (int i = 0; i < Size; ++i)
            out[i] = value[i];
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key valueBuffer;
        const T *value = reader.get(key, &valueBuffer);
        typename Reader::Key baseBuffer;
        const T *base = reader.get(baseKey, &baseBuffer);
        T *out = static_cast<T *>(result);
        for (int i = 0; i < Size; ++i)
            *out++ = *value++ - *base++;
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *result)
    {
        Reader reader(accessor);
        float weights[2] = { 1.0f - ratio, ratio };
        typename Reader::Cookie cookie;
        Mixin::getBlendedValueEx(const_cast<T *>(reader.get(key, nextKey, &cookie)), weights, 2, result);
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key valueBuffer;
        const T *value = reader.get(key, &valueBuffer);
        typename Reader::Key nextValueBuffer;
        const T *nextValue = reader.get(nextKey, &nextValueBuffer);
        typename Reader::Key baseBuffer;
        const T *base = reader.get(baseKey, &baseBuffer);
        T *out = static_cast<T *>(result);
        T *const end = out + Size;
        for (; out != end; ++out, ++value, ++nextValue, ++base)
            *out = interpolate(*value, *nextValue, ratio) - *base;
    }
};

template<typename Mixin, typename T, int Size, int Component, typename InT> struct CInterpreter<Mixin, T, Size, SUseDefaultValues<Component, InT> > {
    typedef CInputReader<InT, T, 1> Reader;

    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key valueBuffer;
        const T *value = reader.get(key, &valueBuffer);
        T *out = static_cast<T *>(result);
        if (accessor.hasDefaultValue() && accessor.getDefaultValue()) {
            const T *defaults = static_cast<const T *>(accessor.getDefaultValue());
            for (int i = 0; i < Component; ++i)
                out[i] = defaults[i];
            out[Component] = value[0];
            for (int i = Component + 1; i < Size; ++i)
                out[i] = defaults[i];
        } else {
            out[0] = value[0];
        }
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key baseBuffer;
        const T *base = reader.get(baseKey, &baseBuffer);
        typename Reader::Key valueBuffer;
        const T *value = reader.get(key, &valueBuffer);
        *static_cast<T *>(result) = value[0] - base[0];
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key valueBuffer;
        const T *value = reader.get(key, &valueBuffer);
        typename Reader::Key nextValueBuffer;
        const T *nextValue = reader.get(nextKey, &nextValueBuffer);
        T *out = static_cast<T *>(result);
        if (accessor.hasDefaultValue()) {
            for (int i = 0; i < Component; ++i, ++out)
                *out = static_cast<const T *>(accessor.getDefaultValue())[i];
            *out = interpolate(value[0], nextValue[0], ratio);
            ++out;
            for (int i = Component + 1; i < Size; ++i, ++out)
                *out = static_cast<const T *>(accessor.getDefaultValue())[i];
        } else {
            *out = interpolate(value[0], nextValue[0], ratio);
        }
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *result)
    {
        Reader reader(accessor);
        typename Reader::Key baseBuffer;
        const T *base = reader.get(baseKey, &baseBuffer);
        typename Reader::Key valueBuffer;
        const T *value = reader.get(key, &valueBuffer);
        typename Reader::Key nextValueBuffer;
        const T *nextValue = reader.get(nextKey, &nextValueBuffer);
        *static_cast<T *>(result) = interpolate<T>(value[0] - base[0], nextValue[0] - base[0], ratio);
    }
};

// Keys are quaternions.
template<typename Mixin, typename InT> struct CInterpreterQuaternion : CInterpreter<Mixin, float, 4, SUseDefaultLerp<InT> > {
    typedef CInterpreter<Mixin, float, 4, SUseDefaultLerp<InT> > Keys;
    using Keys::getKeyBasedValueEx;

    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *result)
    {
        core::quaternion value;
        core::quaternion base;
        Keys::getKeyBasedValueEx(accessor, key, &value);
        Keys::getKeyBasedValueEx(accessor, baseKey, &base);
        base.makeInverse();
        *static_cast<core::quaternion *>(result) = base * value;
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *result)
    {
        core::quaternion value;
        core::quaternion nextValue;
        core::quaternion mixed;
        core::quaternion base;
        Keys::getKeyBasedValueEx(accessor, key, &value);
        Keys::getKeyBasedValueEx(accessor, nextKey, &nextValue);
        Keys::getKeyBasedValueEx(accessor, baseKey, &base);
        mixed.slerp(value, nextValue, ratio);
        base.makeInverse();
        *static_cast<core::quaternion *>(result) = base * mixed;
    }
};

// Keys are angles, the axis is the default value of the channel.
template<typename Mixin, typename InT> struct CInterpreterQuaternionAngle {
    typedef CInterpreter<Mixin, float, 4, SUseDefaultValues<3, InT> > Keys;
    struct SAxisAngle {
        SAxisAngle() : m_axis(0.0f, 0.0f, 0.0f) {}
        core::vector3d<float> m_axis;
        float m_angle;
    };

    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *result)
    {
        SAxisAngle value;
        Keys::getKeyBasedValueEx(accessor, key, &value);
        static_cast<core::quaternion *>(result)->fromAngleAxis(value.m_angle, value.m_axis);
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *result)
    {
        SAxisAngle value;
        SAxisAngle base;
        Keys::getKeyBasedValueEx(accessor, key, &value);
        Keys::getKeyBasedValueEx(accessor, baseKey, &base);
        core::quaternion rotation;
        core::quaternion baseRotation;
        rotation.fromAngleAxis(value.m_angle, value.m_axis);
        baseRotation.fromAngleAxis(base.m_angle, base.m_axis);
        baseRotation.makeInverse();
        *static_cast<core::quaternion *>(result) = baseRotation * rotation;
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *result)
    {
        SAxisAngle value;
        Keys::getKeyBasedValueEx(accessor, key, nextKey, ratio, &value);
        static_cast<core::quaternion *>(result)->fromAngleAxis(value.m_angle, value.m_axis);
    }
    HEADER_INLINE static void getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *result)
    {
        SAxisAngle value;
        SAxisAngle nextValue;
        SAxisAngle base;
        Keys::getKeyBasedValueEx(accessor, key, &value);
        Keys::getKeyBasedValueEx(accessor, nextKey, &nextValue);
        Keys::getKeyBasedValueEx(accessor, baseKey, &base);
        core::quaternion rotation;
        core::quaternion nextRotation;
        core::quaternion mixed;
        core::quaternion baseRotation;
        rotation.fromAngleAxis(value.m_angle, value.m_axis);
        nextRotation.fromAngleAxis(nextValue.m_angle, nextValue.m_axis);
        mixed.slerp(rotation, nextRotation, ratio);
        baseRotation.fromAngleAxis(base.m_angle, base.m_axis);
        baseRotation.makeInverse();
        *static_cast<core::quaternion *>(result) = baseRotation * mixed;
    }
};

// ---- targets

struct SSceneNodePosition;
struct SLightColor;

template<typename Target> struct CApplicator;

template<> struct CApplicator<SSceneNodePosition> {
    static void applyValueEx(void *target, void *value, CApplicatorInfo *) { static_cast<scene::ISceneNode *>(target)->setPosition(*static_cast<core::vector3d<float> *>(value)); }
    static void retrieveValueEx(void *target, void *value) { *static_cast<core::vector3d<float> *>(value) = static_cast<scene::ISceneNode *>(target)->getPosition(); }
};
struct SSceneNodeScale;
template<> struct CApplicator<SSceneNodeScale> {
    static void applyValueEx(void *target, void *value, CApplicatorInfo *) { static_cast<scene::ISceneNode *>(target)->setScale(*static_cast<core::vector3d<float> *>(value)); }
    static void retrieveValueEx(void *target, void *value) { *static_cast<core::vector3d<float> *>(value) = static_cast<scene::ISceneNode *>(target)->getScale(); }
};
struct SSceneNodeRotation;
template<> struct CApplicator<SSceneNodeRotation> {
    static void applyValueEx(void *target, void *value, CApplicatorInfo *) { static_cast<scene::ISceneNode *>(target)->setRotation(*static_cast<core::quaternion *>(value)); }
    static void retrieveValueEx(void *target, void *value) { *static_cast<core::quaternion *>(value) = static_cast<scene::ISceneNode *>(target)->getRotation(); }
};
template<> struct CApplicator<SLightColor> {
    HEADER_INLINE static void applyValueEx(void *target, void *value, CApplicatorInfo *)
    {
        const unsigned char (&color)[3] = *static_cast<const unsigned char (*)[3]>(value);
        static_cast<video::CLight *>(target)->m_diffuseColor = video::SColorf(color[0] / 255.0f, color[1] / 255.0f, color[2] / 255.0f, 1.0f);
    }
    static void retrieveValueEx(void *target, void *value)
    {
        const video::SColorf &color = static_cast<video::CLight *>(target)->m_diffuseColor;
        unsigned char (&out)[3] = *static_cast<unsigned char (*)[3]>(value);
        out[0] = static_cast<unsigned char>(color.m_unk_0 * 255.0f);
        out[1] = static_cast<unsigned char>(color.m_unk_4 * 255.0f);
        out[2] = static_cast<unsigned char>(color.m_unk_8 * 255.0f);
    }
};

// Value: type of the track, Parameter: type of the shader parameter that takes it
template<typename Value, typename Parameter> struct SAnimationTypes;
// the vector class for Size floats
template<int Size> struct SVector;
template<> struct SVector<2> { typedef core::vector2d<float> Type; };
template<> struct SVector<3> { typedef core::vector3d<float> Type; };
template<> struct SVector<4> { typedef core::vector4d<float> Type; };
template<int Size> struct SAnimationTypes<float[Size], float[Size]> {
    static const typename SVector<Size>::Type &convert(void *value) { return *static_cast<typename SVector<Size>::Type *>(value); }
};
template<> struct SAnimationTypes<float, float> {
    static const float &convert(void *value) { return *static_cast<float *>(value); }
};
template<> struct SAnimationTypes<unsigned char[3], video::SColor> {
    FORCE_INLINE static void convert(void *value, video::SColor &color)
    {
        const unsigned char (&in)[3] = *static_cast<const unsigned char (*)[3]>(value);
        color.Alpha = 255;
        color.Red = in[0];
        color.Green = in[1];
        color.Blue = in[2];
    }
};
template<> struct SAnimationTypes<unsigned char[4], video::SColor> {
    FORCE_INLINE static void convert(void *value, video::SColor &color)
    {
        const unsigned char (&in)[4] = *static_cast<const unsigned char (*)[4]>(value);
        color.Alpha = in[3];
        color.Red = in[0];
        color.Green = in[1];
        color.Blue = in[2];
    }
};

template<typename Types> struct SMaterialSetParam;
template<typename Types> struct CApplicator<SMaterialSetParam<Types> > {
    typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > Parameters; // base class of CMaterial
    FORCE_INLINE static void applyValueEx(void *target, void *value, CApplicatorInfo *info)
    {
        static_cast<Parameters *>(target)->setParameterCvt(static_cast<const CMaterialApplicatorInfo *>(info)->m_unk_8, 0, Types::convert(value));
    }
    static void retrieveValueEx(void *, void *) {}
};
template<typename Value> struct CApplicator<SMaterialSetParam<SAnimationTypes<Value, video::SColor> > > {
    typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > Parameters; // base class of CMaterial
    FORCE_INLINE static void applyValueEx(void *target, void *value, CApplicatorInfo *info)
    {
        video::SColor color;
        SAnimationTypes<Value, video::SColor>::convert(value, color);
        static_cast<Parameters *>(target)->setParameterCvt(static_cast<const CMaterialApplicatorInfo *>(info)->m_unk_8, 0, color);
    }
    static void retrieveValueEx(void *, void *) {}
};

// ---- mixins: everything about one kind of track

template<typename T, int Size> struct SIdentity {
    static void getIdentityValueEx(void *value) { memset(value, 0, Size * sizeof(T)); }
    static int getValueSizeEx() { return Size * sizeof(T); }
};

template<typename T, int Size, typename Target, int Component, typename InT> struct CMixin
    : CInterpreter<CMixin<T, Size, Target, Component, InT>, T, Size, SUseDefaultValues<Component, InT> >, CBlender<T, Size, SUseDefaultBlender>, CApplicator<Target>, SIdentity<T, Size> {
};
template<typename T, int Size, typename Target, typename InT> struct CMixin<T, Size, Target, -1, InT>
    : CInterpreter<CMixin<T, Size, Target, -1, InT>, T, Size, SUseDefaultLerp<InT> >, CBlender<T, Size, SUseDefaultBlender>, CApplicator<Target>, SIdentity<T, Size> {
};

template<typename InT> struct CSceneNodePositionMixin
    : CInterpreter<CMixin<float, 3, SSceneNodePosition, -1, float>, float, 3, SUseDefaultLerp<InT> >, CBlender<float, 3, SUseDefaultBlender>, CApplicator<SSceneNodePosition>, SIdentity<float, 3> {
};
template<typename Track, int Component, typename InT> struct CSceneNodePositionComponentMixin
    : CInterpreter<Track, float, 3, SUseDefaultValues<Component, InT> >, CBlender<float, 3, SUseDefaultBlender>, CApplicator<SSceneNodePosition>, SIdentity<float, 3> {
};
template<typename InT> struct CSceneNodeScaleMixin
    : CInterpreter<CSceneNodeScaleMixin<InT>, float, 3, SUseDefaultLerp<InT> >, CBlender<float, 3, SUseDefaultBlender>, CApplicator<SSceneNodeScale>, SIdentity<float, 3> {
};
template<typename Track, int Component, typename InT> struct CSceneNodeScaleComponentMixin
    : CInterpreter<Track, float, 3, SUseDefaultValues<Component, InT> >, CBlender<float, 3, SUseDefaultBlender>, CApplicator<SSceneNodeScale>, SIdentity<float, 3> {
};

struct SRotationIdentity {
    static void getIdentityValueEx(void *value) { static_cast<core::quaternion *>(value)->makeIdentity(); }
    static int getValueSizeEx() { return sizeof(core::quaternion); }
};
template<typename InT> struct CSceneNodeQuaternionMixin
    : CInterpreterQuaternion<CSceneNodeQuaternionMixin<InT>, InT>, CBlender<core::quaternion, 1, core::quaternion>, CApplicator<SSceneNodeRotation>, SRotationIdentity {
};
template<typename InT> struct CSceneNodeQuaternionAngleMixin
    : CInterpreterQuaternionAngle<CSceneNodeQuaternionAngleMixin<InT>, InT>, CBlender<core::quaternion, 1, core::quaternion>, CApplicator<SSceneNodeRotation>, SRotationIdentity {
};
template<typename InT> struct CLightColorMixin : CMixin<unsigned char, 3, SLightColor, -1, InT> {
};

// ---- the tracks

template<typename T> struct SApplyValue { T m_value; };
template<> struct SApplyValue<core::vector3d<float> > {
    SApplyValue() : m_value(0.0f, 0.0f, 0.0f) {}
    core::vector3d<float> m_value;
};

template<typename T, typename Mixin> struct CApplyValueEx : Mixin {
    HEADER_INLINE static void applyKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *target, CApplicatorInfo *info)
    {
        SApplyValue<T> value;
        Mixin::getKeyBasedValueEx(accessor, key, &value.m_value);
        Mixin::applyValueEx(target, &value.m_value, info);
    }
    HEADER_INLINE static void applyKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *target, CApplicatorInfo *info)
    {
        SApplyValue<T> value;
        Mixin::getKeyBasedValueEx(accessor, key, nextKey, ratio, &value.m_value);
        Mixin::applyValueEx(target, &value.m_value, info);
    }
    HEADER_INLINE static void applyBlendedValueEx(void *values, float *weights, int count, void *target, CApplicatorInfo *info)
    {
        SApplyValue<T> value;
        Mixin::getBlendedValueEx(values, weights, count, &value.m_value);
        Mixin::applyValueEx(target, &value.m_value, info);
    }
    HEADER_INLINE static void applyAddedValueEx(void *values, float *weights, int count, void *target, CApplicatorInfo *info)
    {
        SApplyValue<T> value;
        Mixin::getAddedValueEx(values, weights, count, &value.m_value);
        Mixin::applyValueEx(target, &value.m_value, info);
    }
};

template<typename Track> struct CVirtualEx : CAnimationTrackEx {
    HEADER_IMPLICIT(virtual ~CVirtualEx();)
    virtual int getValueSize() const { return Track::getValueSizeEx(); }
    virtual void getIdentityValue(void *value) const { Track::getIdentityValueEx(value); }
    virtual void getBlendedValue(void *values, float *weights, int count, void *result) const { Track::getBlendedValueEx(values, weights, count, result); }
    virtual void getAddedValue(void *values, float *weights, int count, void *result) const { Track::getAddedValueEx(values, weights, count, result); }
    virtual void applyBlendedValue(void *values, float *weights, int count, void *target, CApplicatorInfo *info) const { Track::applyBlendedValueEx(values, weights, count, target, info); }
    virtual void applyAddedValue(void *values, float *weights, int count, void *target, CApplicatorInfo *info) const { Track::applyAddedValueEx(values, weights, count, target, info); }
    virtual void getKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *result) const { Track::getKeyBasedValueEx(accessor, key, nextKey, ratio, result); }
    virtual void getKeyBasedValue(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *result) const { Track::getKeyBasedValueEx(accessor, baseKey, key, nextKey, ratio, result); }
    virtual void getKeyBasedValue(const SAnimationAccessor &accessor, int key, void *result) const { Track::getKeyBasedValueEx(accessor, key, result); }
    virtual void getKeyBasedValue(const SAnimationAccessor &accessor, int baseKey, int key, void *result) const { Track::getKeyBasedValueEx(accessor, baseKey, key, result); }
    virtual void applyKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *target, CApplicatorInfo *info) const { Track::applyKeyBasedValueEx(accessor, key, nextKey, ratio, target, info); }
    virtual void applyKeyBasedValue(const SAnimationAccessor &accessor, int key, void *target, CApplicatorInfo *info) const { Track::applyKeyBasedValueEx(accessor, key, target, info); }
    virtual void applyValue(void *value, void *target, CApplicatorInfo *) const { Track::applyValueEx(target, value, 0); }
    virtual void retrieveValue(void *target, void *value) const { Track::retrieveValueEx(target, value); }

    HEADER_INLINE static CVirtualEx *getInstance()
    {
        static CVirtualEx s_Instance;
        return &s_Instance;
    }
};

}}}
