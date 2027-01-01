// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define SIDED_COLLECTION_BODIES
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/video/ICodeShaderManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SEmptyProperties.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/IShaderCode.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IShaderManager.h"
#include "glitch/video/ITexture.h"
#include <string.h>

namespace glitch { namespace core { namespace detail {

template struct SIDedCollection<boost::intrusive_ptr<video::IShaderCode>, unsigned short, false, sidedcollection::SEmptyProperties, sidedcollection::SValueTraits>;
// the "Invalid" objects of the other collections of the driver
template boost::intrusive_ptr<video::IShader> SIDedCollection<boost::intrusive_ptr<video::IShader>, unsigned short, false, video::detail::shadermanager::SShaderProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::ITexture> SIDedCollection<boost::intrusive_ptr<video::ITexture>, unsigned short, false, video::detail::texturemanager::STextureProperties, sidedcollection::SValueTraits>::Invalid;
template boost::intrusive_ptr<video::CMaterialRenderer> SIDedCollection<boost::intrusive_ptr<video::CMaterialRenderer>, unsigned short, false, video::detail::materialrenderermanager::SProperties, sidedcollection::SValueTraits>::Invalid;
template video::SShaderParameterDef SIDedCollection<video::SShaderParameterDef, unsigned short, false, video::detail::globalmaterialparametermanager::SPropeties, video::detail::globalmaterialparametermanager::SValueTraits>::Invalid;

}}}

namespace glitch { namespace video {

const int CONFIG_NOT_READ = -1;

ICodeShaderManager::~ICodeShaderManager()
{
    delete[] m_unk_68;
}

unsigned short ICodeShaderManager::removeUnusedShaders()
{
    const unsigned short removed = IShaderManager::removeUnusedShaders();
    m_unk_40.removeAll(false);
    return removed;
}

boost::intrusive_ptr<IShaderCode> ICodeShaderManager::getShaderCode(const char *name) const
{
    const unsigned short id = m_unk_40.getId(name);
    if (id != 0xffff) {
        return m_unk_40.get(id);
    }
    return 0;
}

ICodeShaderManager::ICodeShaderManager()
    : m_unk_68(0), m_unk_6C(CONFIG_NOT_READ)
{
}

void ICodeShaderManager::initAdditionalConfig(const char *name)
{
    static bool warnOnce = true;
    if (m_unk_6C != CONFIG_NOT_READ) {
        return;
    }
    boost::intrusive_ptr<io::IFileSystem> fileSystem = m_videoDriver->m_device->m_fileSystem;
    io::IReadFile *file = fileSystem->createAndOpenFile(name);
    if (file) {
        m_unk_6C = file->getSize();
        char *text = new char[m_unk_6C + 1];
        std::swap(text, m_unk_68);
        delete[] text;
        file->read(m_unk_68, m_unk_6C);
        file->drop();
        m_unk_68[m_unk_6C] = 0;
        for (char *it = m_unk_68, *end = m_unk_68 + m_unk_6C; it != end; ++it) {
            if (*it == '^') {
                *it = '\n';
            }
        }
    } else if (warnOnce) {
        os::Printer::logf(ELOGL_2, "%s not found; if you do not need one, create an empty one", name);
        warnOnce = false;
    }
}

char *ICodeShaderManager::makeShaderCodeName(const char *fileName, const char *entryPoint, const char *defines, unsigned int *length)
{
    if (!entryPoint) {
        entryPoint = "";
    }
    if (!defines) {
        defines = "";
    }
    return makeShaderCodeName(fileName, strlen(fileName), entryPoint, strlen(entryPoint), defines, strlen(defines), length);
}

char *ICodeShaderManager::makeShaderCodeName(const char *fileName, unsigned int fileNameLength, const char *entryPoint, unsigned int entryPointLength,
                                             const char *defines, unsigned int definesLength, unsigned int *length)
{
    core::SScopedEnableProcessBufferHeapExcess heapExcess(true);
    unsigned int total = fileNameLength + entryPointLength + definesLength;
    if (m_unk_68) {
        total += m_unk_6C;
    }
    char *name = static_cast<char *>(core::allocProcessBuffer(total + 1));
    strcpy(name, fileName);
    strcpy(name + fileNameLength, entryPoint);
    strcpy(name + fileNameLength + entryPointLength, defines);
    if (m_unk_68) {
        strcpy(name + fileNameLength + entryPointLength + definesLength, m_unk_68);
    }
    if (length) {
        *length = total;
    }
    return name;
}

} }
