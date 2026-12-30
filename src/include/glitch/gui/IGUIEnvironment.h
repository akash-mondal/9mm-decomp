#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/irrEnums.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIEnvironment : glitch::IReferenceCounted {
    HEADER_IMPLICIT(virtual ~IGUIEnvironment();) // slot +0x00 0x3021c2
    virtual void drawAll() = 0; // slot +0x0C
    virtual bool setFocus(glitch::gui::IGUIElement *) = 0; // slot +0x10
    virtual glitch::gui::IGUIElement *getFocus() const = 0; // slot +0x14
    virtual bool removeFocus(glitch::gui::IGUIElement *) = 0; // slot +0x18
    virtual bool hasFocus(glitch::gui::IGUIElement *) const = 0; // slot +0x1C
    virtual glitch::video::IVideoDriver *getVideoDriver() const = 0; // slot +0x20
    virtual const boost::intrusive_ptr<glitch::io::IFileSystem> &getFileSystem() const = 0; // slot +0x24
    virtual glitch::IOSOperator *getOSOperator() const = 0; // slot +0x28
    virtual void clear() = 0; // slot +0x2C
    virtual bool postEventFromUser(const glitch::SEvent &) = 0; // slot +0x30
    virtual void setUserEventReceiver(glitch::IEventReceiver *) = 0; // slot +0x34
    virtual glitch::gui::IGUISkin *getSkin() const = 0; // slot +0x38
    virtual void setSkin(glitch::gui::IGUISkin *) = 0; // slot +0x3C
    virtual glitch::gui::IGUISkin *createSkin(glitch::gui::EGUI_SKIN_TYPE) = 0; // slot +0x40
    virtual glitch::gui::IGUIElement *getElementById(int, glitch::gui::IGUIElement *) = 0; // slot +0x44
    virtual glitch::gui::IGUIElement *getElementByName(const char *, glitch::gui::IGUIElement *) = 0; // slot +0x48
    virtual glitch::gui::IGUIFont *getFont(const char *) = 0; // slot +0x4C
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
    virtual glitch::gui::IGUIButton *addButton(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1, const wchar_t * = 0, const wchar_t * = 0) = 0; // slot +0x78
    virtual glitch::gui::IGUIWindow *addWindow(const glitch::core::recti &, bool = false, const wchar_t * = 0, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0x7C
    virtual glitch::gui::IGUIElement *addModalScreen(glitch::gui::IGUIElement *) = 0; // slot +0x80
    virtual glitch::gui::IGUIWindow *addMessageBox(const wchar_t *, const wchar_t * = 0, bool = true, int = EMBF_OK, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0x84
    virtual glitch::gui::IGUIScrollBar *addScrollBar(bool, const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0x88
    virtual glitch::gui::CGUIImage *addImage(const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::core::position2d<int>, bool = true, glitch::gui::IGUIElement * = 0, int = -1, const wchar_t * = 0) = 0; // slot +0x8C
    virtual glitch::gui::CGUIImage *addImage(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1, const wchar_t * = 0) = 0; // slot +0x90
    virtual glitch::gui::IGUICheckBox *addCheckBox(bool, const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1, const wchar_t * = 0) = 0; // slot +0x94
    virtual glitch::gui::IGUIListBox *addListBox(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1, bool = false) = 0; // slot +0x98
    virtual glitch::gui::IGUIMeshViewer *addMeshViewer(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1, const wchar_t * = 0) = 0; // slot +0x9C
    virtual glitch::gui::IGUIFileOpenDialog *addFileOpenDialog(const wchar_t * = 0, bool = true, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xA0
    virtual glitch::gui::IGUIColorSelectDialog *addColorSelectDialog(const wchar_t * = 0, bool = true, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xA4
    virtual glitch::gui::IGUIStaticText *addStaticText(const wchar_t *, const glitch::core::recti &, bool = false, bool = true, glitch::gui::IGUIElement * = 0, int = -1, bool = false) = 0; // slot +0xA8
    virtual glitch::gui::IGUIEditBox *addEditBox(const wchar_t *, const glitch::core::recti &, bool = true, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xAC
    virtual glitch::gui::IGUISpinBox *addSpinBox(const wchar_t *, const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xB0
    virtual glitch::gui::IGUIInOutFader *addInOutFader(const glitch::core::recti * = 0, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xB4
    virtual glitch::gui::IGUITabControl *addTabControl(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, bool = false, bool = true, int = -1) = 0; // slot +0xB8
    virtual glitch::gui::IGUITab *addTab(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xBC
    virtual glitch::gui::IGUIContextMenu *addContextMenu(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xC0
    virtual glitch::gui::IGUIContextMenu *addMenu(glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xC4
    virtual glitch::gui::IGUIToolBar *addToolBar(glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xC8
    virtual glitch::gui::IGUIComboBox *addComboBox(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1) = 0; // slot +0xCC
    virtual glitch::gui::IGUITable *addTable(const glitch::core::recti &, glitch::gui::IGUIElement * = 0, int = -1, bool = false) = 0; // slot +0xD0
    virtual glitch::gui::IGUIElementFactory *getDefaultGUIElementFactory() const = 0; // slot +0xD4
    virtual void registerGUIElementFactory(glitch::gui::IGUIElementFactory *) = 0; // slot +0xD8
    virtual unsigned int getRegisteredGUIElementFactoryCount() const = 0; // slot +0xDC
    virtual glitch::gui::IGUIElementFactory *getGUIElementFactory(unsigned int) const = 0; // slot +0xE0
    virtual glitch::gui::IGUIElement *addGUIElement(const char *, glitch::gui::IGUIElement * = 0) = 0; // slot +0xE4
    virtual bool saveGUI(const char *, glitch::gui::IGUIElement * = 0) = 0; // slot +0xE8
    virtual bool saveGUI(glitch::io::IWriteFile *, glitch::gui::IGUIElement * = 0) = 0; // slot +0xEC
    virtual bool loadGUI(const char *, glitch::gui::IGUIElement * = 0) = 0; // slot +0xF0
    virtual bool loadGUI(glitch::io::IReadFile *, glitch::gui::IGUIElement * = 0) = 0; // slot +0xF4
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const = 0; // slot +0xF8
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) = 0; // slot +0xFC
    virtual void writeGUIElement(glitch::io::IXMLWriter *, glitch::gui::IGUIElement *) = 0; // slot +0x100
    virtual void readGUIElement(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::gui::IGUIElement *) = 0; // slot +0x104
};
}}
SIZE_IS(glitch::gui::IGUIEnvironment, 0x8); // estimated
