#pragma once
// Bodies of IMaterialParameters. Only the .cpp files that instantiate them include this header.
#include <boost/pool/pool.hpp>
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SAlignedMalloc.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/CLight.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/SShaderParameterTypeInspection.h"

namespace glitch { namespace video { namespace detail {

// value type of a parameter that holds a T
template<typename T> struct SParameterValueType;
template<> struct SParameterValueType<int> { enum { Value = ESPVT_INT }; };
template<> struct SParameterValueType<core::vector2d<int> > { enum { Value = ESPVT_INT2 }; };
template<> struct SParameterValueType<core::vector3d<int> > { enum { Value = ESPVT_INT3 }; };
template<> struct SParameterValueType<core::vector4d<int> > { enum { Value = ESPVT_INT4 }; };
template<> struct SParameterValueType<float> { enum { Value = ESPVT_FLOAT }; };
template<> struct SParameterValueType<core::vector2d<float> > { enum { Value = ESPVT_FLOAT2 }; };
template<> struct SParameterValueType<core::vector3d<float> > { enum { Value = ESPVT_FLOAT3 }; };
template<> struct SParameterValueType<core::vector4d<float> > { enum { Value = ESPVT_FLOAT4 }; };
template<> struct SParameterValueType<SColor> { enum { Value = ESPVT_COLOR }; };
template<> struct SParameterValueType<SColorf> { enum { Value = ESPVT_COLORF }; };
template<> struct SParameterValueType<boost::intrusive_ptr<CLight> > { enum { Value = ESPVT_LIGHT }; };
template<> struct SParameterValueType<boost::intrusive_ptr<ITexture> > { enum { Value = ESPVT_SAMPLER2_D }; };

// types of parameters that can be made from an SColor
template<typename T> struct SIsValidColorSourceCvt { enum { value = false }; };
template<> struct SIsValidColorSourceCvt<core::vector4d<float> > { enum { value = true }; };
template<> struct SIsValidColorSourceCvt<SColorf> { enum { value = true }; };

// how an array of T is written
template<typename T> struct SParameterArray { enum { IsPlainData = true, IsTexture = false }; };
template<> struct SParameterArray<boost::intrusive_ptr<CLight> > { enum { IsPlainData = false, IsTexture = false }; };
template<> struct SParameterArray<boost::intrusive_ptr<ITexture> > { enum { IsPlainData = false, IsTexture = true }; };

void getMatrixParameter(const core::matrix4 *const *parameter, core::matrix4 &value);
void setMatrixParameter(core::matrix4 **parameter, const core::matrix4 &value, core::SAllocator<core::matrix4> allocator = core::SAllocator<core::matrix4>());
void setArrayParameter(const SShaderParameterDef *def, boost::intrusive_ptr<ITexture> *parameter, const boost::intrusive_ptr<ITexture> *values, int stride);

// The parameters were copied as raw memory: every pointer in the copy needs a reference of its own.
template<typename T> void grabParameter(T *parameter, unsigned int count)
{
    for (T *end = parameter + count; parameter != end; ++parameter) {
        typename T::element_type *object = parameter->get();
        memset(parameter, 0, sizeof(*parameter));
        *parameter = object;
    }
}

template<typename T> FORCE_INLINE bool isParameterDifferent(const T &a, const T &b) { return a != b; }
template<typename T> FORCE_INLINE bool isParameterDifferent(const core::vector3d<T> &a, const core::vector3d<T> &b) { return a.X != b.X || a.Y != b.Y || a.Z != b.Z; }
template<typename T> FORCE_INLINE bool isParameterDifferent(const core::vector4d<T> &a, const core::vector4d<T> &b) { return a.X != b.X || a.Y != b.Y || a.Z != b.Z || a.W != b.W; }
FORCE_INLINE bool isParameterDifferent(const SColorf &a, const SColorf &b) { return !a.equals(b, 0.000001f); }

template<typename T> FORCE_INLINE void assignParameter(T &dst, const T &src) { dst = src; }
template<typename T> FORCE_INLINE void assignParameter(core::vector4d<T> &dst, const core::vector4d<T> &src)
{
    T (&target)[4] = reinterpret_cast<T (&)[4]>(dst);
    const T (&source)[4] = reinterpret_cast<const T (&)[4]>(src);
    for (int i = 0; i < 4; ++i)
        target[i] = source[i];
}

FORCE_INLINE bool isParameterOfType(const SShaderParameterDef *def, int valueType)
{
    if (!def)
        return false;
    return def->m_valueType == valueType;
}

FORCE_INLINE bool isTextureType(int valueType) { return valueType >= ESPVT_SAMPLER2_D && valueType <= ESPVT_SAMPLER_RECT; }

template<typename M0> FORCE_INLINE bool isParameterReadableAs(const SShaderParameterDef *def, const M0 *)
{
    return isParameterOfType(def, SParameterValueType<M0>::Value);
}
FORCE_INLINE bool isParameterReadableAs(const SShaderParameterDef *def, const boost::intrusive_ptr<ITexture> *)
{
    if (!def)
        return false;
    return isTextureType(def->m_valueType);
}

template<typename M0> FORCE_INLINE bool isParameterWritableWith(const SShaderParameterDef *def, const M0 *)
{
    return isParameterOfType(def, SParameterValueType<M0>::Value);
}
FORCE_INLINE bool isParameterWritableWith(const SShaderParameterDef *def, const boost::intrusive_ptr<ITexture> *texture)
{
    if (!def)
        return false;
    int valueType = def->m_valueType;
    return *texture ? valueType == ESPVT_SAMPLER2_D + ((*texture)->m_unk_24 & 3) : isTextureType(valueType);
}

template<typename M0> FORCE_INLINE bool isParameterConvertible(int valueType, const M0 *)
{
    return (SShaderParameterTypeInspection::Convertions[valueType] & (1 << SParameterValueType<M0>::Value)) != 0;
}
FORCE_INLINE bool isParameterConvertible(int valueType, const boost::intrusive_ptr<ITexture> *) { return isTextureType(valueType); }
template<typename M0> FORCE_INLINE bool isParameterConvertibleFrom(int valueType, const M0 *value) { return isParameterConvertible(valueType, value); }
FORCE_INLINE bool isParameterConvertibleFrom(int valueType, const boost::intrusive_ptr<ITexture> *texture)
{
    return *texture ? valueType == ESPVT_SAMPLER2_D + ((*texture)->m_unk_24 & 3) : isTextureType(valueType);
}

template<typename T> inline T *advance(T *p, int bytes) { return reinterpret_cast<T *>(reinterpret_cast<char *>(p) + bytes); }
template<typename T> inline const T *advance(const T *p, int bytes) { return reinterpret_cast<const T *>(reinterpret_cast<const char *>(p) + bytes); }

// conversion of a value between the type of the parameter and the type of the caller
template<typename T, typename M0> static inline void convertParameter(const T &, M0 &) {} // no conversion
template<typename T> static inline void convertParameter(const T &source, T &destination) { assignParameter(destination, source); }
static inline void convertParameter(int source, float &destination) { destination = static_cast<float>(source); }
static inline void convertParameter(float source, int &destination) { destination = static_cast<int>(source); }
static inline void convertParameter(const SColorf &source, SColor &destination) { destination = source.toSColor(); }
static inline void convertParameter(const SColor &source, SColorf &destination) { destination = SColorf(source); }
static inline void convertParameter(const core::vector4d<float> &source, SColor &destination)
{
    destination = reinterpret_cast<const SColorf &>(source).toSColor();
}
static inline void convertParameter(const SColor &source, core::vector4d<float> &destination)
{
    reinterpret_cast<SColorf &>(destination) = SColorf(source);
}
static inline void convertParameter(const core::vector4d<float> &source, SColorf &destination) { destination = reinterpret_cast<const SColorf &>(source); }
static inline void convertParameter(const SColorf &source, core::vector4d<float> &destination)
{
    assignParameter(destination, reinterpret_cast<const core::vector4d<float> &>(source));
}

// one value of a parameter, converted
// copy between the parameters, that lie close together, and the values of the caller, that lie stride bytes apart
template<typename T, typename M0> FORCE_INLINE void readValues(const T *parameter, M0 *values, int count, int stride)
{
    for (; count--; ++parameter) {
        convertParameter(*parameter, *values);
        values = advance(values, stride);
    }
}
template<typename T> FORCE_INLINE void readValues(const core::vector4d<T> *parameter, core::vector4d<T> *values, int count, int stride)
{
    for (;; ++parameter) {
        if (count-- == 0)
            break;
        assignParameter(*values, *parameter);
        values = advance(values, stride);
    }
}
template<typename T, typename M0> FORCE_INLINE void writeValues(T *parameter, const M0 *values, int count, int stride)
{
    while (count--) {
        convertParameter(*values, *parameter);
        ++parameter;
        values = advance(values, stride);
    }
}
template<typename T> FORCE_INLINE void writeValues(core::vector4d<T> *parameter, const core::vector4d<T> *values, int count, int stride)
{
    for (;;) {
        if (count-- == 0)
            break;
        assignParameter(*parameter, *values);
        ++parameter;
        values = advance(values, stride);
    }
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::getParameter(unsigned short id, unsigned int index, M0 &value) const
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (isParameterReadableAs(def, &value) && index < def->m_arraySize) {
        assignParameter(value, reinterpret_cast<const M0 *>(self()->getParameterBlock() + def->m_index)[index]);
        return true;
    }
    return false;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::setParameter(unsigned short id, unsigned int index, const M0 &value)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (isParameterWritableWith(def, &value) && index < def->m_arraySize) {
        M0 &parameter = reinterpret_cast<M0 *>(self()->getParameterBlock() + def->m_index)[index];
        if (T0::TracksParameterChanges && isParameterDifferent(parameter, value))
            self()->setParametersDirty();
        assignParameter(parameter, value);
        return true;
    }
    return false;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::getParameter(unsigned short id, M0 *values, int stride) const
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (isParameterReadableAs(def, values)) {
        if (stride == 0 || stride == sizeof(M0)) {
            memcpy(values, self()->getParameterBlock() + def->m_index, def->m_arraySize * sizeof(M0));
        } else {
            int count = def->m_arraySize;
            const M0 *parameter = reinterpret_cast<const M0 *>(self()->getParameterBlock() + def->m_index);
            readValues(parameter, values, count, stride);
        }
        return true;
    }
    return false;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::setParameter(unsigned short id, const M0 *values, int stride)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (isParameterReadableAs(def, values)) {
        self()->setParametersDirty();
        if (SParameterArray<M0>::IsTexture) {
            setArrayParameter(def, reinterpret_cast<boost::intrusive_ptr<ITexture> *>(self()->getParameterBlock() + def->m_index),
                              reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(values), stride ? stride : sizeof(M0));
            return true;
        }
        if (!SParameterArray<M0>::IsPlainData && stride == 0)
            stride = sizeof(M0);
        if (SParameterArray<M0>::IsPlainData && (stride == 0 || stride == sizeof(M0))) {
            memcpy(self()->getParameterBlock() + def->m_index, values, def->m_arraySize * sizeof(M0));
        } else {
            M0 *parameter = reinterpret_cast<M0 *>(self()->getParameterBlock() + def->m_index);
            int count = def->m_arraySize;
            writeValues(parameter, values, count, stride);
        }
        return true;
    }
    return false;
}

template<typename M0> static bool readParameter(int valueType, const char *parameter, M0 &value)
{
    switch (valueType) {
    case SParameterValueType<M0>::Value:
        convertParameter(*reinterpret_cast<const M0 *>(parameter), value);
        return true;
    }
    return true;
}
template<typename M0> static bool readNumber(int valueType, const char *parameter, M0 &value)
{
    switch (valueType) {
    case ESPVT_INT:
        convertParameter(*reinterpret_cast<const int *>(parameter), value);
        return true;
    case ESPVT_FLOAT:
        convertParameter(*reinterpret_cast<const float *>(parameter), value);
        return true;
    }
    return true;
}
template<typename M0> static bool readColor(int valueType, const char *parameter, M0 &value)
{
    switch (valueType) {
    case ESPVT_FLOAT4:
        convertParameter(*reinterpret_cast<const core::vector4d<float> *>(parameter), value);
        return true;
    case ESPVT_COLOR:
        convertParameter(*reinterpret_cast<const SColor *>(parameter), value);
        return true;
    case ESPVT_COLORF:
        convertParameter(*reinterpret_cast<const SColorf *>(parameter), value);
        return true;
    }
    return true;
}
static inline bool readParameter(int valueType, const char *parameter, int &value) { return readNumber(valueType, parameter, value); }
static inline bool readParameter(int valueType, const char *parameter, float &value) { return readNumber(valueType, parameter, value); }
static inline bool readParameter(int valueType, const char *parameter, SColor &value) { return readColor(valueType, parameter, value); }
static inline bool readParameter(int valueType, const char *parameter, SColorf &value) { return readColor(valueType, parameter, value); }
static inline bool readParameter(int valueType, const char *parameter, core::vector4d<float> &value)
{
    return readColor(valueType, parameter, reinterpret_cast<SColorf &>(value));
}
static bool readParameter(int valueType, const char *parameter, boost::intrusive_ptr<ITexture> &value)
{
    switch (valueType) {
    case ESPVT_SAMPLER2_D:
        value = *reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(parameter);
        return true;
    case ESPVT_SAMPLER3_D:
        value = *reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(parameter);
        return true;
    case ESPVT_SAMPLER_CUBE:
        value = *reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(parameter);
        return true;
    case ESPVT_SAMPLER_RECT:
        value = *reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(parameter);
        return true;
    }
    return true;
}

// writes one value and remembers that the parameters have changed
template<typename T0, typename T1, typename M0> static inline void writeParameter(IMaterialParameters<T0, T1> *owner, M0 &parameter, const M0 &value)
{
    if (T0::TracksParameterChanges && isParameterDifferent(parameter, value))
        owner->self()->setParametersDirty();
    assignParameter(parameter, value);
}

template<typename T0, typename T1, typename M0> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const M0 &value)
{
    switch (valueType) {
    case SParameterValueType<M0>::Value:
        writeParameter(owner, *reinterpret_cast<M0 *>(parameter), value);
        return true;
    }
    return true;
}
template<typename T0, typename T1> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const int &value)
{
    switch (valueType) {
    case ESPVT_INT:
        writeParameter(owner, *reinterpret_cast<int *>(parameter), value);
        return true;
    case ESPVT_FLOAT:
        writeParameter(owner, *reinterpret_cast<float *>(parameter), static_cast<float>(value));
        return true;
    }
    return true;
}
template<typename T0, typename T1> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const float &value)
{
    switch (valueType) {
    case ESPVT_INT:
        writeParameter(owner, *reinterpret_cast<int *>(parameter), static_cast<int>(value));
        return true;
    case ESPVT_FLOAT:
        writeParameter(owner, *reinterpret_cast<float *>(parameter), value);
        return true;
    }
    return true;
}
template<typename T0, typename T1> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const core::vector4d<float> &value)
{
    switch (valueType) {
    case ESPVT_FLOAT4:
        writeParameter(owner, *reinterpret_cast<core::vector4d<float> *>(parameter), value);
        return true;
    case ESPVT_COLOR: {
        const SColor color = reinterpret_cast<const SColorf &>(value).toSColor();
        writeParameter(owner, *reinterpret_cast<SColor *>(parameter), color);
        return true;
    }
    case ESPVT_COLORF:
        writeParameter(owner, *reinterpret_cast<SColorf *>(parameter), reinterpret_cast<const SColorf &>(value));
        return true;
    }
    return true;
}
template<typename T0, typename T1> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const SColorf &value)
{
    switch (valueType) {
    case ESPVT_FLOAT4:
        writeParameter(owner, *reinterpret_cast<core::vector4d<float> *>(parameter), reinterpret_cast<const core::vector4d<float> &>(value));
        return true;
    case ESPVT_COLOR: {
        const SColor color = value.toSColor();
        writeParameter(owner, *reinterpret_cast<SColor *>(parameter), color);
        return true;
    }
    case ESPVT_COLORF:
        writeParameter(owner, *reinterpret_cast<SColorf *>(parameter), value);
        return true;
    }
    return true;
}
template<typename T0, typename T1> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const SColor &value)
{
    switch (valueType) {
    case ESPVT_FLOAT4:
        owner->setParameterAt(reinterpret_cast<core::vector4d<float> *>(parameter), value);
        return true;
    case ESPVT_COLOR:
        writeParameter(owner, *reinterpret_cast<SColor *>(parameter), value);
        return true;
    case ESPVT_COLORF:
        owner->setParameterAt(reinterpret_cast<SColorf *>(parameter), value);
        return true;
    }
    return true;
}
template<typename T0, typename T1> static bool writeParameterCvt(IMaterialParameters<T0, T1> *owner, int valueType, char *parameter, const boost::intrusive_ptr<ITexture> &value)
{
    switch (valueType) {
    case ESPVT_SAMPLER2_D:
        writeParameter(owner, *reinterpret_cast<boost::intrusive_ptr<ITexture> *>(parameter), value);
        return true;
    case ESPVT_SAMPLER3_D:
        writeParameter(owner, *reinterpret_cast<boost::intrusive_ptr<ITexture> *>(parameter), value);
        return true;
    case ESPVT_SAMPLER_CUBE:
        writeParameter(owner, *reinterpret_cast<boost::intrusive_ptr<ITexture> *>(parameter), value);
        return true;
    case ESPVT_SAMPLER_RECT:
        writeParameter(owner, *reinterpret_cast<boost::intrusive_ptr<ITexture> *>(parameter), value);
        return true;
    }
    return true;
}

// which conversions exist for arrays, seen from the type of the parameter and the type of the caller
enum E_ARRAY_CONVERSION { EAC_NONE, EAC_VALUE, EAC_COLOR };
template<typename T, typename M0> struct SArrayConversion { enum { Read = EAC_NONE, Write = EAC_NONE }; };
template<typename T> struct SArrayConversion<T, T> { enum { Read = EAC_VALUE, Write = EAC_VALUE }; };
template<> struct SArrayConversion<int, float> { enum { Read = EAC_VALUE, Write = EAC_VALUE }; };
template<> struct SArrayConversion<float, int> { enum { Read = EAC_NONE, Write = EAC_VALUE }; }; // the original cannot read floats as an array of int
struct SColorArrayConversion { enum { Read = EAC_COLOR, Write = EAC_COLOR }; };
template<> struct SArrayConversion<core::vector4d<float>, SColor> : SColorArrayConversion {};
template<> struct SArrayConversion<core::vector4d<float>, SColorf> : SColorArrayConversion {};
template<> struct SArrayConversion<SColor, core::vector4d<float> > : SColorArrayConversion {};
template<> struct SArrayConversion<SColor, SColorf> : SColorArrayConversion {};
template<> struct SArrayConversion<SColorf, core::vector4d<float> > : SColorArrayConversion {};
template<> struct SArrayConversion<SColorf, SColor> : SColorArrayConversion {};

#define PARAMETER_TYPES(CASE) \
    CASE(ESPVT_INT, int) \
    CASE(ESPVT_INT2, core::vector2d<int>) \
    CASE(ESPVT_INT3, core::vector3d<int>) \
    CASE(ESPVT_INT4, core::vector4d<int>) \
    CASE(ESPVT_FLOAT, float) \
    CASE(ESPVT_FLOAT2, core::vector2d<float>) \
    CASE(ESPVT_FLOAT3, core::vector3d<float>) \
    CASE(ESPVT_FLOAT4, core::vector4d<float>) \
    CASE(ESPVT_SAMPLER2_D, boost::intrusive_ptr<ITexture>) \
    CASE(ESPVT_SAMPLER3_D, boost::intrusive_ptr<ITexture>) \
    CASE(ESPVT_SAMPLER_CUBE, boost::intrusive_ptr<ITexture>) \
    CASE(ESPVT_SAMPLER_RECT, boost::intrusive_ptr<ITexture>) \
    CASE(ESPVT_COLOR, SColor) \
    CASE(ESPVT_COLORF, SColorf) \
    CASE(ESPVT_LIGHT, boost::intrusive_ptr<CLight>)

#define READ_ARRAY_CASE(VALUE_TYPE, T) \
    case VALUE_TYPE: \
        if (int(SArrayConversion<T, M0>::Read) == EAC_VALUE) { \
            const T *parameter = reinterpret_cast<const T *>(data); \
            readValues(parameter, values, def->m_arraySize, stride); \
        } else if (int(SArrayConversion<T, M0>::Read) == EAC_COLOR) { \
            const T *parameter = reinterpret_cast<const T *>(data); \
            for (const T *end = reinterpret_cast<const T *>(data) + def->m_arraySize; parameter != end; ++parameter) { \
                convertParameter(*parameter, *values); \
                values = advance(values, stride); \
            } \
        } \
        break;

#define WRITE_ARRAY_CASE(VALUE_TYPE, T) \
    case VALUE_TYPE: \
        if (SParameterArray<M0>::IsTexture && SParameterArray<T>::IsTexture) { \
            setArrayParameter(def, reinterpret_cast<boost::intrusive_ptr<ITexture> *>(data), \
                              reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(values), stride); \
        } else if (int(SArrayConversion<T, M0>::Write) == EAC_VALUE) { \
            T *parameter = reinterpret_cast<T *>(data); \
            writeValues(parameter, values, def->m_arraySize, stride); \
        } else if (int(SArrayConversion<T, M0>::Write) == EAC_COLOR) { \
            T *parameter = reinterpret_cast<T *>(data); \
            for (T *end = reinterpret_cast<T *>(data) + def->m_arraySize; parameter != end; ++parameter) { \
                convertParameter(*values, *parameter); \
                values = advance(values, stride); \
            } \
        } \
        break;

// The values of the caller lie in memory as those of the parameter do.
template<typename M0> inline bool isCopyable(const SShaderParameterDef *def, int stride)
{
    return (stride == 0 || stride == sizeof(M0)) && def->m_valueType == SParameterValueType<M0>::Value;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidColorSourceCvt<M0>, void>::type
IMaterialParameters<T0, T1>::setParameterAt(M0 *parameter, const SColor &color)
{
    const SColorf value(color);
    writeParameter(this, *parameter, reinterpret_cast<const M0 &>(value));
}

// The original forgets the index in the two converting functions for one value: always the first value is used.
template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::getParameterCvt(unsigned short id, unsigned int index, M0 &value) const
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (!def)
        return false;
    const E_SHADER_PARAMETER_VALUE_TYPE valueType = def->getValueType();
    if (isParameterConvertible(valueType, &value) && index < def->m_arraySize) {
        return readParameter(valueType, self()->getParameterBlock() + def->m_index, value);
    }
    return false;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::setParameterCvt(unsigned short id, unsigned int index, const M0 &value)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (!def)
        return false;
    const E_SHADER_PARAMETER_VALUE_TYPE valueType = def->getValueType();
    if (isParameterConvertibleFrom(valueType, &value) && index < def->m_arraySize) {
        return writeParameterCvt(this, valueType, self()->getParameterBlock() + def->m_index, value);
    }
    return false;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::getParameterCvt(unsigned short id, M0 *values, int stride) const
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (def && isParameterConvertible(def->getValueType(), values)) {
        const bool isZeroStride = (stride == 0);
        if (!SParameterArray<M0>::IsPlainData) {
            if (isZeroStride)
                return true;
        } else if (isCopyable<M0>(def, stride)) {
            memcpy(values, self()->getParameterBlock() + def->m_index, def->m_arraySize * sizeof(M0));
            return true;
        } else if (isZeroStride) {
            return true;
        }
        const char *data = self()->getParameterBlock() + def->m_index;
        switch (def->getValueType()) {
            PARAMETER_TYPES(READ_ARRAY_CASE)
        default:
            break;
        }
        return true;
    }
    return false;
}

template<typename T0, typename T1> template<typename M0>
typename boost::enable_if<SIsValidSetMaterialParamaterOverload<M0>, bool>::type
IMaterialParameters<T0, T1>::setParameterCvt(unsigned short id, const M0 *values, int stride)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (def && isParameterConvertible(def->getValueType(), values)) {
        self()->setParametersDirty();
        const bool isZeroStride = (stride == 0);
        if (!SParameterArray<M0>::IsPlainData) {
            if (isZeroStride)
                return true;
        } else if (isCopyable<M0>(def, stride)) {
            memcpy(self()->getParameterBlock() + def->m_index, values, def->m_arraySize * sizeof(M0));
            return true;
        } else if (isZeroStride) {
            return true;
        }
        char *data = self()->getParameterBlock() + def->m_index;
        switch (def->getValueType()) {
            PARAMETER_TYPES(WRITE_ARRAY_CASE)
        default:
            break;
        }
        return true;
    }
    return false;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::getParameter(unsigned short id, unsigned int index, core::matrix4 &value) const
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (isParameterOfType(def, ESPVT_FLOAT4X4) && index < def->m_arraySize) {
        getMatrixParameter(reinterpret_cast<const core::matrix4 *const *>(self()->getParameterBlock() + def->m_index) + index, value);
        return true;
    }
    return false;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::getParameter(unsigned short id, core::matrix4 *values, int stride) const
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (def && def->m_valueType == ESPVT_FLOAT4X4) {
        if (stride == 0)
            stride = sizeof(core::matrix4);
        const core::matrix4 *const *parameter = reinterpret_cast<const core::matrix4 *const *>(self()->getParameterBlock() + def->m_index);
        for (core::matrix4 *end = advance(values, stride * def->m_arraySize); values != end; values = advance(values, stride), ++parameter)
            getMatrixParameter(parameter, *values);
        return true;
    }
    return false;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::setParameter(unsigned short id, unsigned int index, const core::matrix4 &value)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (isParameterOfType(def, ESPVT_FLOAT4X4) && index < def->m_arraySize) {
        self()->setParametersDirty();
        setMatrixParameter(reinterpret_cast<core::matrix4 **>(self()->getParameterBlock() + def->m_index) + index, value);
        return true;
    }
    return false;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::setParameter(unsigned short id, const core::matrix4 *values, int stride)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    if (def && def->m_valueType == ESPVT_FLOAT4X4) {
        self()->setParametersDirty();
        if (stride == 0)
            stride = sizeof(core::matrix4);
        core::matrix4 **parameter = reinterpret_cast<core::matrix4 **>(self()->getParameterBlock() + def->m_index);
        for (const core::matrix4 *end = advance(values, stride * def->m_arraySize); values != end; values = advance(values, stride), ++parameter)
            setMatrixParameter(parameter, *values);
        return true;
    }
    return false;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::getParameter(unsigned short id, unsigned int index, E_SHADER_PARAMETER_VALUE_TYPE valueType, void *value) const
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = getParameter(id, index, *static_cast<int *>(value));
        break;
    case ESPVT_INT2:
        result = getParameter(id, index, *static_cast<core::vector2d<int> *>(value));
        break;
    case ESPVT_INT3:
        result = getParameter(id, index, *static_cast<core::vector3d<int> *>(value));
        break;
    case ESPVT_INT4:
        result = getParameter(id, index, *static_cast<core::vector4d<int> *>(value));
        break;
    case ESPVT_FLOAT:
        result = getParameter(id, index, *static_cast<float *>(value));
        break;
    case ESPVT_FLOAT2:
        result = getParameter(id, index, *static_cast<core::vector2d<float> *>(value));
        break;
    case ESPVT_FLOAT3:
        result = getParameter(id, index, *static_cast<core::vector3d<float> *>(value));
        break;
    case ESPVT_FLOAT4:
        result = getParameter(id, index, *static_cast<core::vector4d<float> *>(value));
        break;
    case ESPVT_FLOAT4X4:
        result = getParameter(id, index, *static_cast<core::matrix4 *>(value));
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = getParameter(id, index, *static_cast<boost::intrusive_ptr<ITexture> *>(value));
        break;
    case ESPVT_COLOR:
        result = getParameter(id, index, *static_cast<SColor *>(value));
        break;
    case ESPVT_COLORF:
        result = getParameter(id, index, *static_cast<SColorf *>(value));
        break;
    case ESPVT_LIGHT:
        result = getParameter(id, index, *static_cast<boost::intrusive_ptr<CLight> *>(value));
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::getParameter(unsigned short id, E_SHADER_PARAMETER_VALUE_TYPE valueType, void *values, int stride) const
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = getParameter(id, static_cast<int *>(values), stride);
        break;
    case ESPVT_INT2:
        result = getParameter(id, static_cast<core::vector2d<int> *>(values), stride);
        break;
    case ESPVT_INT3:
        result = getParameter(id, static_cast<core::vector3d<int> *>(values), stride);
        break;
    case ESPVT_INT4:
        result = getParameter(id, static_cast<core::vector4d<int> *>(values), stride);
        break;
    case ESPVT_FLOAT:
        result = getParameter(id, static_cast<float *>(values), stride);
        break;
    case ESPVT_FLOAT2:
        result = getParameter(id, static_cast<core::vector2d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT3:
        result = getParameter(id, static_cast<core::vector3d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4:
        result = getParameter(id, static_cast<core::vector4d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4X4:
        result = getParameter(id, static_cast<core::matrix4 *>(values), stride);
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = getParameter(id, static_cast<boost::intrusive_ptr<ITexture> *>(values), stride);
        break;
    case ESPVT_COLOR:
        result = getParameter(id, static_cast<SColor *>(values), stride);
        break;
    case ESPVT_COLORF:
        result = getParameter(id, static_cast<SColorf *>(values), stride);
        break;
    case ESPVT_LIGHT:
        result = getParameter(id, static_cast<boost::intrusive_ptr<CLight> *>(values), stride);
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::getParameterCvt(unsigned short id, unsigned int index, E_SHADER_PARAMETER_VALUE_TYPE valueType, void *value) const
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = getParameterCvt(id, index, *static_cast<int *>(value));
        break;
    case ESPVT_INT2:
        result = getParameterCvt(id, index, *static_cast<core::vector2d<int> *>(value));
        break;
    case ESPVT_INT3:
        result = getParameterCvt(id, index, *static_cast<core::vector3d<int> *>(value));
        break;
    case ESPVT_INT4:
        result = getParameterCvt(id, index, *static_cast<core::vector4d<int> *>(value));
        break;
    case ESPVT_FLOAT:
        result = getParameterCvt(id, index, *static_cast<float *>(value));
        break;
    case ESPVT_FLOAT2:
        result = getParameterCvt(id, index, *static_cast<core::vector2d<float> *>(value));
        break;
    case ESPVT_FLOAT3:
        result = getParameterCvt(id, index, *static_cast<core::vector3d<float> *>(value));
        break;
    case ESPVT_FLOAT4:
        result = getParameterCvt(id, index, *static_cast<core::vector4d<float> *>(value));
        break;
    case ESPVT_FLOAT4X4:
        result = getParameter(id, index, *static_cast<core::matrix4 *>(value));
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = getParameterCvt(id, index, *static_cast<boost::intrusive_ptr<ITexture> *>(value));
        break;
    case ESPVT_COLOR:
        result = getParameterCvt(id, index, *static_cast<SColor *>(value));
        break;
    case ESPVT_COLORF:
        result = getParameterCvt(id, index, *static_cast<SColorf *>(value));
        break;
    case ESPVT_LIGHT:
        result = getParameterCvt(id, index, *static_cast<boost::intrusive_ptr<CLight> *>(value));
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::getParameterCvt(unsigned short id, E_SHADER_PARAMETER_VALUE_TYPE valueType, void *values, int stride) const
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = getParameterCvt(id, static_cast<int *>(values), stride);
        break;
    case ESPVT_INT2:
        result = getParameterCvt(id, static_cast<core::vector2d<int> *>(values), stride);
        break;
    case ESPVT_INT3:
        result = getParameterCvt(id, static_cast<core::vector3d<int> *>(values), stride);
        break;
    case ESPVT_INT4:
        result = getParameterCvt(id, static_cast<core::vector4d<int> *>(values), stride);
        break;
    case ESPVT_FLOAT:
        result = getParameterCvt(id, static_cast<float *>(values), stride);
        break;
    case ESPVT_FLOAT2:
        result = getParameterCvt(id, static_cast<core::vector2d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT3:
        result = getParameterCvt(id, static_cast<core::vector3d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4:
        result = getParameterCvt(id, static_cast<core::vector4d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4X4:
        result = getParameter(id, static_cast<core::matrix4 *>(values), stride);
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = getParameterCvt(id, static_cast<boost::intrusive_ptr<ITexture> *>(values), stride);
        break;
    case ESPVT_COLOR:
        result = getParameterCvt(id, static_cast<SColor *>(values), stride);
        break;
    case ESPVT_COLORF:
        result = getParameterCvt(id, static_cast<SColorf *>(values), stride);
        break;
    case ESPVT_LIGHT:
        result = getParameterCvt(id, static_cast<boost::intrusive_ptr<CLight> *>(values), stride);
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::setParameter(unsigned short id, unsigned int index, E_SHADER_PARAMETER_VALUE_TYPE valueType, const void *value)
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = setParameter(id, index, *static_cast<const int *>(value));
        break;
    case ESPVT_INT2:
        result = setParameter(id, index, *static_cast<const core::vector2d<int> *>(value));
        break;
    case ESPVT_INT3:
        result = setParameter(id, index, *static_cast<const core::vector3d<int> *>(value));
        break;
    case ESPVT_INT4:
        result = setParameter(id, index, *static_cast<const core::vector4d<int> *>(value));
        break;
    case ESPVT_FLOAT:
        result = setParameter(id, index, *static_cast<const float *>(value));
        break;
    case ESPVT_FLOAT2:
        result = setParameter(id, index, *static_cast<const core::vector2d<float> *>(value));
        break;
    case ESPVT_FLOAT3:
        result = setParameter(id, index, *static_cast<const core::vector3d<float> *>(value));
        break;
    case ESPVT_FLOAT4:
        result = setParameter(id, index, *static_cast<const core::vector4d<float> *>(value));
        break;
    case ESPVT_FLOAT4X4:
        result = setParameter(id, index, *static_cast<const core::matrix4 *>(value));
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = setParameter(id, index, *static_cast<const boost::intrusive_ptr<ITexture> *>(value));
        break;
    case ESPVT_COLOR:
        result = setParameter(id, index, *static_cast<const SColor *>(value));
        break;
    case ESPVT_COLORF:
        result = setParameter(id, index, *static_cast<const SColorf *>(value));
        break;
    case ESPVT_LIGHT:
        result = setParameter(id, index, *static_cast<const boost::intrusive_ptr<CLight> *>(value));
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::setParameter(unsigned short id, E_SHADER_PARAMETER_VALUE_TYPE valueType, const void *values, int stride)
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = setParameter(id, static_cast<const int *>(values), stride);
        break;
    case ESPVT_INT2:
        result = setParameter(id, static_cast<const core::vector2d<int> *>(values), stride);
        break;
    case ESPVT_INT3:
        result = setParameter(id, static_cast<const core::vector3d<int> *>(values), stride);
        break;
    case ESPVT_INT4:
        result = setParameter(id, static_cast<const core::vector4d<int> *>(values), stride);
        break;
    case ESPVT_FLOAT:
        result = setParameter(id, static_cast<const float *>(values), stride);
        break;
    case ESPVT_FLOAT2:
        result = setParameter(id, static_cast<const core::vector2d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT3:
        result = setParameter(id, static_cast<const core::vector3d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4:
        result = setParameter(id, static_cast<const core::vector4d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4X4:
        result = setParameter(id, static_cast<const core::matrix4 *>(values), stride);
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = setParameter(id, static_cast<const boost::intrusive_ptr<ITexture> *>(values), stride);
        break;
    case ESPVT_COLOR:
        result = setParameter(id, static_cast<const SColor *>(values), stride);
        break;
    case ESPVT_COLORF:
        result = setParameter(id, static_cast<const SColorf *>(values), stride);
        break;
    case ESPVT_LIGHT:
        result = setParameter(id, static_cast<const boost::intrusive_ptr<CLight> *>(values), stride);
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::setParameterCvt(unsigned short id, unsigned int index, E_SHADER_PARAMETER_VALUE_TYPE valueType, const void *value)
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = setParameterCvt(id, index, *static_cast<const int *>(value));
        break;
    case ESPVT_INT2:
        result = setParameterCvt(id, index, *static_cast<const core::vector2d<int> *>(value));
        break;
    case ESPVT_INT3:
        result = setParameterCvt(id, index, *static_cast<const core::vector3d<int> *>(value));
        break;
    case ESPVT_INT4:
        result = setParameterCvt(id, index, *static_cast<const core::vector4d<int> *>(value));
        break;
    case ESPVT_FLOAT:
        result = setParameterCvt(id, index, *static_cast<const float *>(value));
        break;
    case ESPVT_FLOAT2:
        result = setParameterCvt(id, index, *static_cast<const core::vector2d<float> *>(value));
        break;
    case ESPVT_FLOAT3:
        result = setParameterCvt(id, index, *static_cast<const core::vector3d<float> *>(value));
        break;
    case ESPVT_FLOAT4:
        result = setParameterCvt(id, index, *static_cast<const core::vector4d<float> *>(value));
        break;
    case ESPVT_FLOAT4X4:
        result = setParameter(id, index, *static_cast<const core::matrix4 *>(value));
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = setParameterCvt(id, index, *static_cast<const boost::intrusive_ptr<ITexture> *>(value));
        break;
    case ESPVT_COLOR:
        result = setParameterCvt(id, index, *static_cast<const SColor *>(value));
        break;
    case ESPVT_COLORF:
        result = setParameterCvt(id, index, *static_cast<const SColorf *>(value));
        break;
    case ESPVT_LIGHT:
        result = setParameterCvt(id, index, *static_cast<const boost::intrusive_ptr<CLight> *>(value));
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
bool IMaterialParameters<T0, T1>::setParameterCvt(unsigned short id, E_SHADER_PARAMETER_VALUE_TYPE valueType, const void *values, int stride)
{
    bool result;
    switch (valueType) {
    case ESPVT_INT:
        result = setParameterCvt(id, static_cast<const int *>(values), stride);
        break;
    case ESPVT_INT2:
        result = setParameterCvt(id, static_cast<const core::vector2d<int> *>(values), stride);
        break;
    case ESPVT_INT3:
        result = setParameterCvt(id, static_cast<const core::vector3d<int> *>(values), stride);
        break;
    case ESPVT_INT4:
        result = setParameterCvt(id, static_cast<const core::vector4d<int> *>(values), stride);
        break;
    case ESPVT_FLOAT:
        result = setParameterCvt(id, static_cast<const float *>(values), stride);
        break;
    case ESPVT_FLOAT2:
        result = setParameterCvt(id, static_cast<const core::vector2d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT3:
        result = setParameterCvt(id, static_cast<const core::vector3d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4:
        result = setParameterCvt(id, static_cast<const core::vector4d<float> *>(values), stride);
        break;
    case ESPVT_FLOAT4X4:
        result = setParameter(id, static_cast<const core::matrix4 *>(values), stride);
        break;
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT:
        result = setParameterCvt(id, static_cast<const boost::intrusive_ptr<ITexture> *>(values), stride);
        break;
    case ESPVT_COLOR:
        result = setParameterCvt(id, static_cast<const SColor *>(values), stride);
        break;
    case ESPVT_COLORF:
        result = setParameterCvt(id, static_cast<const SColorf *>(values), stride);
        break;
    case ESPVT_LIGHT:
        result = setParameterCvt(id, static_cast<const boost::intrusive_ptr<CLight> *>(values), stride);
        break;
    default:
        result = false;
        break;
    }
    return result;
}

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::dropParameters()
{
    unsigned short count = self()->getParameterCount();
    for (unsigned short id = 0; id != count; ++id)
        dropParameter(id);
}

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::dropParameter(unsigned short id)
{
    const SShaderParameterDef *def = self()->getParameterDef(id);
    switch (def->getValueType()) {
    case ESPVT_FLOAT4X4: {
        core::matrix4 **parameter = reinterpret_cast<core::matrix4 **>(self()->getParameterBlock() + def->m_index);
        for (core::matrix4 **end = parameter + def->m_arraySize; parameter != end; ++parameter) {
            if (*parameter) {
                memory::Matrix4Pool.free(*parameter);
                *parameter = 0;
            }
        }
        break;
    }
    case ESPVT_SAMPLER2_D:
    case ESPVT_SAMPLER3_D:
    case ESPVT_SAMPLER_CUBE:
    case ESPVT_SAMPLER_RECT: {
        boost::intrusive_ptr<ITexture> *parameter = reinterpret_cast<boost::intrusive_ptr<ITexture> *>(self()->getParameterBlock() + def->m_index);
        for (boost::intrusive_ptr<ITexture> *end = parameter + def->m_arraySize; parameter != end; ++parameter)
            parameter->reset();
        break;
    }
    case ESPVT_LIGHT: {
        boost::intrusive_ptr<CLight> *parameter = reinterpret_cast<boost::intrusive_ptr<CLight> *>(self()->getParameterBlock() + def->m_index);
        for (boost::intrusive_ptr<CLight> *end = parameter + def->m_arraySize; parameter != end; ++parameter)
            parameter->reset();
        break;
    }
    }
}

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::grabParameters()
{
    unsigned short count = self()->getParameterCount();
    for (unsigned short id = 0; id != count; ++id) {
        const SShaderParameterDef *def = self()->getParameterDef(id);
        switch (def->getValueType()) {
        case ESPVT_SAMPLER2_D:
        case ESPVT_SAMPLER3_D:
        case ESPVT_SAMPLER_CUBE:
        case ESPVT_SAMPLER_RECT:
            grabParameter(reinterpret_cast<boost::intrusive_ptr<ITexture> *>(self()->getParameterBlock() + def->m_index), def->m_arraySize);
            break;
        case ESPVT_LIGHT:
            grabParameter(reinterpret_cast<boost::intrusive_ptr<CLight> *>(self()->getParameterBlock() + def->m_index), def->m_arraySize);
            break;
        case ESPVT_FLOAT4X4: {
            core::matrix4 **parameter = reinterpret_cast<core::matrix4 **>(self()->getParameterBlock() + def->m_index);
            for (core::matrix4 **end = parameter + def->m_arraySize; parameter != end; ++parameter) {
                if (const core::matrix4 *matrix = *parameter)
                    *parameter = ::new (memory::Matrix4Pool) core::matrix4(*matrix, core::matrix4::EM4CONST_COPY);
            }
            break;
        }
        }
    }
}

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::initParametersToIdentity()
{
    unsigned short count = self()->getParameterCount();
    for (unsigned short id = 0; id != count; ++id) {
        const SShaderParameterDef *def = self()->getParameterDef(id);
        char *parameter = self()->getParameterBlock() + def->m_index;
        switch (def->getValueType()) {
        case ESPVT_UBYTE:
            *reinterpret_cast<unsigned char *>(parameter) = 0;
            break;
        case ESPVT_INT:
            *reinterpret_cast<int *>(parameter) = 0;
            break;
        case ESPVT_INT2:
            reinterpret_cast<core::vector2d<int> *>(parameter)->set(0, 0);
            break;
        case ESPVT_INT3:
            reinterpret_cast<core::vector3d<int> *>(parameter)->set(0, 0, 0);
            break;
        case ESPVT_INT4:
            assignParameter(*reinterpret_cast<core::vector4d<int> *>(parameter), core::vector4d<int>(0, 0, 0, 0));
            break;
        case ESPVT_FLOAT:
            *reinterpret_cast<float *>(parameter) = 0.0f;
            break;
        case ESPVT_FLOAT2:
            reinterpret_cast<core::vector2d<float> *>(parameter)->set(0.0f, 0.0f);
            break;
        case ESPVT_FLOAT3:
            reinterpret_cast<core::vector3d<float> *>(parameter)->set(0.0f, 0.0f, 0.0f);
            break;
        case ESPVT_FLOAT4:
            assignParameter(*reinterpret_cast<core::vector4d<float> *>(parameter), core::vector4d<float>(1.0f, 1.0f, 1.0f, 1.0f));
            break;
        case ESPVT_FLOAT4X4: // no matrix stands for the identity
            if (core::matrix4 *matrix = *reinterpret_cast<core::matrix4 **>(parameter))
                memory::Matrix4Pool.free(matrix);
            break;
        case ESPVT_SAMPLER2_D:
        case ESPVT_SAMPLER3_D:
        case ESPVT_SAMPLER_CUBE:
        case ESPVT_SAMPLER_RECT:
            reinterpret_cast<boost::intrusive_ptr<ITexture> *>(parameter)->reset();
            break;
        case ESPVT_COLOR:
            reinterpret_cast<SColor *>(parameter)->set(255, 255, 255, 255);
            break;
        case ESPVT_COLORF:
            *reinterpret_cast<SColorf *>(parameter) = SColorf(1.0f, 1.0f, 1.0f, 1.0f);
            break;
        case ESPVT_LIGHT:
            reinterpret_cast<boost::intrusive_ptr<CLight> *>(parameter)->reset();
            break;
        }
    }
}

}}}
