#include "functions.h"
#include "globals.h"

void operator delete(void *data)
{
    GlitchFree(data);
}

void *operator new(unsigned long unsignedlong)
{
    return GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}

glitch::CMacOSXDevice *glitch::createDevice(glitch::video::E_DRIVER_TYPE driverType, const glitch::core::dimension2di &windowSize, unsigned int bits, bool fullscreen, bool stencilbuffer, bool vsync, glitch::IEventReceiver *receiver)
{
	SCreationParameters params;
	params.m_unk_0 = driverType;
	params.m_unk_4 = windowSize;
	params.m_unk_C = bits;
	params.m_unk_E = fullscreen;
	params.m_unk_F = stencilbuffer;
	params.m_unk_10 = vsync;
	params.m_unk_28 = receiver;
	params.m_unk_11 = true;
	params.m_unk_14 = 2;
	return createDeviceEx(params);
}
