// glitch/video/CTextureManager_m1.cpp
#define SIDED_COLLECTION_BODIES
#include "glitch/video/CTextureManager.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IImageLoader.h"
#include "glitch/video/CImage.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/video/SMapTextureWrite.h"
#include "glitch/video/SScopedDriverOption.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/CZipReader.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/detail/texturemanager/STextureProperties.h"
#include "glitch/os/Printer.h"
#include "glitch/core/position2d.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/IDevice.h"
#include <cstdio>

struct SFormatTableEntry {
    unsigned int flags;
    unsigned int pad[9];
};

extern "C" const SFormatTableEntry *g_00514238;
extern "C" const char *g_005505a0[];
extern "C" unsigned int g_0055c6fd[];
extern "C" unsigned int g_00495950;
extern "C" int fn_00444f92(int);

namespace glitch { namespace video {

extern CImageLoaderBMP *createImageLoaderBMP();
extern CImageLoaderTGA *createImageLoaderTGA();
extern CImageLoaderPng *createImageLoaderPNG();
extern CImageLoaderPVR *createImageLoaderPVR(IVideoDriver *);
extern const char **getStringsInternal(E_TEXTURE_TYPE *);

namespace pixel_format {
extern unsigned int computePitch(E_PIXEL_FORMAT, unsigned int);
}

CTextureManager::CTextureManager(IVideoDriver *driver)
    : m_videoDriver(driver)
    , m_fileSystem(driver->m_device->m_fileSystem)
    , m_unk_74(0x42)
    , m_unk_78(0)
{
    std::memset(m_unk_48, 0, sizeof(m_unk_48));
    m_unk_30.push_back(boost::intrusive_ptr<IImageLoader>(reinterpret_cast<IImageLoader *>(createImageLoaderBMP())));
    m_unk_30.push_back(boost::intrusive_ptr<IImageLoader>(reinterpret_cast<IImageLoader *>(createImageLoaderTGA())));
    m_unk_30.push_back(boost::intrusive_ptr<IImageLoader>(reinterpret_cast<IImageLoader *>(createImageLoaderPNG())));
    m_unk_30.push_back(boost::intrusive_ptr<IImageLoader>(reinterpret_cast<IImageLoader *>(createImageLoaderPVR(driver))));
}

void CTextureManager::makeColorKeyTexture(const boost::intrusive_ptr<ITexture> &texture, core::position2d<int> colorKeyPixelPos) const
{
    if (!texture)
        return;

    E_PIXEL_FORMAT format = static_cast<E_PIXEL_FORMAT>((texture->m_unk_24 >> 4) & 0x3f);
    if (format == static_cast<E_PIXEL_FORMAT>(8) || format == static_cast<E_PIXEL_FORMAT>(0xc)) {
        SMapTextureWrite map(texture, 0, static_cast<E_TEXTURE_CUBE_MAP_FACE>(0), static_cast<E_BUFFER_MAP_ACCESS>(4));
        void *data = reinterpret_cast<void *>(map.m_unk_4);
        if (data) {
            ITexture *tex = texture.get();
            E_PIXEL_FORMAT fmt = static_cast<E_PIXEL_FORMAT>((tex->m_unk_24 >> 4) & 0x3f);
            if (fmt == static_cast<E_PIXEL_FORMAT>(8)) {
                unsigned int pitch = pixel_format::computePitch(static_cast<E_PIXEL_FORMAT>(8), tex->m_unk_C.Width) >> 1;
                unsigned short *pixels = static_cast<unsigned short *>(data);
                unsigned short key = pixels[tex->m_unk_C.Width * colorKeyPixelPos.Y + colorKeyPixelPos.X] | 0x8000;
                for (int y = 0; y < tex->m_unk_C.Height; ++y) {
                    unsigned short *row = pixels;
                    for (unsigned int x = 0; x != pitch; ++x) {
                        unsigned short p = row[x] | 0x8000;
                        if (p == key)
                            p = 0;
                        row[x] = p;
                    }
                    pixels += pitch;
                }
            } else {
                unsigned int pitch = pixel_format::computePitch(fmt, tex->m_unk_C.Width) >> 2;
                unsigned int alphaMask = *reinterpret_cast<const unsigned int *>(reinterpret_cast<const unsigned char *>(g_00514238) + 0x1f0);
                unsigned int *pixels = static_cast<unsigned int *>(data);
                unsigned int key = alphaMask | pixels[tex->m_unk_C.Width * colorKeyPixelPos.Y + colorKeyPixelPos.X];
                for (int y = 0; y < tex->m_unk_C.Height; ++y) {
                    unsigned int *row = pixels;
                    for (unsigned int x = 0; x != pitch; ++x) {
                        unsigned int p = alphaMask | row[x];
                        if (p == key)
                            p = 0;
                        row[x] = p;
                    }
                    pixels += pitch;
                }
            }
        } else {
            os::Printer::log("Could not lock texture for making color key channel.", static_cast<ELOG_LEVEL>(3));
        }
    } else {
        os::Printer::log("Error: Unsupported texture color format for making color key channel.", static_cast<ELOG_LEVEL>(3));
    }
}

boost::intrusive_ptr<ITexture> CTextureManager::loadTextureFromFile(io::IReadFile *file, const char *name, E_PIXEL_FORMAT &outFormat, bool)
{
    boost::intrusive_ptr<ITexture> texture;
    boost::intrusive_ptr<IImageLoader> loader = getImageLoader(file);
    if (!loader)
        return texture;

    if (!loader->hasTextureLoadInterface()) {
        boost::intrusive_ptr<CImage> image = loader->loadImage(file);
        if (image) {
            outFormat = static_cast<E_PIXEL_FORMAT>(image->m_unk_20);
            texture = createTextureFromImage(name, image, static_cast<E_TEXTURE_LAYOUT>(0));
        }
        return texture;
    }

    STextureDesc desc;
    desc.m_unk_0 = 0;
    desc.m_unk_4 = static_cast<E_PIXEL_FORMAT>(0xc);
    desc.m_unk_8 = 0;
    desc.m_unk_C = 0;
    desc.m_unk_10 = 1;
    desc.m_unk_14 = 1;
    desc.m_unk_18 = 1;
    desc.m_unk_1C = false;
    desc.m_unk_1D = false;
    desc.m_unk_1E = false;

    if (!loader->loadTextureHeader(file, desc)) {
        reinterpret_cast<os::Printer *>(0)->logf(static_cast<ELOG_LEVEL>(3), "loading %s: corrupt header", file->getFileName());
        return boost::intrusive_ptr<ITexture>();
    }

    outFormat = desc.m_unk_4;
    bool origMipmaps = desc.m_unk_1C;
    bool useMipmaps = origMipmaps ? ((m_unk_74 & 0x40) != 0) : false;

    desc.m_unk_1C = true;
    if (!(*reinterpret_cast<unsigned char *>(&m_videoDriver->m_unk_60) & 0x10))
        desc.m_unk_1C = useMipmaps;

    if (m_unk_74 & 0x20)
        desc.m_unk_C = 3;
    else if (m_unk_74 & 0x10)
        desc.m_unk_C = 1;

    texture = m_videoDriver->createTexture(name, desc);
    desc.m_unk_1C = origMipmaps;

    if (!texture)
        return boost::intrusive_ptr<ITexture>();

    texture->setData(0, true, !useMipmaps);

    IVideoDriver *driver = m_videoDriver;
    if (((reinterpret_cast<unsigned char *>(&driver->m_unk_74)[1] & 0x20) != 0)
        && ((m_unk_74 & 2) != 0)
        && ((m_unk_74 & 1) == 0)) {
        bool cond = ((g_00514238[desc.m_unk_4].flags & 8) == 0)
            || (texture->m_unk_2B & 2) != 0
            || (((reinterpret_cast<unsigned char *>(&driver->m_unk_74)[1] & 0x40) != 0)
                && (((texture->m_unk_24 >> 2) & 3) == 1))
            || (((texture->m_unk_C.Width & (texture->m_unk_C.Width - 1)) == 0)
                && ((texture->m_unk_C.Height & (texture->m_unk_C.Height - 1)) == 0)
                && ((texture->m_unk_14 & (texture->m_unk_14 - 1)) == 0));
        if (cond) {
            SScopedDriverOption opt(driver, static_cast<E_VIDEO_DRIVER_OPTION>(0x2000), false);
            texture->bind(false);
        }
    }

    if (!loader->loadTextureData(file, texture, desc)) {
        reinterpret_cast<os::Printer *>(0)->logf(static_cast<ELOG_LEVEL>(3), "loading %s: failed to load data", file->getFileName());
        return boost::intrusive_ptr<ITexture>();
    }

    if (texture->m_unk_2B & 8) {
        if (texture->m_unk_18 && !(m_unk_74 & 1))
            texture->bind(true);
    } else if (m_unk_74 & 2) {
        texture->bind((m_unk_74 & 1) == 0);
    }

    return texture;
}

int CTextureManager::getPlaceHolder(E_PLACE_HOLDER placeholder, E_TEXTURE_TYPE type)
{
    int index = static_cast<int>(type) + static_cast<int>(placeholder) * 4;
    if (!m_unk_48[index]) {
        ELOG_LEVEL oldLevel = os::Printer::getLogLevel();
        os::Printer::setLogLevel(static_cast<ELOG_LEVEL>(4));

        STextureDesc desc;
        desc.m_unk_8 = 0;
        desc.m_unk_C = 0;
        desc.m_unk_10 = 1;
        desc.m_unk_14 = 1;
        desc.m_unk_18 = 1;
        desc.m_unk_1C = false;
        desc.m_unk_1D = false;
        desc.m_unk_1E = false;
        desc.m_unk_0 = static_cast<int>(type);
        desc.m_unk_4 = static_cast<E_PIXEL_FORMAT>(0xe);

        const char *typeName = (static_cast<short>(type) != 0xff)
            ? getStringsInternal(0)[type]
            : "unknown";

        char name[64];
        std::sprintf(name, "%s-%s", g_005505a0[placeholder], typeName);
        for (int i = 0; i < 64; ++i) {
            if (name[i] == ' ')
                name[i] = '-';
            else
                name[i] = static_cast<char>(fn_00444f92(name[i]));
        }

        unsigned short prevCount = *reinterpret_cast<unsigned short *>(m_count);
        boost::intrusive_ptr<ITexture> texture = addTexture(name, desc, true);
        if (texture && prevCount < *reinterpret_cast<unsigned short *>(m_count)) {
            int faceCount = ((texture->m_unk_24 & 3) == 2) ? 6 : 1;
            for (int face = 0; face < faceCount; ++face) {
                SMapTextureWrite map(texture, 0, static_cast<E_TEXTURE_CUBE_MAP_FACE>(face), static_cast<E_BUFFER_MAP_ACCESS>(4));
                *reinterpret_cast<unsigned int *>(map.m_unk_4) = g_0055c6fd[placeholder];
            }
            if (texture->m_unk_24 & 0x7000u) {
                texture->m_unk_24 &= 0xffff8fffu;
                texture->m_unk_2C |= 4;
            }
            if (texture->m_unk_24 & 0x38000u) {
                texture->m_unk_24 &= 0xfffc7fffu;
                texture->m_unk_2C |= 8;
            }
        }

        os::Printer::setLogLevel(oldLevel);
        m_unk_48[index] = reinterpret_cast<int>(texture.get());
    }
    return m_unk_48[index];
}

boost::intrusive_ptr<ITexture> CTextureManager::getTextureInternal(io::IReadFile *file, const core::stringc &name, bool mipmaps)
{
    unsigned int tag;
    file->read(&tag, 4);
    io::IReadFile *actualFile;
    if (tag == g_00495950) {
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
        os::Printer::log("Loaded texture", file->getFileName(), static_cast<ELOG_LEVEL>(1));
        addTexture(texture, format, actualFile->getFileName());
    } else {
        os::Printer::log("Could not load texture", file->getFileName(), static_cast<ELOG_LEVEL>(3));
    }

    if (actualFile != file)
        actualFile->drop();

    return texture;
}

}}

namespace glitch { namespace core { namespace detail {

template struct SIDedCollection<boost::intrusive_ptr<video::ITexture>, unsigned short, false, video::detail::texturemanager::STextureProperties, sidedcollection::SValueTraits>;

}}}
