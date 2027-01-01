// glitch/video/CTextureManager.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define SIDED_COLLECTION_BODIES // this file creates the collection of the textures
#include "glitch/video/CTextureManager.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IDevice.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/createUniqueName.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/core/position2d.h"
#include "glitch/io/CZipReader.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/CImage.h"
#include "glitch/video/IImageLoader.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SMapTextureWrite.h"
#include "glitch/video/SScopedDriverOption.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/video/detail/texturemanager/STextureProperties.h"
#include "glitch/video/pixel_format/detail.h"
#include <algorithm>
#include <cctype>
#include <cstdio>

namespace std {
template<> template<>
inline boost::intrusive_ptr<glitch::video::IImageLoader> *__copy_backward<false, random_access_iterator_tag>::__copy_b<boost::intrusive_ptr<glitch::video::IImageLoader> *, boost::intrusive_ptr<glitch::video::IImageLoader> *>(boost::intrusive_ptr<glitch::video::IImageLoader> *first, boost::intrusive_ptr<glitch::video::IImageLoader> *last, boost::intrusive_ptr<glitch::video::IImageLoader> *result)
{
    for (ptrdiff_t n = last - first; n > 0; --n) {
        boost::intrusive_ptr<glitch::video::IImageLoader> &dst = *--result;
        dst = *--last;
    }
    return result;
}
}

template struct glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::ITexture>, unsigned short, false, glitch::video::detail::texturemanager::STextureProperties, glitch::core::detail::sidedcollection::SValueTraits>;

namespace glitch { namespace video {

namespace {

const char ZipSignature[] = { 'P', 'K', 3, 4 };

const char *PlaceHolderNames[] = { "glitch::texture-not-found", "glitch::texture-bind-failed" };

const SColor PlaceHolderColors[] = { SColor(255, 255, 0, 128), SColor(255, 55, 215, 55) };

inline const char *getName(E_TEXTURE_TYPE type)
{
    if (static_cast<short>(type) == 0xff)
        return "unknown";
    return getStringsInternal(static_cast<E_TEXTURE_TYPE *>(0))[type];
}

inline const char *getName(E_TEXTURE_LAYOUT layout)
{
    if (static_cast<short>(layout) == 0xff)
        return "unknown";
    return getStringsInternal(static_cast<E_TEXTURE_LAYOUT *>(0))[layout];
}

inline const char *getName(E_PIXEL_FORMAT format)
{
    if (static_cast<short>(format) == EPF_36)
        return "unknown";
    return getStringsInternal(static_cast<E_PIXEL_FORMAT *>(0))[format];
}

inline int log2(int value)
{
    int result = -1;
    while (value) {
        value >>= 1;
        ++result;
    }
    return result;
}

inline bool isPowerOfTwo(unsigned int value)
{
    return (value & (value - 1)) == 0;
}

inline E_PIXEL_FORMAT getFormat(const boost::intrusive_ptr<ITexture> &texture)
{
    return static_cast<E_PIXEL_FORMAT>((texture->m_unk_24 >> 4) & 0x3f);
}

}

SMapTextureWrite::~SMapTextureWrite()
{
    if (m_unk_4)
        m_texture->unmap();
}

core::stringc CTextureManager::getHashName(const char *name) const
{
    if (getTextureCreationFlag(8)) {
        io::IReadFile *file = m_fileSystem->createAndOpenFile(name);
        if (file) {
            core::stringc fileName(file->getFileName());
            file->drop();
            return fileName;
        }
        return name;
    }
    if (getTextureCreationFlag(4))
        return m_fileSystem->getAbsolutePath(name);
    return name;
}

boost::intrusive_ptr<ITexture> CTextureManager::findTexture(const char *name) const
{
    return get(getId(name));
}

void CTextureManager::markTextureAsUnloadable(const boost::intrusive_ptr<ITexture> &texture)
{
    ITexture *unloadable = texture.get();
    if (std::find(m_unk_68.begin(), m_unk_68.end(), unloadable) == m_unk_68.end())
        m_unk_68.push_back(unloadable);
}

DEFINED_IN_HEADER(
SMapTextureWrite::SMapTextureWrite(const boost::intrusive_ptr<ITexture> &texture, unsigned char level, E_TEXTURE_CUBE_MAP_FACE face, E_BUFFER_MAP_ACCESS access)
    : m_texture(texture), m_unk_4(texture ? texture->map(access, face, level) : 0)
{
}
)

boost::intrusive_ptr<ITexture> CTextureManager::getTexture(const char *fileName, const char *hashName)
{
    boost::intrusive_ptr<ITexture> texture;
    const core::stringc name = hashName ? core::stringc(hashName) : getHashName(fileName);
    texture = findTexture(name.c_str());
    if (!texture) {
        io::IReadFile *file = m_fileSystem->createAndOpenFile(fileName);
        if (file) {
            texture = getTextureInternal(file, name, false);
            file->drop();
        } else {
            os::Printer::log("Could not find texture file", fileName, ELOGL_3);
        }
    }
    return texture;
}

boost::intrusive_ptr<ITexture> CTextureManager::getTexture(io::IReadFile *file, const char *hashName, bool mipmaps)
{
    boost::intrusive_ptr<ITexture> texture;
    if (file) {
        const core::stringc name = hashName ? core::stringc(hashName) : getHashName(file->getFileName());
        texture = findTexture(name.c_str());
        if (!texture)
            texture = getTextureInternal(file, name, mipmaps);
    }
    return texture;
}

boost::intrusive_ptr<ITexture> CTextureManager::getTextureInternal(io::IReadFile *file, const core::stringc &name, bool mipmaps)
{
    unsigned int tag;
    file->read(&tag, 4);
    io::IReadFile *actualFile;
    const unsigned int zipTag = *reinterpret_cast<const unsigned int *>(ZipSignature);
    if (tag == zipTag) {
        file->seek(0, false);
        io::CZipReader reader(file, true, true, 0);
        actualFile = reader.openFile(file->getFileName());
    } else {
        file->seek(0, false);
        actualFile = file;
    }

    E_PIXEL_FORMAT format;
    boost::intrusive_ptr<ITexture> texture = loadTextureFromFile(actualFile, name.c_str(), format, mipmaps);
    if (texture) {
        os::Printer::log("Loaded texture", file->getFileName(), ELOGL_1);
        addTexture(texture, format, actualFile->getFileName());
    } else {
        os::Printer::log("Could not load texture", file->getFileName(), ELOGL_3);
    }

    if (file != actualFile)
        actualFile->drop();

    return texture;
}

boost::intrusive_ptr<ITexture> CTextureManager::addTexture(const char *name, const boost::intrusive_ptr<CImage> &image, bool mustBeNew, E_TEXTURE_LAYOUT layout)
{
    if (!image)
        return 0;

    core::SScopedProcessArray<char> uniqueName;
    STextureLookup lookup = getTexture(name, mustBeNew, uniqueName);
    if (!lookup.m_texture) {
        lookup.m_texture = createTextureFromImage(lookup.m_name, image, layout);
        if (lookup.m_texture) {
            addTexture(lookup.m_texture, image->m_unk_20, 0);
        }
    }
    return lookup.m_texture;
}

ITexture *CTextureManager::getPlaceHolder(E_PLACE_HOLDER placeHolder, E_TEXTURE_TYPE type)
{
    if (!m_unk_48[placeHolder][type]) {
        const ELOG_LEVEL logLevel = os::Printer::getLogLevel();
        os::Printer::setLogLevel(ELOGL_4);

        STextureDesc desc;
        desc.m_unk_0 = type;
        desc.m_unk_4 = EPF_R8_G8_B8_A8;

        char name[64];
        sprintf(name, "%s-%s", PlaceHolderNames[placeHolder], getName(type));
        for (char *c = name, *end = name + sizeof(name) - 1; c != end; ++c) {
            if (*c == ' ')
                *c = '-';
            else
                *c = tolower(*c);
        }

        const unsigned short previousCount = m_count;
        boost::intrusive_ptr<ITexture> texture = addTexture(name, desc, true);
        if (texture && m_count > previousCount) {
            const unsigned char faceCount = texture->getFaceCount();
            for (E_TEXTURE_CUBE_MAP_FACE face = ETCMF_0; face < faceCount; face = static_cast<E_TEXTURE_CUBE_MAP_FACE>(face + 1)) {
                SMapTextureWrite map(texture, 0, face, EBMA_4);
                *reinterpret_cast<SColor *>(map.m_unk_4) = PlaceHolderColors[placeHolder];
            }
            texture->setMinFilter(0);
            texture->setMagFilter(0);
        }

        os::Printer::setLogLevel(logLevel);
        m_unk_48[placeHolder][type] = texture.get();
    }
    return m_unk_48[placeHolder][type];
}

boost::intrusive_ptr<ITexture> CTextureManager::addTexture(const core::dimension2di &size, const char *name, E_PIXEL_FORMAT format, bool mustBeNew)
{
    STextureDesc desc;
    const int w = size.Width;
    desc.m_unk_14 = size.Height;
    desc.m_unk_10 = w;
    desc.m_unk_4 = format;
    desc.m_unk_1C = m_videoDriver->getOption(0x10);
    if (getTextureCreationFlag(0x20))
        desc.m_unk_C = 3;
    else if (getTextureCreationFlag(0x10))
        desc.m_unk_C = 1;
    return addTexture(name, desc, mustBeNew);
}

boost::intrusive_ptr<ITexture> CTextureManager::addTexture(const char *name, const STextureDesc &desc, bool mustBeNew)
{
    core::SScopedProcessArray<char> uniqueName;
    STextureLookup lookup = getTexture(name, mustBeNew, uniqueName);
    if (!lookup.m_texture) {
        lookup.m_texture = m_videoDriver->createTexture(lookup.m_name, desc);
        if (lookup.m_texture) {
            addTexture(lookup.m_texture, desc.m_unk_4, 0);
            if (desc.m_unk_1E)
                markTextureAsUnloadable(lookup.m_texture);
        }
    }
    return lookup.m_texture;
}

unsigned short CTextureManager::addTexture(const boost::intrusive_ptr<ITexture> &texture, E_PIXEL_FORMAT format, const char *path)
{
    unsigned short id = 0xffff;
    if (texture) {
        id = insert(texture->m_unk_8.c_str(), texture, false);
        if (id != 0xffff) {
            m_entries[id].m_name->second.m_unk_4 = format;
            if (path)
                m_entries[id].m_name->second.m_unk_0 = path;
        }
        texture->m_unk_28 = id;
    }
    return id;
}

CTextureManager::~CTextureManager()
{
    clearPlaceHolders();
    removeAll(false);
    for (unsigned int i = 0; i < m_unk_3C.size(); ++i)
        reinterpret_cast<IReferenceCounted *>(m_unk_3C[i])->drop();
}

boost::intrusive_ptr<ITexture> CTextureManager::loadTextureFromFile(io::IReadFile *file, const char *name, E_PIXEL_FORMAT &format, bool)
{
    boost::intrusive_ptr<ITexture> texture;
    boost::intrusive_ptr<IImageLoader> loader = getImageLoader(file);
    if (loader) {
        if (loader->hasTextureLoadInterface()) {
            STextureDesc desc;
            if (!loader->loadTextureHeader(file, desc)) {
                os::Printer::logf(ELOGL_3, "loading %s: corrupt header", file->getFileName());
                return 0;
            }
            format = desc.m_unk_4;

            const bool fileHasMipmaps = desc.m_unk_1C;
            const bool useMipmaps = fileHasMipmaps && getTextureCreationFlag(0x40);
            desc.m_unk_1C = m_videoDriver->getOption(0x10) || useMipmaps;
            if (getTextureCreationFlag(0x20))
                desc.m_unk_C = 3;
            else if (getTextureCreationFlag(0x10))
                desc.m_unk_C = 1;

            texture = m_videoDriver->createTexture(name, desc);
            desc.m_unk_1C = fileHasMipmaps;
            if (!texture)
                return 0;
            if (texture) {
                texture->setData(0, true, !useMipmaps);

                if (m_videoDriver->queryFeature(0x2000) && getTextureCreationFlag(2) && !getTextureCreationFlag(1)
                    && (!(pixel_format::detail::PFDTable[desc.m_unk_4].Flags & 8) || (texture->m_unk_2B & 2)
                        || (m_videoDriver->queryFeature(0x4000) && ((texture->m_unk_24 >> 2) & 3) == 1)
                        || (isPowerOfTwo(texture->m_unk_C.Width) && isPowerOfTwo(texture->m_unk_C.Height) && isPowerOfTwo(texture->m_unk_14)))) {
                    SScopedDriverOption option(m_videoDriver, static_cast<E_VIDEO_DRIVER_OPTION>(0x2000), false);
                    texture->bind(false);
                    option.restore();
                }

                if (!loader->loadTextureData(file, texture, desc)) {
                    os::Printer::logf(ELOGL_3, "loading %s: failed to load data", file->getFileName());
                    return 0;
                }

                if (texture->m_unk_2B & 8) {
                    if (texture->m_unk_18 && !getTextureCreationFlag(1))
                        texture->bind(true);
                } else if (getTextureCreationFlag(2)) {
                    texture->bind(!getTextureCreationFlag(1));
                }
            } else {
                return 0;
            }
        } else {
            boost::intrusive_ptr<CImage> image = loader->loadImage(file);
            if (image) {
                format = image->m_unk_20;
                texture = createTextureFromImage(name, image, ETL_LINEAR);
            }
        }
    }
    return texture;
}
CTextureManager::STextureLookup CTextureManager::getTexture(const char *name, bool mustBeNew, core::SScopedProcessArray<char> &uniqueName) const
{
    STextureLookup result(name);
    if (name) {
        result.m_texture = boost::intrusive_ptr<ITexture>(get(getId(name)));
        if (result.m_texture) {
            if (mustBeNew) {
                os::Printer::logf(ELOGL_1, "adding texture %s: name exists already", name);
            } else {
                uniqueName.reset(core::detail::createUniqueName(name, 0x3f7, SHasTextureName(this)));
                if (!uniqueName.get()) {
                    os::Printer::logf(ELOGL_3, "adding texture %s: Could not generate a unique name", name);
                } else {
                    result.m_texture = 0;
                    result.m_name = uniqueName.get();
                }
            }
        }
    }
    return result;
}

void CTextureManager::clearDriverSpecificResources()
{
    for (Names::const_iterator it = m_names.begin(), end = m_names.end(); it != end; ++it) {
        boost::intrusive_ptr<ITexture> texture = get(it->second.m_id);
        if (texture)
            texture->unbind();
    }
}

boost::intrusive_ptr<ITexture> CTextureManager::createTextureFromImage(const char *name, const boost::intrusive_ptr<CImage> &image, E_TEXTURE_LAYOUT layout)
{
    STextureDesc desc;
    desc.m_unk_4 = image->m_unk_20;
    const int imgWidth = image->m_unk_10.Width;
    const int imgHeight = image->m_unk_10.Height;
    desc.m_unk_14 = imgHeight;
    desc.m_unk_10 = imgWidth;

    const bool useMipmaps = image->m_unk_28 && getTextureCreationFlag(0x40);
    desc.m_unk_1C = m_videoDriver->getOption(0x10) || useMipmaps;
    if (getTextureCreationFlag(0x20))
        desc.m_unk_C = 3;
    else if (getTextureCreationFlag(0x10))
        desc.m_unk_C = 1;

    if (layout == ETL_LINEAR_UNIFORM_PITCH) {
        if (image->m_unk_28)
            os::Printer::logf(ELOGL_2, "adding texture %s: ignoring layout override %s (not supported when creating textures from images with mipmaps)", name, getName(layout));
        else
            desc.m_unk_8 = ETL_LINEAR_UNIFORM_PITCH;
    } else if (layout != ETL_LINEAR) {
        os::Printer::logf(ELOGL_2, "adding texture %s: ignoring layout override %s (not supported when creating textures from images)", name, getName(layout));
    }

    boost::intrusive_ptr<ITexture> texture = m_videoDriver->createTexture(name, desc);
    if (!texture)
        return 0;
        const int levelCount = std::max(log2(desc.m_unk_10), log2(desc.m_unk_14));
        bool onlyFirstLevel = true;
        if (levelCount == image->m_unk_24)
            onlyFirstLevel = !useMipmaps;
        unsigned char *const imageData = image->m_unk_8;

        if (imageData
            && !(getFormat(texture) == image->m_unk_20 && !getTextureCreationFlag(1) && getTextureCreationFlag(2)
                && pixel_format::computePitch(getFormat(texture), texture->m_unk_C.Width) == image->m_unk_18
                && (texture->m_unk_2A <= 1 || onlyFirstLevel || image->m_unk_1C == texture->getSizeInBytes()))) {
            unsigned char *data = new unsigned char[onlyFirstLevel ? texture->m_unk_1C[1] - texture->m_unk_1C[0] : texture->getSizeInBytes()];
            texture->setData(data, imageData != data, onlyFirstLevel);
            if (imageData != data) {
                if (getFormat(texture) != image->m_unk_20) {
                    os::Printer::logf(ELOGL_2, "adding texture %s: slow path pixel format conversion from %s to %s", name, getName(image->m_unk_20), getName(getFormat(texture)));
                } else if (!getTextureCreationFlag(1)
                    && (pixel_format::computePitch(getFormat(texture), texture->m_unk_C.Width) != image->m_unk_18
                        || (texture->m_unk_2A > 1 && texture->getSizeInBytes() != image->m_unk_1C))) {
                    os::Printer::logf(ELOGL_2, "adding texture %s: repacking", name);
                }

                unsigned char *const *mipmaps = image->m_unk_C;
                core::dimension2di size = texture->getSize();
                unsigned char count = 1;
                if (!onlyFirstLevel)
                    count = texture->m_unk_2A;
                for (unsigned char level = 0; level != count; ++level) {
                    SMapTextureWrite map(texture, level, ETCMF_0, EBMA_4);
                    const void *source = imageData;
                    if (level)
                        source = mipmaps[level - 1];
                    if (!pixel_format::convert(image->m_unk_20, source, 0, getFormat(texture), reinterpret_cast<void *>(map.m_unk_4), texture->getPitch(level), size.Width, size.Height, false))
                        return 0;
                    size.Width = std::max(size.Width >> 1, 1);
                    size.Height = std::max(size.Height >> 1, 1);
                }
            }
        } else {
            texture->setData(imageData, false, onlyFirstLevel);
        }

        if (getTextureCreationFlag(2))
            texture->bind(!getTextureCreationFlag(1));
        return texture;
}

void CTextureManager::makeColorKeyTexture(const boost::intrusive_ptr<ITexture> &texture, core::position2d<int> position) const
{
    if (!texture)
        return;

    if (getFormat(texture) != EPF_A1_R5_G5_B5 && getFormat(texture) != EPF_A8_R8_G8_B8) {
        os::Printer::log("Error: Unsupported texture color format for making color key channel.", ELOGL_3);
        return;
    }

    SMapTextureWrite map(texture, 0, ETCMF_0, EBMA_4);
    void *data = reinterpret_cast<void *>(map.m_unk_4);
    if (!data) {
        os::Printer::log("Could not lock texture for making color key channel.", ELOGL_3);
        return;
    }

    const ITexture *const target = texture.get();
    if (getFormat(texture) == EPF_A1_R5_G5_B5) {
        const unsigned int pitch = static_cast<unsigned int>(pixel_format::computePitch(EPF_A1_R5_G5_B5, target->m_unk_C.Width)) / sizeof(unsigned short);
        unsigned short *pixels = static_cast<unsigned short *>(data);
        const unsigned short key = pixels[position.Y * target->m_unk_C.Width + position.X] | 0x8000;
        const unsigned int stride = pitch * sizeof(unsigned short);
        for (int y = 0; y < target->m_unk_C.Height; ++y) {
            unsigned short *pixel = pixels;
            for (unsigned int x = 0; x != pitch; ++x) {
                const unsigned short value = *pixel | 0x8000;
                *pixel++ = value == key ? 0 : value;
            }
            pixels = reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(pixels) + stride);
        }
    } else {
        const unsigned int pitch = static_cast<unsigned int>(pixel_format::computePitch(getFormat(texture), target->m_unk_C.Width)) / sizeof(unsigned int);
        const unsigned int alphaMask = pixel_format::detail::PFDTable[EPF_A8_R8_G8_B8].Masks[3];
        unsigned int *pixels = static_cast<unsigned int *>(data);
        const unsigned int key = pixels[position.Y * target->m_unk_C.Width + position.X] | alphaMask;
        unsigned int *pixel = pixels;
        for (int y = 0; y < target->m_unk_C.Height; ++y) {
            for (unsigned int x = 0; x != pitch; ++x) {
                const unsigned int value = *pixel | alphaMask;
                *pixel++ = value == key ? 0 : value;
            }
            pixels += pitch;
            pixel = pixels;
        }
    }
}

CTextureManager::CTextureManager(IVideoDriver *driver)
    : m_videoDriver(driver)
    , m_fileSystem(driver->m_device->m_fileSystem)
    , m_unk_74(0x42)
    , m_unk_78(0)
{
    std::memset(m_unk_48, 0, sizeof(m_unk_48));
    m_unk_30.push_back(createImageLoaderBMP());
    m_unk_30.push_back(createImageLoaderTGA());
    m_unk_30.push_back(createImageLoaderPNG());
    m_unk_30.push_back(createImageLoaderPVR(driver));
}

boost::intrusive_ptr<CImage> CTextureManager::createImageFromFile(const char *fileName)
{
    boost::intrusive_ptr<CImage> image;
    if (fileName) {
        io::IReadFile *file = m_fileSystem->createAndOpenFile(fileName);
        if (file) {
            image = createImageFromFile(file);
            file->drop();
        } else {
            os::Printer::log("Could not open file of image", fileName, ELOGL_2);
        }
    }
    return image;
}

boost::intrusive_ptr<CImage> CTextureManager::createImageFromFile(io::IReadFile *file)
{
    boost::intrusive_ptr<IImageLoader> loader = getImageLoader(file);
    if (loader)
        return loader->loadImage(file);
    return 0;
}

boost::intrusive_ptr<CImage> CTextureManager::createImage(E_PIXEL_FORMAT format, const core::dimension2di &size)
{
    return new CImage(format, size);
}

void CTextureManager::clearPlaceHolders()
{
    for (ITexture **it = m_unk_48[0], **end = m_unk_48[2]; it != end; ++it) {
        if (*it && (*it)->m_refCounter == 1)
            *it = 0;
    }
}

void CTextureManager::clearPlaceHolder(E_TEXTURE_TYPE type, ITexture *texture)
{
    if (m_unk_48[0][type] == texture)
        m_unk_48[0][type] = 0;
    if (m_unk_48[1][type] == texture)
        m_unk_48[1][type] = 0;
}

boost::intrusive_ptr<IImageLoader> CTextureManager::getImageLoader(io::IReadFile *file) const
{
    if (file) {
        typedef std::vector<boost::intrusive_ptr<IImageLoader>, core::SAllocator<boost::intrusive_ptr<IImageLoader> > >::const_iterator Iterator;
        const long position = file->getPos();
        for (Iterator it = m_unk_30.begin(), end = m_unk_30.end(); it != end; ++it) {
            const bool loadable = (*it)->isALoadableFileFormat(file);
            file->seek(position, false);
            if (loadable)
                return *it;
        }
        for (Iterator it = m_unk_30.begin(), end = m_unk_30.end(); it != end; ++it) {
            if ((*it)->isALoadableFileExtension(file->getFileName()))
                return *it;
        }
    }
    return 0;
}

}}
