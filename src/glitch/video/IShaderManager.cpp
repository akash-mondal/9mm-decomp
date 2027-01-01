// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define SIDED_COLLECTION_BODIES
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/video/IShaderManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/video/CGenericBaker.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/shadermanager/SShaderProperties.h"
#include "glitch/core/detail/sidedcollection/SEmptyProperties.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ICodeShaderManager.h"
#include "glitch/video/IShaderCode.h"
#include "glitch/video/ITexture.h"
#include <algorithm>

namespace glitch { namespace core { namespace detail {

template struct SIDedCollection<boost::intrusive_ptr<video::IShader>, unsigned short, false, video::detail::shadermanager::SShaderProperties, sidedcollection::SValueTraits>;
// the "Invalid" objects of the other collections of the driver
template boost::intrusive_ptr<video::ITexture> SIDedCollection<boost::intrusive_ptr<video::ITexture>, unsigned short, false, video::detail::texturemanager::STextureProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::CMaterialRenderer> SIDedCollection<boost::intrusive_ptr<video::CMaterialRenderer>, unsigned short, false, video::detail::materialrenderermanager::SProperties, sidedcollection::SValueTraits>::Invalid;
template video::SShaderParameterDef SIDedCollection<video::SShaderParameterDef, unsigned short, false, video::detail::globalmaterialparametermanager::SPropeties, video::detail::globalmaterialparametermanager::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::IShaderCode> SIDedCollection<boost::intrusive_ptr<video::IShaderCode>, unsigned short, false, sidedcollection::SEmptyProperties, sidedcollection::SValueTraits>::Invalid;

}}}

namespace glitch { namespace video {

void IShaderManager::init(IVideoDriver *driver, bool addDefaultSearchPath)
{
    m_videoDriver = driver;
    const boost::intrusive_ptr<io::IFileSystem> fileSystem = driver->m_device->m_fileSystem;
    m_unk_3C = fileSystem->getWorkingDirectory();
    if (addDefaultSearchPath) {
        addShaderSearchPath(m_unk_3C.c_str(), false);
    }
}

void IShaderManager::addShaderSearchPath(const char *path, bool atFront)
{
    if (atFront) {
        if (std::find(m_unk_30.begin(), m_unk_30.end(), core::stringc(path)) == m_unk_30.end()) {
            m_unk_30.insert(m_unk_30.begin(), core::stringc(path));
        }
    } else {
        if (std::find(m_unk_30.rbegin(), m_unk_30.rend(), core::stringc(path)) == m_unk_30.rend()) {
            m_unk_30.push_back(core::stringc(path));
        }
    }
}

IShaderManager::~IShaderManager()
{
}

bool IShaderManager::addShader(const boost::intrusive_ptr<IShader> &shader)
{
    insert(shader->m_name.c_str(), shader, false);
    return true;
}

unsigned short IShaderManager::removeUnusedShaders()
{
    return removeAll(false);
}

IShaderManager::IShaderManager()
    : m_videoDriver(0), m_unk_3C("")
{
}

void IShaderManager::clearDriverSpecificResources()
{
    for (Names::const_iterator it = m_names.begin(), end = m_names.end(); it != end; ++it) {
        get(it->second.m_id)->releaseDriverSpecificResources();
    }
}

boost::intrusive_ptr<CGenericBaker> IShaderManager::createBatchBaker(const IShader *shader) const
{
    return new CGenericBaker(shader);
}

} }
