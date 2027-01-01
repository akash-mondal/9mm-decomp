#include "glitch/ps/PSHalf.h"
#include "glitch/core/CMatrix4.h"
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

namespace glitch { namespace core {

template<typename T> inline CMatrix4<T>::CMatrix4(typename CMatrix4<T>::eConstructor constructor) : definitelyIdentityMatrix(false)
{
    switch (constructor) {
    case EM4CONST_NOTHING:
    case EM4CONST_COPY:
        break;
    default:
        makeIdentity();
        break;
    }
}

}}

namespace glitch { namespace core {
matrix4 IdentityMatrix(matrix4::EM4CONST_IDENTITY);
}}
