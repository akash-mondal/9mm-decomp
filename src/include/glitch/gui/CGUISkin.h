#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUISkin.h"

namespace glitch { namespace gui {
// size 0x128
struct CGUISkin : glitch::gui::IGUISkin {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x30fb76
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x30fd32
    virtual ~CGUISkin(); // slot +0x08 0x310502
    virtual glitch::video::SColor getColor(glitch::gui::EGUI_DEFAULT_COLOR) const; // slot +0x10 0x30fb1e
    virtual void setColor(glitch::gui::EGUI_DEFAULT_COLOR, glitch::video::SColor); // slot +0x14 0x30e5fa
    virtual int getSize(glitch::gui::EGUI_DEFAULT_SIZE) const; // slot +0x18 0x30e612
    virtual wchar_t *getDefaultText(glitch::gui::EGUI_DEFAULT_TEXT) const; // slot +0x1C 0x30fcd8
    virtual void setDefaultText(glitch::gui::EGUI_DEFAULT_TEXT, const wchar_t *); // slot +0x20 0x30fe5e
    virtual void setSize(glitch::gui::EGUI_DEFAULT_SIZE, int); // slot +0x24 0x30e628
    virtual glitch::gui::IGUIFont *getFont(glitch::gui::EGUI_DEFAULT_FONT) const; // slot +0x28 0x30e640
    virtual void setFont(glitch::gui::IGUIFont *, glitch::gui::EGUI_DEFAULT_FONT); // slot +0x2C 0x30e662
    virtual glitch::gui::CGUISpriteBank *getSpriteBank() const; // slot +0x30 0x30e6ac
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *); // slot +0x34 0x30fcf8
    virtual unsigned int getIcon(glitch::gui::EGUI_DEFAULT_ICON) const; // slot +0x38 0x30e6ba
    virtual void setIcon(glitch::gui::EGUI_DEFAULT_ICON, unsigned int); // slot +0x3C 0x30e6d4
    virtual void draw3DButtonPaneStandard(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti *); // slot +0x40 0x30ea4c
    virtual void draw3DButtonPanePressed(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti *); // slot +0x44 0x30f9ae
    virtual void draw3DSunkenPane(glitch::gui::IGUIElement *, glitch::video::SColor, bool, bool, const glitch::core::recti &, const glitch::core::recti *); // slot +0x48 0x30f75e
    virtual UnknownRet draw3DWindowBackground(glitch::gui::IGUIElement *, bool, glitch::video::SColor, const glitch::core::recti &, const glitch::core::recti *); // slot +0x4C 0x30f32c
    virtual void draw3DMenuPane(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti *); // slot +0x50 0x30f09a
    virtual void draw3DToolBar(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti *); // slot +0x54 0x30ef0c
    virtual void draw3DTabButton(glitch::gui::IGUIElement *, bool, const glitch::core::recti &, const glitch::core::recti *, glitch::gui::EGUI_ALIGNMENT); // slot +0x58 0x30ec60
    virtual void draw3DTabBody(glitch::gui::IGUIElement *, bool, bool, const glitch::core::recti &, const glitch::core::recti *, int, glitch::gui::EGUI_ALIGNMENT); // slot +0x5C 0x30e7a0
    virtual void drawIcon(glitch::gui::IGUIElement *, glitch::gui::EGUI_DEFAULT_ICON, glitch::core::position2d<int>, unsigned int, unsigned int, bool, const glitch::core::recti *); // slot +0x60 0x30e726
    virtual void draw2DRectangle(glitch::gui::IGUIElement *, const glitch::video::SColor &, const glitch::core::recti &, const glitch::core::recti *); // slot +0x64 0x30e6fc
    virtual glitch::gui::EGUI_SKIN_TYPE getType() const; // slot +0x68 0x30e6ee

    CGUISkin(glitch::gui::EGUI_SKIN_TYPE, glitch::video::IVideoDriver *); // 0x30fe84

    unsigned char m_unk_4; // +0x4
    unsigned char m_unk_5; // +0x5
    unsigned char m_unk_6; // +0x6
    unsigned char m_unk_7; // +0x7
    unsigned char m_unk_8; // +0x8
    unsigned char m_unk_9; // +0x9
    unsigned char m_unk_A; // +0xA
    unsigned char m_unk_B; // +0xB
    unsigned char m_unk_C; // +0xC
    unsigned char m_unk_D; // +0xD
    unsigned char m_unk_E; // +0xE
    unsigned char m_unk_F; // +0xF
    unsigned char m_unk_10; // +0x10
    unsigned char m_unk_11; // +0x11
    unsigned char m_unk_12; // +0x12
    unsigned char m_unk_13; // +0x13
    unsigned char m_unk_14; // +0x14
    unsigned char m_unk_15; // +0x15
    unsigned char m_unk_16; // +0x16
    unsigned char m_unk_17; // +0x17
    unsigned char m_unk_18; // +0x18
    unsigned char m_unk_19; // +0x19
    unsigned char m_unk_1A; // +0x1A
    unsigned char m_unk_1B; // +0x1B
    unsigned char m_unk_1C; // +0x1C
    unsigned char m_unk_1D; // +0x1D
    unsigned char m_unk_1E; // +0x1E
    unsigned char m_unk_1F; // +0x1F
    unsigned char m_unk_20; // +0x20
    unsigned char m_unk_21; // +0x21
    unsigned char m_unk_22; // +0x22
    unsigned char m_unk_23; // +0x23
    unsigned char m_unk_24; // +0x24
    unsigned char m_unk_25; // +0x25
    unsigned char m_unk_26; // +0x26
    unsigned char m_unk_27; // +0x27
    unsigned char m_unk_28; // +0x28
    unsigned char m_unk_29; // +0x29
    unsigned char m_unk_2A; // +0x2A
    unsigned char m_unk_2B; // +0x2B
    unsigned char m_unk_2C; // +0x2C
    unsigned char m_unk_2D; // +0x2D
    unsigned char m_unk_2E; // +0x2E
    unsigned char m_unk_2F; // +0x2F
    unsigned char m_unk_30; // +0x30
    unsigned char m_unk_31; // +0x31
    unsigned char m_unk_32; // +0x32
    unsigned char m_unk_33; // +0x33
    unsigned char m_unk_34; // +0x34
    unsigned char m_unk_35; // +0x35
    unsigned char m_unk_36; // +0x36
    unsigned char m_unk_37; // +0x37
    unsigned char m_unk_38; // +0x38
    unsigned char m_unk_39; // +0x39
    unsigned char m_unk_3A; // +0x3A
    unsigned char m_unk_3B; // +0x3B
    unsigned char m_unk_3C; // +0x3C
    unsigned char m_unk_3D; // +0x3D
    unsigned char m_unk_3E; // +0x3E
    unsigned char m_unk_3F; // +0x3F
    unsigned char m_unk_40; // +0x40
    unsigned char m_unk_41; // +0x41
    unsigned char m_unk_42; // +0x42
    unsigned char m_unk_43; // +0x43
    unsigned char m_unk_44; // +0x44
    unsigned char m_unk_45; // +0x45
    unsigned char m_unk_46; // +0x46
    unsigned char m_unk_47; // +0x47
    unsigned char m_unk_48; // +0x48
    unsigned char m_unk_49; // +0x49
    unsigned char m_unk_4A; // +0x4A
    unsigned char m_unk_4B; // +0x4B
    unsigned char m_unk_4C; // +0x4C
    unsigned char m_unk_4D; // +0x4D
    unsigned char m_unk_4E; // +0x4E
    unsigned char m_unk_4F; // +0x4F
    unsigned char m_unk_50; // +0x50
    unsigned char m_unk_51; // +0x51
    unsigned char m_unk_52; // +0x52
    unsigned char m_unk_53; // +0x53
    unsigned char m_unk_54; // +0x54
    unsigned char m_unk_55; // +0x55
    unsigned char m_unk_56; // +0x56
    unsigned char m_unk_57; // +0x57
    int m_unk_58[9]; // +0x58
    int m_unk_7C; // +0x7C
    int m_unk_80[23]; // +0x80
    glitch::IReferenceCounted *m_unk_DC[6]; // +0xDC
    glitch::core::stringw m_unk_F4; // +0xF4
    glitch::core::stringw m_unk_F8; // +0xF8
    glitch::core::stringw m_unk_FC; // +0xFC
    glitch::core::stringw m_unk_100; // +0x100
    glitch::core::stringw m_unk_104; // +0x104
    glitch::core::stringw m_unk_108; // +0x108
    glitch::core::stringw m_unk_10C; // +0x10C
    glitch::core::stringw m_unk_110; // +0x110
    glitch::IReferenceCounted *m_unk_114; // +0x114
    bool m_unk_118; // +0x118
    glitch::gui::EGUI_SKIN_TYPE m_type; // +0x11C
};
}}
SIZE_IS(glitch::gui::CGUISkin, 0x128);
AT(glitch::gui::CGUISkin, m_unk_4, 0x4);
AT(glitch::gui::CGUISkin, m_unk_31, 0x31);
AT(glitch::gui::CGUISkin, m_type, 0x11C);
