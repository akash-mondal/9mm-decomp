// glitch/video/CGlobalMaterialParameterManager.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#define SIDED_COLLECTION_BODIES
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/os/Printer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParametersImpl.h"
#include "glitch/video/detail/SShaderParameterTypeInspection.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/detail/sidedcollection/SEmptyProperties.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ICodeShaderManager.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IShaderCode.h"
#include "glitch/video/IShaderManager.h"

namespace glitch { namespace core { namespace detail {

typedef SIDedCollection<video::SShaderParameterDef, unsigned short, false, video::detail::globalmaterialparametermanager::SPropeties, video::detail::globalmaterialparametermanager::SValueTraits> GlobalParameterCollection;
template video::SShaderParameterDef GlobalParameterCollection::Invalid;
template GlobalParameterCollection::~SIDedCollection();
template unsigned short GlobalParameterCollection::getId(const char *) const;
template unsigned short GlobalParameterCollection::insert(const char *, const video::SShaderParameterDef &, bool);
// the "Invalid" objects of the other collections of the driver
template boost::intrusive_ptr<video::IShader> SIDedCollection<boost::intrusive_ptr<video::IShader>, unsigned short, false, video::detail::shadermanager::SShaderProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::ITexture> SIDedCollection<boost::intrusive_ptr<video::ITexture>, unsigned short, false, video::detail::texturemanager::STextureProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::CMaterialRenderer> SIDedCollection<boost::intrusive_ptr<video::CMaterialRenderer>, unsigned short, false, video::detail::materialrenderermanager::SProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::IShaderCode> SIDedCollection<boost::intrusive_ptr<video::IShaderCode>, unsigned short, false, sidedcollection::SEmptyProperties, sidedcollection::SValueTraits>::Invalid;

}}}

namespace glitch { namespace video {

static const unsigned short INVALID_ID = 0xffff;

namespace detail {

static inline const char *getString(unsigned short type)
{
    if (type == ESPVT_255)
        return "unknown";
    return getStringsInternal(static_cast<E_SHADER_PARAMETER_VALUE_TYPE *>(0))[type];
}

void setArrayParameter(const SShaderParameterDef *def, boost::intrusive_ptr<ITexture> *parameter, const boost::intrusive_ptr<ITexture> *values, int stride)
{
    for (unsigned int i = def->m_arraySize; i; values = advance(values, stride), --i, ++parameter) {
        if (!*values) {
            *parameter = 0;
            continue;
        }
        const unsigned int index = (*values)->m_unk_24 & 3;
        const unsigned short type = ESPVT_SAMPLER2_D + index;
        if (type == def->m_valueType) {
            *parameter = *values;
        } else {
            const char *typeName = getString(type);
            const char *valueName = getString(def->m_valueType);
            os::Printer::logf(ELOGL_3, "Material Parameter Error: trying to set parameter %s of type %s from type %s",
                reinterpret_cast<const core::SSharedString &>(def->m_data).c_str(), valueName, typeName);
        }
    }
}

typedef IMaterialParameters<CGlobalMaterialParameterManager, globalmaterialparametermanager::SEmptyBase> Parameters;

template void Parameters::dropParameter(unsigned short);

// the ids of the global parameters have gaps, so this goes through the names
template<> void Parameters::dropParameters()
{
    typedef CGlobalMaterialParameterManager::Names Names;
    for (Names::const_iterator it = self()->m_names.begin(), end = self()->m_names.end(); it != end; ++it)
        dropParameter(it->second.m_id);
}

template boost::enable_if<SIsValidSetMaterialParamaterOverload<boost::intrusive_ptr<CLight> >, bool>::type
Parameters::setParameter<boost::intrusive_ptr<CLight> >(unsigned short, unsigned int, const boost::intrusive_ptr<CLight> &);

#define VALID(T) boost::enable_if<SIsValidSetMaterialParamaterOverload<T >, bool>::type
#define INSTANTIATE_PARAMETER_ACCESS(T) \
    template VALID(T) Parameters::getParameter<T >(unsigned short, unsigned int, T &) const; \
    template VALID(T) Parameters::setParameter<T >(unsigned short, unsigned int, const T &); \
    template VALID(T) Parameters::getParameter<T >(unsigned short, T *, int) const; \
    template VALID(T) Parameters::setParameter<T >(unsigned short, const T *, int);

INSTANTIATE_PARAMETER_ACCESS(int)
INSTANTIATE_PARAMETER_ACCESS(core::vector2d<int>)
INSTANTIATE_PARAMETER_ACCESS(core::vector3d<int>)
INSTANTIATE_PARAMETER_ACCESS(core::vector4d<int>)
INSTANTIATE_PARAMETER_ACCESS(float)
INSTANTIATE_PARAMETER_ACCESS(core::vector2d<float>)
INSTANTIATE_PARAMETER_ACCESS(core::vector3d<float>)
INSTANTIATE_PARAMETER_ACCESS(core::vector4d<float>)
INSTANTIATE_PARAMETER_ACCESS(SColor)
INSTANTIATE_PARAMETER_ACCESS(SColorf)

}

void CGlobalMaterialParameterManager::clearParameters()
{
    static_cast<detail::Parameters *>(static_cast<void *>(this))->dropParameters();
}

unsigned int CGlobalMaterialParameterManager::addParameter(const char *name, E_SHADER_PARAMETER_TYPE type, E_SHADER_PARAMETER_VALUE_TYPE valueType, unsigned int arraySize, unsigned char subID)
{
    int id = INVALID_ID;
    if (!name) {
        os::Printer::log("addParameter", "invalid parameter name", ELOGL_3);
    } else if (!*name) {
        os::Printer::log("addParameter", "invalid parameter name", ELOGL_3);
    } else {
        id = getId(name);
        if (id == INVALID_ID) {
            if (type == ESPT_255) {
                os::Printer::log(name, "unknown parameter type", ELOGL_3);
            } else if (valueType == ESPVT_255) {
                os::Printer::log(name, "unknown parameter value type", ELOGL_3);
            } else if (!arraySize) {
                os::Printer::log(name, "null array size", ELOGL_3);
            } else {
                const int offset = m_unk_30 - m_unk_2C;
                int capacity = m_unk_34 - m_unk_2C;
                const int size = offset + detail::SShaderParameterTypeInspection::ValueTypeSize[valueType];
                if (capacity < size) {
                    if (!capacity)
                        capacity = 1;
                    while (capacity < size)
                        capacity *= 2;
                    char *data = new char[capacity];
                    memcpy(data, m_unk_2C, offset);
                    memset(data + offset, 0, capacity - offset);
                    char *oldData = m_unk_2C;
                    m_unk_2C = data;
                    m_unk_34 = data + capacity;
                    delete[] oldData;
                }
                m_unk_30 = m_unk_2C + size;
                m_unk_39 = m_unk_38 && capacity == size;

                const SShaderParameterDef def(name, type, valueType, subID, arraySize, offset);
                id = insert(reinterpret_cast<const core::SSharedString &>(def.m_data).c_str(), def, false);
            }
        } else {
            os::Printer::log("Global parameter exists already", name, ELOGL_2);
        }
    }
    return id;
}

CGlobalMaterialParameterManager::~CGlobalMaterialParameterManager()
{
    delete[] m_unk_2C;
}

CGlobalMaterialParameterManager::CGlobalMaterialParameterManager(IVideoDriver *driver)
    : m_videoDriver(driver), m_unk_2C(0), m_unk_30(0), m_unk_34(0), m_unk_38(true), m_unk_39(true), m_unk_3A(true)
{
}

void CGlobalMaterialParameterManager::grabInternal(unsigned short id)
{
    ++m_entries[id].m_name->second.m_unk_0;
}

void CGlobalMaterialParameterManager::dropInternal(unsigned short id)
{
    --m_entries[id].m_name->second.m_unk_0;
}

}}
