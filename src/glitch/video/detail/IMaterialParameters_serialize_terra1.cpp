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
#include "glitch/core/SAlignedMalloc.h"
#include <boost/iterator/counting_iterator.hpp>
#include <boost/range/iterator_range.hpp>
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

typedef std::basic_stringstream<char, std::char_traits<char>, core::SAllocator<char> > stringstreamc;
template<typename T> inline boost::iterator_range<boost::counting_iterator<T> > countingRange(const T &first, const T &last)
{
    return boost::make_iterator_range(boost::counting_iterator<T>(first), boost::counting_iterator<T>(last));
}
typedef boost::iterator_range<boost::counting_iterator<unsigned short> > ParameterRange;

inline const char *getText(const core::detail::SSharedStringHeapEntry::SData *text)
{
    return text ? reinterpret_cast<const char *>(&text->m_unk_4) : 0;
}

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::serializeAttributes(io::IAttributes *attributes) const
{
    const boost::counting_iterator<unsigned short> first = boost::counting_iterator<unsigned short>(0);
    boost::counting_iterator<unsigned short> it = first;
    const boost::counting_iterator<unsigned short> last = boost::counting_iterator<unsigned short>(self()->getParameterCount());
    boost::counting_iterator<unsigned short> end = last;
    while (it != end) {
        const SShaderParameterDef *def = self()->getParameterDef(*it);
        attributes->push(getText(def->m_data.get()));
        attributes->addEnum("Type", static_cast<E_SHADER_PARAMETER_TYPE>(def->m_type), true);
        attributes->addEnum("Value Type", def->getValueType(), true);
        attributes->addInt("Array Size", def->m_arraySize, true);

        const char *value = self()->getParameterBlock() + def->m_index;
        stringstreamc name;
        if (1 == def->m_arraySize)
            name << "value";

        int i = 0, arraySize = def->m_arraySize;
        while (i != arraySize) {
            if (def->m_arraySize > 1) {
                name.str("");
                name << "[" << ((unsigned int)i) << "]";
            }
            core::matrix4 identity;
            identity.makeIdentity();

            switch (def->getValueType()) {
            case 1:
                attributes->addInt(name.str().c_str(), *reinterpret_cast<const int *>(value));
                value = value + (sizeof(int));
                break;
            case 2:
                attributes->addVector2di(name.str().c_str(), *reinterpret_cast<const core::vector2di *>(value));
                value += sizeof(core::vector2di);
                break;
            case 3:
                attributes->addVector3di(name.str().c_str(), *reinterpret_cast<const core::vector3di *>(value));
                value += sizeof(core::vector3di);
                break;
            case 4:
                attributes->addVector4di(name.str().c_str(), *reinterpret_cast<const core::vector4d<int> *>(((const char*)value)));
                value += sizeof(core::vector4d<int>);
                break;
            case 5:
                attributes->addFloat(name.str().c_str(), *reinterpret_cast<const float *>(value));
                value = (sizeof(float)) + value;
                break;
            case 6:
                attributes->addVector2d(name.str().c_str(), *reinterpret_cast<const core::vector2df *>(value));
                value += sizeof(core::vector2df);
                break;
            case 7:
                attributes->addVector3d(name.str().c_str(), *reinterpret_cast<const core::vector3df *>(value));
                value += sizeof(core::vector3df);
                break;
            case 8:
                attributes->addVector4d(name.str().c_str(), *reinterpret_cast<const core::vector4d<float> *>(value));
                value += sizeof(core::vector4d<float>);
                break;
            case 11:
                if (const core::matrix4 *matrix = *reinterpret_cast<const core::matrix4 *const *>(value))
                    attributes->addMatrix(name.str().c_str(), *matrix);
                else
                    attributes->addMatrix(name.str().c_str(), identity);
                value = value + (sizeof(core::matrix4 *));
                break;
            case 12:
            case 13:
            case 14:
            case 15:
                attributes->addTexture(name.str().c_str(), *reinterpret_cast<const boost::intrusive_ptr<ITexture> *>(value));
                value = value + (sizeof(boost::intrusive_ptr<ITexture>));
                break;
            case 16:
                attributes->addColor(name.str().c_str(), *reinterpret_cast<const SColor *>(value));
                value += sizeof(SColor);
                break;
            case 17:
                attributes->addColorf(name.str().c_str(), *reinterpret_cast<const SColorf *>(value));
                value += sizeof(SColorf);
                break;
            case 18:
                attributes->addLight(name.str().c_str(), *reinterpret_cast<const boost::intrusive_ptr<CLight> *>(((const char*)value)));
                value += sizeof(boost::intrusive_ptr<CLight>);
                break;
            default:
                break;
            }
            i = i + 1;
        }
        attributes->pop();
        ++it;
    }
}

const int FIRST_VALUE = 3; // after "Type", "Value Type" and "Array Size"

template<typename T0, typename T1>
void IMaterialParameters<T0, T1>::deserializeAttributes(io::IAttributes *attributes)
{
    const boost::counting_iterator<unsigned short> first = boost::counting_iterator<unsigned short>(0);
    boost::counting_iterator<unsigned short> it = first;
    const boost::counting_iterator<unsigned short> last = boost::counting_iterator<unsigned short>(self()->getParameterCount());
    boost::counting_iterator<unsigned short> end = last;
    for (; it != end; it++) {
        const SShaderParameterDef *def = self()->getParameterDef(*it);
        attributes->push(getText(def->m_data.get()));

        char *value = self()->getParameterBlock() + def->m_index;
        stringstreamc name; // not used
        for (unsigned int i = 0; i < def->m_arraySize; ++i) {
            core::matrix4 matrix;
            switch (def->getValueType()) {
            case 1:
                *reinterpret_cast<int *>(value) = attributes->getInt(i + FIRST_VALUE);
                value += sizeof(int);
                break;
            case 2:
                *reinterpret_cast<core::vector2di *>(value) = attributes->getVector2di(i + FIRST_VALUE);
                value += sizeof(core::vector2di);
                break;
            case 3:
                *reinterpret_cast<core::vector3di *>(value) = attributes->getVector3di(i + FIRST_VALUE);
                value += sizeof(core::vector3di);
                break;
            case 4:
                *reinterpret_cast<core::vector4d<int> *>(value) = attributes->getVector4di(i + FIRST_VALUE);
                value += sizeof(core::vector4d<int>);
                break;
            case 5:
                *reinterpret_cast<float *>(value) = attributes->getFloat(i + FIRST_VALUE);
                value += sizeof(float);
                break;
            case 6:
                *reinterpret_cast<core::vector2df *>(value) = attributes->getVector2d(i + FIRST_VALUE);
                value += sizeof(core::vector2df);
                break;
            case 7:
                *reinterpret_cast<core::vector3df *>(value) = attributes->getVector3d(i + FIRST_VALUE);
                value += sizeof(core::vector3df);
                break;
            case 8:
                *reinterpret_cast<core::vector4d<float> *>(value) = attributes->getVector4d(i + FIRST_VALUE);
                value += sizeof(core::vector4d<float>);
                break;
            case 11:
                matrix = attributes->getMatrix(i + FIRST_VALUE);
                if (matrix.isIdentity()) {
                    *reinterpret_cast<core::matrix4 **>(value) = 0;
                } else {
                    *reinterpret_cast<core::matrix4 **>(value) = ::new (memory::Matrix4Pool) core::matrix4(matrix, core::matrix4::EM4CONST_COPY);
                }
                value += sizeof(core::matrix4 *);
                break;
            case 12:
            case 13:
            case 14:
            case 15:
                *reinterpret_cast<boost::intrusive_ptr<ITexture> *>(value) = attributes->getTexture(i + FIRST_VALUE);
                value += sizeof(boost::intrusive_ptr<ITexture>);
                break;
            case 16:
                *reinterpret_cast<SColor *>(value) = attributes->getColor(i + FIRST_VALUE);
                value += sizeof(SColor);
                break;
            case 17:
                *reinterpret_cast<SColorf *>(value) = attributes->getColorf(i + FIRST_VALUE);
                value += sizeof(SColorf);
                break;
            case 18:
                *reinterpret_cast<boost::intrusive_ptr<CLight> *>(value) = attributes->getLight(i + FIRST_VALUE);
                value += sizeof(boost::intrusive_ptr<CLight>);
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
