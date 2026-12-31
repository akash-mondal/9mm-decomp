#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/SCreationParameters.h"
#include "glitch/SEvent.h"
#include "glitch/video/CVideoModeList.h"
#include "glitch/IReferenceCounted.h"

namespace glitch {
// size about 0x24 (never allocated alone)
struct IDevice : glitch::IReferenceCounted {
    virtual ~IDevice(); // slot +0x00 0x31b628
    virtual void yield() = 0; // slot +0x0C
    virtual void sleep(unsigned int, bool) = 0; // slot +0x10
    virtual glitch::video::CVideoModeList &getVideoModeList(); // slot +0x14 0x31b38c
    virtual void setWindowCaption(const wchar_t *) = 0; // slot +0x18
    virtual bool isWindowActive() const = 0; // slot +0x1C
    virtual bool isWindowFocused() const = 0; // slot +0x20
    virtual bool isWindowMinimized() const = 0; // slot +0x24
    virtual bool isFullscreen() const; // slot +0x28 0x31b398
    virtual int getColorFormat() const; // slot +0x2C 0x31b3a4
    virtual void closeDevice() = 0; // slot +0x30
    virtual void setResizeAble(bool) = 0; // slot +0x34
    virtual void setScreenCapture(bool); // slot +0x38 0x31b386
    HEADER_INLINE virtual bool isExitRequested(); // slot +0x3C 0x31ba9a
    virtual bool runImpl() = 0; // slot +0x40

    IDevice(const glitch::SCreationParameters &); // 0x31b8ae
    void setEventReceiver(glitch::IEventReceiver *); // 0x31b3ae
    void createGUIAndScene(); // 0x31b3fa
    bool postEventFromUser(const glitch::SEvent &, bool); // 0x31b490
    bool run(); // 0x31b746
    bool checkVersion(const char *); // 0x31b7e2

    glitch::collada::CResFileManager *m_resFileManager; // +0x8
    glitch::collada::CAnimationStreamingManager *m_animationStreamingManager; // +0xC
    glitch::video::CNullDriver *m_nullDriver; // +0x10
    glitch::video::C2DDriver *m_c2DDriver; // +0x14
    glitch::gui::CGUIEnvironment *m_cguiEnvironment; // +0x18
    glitch::scene::CSceneManager *m_unk_1C; // +0x1C
    glitch::CTimer *m_timer; // +0x20
    glitch::gui::ICursorControl *m_cursorControl; // +0x24
    glitch::IEventReceiver *m_userReceiver; // +0x28
    glitch::CLogger *m_logger; // +0x2C
    glitch::IOSOperator *m_osOperator; // +0x30
    boost::intrusive_ptr<glitch::io::IFileSystem> m_fileSystem; // +0x34
    glitch::scene::CSceneManager *m_unk_38; // +0x38
    glitch::video::CVideoModeList m_videoModeList; // +0x3C
    glitch::SCreationParameters m_creationParameters; // +0x5C
    std::queue<glitch::SEvent, std::deque<glitch::SEvent, glitch::core::SAllocator<glitch::SEvent> > > m_events; // +0xB4
};
}
SIZE_IS(glitch::IDevice, 0xDC); // estimated
AT(glitch::IDevice, m_resFileManager, 0x8);
AT(glitch::IDevice, m_c2DDriver, 0x14);
AT(glitch::IDevice, m_timer, 0x20);
AT(glitch::IDevice, m_fileSystem, 0x34);
AT(glitch::IDevice, m_creationParameters, 0x5C);
AT(glitch::IDevice, m_events, 0xB4);
