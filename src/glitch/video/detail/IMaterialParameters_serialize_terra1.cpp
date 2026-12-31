// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/IAttributes.h"
#include "glitch/video/CLight.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SColorf.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "globals.h"
#include "functions.h"
#include <sstream>

namespace glitch { namespace io {

template<typename M0>
typename boost::disable_if<boost::is_integral<M0>, void>::type
IAttributes::addEnum(const char *attributeName, M0 enumValue, bool readOnly)
{
    addEnum(attributeName, static_cast<int>(enumValue), video::getStringsInternal(static_cast<M0 *>(0)), readOnly);
}

} } // namespace glitch::io

namespace glitch { namespace video { namespace detail {

typedef std::basic_stringstream<char, std::char_traits<char>, core::SAllocator<char> > ParamStringStream;

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::serializeAttributes(io::IAttributes *attributes) const
{
    const T0 *owner = self();
    const unsigned short count = owner->getParameterCount();
    const char *base = owner->getParameterBlock();

    for (unsigned short id = 0; id < count; ++id) {
        const SShaderParameterDef *def = owner->getParameterDef(id);
        const char *name = def->m_data ? reinterpret_cast<const char *>(&def->m_data->m_unk_4) : 0;
        attributes->push(name);
        attributes->addEnum("Type", static_cast<E_SHADER_PARAMETER_TYPE>(def->m_type), true);
        attributes->addEnum("Value Type", static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(def->m_valueType), true);
        attributes->addInt("Array Size", static_cast<int>(def->m_arraySize), true);

        ParamStringStream ss;
        if (def->m_arraySize == 1)
            ss << "value";

        const char *ptr = base + def->m_index;
        for (unsigned int i = 0; i < def->m_arraySize; ++i) {
            if (def->m_arraySize > 1) {
                ss.str("");
                ss << "[" << i << "]";
            }
            const std::basic_string<char, std::char_traits<char>, core::SAllocator<char> > elemName = ss.str();
            const char *attrName = elemName.c_str();

            switch (def->m_valueType) {
            case 1:
                attributes->addInt(attrName, *reinterpret_cast<const int *>(ptr), false);
                ptr += sizeof(int);
                break;
            case 2:
                attributes->addVector2di(attrName, *reinterpret_cast<const core::vector2di *>(ptr), false);
                ptr += sizeof(core::vector2di);
                break;
            case 3:
                attributes->addVector3di(attrName, *reinterpret_cast<const core::vector3di *>(ptr), false);
                ptr += sizeof(core::vector3di);
                break;
            case 4:
                attributes->addVector4di(attrName, *reinterpret_cast<const core::vector4d<int> *>(ptr), false);
                ptr += sizeof(core::vector4d<int>);
                break;
            case 5:
                attributes->addFloat(attrName, *reinterpret_cast<const float *>(ptr), false);
                ptr += sizeof(float);
                break;
            case 6:
                attributes->addVector2d(attrName, *reinterpret_cast<const core::vector2df *>(ptr), false);
                ptr += sizeof(core::vector2df);
                break;
            case 7:
                attributes->addVector3d(attrName, *reinterpret_cast<const core::vector3df *>(ptr), false);
                ptr += sizeof(core::vector3df);
                break;
            case 8:
                attributes->addVector4d(attrName, *reinterpret_cast<const core::vector4d<float> *>(ptr), false);
                ptr += sizeof(core::vector4d<float>);
                break;
            case 11: {
                const core::matrix4 *slot = *reinterpret_cast<const core::matrix4 *const *>(ptr);
                attributes->addMatrix(attrName, slot ? *slot : core::IdentityMatrix, false);
                ptr += sizeof(core::matrix4 *);
                break;
            }
            case 12:
            case 13:
            case 14:
            case 15:
                attributes->addTexture(attrName, *reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(ptr), false);
                ptr += sizeof(boost::intrusive_ptr<ITexture>);
                break;
            case 16:
                attributes->addColor(attrName, *reinterpret_cast<const SColor *>(ptr), false);
                ptr += sizeof(SColor);
                break;
            case 17:
                attributes->addColorf(attrName, *reinterpret_cast<const SColorf *>(ptr), false);
                ptr += sizeof(SColorf);
                break;
            case 18:
                attributes->addLight(attrName, *reinterpret_cast<const boost::intrusive_ptr<CLight> *>(ptr), false);
                ptr += sizeof(boost::intrusive_ptr<CLight>);
                break;
            default:
                break;
            }
        }
        attributes->pop();
    }
}

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::deserializeAttributes(io::IAttributes *attributes)
{
    T0 *owner = self();
    const unsigned short count = owner->getParameterCount();
    char *base = owner->getParameterBlock();

    for (unsigned short id = 0; id < count; ++id) {
        const SShaderParameterDef *def = owner->getParameterDef(id);
        const char *name = def->m_data ? reinterpret_cast<const char *>(&def->m_data->m_unk_4) : 0;
        attributes->push(name);

        char *ptr = base + def->m_index;
        ParamStringStream ss;
        int attrIndex = 3;
        for (unsigned int i = 0; i < def->m_arraySize; ++i, ++attrIndex) {
            switch (def->m_valueType) {
            case 1:
                *reinterpret_cast<int *>(ptr) = attributes->getInt(attrIndex);
                ptr += sizeof(int);
                break;
            case 2:
                *reinterpret_cast<core::vector2di *>(ptr) = attributes->getVector2di(attrIndex);
                ptr += sizeof(core::vector2di);
                break;
            case 3:
                *reinterpret_cast<core::vector3di *>(ptr) = attributes->getVector3di(attrIndex);
                ptr += sizeof(core::vector3di);
                break;
            case 4:
                *reinterpret_cast<core::vector4d<int> *>(ptr) = attributes->getVector4di(attrIndex);
                ptr += sizeof(core::vector4d<int>);
                break;
            case 5:
                *reinterpret_cast<float *>(ptr) = attributes->getFloat(attrIndex);
                ptr += sizeof(float);
                break;
            case 6:
                *reinterpret_cast<core::vector2df *>(ptr) = attributes->getVector2d(attrIndex);
                ptr += sizeof(core::vector2df);
                break;
            case 7:
                *reinterpret_cast<core::vector3df *>(ptr) = attributes->getVector3d(attrIndex);
                ptr += sizeof(core::vector3df);
                break;
            case 8:
                *reinterpret_cast<core::vector4d<float> *>(ptr) = attributes->getVector4d(attrIndex);
                ptr += sizeof(core::vector4d<float>);
                break;
            case 11: {
                core::matrix4 value = attributes->getMatrix(attrIndex);
                setParameter(id, i, value);
                ptr += sizeof(core::matrix4 *);
                break;
            }
            case 12:
            case 13:
            case 14:
            case 15:
                *reinterpret_cast<boost::intrusive_ptr<ITexture> *>(ptr) = attributes->getTexture(attrIndex);
                ptr += sizeof(boost::intrusive_ptr<ITexture>);
                break;
            case 16:
                *reinterpret_cast<SColor *>(ptr) = attributes->getColor(attrIndex);
                ptr += sizeof(SColor);
                break;
            case 17:
                *reinterpret_cast<SColorf *>(ptr) = attributes->getColorf(attrIndex);
                ptr += sizeof(SColorf);
                break;
            case 18:
                *reinterpret_cast<boost::intrusive_ptr<CLight> *>(ptr) = attributes->getLight(attrIndex);
                ptr += sizeof(boost::intrusive_ptr<CLight>);
                break;
            default:
                break;
            }
        }
        attributes->pop();
    }
}

template void IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> >::serializeAttributes(io::IAttributes *) const;
template void IMaterialParameters<CMaterial, ISharedMemoryBlockHeader<CMaterial> >::deserializeAttributes(io::IAttributes *);
template void IMaterialParameters<CMaterialRenderer, ISharedMemoryBlockHeader<CMaterialRenderer> >::serializeAttributes(io::IAttributes *) const;
template void IMaterialParameters<CMaterialRenderer, ISharedMemoryBlockHeader<CMaterialRenderer> >::deserializeAttributes(io::IAttributes *);

} } } // namespace glitch::video::detail
