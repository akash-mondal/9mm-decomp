#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIFontBitmap.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size 0x48
struct CGUIFont : glitch::gui::IGUIFontBitmap {
    struct SFontArea;
    // size about 0x10 (never allocated alone)
    struct SFontArea {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        unsigned int m_unk_C; // +0xC
    };
    virtual ~CGUIFont(); // slot +0x00 0x3050c0
    virtual void draw(const wchar_t *, const glitch::core::recti &, glitch::video::SColor, bool = false, bool = false, const glitch::core::recti * = 0); // slot +0x0C 0x304f62
    HEADER_INLINE virtual void draw(const char *, const glitch::core::recti &, glitch::video::SColor, bool = false, bool = false, const glitch::core::recti * = 0); // slot +0x10 0x3060a6
    HEADER_INLINE virtual void drawInTexture(const wchar_t *, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::recti, glitch::video::SColor, bool, bool); // slot +0x14 0x3060ac
    HEADER_INLINE virtual void drawInTexture(const char *, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::recti, glitch::video::SColor, bool, bool); // slot +0x18 0x3060b2
    virtual glitch::core::dimension2d<int> getDimension(const wchar_t *) const; // slot +0x1C 0x304ec6
    HEADER_INLINE virtual bool getDimension(const char *) const; // slot +0x20 0x3060d4
    virtual int getCharacterFromPos(const wchar_t *, int) const; // slot +0x24 0x304dec
    HEADER_INLINE virtual glitch::gui::EGUI_FONT_TYPE getType() const; // slot +0x28 0x3060be
    virtual void setKerningWidth(int); // slot +0x2C 0x304d70
    virtual void setKerningHeight(int); // slot +0x30 0x304d7e
    HEADER_INLINE virtual void setBorder(unsigned int, glitch::video::SColor); // slot +0x34 0x3060b8
    virtual int getKerningWidth(const wchar_t * = 0, const wchar_t * = 0) const; // slot +0x38 0x304e66
    virtual int getKerningHeight() const; // slot +0x3C 0x304d8c
    HEADER_INLINE virtual void setTracking(int); // slot +0x40 0x3060c6
    HEADER_INLINE virtual bool getTracking() const; // slot +0x44 0x3060cc
    virtual glitch::gui::IGUISpriteBank *getSpriteBank() const; // slot +0x48 0x304d98
    virtual unsigned int getSpriteNoFromChar(const wchar_t *) const; // slot +0x4C 0x304e3a

    CGUIFont(glitch::gui::IGUIEnvironment *, const char *); // 0x304c52
    void setMaxHeight(); // 0x304d12
    int getAreaFromCharacter(wchar_t) const; // 0x304da4
    void readPositions16bit(const boost::intrusive_ptr<glitch::video::CImage> &, int &); // 0x305182
    void readPositions32bit(const boost::intrusive_ptr<glitch::video::CImage> &, int &); // 0x305412
    bool loadTexture(const boost::intrusive_ptr<glitch::video::CImage> &, const char *); // 0x30569e
    bool load(const char *); // 0x305944
    bool load(glitch::io::IReadFile *); // 0x3059ae
    bool load(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *); // 0x305a2a

    std::vector<glitch::gui::CGUIFont::SFontArea, glitch::core::SAllocator<glitch::gui::CGUIFont::SFontArea> > m_unk_8; // +0x8
    std::map<wchar_t, int, std::less<wchar_t>, glitch::core::SAllocator<std::pair<const wchar_t, int> > > m_unk_14; // +0x14
    glitch::video::IVideoDriver *m_videoDriver; // +0x2C
    glitch::gui::IGUISpriteBank *m_spriteBank; // +0x30
    glitch::gui::IGUIEnvironment *m_iguiEnvironment; // +0x34
    unsigned int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_kerningWidth; // +0x40
    int m_kerningHeight; // +0x44
};
}}
SIZE_IS(glitch::gui::CGUIFont, 0x48);
AT(glitch::gui::CGUIFont, m_unk_8, 0x8);
AT(glitch::gui::CGUIFont, m_iguiEnvironment, 0x34);
AT(glitch::gui::CGUIFont, m_kerningHeight, 0x44);
SIZE_IS(glitch::gui::CGUIFont::SFontArea, 0x10); // estimated
AT(glitch::gui::CGUIFont::SFontArea, m_unk_0, 0x0);
AT(glitch::gui::CGUIFont::SFontArea, m_unk_C, 0xC);
