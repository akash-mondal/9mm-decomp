#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIEnvironment : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IGUIEnvironment() HEADER_EMPTY_BODY // slot +0x00 0x3021c2
    virtual void drawAll() = 0; // slot +0x0C
    virtual bool setFocus(glitch::gui::IGUIElement *) = 0; // slot +0x10
    virtual glitch::gui::IGUIElement *getFocus() const = 0; // slot +0x14
    virtual bool removeFocus(glitch::gui::IGUIElement *) = 0; // slot +0x18
    virtual bool hasFocus(glitch::gui::IGUIElement *) const = 0; // slot +0x1C
    virtual glitch::video::IVideoDriver *getVideoDriver() const = 0; // slot +0x20
    virtual glitch::io::IFileSystem **getFileSystem() const = 0; // slot +0x24
    virtual glitch::IOSOperator *getOSOperator() const = 0; // slot +0x28
    virtual void clear() = 0; // slot +0x2C
    virtual bool postEventFromUser(const glitch::SEvent &) = 0; // slot +0x30
    virtual void setUserEventReceiver(glitch::IEventReceiver *) = 0; // slot +0x34
    virtual glitch::gui::IGUISkin *getSkin() const = 0; // slot +0x38
    virtual void setSkin(glitch::gui::IGUISkin *) = 0; // slot +0x3C
    virtual glitch::gui::CGUISkin *createSkin(glitch::gui::EGUI_SKIN_TYPE) = 0; // slot +0x40
    virtual glitch::gui::IGUIElement *getElementById(int, glitch::gui::IGUIElement *) = 0; // slot +0x44
    virtual glitch::gui::IGUIElement *getElementByName(const char *, glitch::gui::IGUIElement *) = 0; // slot +0x48
    virtual glitch::gui::CGUIFont *getFont(const char *) = 0; // slot +0x4C
    virtual bool getTTFont(const char *, unsigned int) = 0; // slot +0x50
    virtual bool getTTFont(glitch::io::IReadFile *, unsigned int) = 0; // slot +0x54
    virtual bool removeTTFont(const char *, unsigned int) = 0; // slot +0x58
    virtual bool removeTTFont(glitch::io::IReadFile *, unsigned int) = 0; // slot +0x5C
    virtual bool removeTTFontFace(const char *) = 0; // slot +0x60
    virtual bool removeTTFontFace(glitch::io::IReadFile *) = 0; // slot +0x64
    virtual glitch::gui::IGUIFont *getBuiltInFont() const = 0; // slot +0x68
    virtual glitch::gui::IGUISpriteBank *getSpriteBank(const char *) = 0; // slot +0x6C
    virtual glitch::gui::IGUISpriteBank *addEmptySpriteBank(const char *) = 0; // slot +0x70
    virtual glitch::gui::IGUIElement *getRootGUIElement() = 0; // slot +0x74
    virtual glitch::gui::CGUIButton *addButton(const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *, const wchar_t *) = 0; // slot +0x78
    virtual glitch::gui::CGUIWindow *addWindow(const glitch::core::recti &, bool, const wchar_t *, glitch::gui::IGUIElement *, int) = 0; // slot +0x7C
    virtual glitch::gui::CGUIModalScreen *addModalScreen(glitch::gui::IGUIElement *) = 0; // slot +0x80
    virtual glitch::gui::CGUIMessageBox *addMessageBox(const wchar_t *, const wchar_t *, bool, int, glitch::gui::IGUIElement *, int) = 0; // slot +0x84
    virtual glitch::gui::CGUIScrollBar *addScrollBar(bool, const glitch::core::recti &, glitch::gui::IGUIElement *, int) = 0; // slot +0x88
    virtual glitch::gui::CGUIImage *addImage(const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::position2d<int>, bool, glitch::gui::IGUIElement *, int, const wchar_t *) = 0; // slot +0x8C
    virtual glitch::gui::CGUIImage *addImage(const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *) = 0; // slot +0x90
    virtual glitch::gui::CGUICheckBox *addCheckBox(bool, const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *) = 0; // slot +0x94
    virtual glitch::gui::CGUIListBox *addListBox(const glitch::core::recti &, glitch::gui::IGUIElement *, int, bool) = 0; // slot +0x98
    virtual glitch::gui::CGUIMeshViewer *addMeshViewer(const glitch::core::recti &, glitch::gui::IGUIElement *, int, const wchar_t *) = 0; // slot +0x9C
    virtual glitch::gui::CGUIFileOpenDialog *addFileOpenDialog(const wchar_t *, bool, glitch::gui::IGUIElement *, int) = 0; // slot +0xA0
    virtual glitch::gui::CGUIColorSelectDialog *addColorSelectDialog(const wchar_t *, bool, glitch::gui::IGUIElement *, int) = 0; // slot +0xA4
    virtual glitch::gui::CGUIStaticText *addStaticText(const wchar_t *, const glitch::core::recti &, bool, bool, glitch::gui::IGUIElement *, int, bool) = 0; // slot +0xA8
    virtual glitch::gui::CGUIEditBox *addEditBox(const wchar_t *, const glitch::core::recti &, bool, glitch::gui::IGUIElement *, int) = 0; // slot +0xAC
    virtual glitch::gui::CGUISpinBox *addSpinBox(const wchar_t *, const glitch::core::recti &, glitch::gui::IGUIElement *, int) = 0; // slot +0xB0
    virtual glitch::gui::CGUIInOutFader *addInOutFader(const glitch::core::recti *, glitch::gui::IGUIElement *, int) = 0; // slot +0xB4
    virtual glitch::gui::CGUITabControl *addTabControl(const glitch::core::recti &, glitch::gui::IGUIElement *, bool, bool, int) = 0; // slot +0xB8
    virtual glitch::gui::CGUITab *addTab(const glitch::core::recti &, glitch::gui::IGUIElement *, int) = 0; // slot +0xBC
    virtual glitch::gui::CGUIContextMenu *addContextMenu(const glitch::core::recti &, glitch::gui::IGUIElement *, int) = 0; // slot +0xC0
    virtual glitch::gui::CGUIMenu *addMenu(glitch::gui::IGUIElement *, int) = 0; // slot +0xC4
    virtual glitch::gui::CGUIToolBar *addToolBar(glitch::gui::IGUIElement *, int) = 0; // slot +0xC8
    virtual glitch::gui::CGUIComboBox *addComboBox(const glitch::core::recti &, glitch::gui::IGUIElement *, int) = 0; // slot +0xCC
    virtual glitch::gui::CGUITable *addTable(const glitch::core::recti &, glitch::gui::IGUIElement *, int, bool) = 0; // slot +0xD0
    virtual glitch::gui::IGUIElementFactory *getDefaultGUIElementFactory() const = 0; // slot +0xD4
    virtual void registerGUIElementFactory(glitch::gui::IGUIElementFactory *) = 0; // slot +0xD8
    virtual unsigned int getRegisteredGUIElementFactoryCount() const = 0; // slot +0xDC
    virtual glitch::gui::IGUIElementFactory *getGUIElementFactory(unsigned int) const = 0; // slot +0xE0
    virtual glitch::gui::IGUIElement *addGUIElement(const char *, glitch::gui::IGUIElement *) = 0; // slot +0xE4
    virtual bool saveGUI(const char *, glitch::gui::IGUIElement *) = 0; // slot +0xE8
    virtual bool saveGUI(glitch::io::IWriteFile *, glitch::gui::IGUIElement *) = 0; // slot +0xEC
    virtual bool loadGUI(const char *, glitch::gui::IGUIElement *) = 0; // slot +0xF0
    virtual bool loadGUI(glitch::io::IReadFile *, glitch::gui::IGUIElement *) = 0; // slot +0xF4
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const = 0; // slot +0xF8
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) = 0; // slot +0xFC
    virtual void writeGUIElement(glitch::io::IXMLWriter *, glitch::gui::IGUIElement *) = 0; // slot +0x100
    virtual void readGUIElement(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::gui::IGUIElement *) = 0; // slot +0x104
};
}}
SIZE_IS(glitch::gui::IGUIEnvironment, 0x8); // estimated
