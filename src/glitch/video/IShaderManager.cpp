#define SIDED_COLLECTION_BODIES
#include "glitch/video/IShaderManager.h"
#include "glitch/video/IShader.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/detail/shadermanager/SShaderProperties.h"
#include "functions.h"
#include "globals.h"

glitch::video::IShaderManager::~IShaderManager()
{
}

bool glitch::video::IShaderManager::addShader(const boost::intrusive_ptr<glitch::video::IShader> &intrusive_ptr2)
{
    m_unk_4.insert(*reinterpret_cast<char **>(*reinterpret_cast<const int *>(&intrusive_ptr2) + 0xc), intrusive_ptr2, 0);
    return 1;
}

namespace glitch { namespace core { namespace detail {

template struct SIDedCollection<boost::intrusive_ptr<video::IShader>, unsigned short, false, video::detail::shadermanager::SShaderProperties, sidedcollection::SValueTraits>;

}}}

int glitch::video::IShaderManager::removeUnusedShaders()
{
    return m_unk_4.removeAll(0) & 0xffff;
}
