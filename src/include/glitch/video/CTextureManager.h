#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/detail/texturemanager/STextureProperties.h"

namespace glitch { namespace video {
// size 0x7C
struct CTextureManager : glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::ITexture>, unsigned short, false, glitch::video::detail::texturemanager::STextureProperties, glitch::core::detail::sidedcollection::SValueTraits> {
    enum E_PLACE_HOLDER { EPH_0 = 0 }; // values seen in the code, names unknown
    struct SHasTextureName {
        explicit SHasTextureName(const CTextureManager *manager) : m_manager(manager) {}
        bool operator()(const char *name) const { return m_manager->getId(name) != 0xffff; }

        const CTextureManager *m_manager;
    };
    struct STextureLookup { // the texture of that name, or the name under which a new one can be added
        explicit STextureLookup(const char *name) : m_texture(), m_name(name) {}

        boost::intrusive_ptr<glitch::video::ITexture> m_texture;
        const char *m_name;
    };
    CTextureManager(glitch::video::IVideoDriver *); // 0x38820c
    ~CTextureManager(); // 0x389202
    HEADER_INLINE bool removeTexture(glitch::video::ITexture *); // 0x70f0
    HEADER_INLINE bool removeTexture(boost::intrusive_ptr<glitch::video::ITexture> &); // 0x7192
    BODY_INLINE int removeUnused() // 0x11442
    {
        clearPlaceHolders();
        return removeAll(0) & 0xffff;
    }
    boost::intrusive_ptr<glitch::video::IImageLoader> getImageLoader(glitch::io::IReadFile *) const; // 0x387f24
    void clearPlaceHolder(glitch::video::E_TEXTURE_TYPE, glitch::video::ITexture *); // 0x387ffa
    void clearPlaceHolders(); // 0x388024
    boost::intrusive_ptr<glitch::video::CImage> createImage(glitch::video::E_PIXEL_FORMAT, const glitch::core::dimension2di &); // 0x3880b4
    boost::intrusive_ptr<glitch::video::CImage> createImageFromFile(glitch::io::IReadFile *); // 0x3880fc
    boost::intrusive_ptr<glitch::video::CImage> createImageFromFile(const char *); // 0x388164
    void makeColorKeyTexture(const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::position2d<int>) const; // 0x3883f0
    boost::intrusive_ptr<glitch::video::ITexture> createTextureFromImage(const char *, const boost::intrusive_ptr<glitch::video::CImage> &, glitch::video::E_TEXTURE_LAYOUT); // 0x3885d4
    void clearDriverSpecificResources(); // 0x388b04
    STextureLookup getTexture(const char *, bool, glitch::core::SScopedProcessArray<char> &) const; // 0x388b9e
    boost::intrusive_ptr<glitch::video::ITexture> loadTextureFromFile(glitch::io::IReadFile *, const char *, glitch::video::E_PIXEL_FORMAT &, bool); // 0x388cb6
    unsigned short addTexture(const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_PIXEL_FORMAT, const char *); // 0x3893f0
    boost::intrusive_ptr<glitch::video::ITexture> addTexture(const char *, const glitch::video::STextureDesc &, bool); // 0x389488
    boost::intrusive_ptr<glitch::video::ITexture> addTexture(const glitch::core::dimension2di &, const char *, glitch::video::E_PIXEL_FORMAT, bool); // 0x3895a4
    glitch::video::ITexture *getPlaceHolder(glitch::video::CTextureManager::E_PLACE_HOLDER, glitch::video::E_TEXTURE_TYPE); // 0x389650
    boost::intrusive_ptr<glitch::video::ITexture> addTexture(const char *, const boost::intrusive_ptr<glitch::video::CImage> &, bool, glitch::video::E_TEXTURE_LAYOUT); // 0x389870
    boost::intrusive_ptr<glitch::video::ITexture> getTextureInternal(glitch::io::IReadFile *, const glitch::core::stringc &, bool); // 0x3899a0
    boost::intrusive_ptr<glitch::video::ITexture> getTexture(glitch::io::IReadFile *, const char *, bool); // 0x389b0a
    boost::intrusive_ptr<glitch::video::ITexture> getTexture(const char *, const char *); // 0x389c2a
    HEADER_INLINE void markTextureAsUnloadable(const boost::intrusive_ptr<glitch::video::ITexture> &); // 0x38a106
    HEADER_INLINE boost::intrusive_ptr<glitch::video::ITexture> findTexture(const char *) const; // 0x38a518
    HEADER_INLINE glitch::core::stringc getHashName(const char *) const; // 0x38a70a

    FORCE_INLINE bool getTextureCreationFlag(unsigned int flag) const { return (m_unk_74 & flag) != 0; }

    glitch::video::IVideoDriver *m_videoDriver; // +0x28
    boost::intrusive_ptr<glitch::io::IFileSystem> m_fileSystem; // +0x2C
    std::vector<boost::intrusive_ptr<glitch::video::IImageLoader>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::IImageLoader> > > m_unk_30; // +0x30
    std::vector<glitch::video::IImageWriter *, glitch::core::SAllocator<glitch::video::IImageWriter *> > m_unk_3C; // +0x3C
    glitch::video::ITexture *m_unk_48[2][4]; // +0x48
    std::vector<glitch::video::ITexture *> m_unk_68; // +0x68
    unsigned int m_unk_74; // +0x74
    unsigned int (*m_unk_78)(const char *); // +0x78
};
}}
SIZE_IS(glitch::video::CTextureManager, 0x7C);
AT(glitch::video::CTextureManager, m_videoDriver, 0x28);
AT(glitch::video::CTextureManager, m_unk_48, 0x48);
AT(glitch::video::CTextureManager, m_unk_78, 0x78);
