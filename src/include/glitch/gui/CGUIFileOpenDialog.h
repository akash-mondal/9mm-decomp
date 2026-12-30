#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIFileOpenDialog.h"

namespace glitch { namespace gui {
// size 0xF8
struct CGUIFileOpenDialog : glitch::gui::IGUIFileOpenDialog {
    virtual ~CGUIFileOpenDialog(); // slot +0x00 0x304960
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x304474
    virtual void draw(); // slot +0x20 0x303b08
    virtual const wchar_t *getFileName() const; // slot +0x7C 0x303afa

    CGUIFileOpenDialog(const wchar_t *, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int); // 0x303e24
    void fillListBox(); // 0x303c4c
    void sendSelectedEvent(); // only inlined in the original
    void sendCancelEvent(); // only inlined in the original

    glitch::core::position2d<int> m_unk_BC; // +0xBC
    glitch::core::stringw m_fileName; // +0xC4
    bool m_unk_C8; // +0xC8
    glitch::gui::IGUIButton *m_unk_CC; // +0xCC
    glitch::gui::IGUIButton *m_unk_D0; // +0xD0
    glitch::gui::IGUIButton *m_unk_D4; // +0xD4
    glitch::gui::IGUIListBox *m_cguiListBox; // +0xD8
    glitch::gui::IGUIElement *m_cguiStaticText; // +0xDC
    glitch::gui::IGUIElement *m_eventParent; // +0xE0
    boost::intrusive_ptr<glitch::io::IFileSystem> m_fileSystem; // +0xE4
    glitch::io::IFileList *m_fileList; // +0xE8
};
}}
SIZE_IS(glitch::gui::CGUIFileOpenDialog, 0xF8);
AT(glitch::gui::CGUIFileOpenDialog, m_unk_D4, 0xD4);
AT(glitch::gui::CGUIFileOpenDialog, m_fileList, 0xE8);
