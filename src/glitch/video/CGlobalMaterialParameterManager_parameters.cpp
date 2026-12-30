// glitch/video/CGlobalMaterialParameterManager.cpp: the parameter functions that stood in this file
#define SIDED_COLLECTION_BODIES
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/detail/IMaterialParametersImpl.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"

namespace glitch { namespace core { namespace detail {

typedef SIDedCollection<video::SShaderParameterDef, unsigned short, false, video::detail::globalmaterialparametermanager::SPropeties, video::detail::globalmaterialparametermanager::SValueTraits> GlobalParameterCollection;
template video::SShaderParameterDef GlobalParameterCollection::Invalid;
template GlobalParameterCollection::~SIDedCollection();
template unsigned short GlobalParameterCollection::getId(const char *) const;
template unsigned short GlobalParameterCollection::insert(const char *, const video::SShaderParameterDef &, bool);

}}}

namespace glitch { namespace video { namespace detail {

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

}}}
