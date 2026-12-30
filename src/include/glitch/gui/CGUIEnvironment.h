#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"

namespace glitch { namespace gui {
// size 0x124
struct CGUIEnvironment : glitch::gui::IGUIEnvironment, glitch::gui::IGUIElement {
    struct SFont;
    struct SSpriteBank;
    // size about 0x8 (never allocated alone)
    struct SFont {
        bool operator<(const SFont &other) const { return m_unk_0 < other.m_unk_0; }

        glitch::core::stringc m_unk_0; // +0x0
        int m_unk_4; // +0x4
    };
    // size about 0x8 (never allocated alone)
    struct SSpriteBank {
        bool operator<(const SSpriteBank &other) const { return m_unk_0 < other.m_unk_0; }

        glitch::core::stringc m_unk_0; // +0x0
        glitch::IReferenceCounted *m_referenceCounted; // +0x4
    };
    virtual ~CGUIEnvironment(); // slot +0x00 0x300cfa
    virtual void drawAll(); // slot +0x0C 0x300604
    virtual bool setFocus(glitch::gui::IGUIElement *); // slot +0x10 0x2ffbd4
    virtual glitch::gui::IGUIElement *getFocus() const; // slot +0x14 0x2fe822
    virtual bool removeFocus(glitch::gui::IGUIElement *); // slot +0x18 0x2fe830
    virtual bool hasFocus(glitch::gui::IGUIElement *) const; // slot +0x1C 0x2fe8a4
    virtual glitch::video::IVideoDriver *getVideoDriver() const; // slot +0x20 0x2fe8bc
    virtual glitch::io::IFileSystem **getFileSystem() const; // slot +0x24 0x2fe8ca
    virtual glitch::IOSOperator *getOSOperator() const; // slot +0x28 0x2fe8d8
    virtual void clear(); // slot +0x2C 0x2feb42
    virtual bool postEventFromUser(const glitch::SEvent &); // slot +0x30 0x2ffaca
    virtual void setUserEventReceiver(glitch::IEventReceiver *); // slot +0x34 0x2fe938
    virtual glitch::gui::IGUISkin *getSkin() const; // slot +0x38 0x2fe94a
    virtual void setSkin(glitch::gui::IGUISkin *); // slot +0x3C 0x2fe958
    virtual glitch::gui::CGUISkin *createSkin(glitch::gui::EGUI_SKIN_TYPE); // slot +0x40 0x2ff186
    virtual glitch::gui::IGUIElement *getElementById(int, glitch::gui::IGUIElement *); // slot +0x44 0x2ffee0
    virtual glitch::gui::IGUIElement *getElementByName(const char *, glitch::gui::IGUIElement *); // slot +0x48 0x2ffe60
    virtual glitch::gui::CGUIFont *getFont(const char *); // slot +0x4C 0x30127e
    virtual bool getTTFont(const char *, unsigned int); // slot +0x50 0x2fe9be
    virtual bool getTTFont(glitch::io::IReadFile *, unsigned int); // slot +0x54 0x2fe9c6
    virtual bool removeTTFont(const char *, unsigned int); // slot +0x58 0x2fe9d8
    virtual bool removeTTFont(glitch::io::IReadFile *, unsigned int); // slot +0x5C 0x2fe9ec
    virtual bool removeTTFontFace(const char *); // slot +0x60 0x2fe9ce
    virtual bool removeTTFontFace(glitch::io::IReadFile *); // slot +0x64 0x2fe9e2
    virtual glitch::gui::IGUIFont *getBuiltInFont() const; // slot +0x68 0x2fec6a
    virtual glitch::gui::IGUISpriteBank *getSpriteBank(const char *); // slot +0x6C 0x3009c0
    virtual glitch::gui::IGUISpriteBank *addEmptySpriteBank(const char *); // slot +0x70 0x301680
    virtual glitch::gui::IGUIElement *getRootGUIElement(); // slot +0x74 0x2fe9f6
    virtual glitch::gui::CGUIButton *addButton(const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *, const wchar_t *); // slot +0x78 0x2ff0da
    virtual glitch::gui::CGUIWindow *addWindow(const glitch::core::recti &, bool, const wchar_t *, glitch::gui::IGUIElement *, int); // slot +0x7C 0x2ff9f8
    virtual glitch::gui::CGUIModalScreen *addModalScreen(glitch::gui::IGUIElement *); // slot +0x80 0x2fef32
    virtual glitch::gui::CGUIMessageBox *addMessageBox(const wchar_t *, const wchar_t *, bool, int, glitch::gui::IGUIElement *, int); // slot +0x84 0x3004c8
    virtual glitch::gui::CGUIScrollBar *addScrollBar(bool, const glitch::core::recti &, glitch::gui::IGUIElement *, int); // slot +0x88 0x2ff960
    virtual glitch::gui::CGUIImage *addImage(const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::position2d<int>, bool, glitch::gui::IGUIElement *, int, const wchar_t *); // slot +0x8C 0x3003f4
    virtual glitch::gui::CGUIImage *addImage(const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *); // slot +0x90 0x2ff82a
    virtual glitch::gui::CGUICheckBox *addCheckBox(bool, const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *); // slot +0x94 0x2ff6f8
    virtual glitch::gui::CGUIListBox *addListBox(const glitch::core::recti &, glitch::gui::IGUIElement *, int, bool); // slot +0x98 0x2ff5e2
    virtual glitch::gui::CGUIMeshViewer *addMeshViewer(const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *); // slot +0x9C 0x2ff794
    virtual glitch::gui::CGUIFileOpenDialog *addFileOpenDialog(const wchar_t *, bool, glitch::gui::IGUIElement *, int); // slot +0xA0 0x2ff036
    virtual glitch::gui::CGUIColorSelectDialog *addColorSelectDialog(const wchar_t *, bool, glitch::gui::IGUIElement *, int); // slot +0xA4 0x2fef92
    virtual glitch::gui::CGUIStaticText *addStaticText(const wchar_t *, const glitch::core::recti &, bool, bool, glitch::gui::IGUIElement *, int, bool); // slot +0xA8 0x2fee8e
    virtual glitch::gui::CGUIEditBox *addEditBox(const wchar_t *, const glitch::core::recti &, bool, glitch::gui::IGUIElement *, int); // slot +0xAC 0x2fee12
    virtual glitch::gui::CGUISpinBox *addSpinBox(const wchar_t *, const glitch::core::recti &, glitch::gui::IGUIElement *, int); // slot +0xB0 0x2feda4
    virtual glitch::gui::CGUIInOutFader *addInOutFader(const glitch::core::recti *, glitch::gui::IGUIElement *, int); // slot +0xB4 0x3006b4
    virtual glitch::gui::CGUITabControl *addTabControl(const glitch::core::recti &, glitch::gui::IGUIElement *, bool, bool, int); // slot +0xB8 0x2fed20
    virtual glitch::gui::CGUITab *addTab(const glitch::core::recti &, glitch::gui::IGUIElement *, int); // slot +0xBC 0x2fecb2
    virtual glitch::gui::CGUIContextMenu *addContextMenu(const glitch::core::recti &, glitch::gui::IGUIElement *, int); // slot +0xC0 0x2ff552
    virtual glitch::gui::CGUIMenu *addMenu(glitch::gui::IGUIElement *, int); // slot +0xC4 0x2fffd4
    virtual glitch::gui::CGUIToolBar *addToolBar(glitch::gui::IGUIElement *, int); // slot +0xC8 0x2fff52
    virtual glitch::gui::CGUIComboBox *addComboBox(const glitch::core::recti &, glitch::gui::IGUIElement *, int); // slot +0xCC 0x2ff4d2
    virtual glitch::gui::CGUITable *addTable(const glitch::core::recti &, glitch::gui::IGUIElement *, int, bool); // slot +0xD0 0x2ff8c0
    virtual glitch::gui::IGUIElementFactory *getDefaultGUIElementFactory() const; // slot +0xD4 0x2fe9a0
    virtual void registerGUIElementFactory(glitch::gui::IGUIElementFactory *); // slot +0xD8 0x2fec88
    virtual unsigned int getRegisteredGUIElementFactoryCount() const; // slot +0xDC 0x3000de
    virtual glitch::gui::IGUIElementFactory *getGUIElementFactory(unsigned int) const; // slot +0xE0 0x3000b4
    virtual glitch::gui::IGUIElement *addGUIElement(const char *, glitch::gui::IGUIElement *); // slot +0xE4 0x30005a
    virtual bool saveGUI(const char *, glitch::gui::IGUIElement *); // slot +0xE8 0x2feae8
    virtual bool saveGUI(glitch::io::IWriteFile *, glitch::gui::IGUIElement *); // slot +0xEC 0x2ff45c
    virtual bool loadGUI(const char *, glitch::gui::IGUIElement *); // slot +0xF0 0x2ff3e4
    virtual bool loadGUI(glitch::io::IReadFile *, glitch::gui::IGUIElement *); // slot +0xF4 0x2ff348
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0xF8 0x2febde
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0xFC 0x2ffd40
    virtual void writeGUIElement(glitch::io::IXMLWriter *, glitch::gui::IGUIElement *); // slot +0x100 0x300764
    virtual void readGUIElement(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::gui::IGUIElement *); // slot +0x104 0x301722
    virtual bool onEvent(const glitch::SEvent &); // slot +0x108 0x2fe8f0
    virtual void OnPostRender(unsigned int); // slot +0x10C 0x300100

    CGUIEnvironment(const boost::intrusive_ptr<glitch::io::IFileSystem> &, glitch::video::IVideoDriver *, glitch::IOSOperator *); // 0x301020
    glitch::gui::IGUIElement *getNextElement(bool, bool); // 0x2fea02
    void updateHoveredElement(glitch::core::position2d<int>); // 0x2ff21e
    void loadBuiltInFont(); // 0x300ee8

    int m_unk_C0; // +0xC0
    int m_unk_C8; // +0xC8
    glitch::gui::CGUIStaticText *m_cguiStaticText; // +0xCC
    std::vector<glitch::gui::IGUIElementFactory *, glitch::core::SAllocator<glitch::gui::IGUIElementFactory *> > m_unk_D0; // +0xD0
    std::vector<glitch::gui::CGUIEnvironment::SFont, glitch::core::SAllocator<glitch::gui::CGUIEnvironment::SFont> > m_unk_DC; // +0xDC
    std::vector<glitch::gui::CGUIEnvironment::SSpriteBank, glitch::core::SAllocator<glitch::gui::CGUIEnvironment::SSpriteBank> > m_unk_E8; // +0xE8
    glitch::video::IVideoDriver *m_videoDriver; // +0xF4
    glitch::gui::IGUIElement *m_unk_F8; // +0xF8
    glitch::gui::IGUIElement *m_focus; // +0xFC
    int m_unk_100; // +0x100
    int m_unk_104; // +0x104
    glitch::gui::IGUISkin *m_skin; // +0x108
    boost::intrusive_ptr<glitch::io::IFileSystem> m_fileSystem; // +0x10C
    glitch::IEventReceiver *m_userEventReceiver; // +0x110
    glitch::IOSOperator *m_osOperator; // +0x114
};
}}
SIZE_IS(glitch::gui::CGUIEnvironment, 0x124);
AT(glitch::gui::CGUIEnvironment, m_unk_C8, 0xC8);
AT(glitch::gui::CGUIEnvironment, m_focus, 0xFC);
AT(glitch::gui::CGUIEnvironment, m_osOperator, 0x114);
SIZE_IS(glitch::gui::CGUIEnvironment::SFont, 0x8); // estimated
AT(glitch::gui::CGUIEnvironment::SFont, m_unk_0, 0x0);
AT(glitch::gui::CGUIEnvironment::SFont, m_unk_4, 0x4);
SIZE_IS(glitch::gui::CGUIEnvironment::SSpriteBank, 0x8); // estimated
AT(glitch::gui::CGUIEnvironment::SSpriteBank, m_unk_0, 0x0);
AT(glitch::gui::CGUIEnvironment::SSpriteBank, m_referenceCounted, 0x4);
