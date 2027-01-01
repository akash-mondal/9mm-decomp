// glitch/CMacOSXDevice.cpp
// Copyright (C) 2005-2009 Etienne Petitjean
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in Irrlicht.h
// Altered: adapted from CIrrDeviceMacOSX of Irrlicht to the engine of this game.
#include "glitch/ps/PSHalf.h"
#include "glitch/CMacOSXDevice.h"
#include "glitch/COSOperator.h"
#include "glitch/CTimer.h"
#include "glitch/SCreationParameters.h"
#include "glitch/core/position2d.h"
#include "glitch/irrEnums.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/COpenGLNoFixedPipelineDriver.h"
#include "functions.h"
#include <iostream>
#include <sys/utsname.h>
#include <time.h>

// from the headers of CoreFoundation and CoreGraphics
typedef const struct __CFDictionary *CFDictionaryRef;
typedef const struct __CFArray *CFArrayRef;
typedef const struct __CFBoolean *CFBooleanRef;
typedef const struct __CFNumber *CFNumberRef;
typedef const struct __CFString *CFStringRef;
typedef const struct __CFAllocator *CFAllocatorRef;
typedef unsigned char Boolean;
typedef unsigned int CGDirectDisplayID;

extern "C" {
const void *CFDictionaryGetValue(CFDictionaryRef dictionary, const void *key);
Boolean CFBooleanGetValue(CFBooleanRef value);
Boolean CFNumberGetValue(CFNumberRef number, int type, void *value);
int CFArrayGetCount(CFArrayRef array);
const void *CFArrayGetValueAtIndex(CFArrayRef array, int index);
CGDirectDisplayID CGMainDisplayID();
CFArrayRef CGDisplayCopyAllDisplayModes(CGDirectDisplayID display, CFDictionaryRef options);
int CGDisplayShowCursor(CGDirectDisplayID display);
int CGDisplayHideCursor(CGDirectDisplayID display);
}

#define CFSTR(text) reinterpret_cast<CFStringRef>(__builtin___CFStringMakeConstantString(text))

enum { kCFNumberLongType = 10 };

// from NSEvent.h
enum E_FUNCTION_KEY {
    NSUpArrowFunctionKey = 0xf700,
    NSDownArrowFunctionKey = 0xf701,
    NSLeftArrowFunctionKey = 0xf702,
    NSRightArrowFunctionKey = 0xf703,
    NSF1FunctionKey = 0xf704,
    NSF2FunctionKey = 0xf705,
    NSF3FunctionKey = 0xf706,
    NSF4FunctionKey = 0xf707,
    NSF5FunctionKey = 0xf708,
    NSF6FunctionKey = 0xf709,
    NSF7FunctionKey = 0xf70a,
    NSF8FunctionKey = 0xf70b,
    NSF9FunctionKey = 0xf70c,
    NSF10FunctionKey = 0xf70d,
    NSF11FunctionKey = 0xf70e,
    NSF12FunctionKey = 0xf70f,
    NSF13FunctionKey = 0xf710,
    NSF14FunctionKey = 0xf711,
    NSF15FunctionKey = 0xf712,
    NSF16FunctionKey = 0xf713,
    NSHomeFunctionKey = 0xf729,
    NSEndFunctionKey = 0xf72b,
    NSInsertFunctionKey = 0xf727,
    NSDeleteFunctionKey = 0xf728,
    NSHelpFunctionKey = 0xf746,
    NSSelectFunctionKey = 0xf741,
    NSPrintFunctionKey = 0xf738,
    NSExecuteFunctionKey = 0xf742,
    NSPrintScreenFunctionKey = 0xf72e,
    NSPauseFunctionKey = 0xf730,
    NSScrollLockFunctionKey = 0xf72f,
};

long GetDictionaryLong(CFDictionaryRef dictionary, const void *key);

Boolean GetDictionaryBoolean(CFDictionaryRef dictionary, const void *key)
{
    Boolean value = false;
    const CFBooleanRef reference = static_cast<CFBooleanRef>(CFDictionaryGetValue(dictionary, key));
    if (reference)
        value = CFBooleanGetValue(reference);
    return value;
}

namespace glitch {

CMacOSXDevice *createDeviceEx(const SCreationParameters &parameters)
{
    CMacOSXDevice *device = new CMacOSXDevice(parameters);
    if (device && !device->m_nullDriver && parameters.m_unk_0) {
        device->drop();
        device = 0;
    }
    return device;
}

CMacOSXDevice::CCursorControl::CCursorControl(const core::dimension2di &windowSize, CMacOSXDevice *device)
    : m_unk_8(0, 0), m_unk_10(windowSize), m_unk_18(0.0f), m_unk_1C(0.0f), m_macOSXDevice(device), m_isVisible(true), m_unk_35(false)
{
    if (m_unk_10.Width != 0)
        m_unk_18 = 1.0f / m_unk_10.Width;
    if (m_unk_10.Height != 0)
        m_unk_1C = 1.0f / m_unk_10.Height;
}

void CMacOSXDevice::CCursorControl::setVisible(bool isVisible)
{
    m_isVisible = isVisible;
    m_macOSXDevice->setCursorVisible(isVisible);
}

bool CMacOSXDevice::CCursorControl::isVisible() const
{
    return m_isVisible;
}

void CMacOSXDevice::CCursorControl::setPosition(const core::position2d<float> &position)
{
    setPosition(position.X, position.Y);
}

void CMacOSXDevice::CCursorControl::setPosition(float x, float y)
{
    setPosition(static_cast<int>(x * m_unk_10.Width), static_cast<int>(y * m_unk_10.Height));
}

void CMacOSXDevice::CCursorControl::setPosition(const core::position2d<int> &position)
{
    if (m_unk_8.X != position.X || m_unk_8.Y != position.Y)
        setPosition(position.X, position.Y);
}

void CMacOSXDevice::CCursorControl::setPosition(int x, int y)
{
    if (m_unk_35)
        m_macOSXDevice->setMouseLocation(m_unk_20.UpperLeftCorner.X + x, m_unk_20.UpperLeftCorner.Y + y);
    else
        m_macOSXDevice->setMouseLocation(x, y);
}

core::position2d<int> CMacOSXDevice::CCursorControl::getPosition()
{
    return m_unk_8;
}

core::position2d<float> CMacOSXDevice::CCursorControl::getRelativePosition()
{
    if (!m_unk_35)
        return core::position2d<float>(m_unk_8.X * m_unk_18, m_unk_8.Y * m_unk_1C);

    return core::position2d<float>(m_unk_8.X / static_cast<float>(m_unk_20.LowerRightCorner.X - m_unk_20.UpperLeftCorner.X),
        m_unk_8.Y / static_cast<float>(m_unk_20.LowerRightCorner.Y - m_unk_20.UpperLeftCorner.Y));
}

void CMacOSXDevice::CCursorControl::setReferenceRect(core::recti *rect)
{
    if (rect) {
        m_unk_20 = *rect;
        m_unk_35 = true;

        // prevent division through zero and uneven sizes
        const int height = m_unk_20.LowerRightCorner.Y - m_unk_20.UpperLeftCorner.Y;
        if (!height || height % 2)
            m_unk_20.LowerRightCorner.Y += 1;

        const int width = m_unk_20.LowerRightCorner.X - m_unk_20.UpperLeftCorner.X;
        if (!width || width % 2)
            m_unk_20.LowerRightCorner.X += 1;
    } else {
        m_unk_35 = false;
    }
}

CMacOSXDevice::~CMacOSXDevice()
{
    closeDevice();
}

CMacOSXDevice::CMacOSXDevice(const SCreationParameters &parameters)
    : IDevice(parameters)
{
    struct utsname information;
    uname(&information);
    m_osOperator = new COSOperator(information.version);
    os::Printer::log(information.version, ELOGL_1);

    initKeycodes();
    if (m_creationParameters.m_unk_0) {
        m_unk_DC = m_creationParameters.m_unk_2C;
        m_unk_E0 = 0;
        m_unk_E4 = 0;
        m_unk_E8 = m_unk_108 = m_creationParameters.m_unk_4.Width;
        m_unk_EC = m_unk_10C = m_creationParameters.m_unk_4.Height;
    }

    m_cursorControl = new CCursorControl(m_creationParameters.m_unk_4, this);
    createDriver();
    createGUIAndScene();
    m_isWindowActive = true;
}

void CMacOSXDevice::initKeycodes()
{
    m_unk_F0[NSUpArrowFunctionKey] = KEY_UP;
    m_unk_F0[NSDownArrowFunctionKey] = KEY_DOWN;
    m_unk_F0[NSLeftArrowFunctionKey] = KEY_LEFT;
    m_unk_F0[NSRightArrowFunctionKey] = KEY_RIGHT;
    m_unk_F0[NSF1FunctionKey] = KEY_F1;
    m_unk_F0[NSF2FunctionKey] = KEY_F2;
    m_unk_F0[NSF3FunctionKey] = KEY_F3;
    m_unk_F0[NSF4FunctionKey] = KEY_F4;
    m_unk_F0[NSF5FunctionKey] = KEY_F5;
    m_unk_F0[NSF6FunctionKey] = KEY_F6;
    m_unk_F0[NSF7FunctionKey] = KEY_F7;
    m_unk_F0[NSF8FunctionKey] = KEY_F8;
    m_unk_F0[NSF9FunctionKey] = KEY_F9;
    m_unk_F0[NSF10FunctionKey] = KEY_F10;
    m_unk_F0[NSF11FunctionKey] = KEY_F11;
    m_unk_F0[NSF12FunctionKey] = KEY_F12;
    m_unk_F0[NSF13FunctionKey] = KEY_F13;
    m_unk_F0[NSF14FunctionKey] = KEY_F14;
    m_unk_F0[NSF15FunctionKey] = KEY_F15;
    m_unk_F0[NSF16FunctionKey] = KEY_F16;
    m_unk_F0[NSHomeFunctionKey] = KEY_HOME;
    m_unk_F0[NSEndFunctionKey] = KEY_END;
    m_unk_F0[NSInsertFunctionKey] = KEY_INSERT;
    m_unk_F0[NSDeleteFunctionKey] = KEY_DELETE;
    m_unk_F0[NSHelpFunctionKey] = KEY_HELP;
    m_unk_F0[NSSelectFunctionKey] = KEY_SELECT;
    m_unk_F0[NSPrintFunctionKey] = KEY_PRINT;
    m_unk_F0[NSExecuteFunctionKey] = KEY_EXECUT;
    m_unk_F0[NSPrintScreenFunctionKey] = KEY_SNAPSHOT;
    m_unk_F0[NSPauseFunctionKey] = KEY_PAUSE;
    m_unk_F0[NSScrollLockFunctionKey] = KEY_SCROLL;
    m_unk_F0[0x7f] = KEY_BACK;
    m_unk_F0['\t'] = KEY_TAB;
    m_unk_F0['\r'] = KEY_RETURN;
    m_unk_F0[0x03] = KEY_RETURN;
    m_unk_F0[0x1b] = KEY_ESCAPE;
}

video::CVideoModeList &CMacOSXDevice::getVideoModeList()
{
    if (!m_videoModeList.getVideoModeCount()) {
        const CFArrayRef availableModes = CGDisplayCopyAllDisplayModes(CGMainDisplayID(), 0);
        const unsigned int count = CFArrayGetCount(availableModes);
        for (unsigned int i = 0; i < count; ++i) {
            const CFDictionaryRef mode = static_cast<CFDictionaryRef>(CFArrayGetValueAtIndex(availableModes, i));
            const long bitsPerPixel = GetDictionaryLong(mode, CFSTR("BitsPerPixel"));
            if (!GetDictionaryBoolean(mode, CFSTR("kCGDisplayModeIsSafeForHardware")))
                continue;

            const long width = GetDictionaryLong(mode, CFSTR("Width"));
            const long height = GetDictionaryLong(mode, CFSTR("Height"));
            m_videoModeList.addMode(core::dimension2di(width, height), bitsPerPixel);
        }
    }
    return m_videoModeList;
}

}

long GetDictionaryLong(CFDictionaryRef dictionary, const void *key)
{
    long value = 0;
    const CFNumberRef number = static_cast<CFNumberRef>(CFDictionaryGetValue(dictionary, key));
    if (number)
        CFNumberGetValue(number, kCFNumberLongType, &value);
    return value;
}

namespace glitch {

void CMacOSXDevice::createDriver()
{
    switch (m_creationParameters.m_unk_0) {
    case 1:
        m_nullDriver = reinterpret_cast<video::CNullDriver *>(video::createOpenGLNoFixedDriver(this));
        break;
    case 0x80:
    case 0x100:
        os::Printer::log("This driver is not available in OSX. Try OpenGL or Software renderer.", ELOGL_3);
        break;
    case 0:
        m_nullDriver = video::createNullDriver(this);
        break;
    default:
        os::Printer::log("Unable to create video driver of unknown type.", ELOGL_3);
        break;
    }
}

bool CMacOSXDevice::runImpl()
{
    os::Timer::tick();
    return true;
}

void CMacOSXDevice::yield()
{
    struct timespec time = { 0, 0 };
    nanosleep(&time, 0);
}

void CMacOSXDevice::sleep(unsigned int milliseconds, bool pauseTimer)
{
    const bool wasStopped = m_timer ? m_timer->isStopped() : true;

    struct timespec time;
    time.tv_sec = milliseconds / 1000;
    time.tv_nsec = (milliseconds % 1000) * 1000000;

    if (pauseTimer && !wasStopped) {
        m_timer->stop();
        nanosleep(&time, 0);
        m_timer->start();
    } else {
        nanosleep(&time, 0);
    }
}

void CMacOSXDevice::setCursorVisible(bool isVisible)
{
    const CGDirectDisplayID display = CGMainDisplayID();
    if (isVisible)
        CGDisplayShowCursor(display);
    else
        CGDisplayHideCursor(display);
}

void CMacOSXDevice::setResizeAble(bool)
{
}

bool CMacOSXDevice::isWindowMinimized() const
{
    return false;
}

bool CMacOSXDevice::isWindowFocused() const
{
    return true;
}

bool CMacOSXDevice::isWindowActive() const
{
    return m_isWindowActive;
}

void CMacOSXDevice::setWindowCaption(const wchar_t *)
{
}

void CMacOSXDevice::closeDevice()
{
    m_isWindowActive = false;
    m_unk_E0 = 0;
}

}
