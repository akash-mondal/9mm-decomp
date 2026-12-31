#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IDevice.h"
#include "glitch/core/position2d.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/video/CVideoModeList.h"

namespace glitch {
// size 0x11C
struct CMacOSXDevice : glitch::IDevice {
    struct CCursorControl;
    // size 0x38
    struct CCursorControl : glitch::gui::ICursorControl {
        HEADER_INLINE virtual ~CCursorControl() HEADER_EMPTY_BODY // slot +0x00 0x39aaf6
        HEADER_INLINE virtual void setVisible(bool); // slot +0x0C 0x39a83c
        HEADER_INLINE virtual bool isVisible() const; // slot +0x10 0x39a63c
        HEADER_INLINE virtual void setPosition(const glitch::core::position2d<float> &); // slot +0x14 0x39a648
        HEADER_INLINE virtual void setPosition(float, float); // slot +0x18 0x39a670
        HEADER_INLINE virtual void setPosition(const glitch::core::position2d<int> &); // slot +0x1C 0x39a6a0
        HEADER_INLINE virtual void setPosition(int, int); // slot +0x20 0x39a85a
        HEADER_INLINE virtual glitch::core::position2d<int> getPosition(); // slot +0x24 0x39a6dc
        HEADER_INLINE virtual glitch::core::position2d<float> getRelativePosition(); // slot +0x28 0x39a952
        HEADER_INLINE virtual void setReferenceRect(glitch::core::recti *); // slot +0x2C 0x39a8fe

        HEADER_INLINE CCursorControl(const glitch::core::dimension2di &, glitch::CMacOSXDevice *); // 0x39a5a4

        glitch::core::position2d<int> m_unk_8; // +0x8
        glitch::core::dimension2di m_unk_10; // +0x10
        float m_unk_18; // +0x18
        float m_unk_1C; // +0x1C
        glitch::core::recti m_unk_20; // +0x20
        glitch::CMacOSXDevice *m_macOSXDevice; // +0x30
        bool m_isVisible; // +0x34
        bool m_unk_35; // +0x35
        char pad_36[2]; // +0x36
    };
    virtual ~CMacOSXDevice(); // slot +0x00 0x39a4b8
    virtual void yield(); // slot +0x0C 0x399d58
    virtual void sleep(unsigned int, bool); // slot +0x10 0x399cb6
    virtual glitch::video::CVideoModeList &getVideoModeList(); // slot +0x14 0x399e6e
    virtual void setWindowCaption(const wchar_t *); // slot +0x18 0x399c0c
    virtual bool isWindowActive() const; // slot +0x1C 0x399c12
    virtual bool isWindowFocused() const; // slot +0x20 0x399c22
    virtual bool isWindowMinimized() const; // slot +0x24 0x399c2c
    virtual void closeDevice(); // slot +0x30 0x399bf2
    virtual void setResizeAble(bool); // slot +0x34 0x399c34
    virtual bool runImpl(); // slot +0x40 0x399d82

    CMacOSXDevice(const glitch::SCreationParameters &); // 0x39a372
    void setCursorVisible(bool); // 0x399c3a
    void setMouseLocation(int, int); // 0x399c68
    void createDriver(); // 0x399d94
    void initKeycodes(); // 0x399f42

    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    int m_unk_E8; // +0xE8
    int m_unk_EC; // +0xEC
    std::map<int, int> m_unk_F0; // +0xF0
    int m_unk_108; // +0x108
    int m_unk_10C; // +0x10C
    bool m_isWindowActive; // +0x110
    char pad_111[11]; // +0x111
};
}
SIZE_IS(glitch::CMacOSXDevice, 0x11C);
AT(glitch::CMacOSXDevice, m_unk_E8, 0xE8);
AT(glitch::CMacOSXDevice, m_isWindowActive, 0x110);
SIZE_IS(glitch::CMacOSXDevice::CCursorControl, 0x38);
