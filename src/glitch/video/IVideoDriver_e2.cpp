#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/os/Timer.h"
#include "glitch/video/CMaterial.h"

int glitch::video::IVideoDriver::getFPS() const
{
    return m_cfpsCounter.getFPS();
}

int glitch::video::IVideoDriver::getDrawCallCount() const
{
    return m_cfpsCounter.getDrawCalls();
}

int glitch::video::IVideoDriver::getDrawCall2DCount() const
{
    return m_cfpsCounter.getDrawCalls2D();
}

int glitch::video::IVideoDriver::getTextureBindingCount() const
{
    return m_cfpsCounter.getTextureBindings();
}

unsigned int glitch::video::IVideoDriver::getPrimitiveCountDrawn(unsigned int value) const
{
    if (!value) {
        return m_cfpsCounter.getPrimitive();
    }
    if (value == 1) {
        return m_cfpsCounter.getPrimitiveAverage();
    }
    return m_cfpsCounter.getPrimitiveTotal();
}

void glitch::video::IVideoDriver::removeUnused()
{
    m_device->m_c2DDriver->freeTextures();
    m_unk_B4->removeAllBatchBaker();
    m_unk_B4->removeUnused();
    m_textureManager->removeUnused();
}

bool glitch::video::IVideoDriver::endScene()
{
    unsigned int number = m_unk_5C;
    unsigned int number2 = m_unk_58;
    unsigned int number3 = m_unk_54;
    unsigned int number4 = m_unk_50;
    m_cfpsCounter.registerFrame(glitch::os::Timer::getRealTime(), number4, number3, number2, number);
    return 1;
}

void glitch::video::IVideoDriver::onMaterialDestroyed(glitch::video::CMaterial *material)
{
    if (m_unk_C4 == material) {
        m_unk_C4 = 0;
        m_unk_D0 = 0xff;
        m_unk_C0 = 0;
    }
    glitch::video::CMaterial* tmp0 = material;
    if (m_unk_C8 == tmp0) {
        m_unk_C8 = 0;
        m_unk_D1 = 0xff;
    }
}

void glitch::video::IVideoDriver::fixUpProjectionMatrixOrientation(glitch::core::matrix4 &matrix42) const
{
    unsigned int number;
    if (static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_A0.end()) - reinterpret_cast<int>(&*m_unk_A0.begin())) >> 2) <= 1 && (number = m_unk_114) != 0) {
        if (number == 1 || number == 3) {
            float amount = matrix42.M[0];
            matrix42.M[0] = matrix42.M[1];
            matrix42.M[1] = amount;
            float amount2 = matrix42.M[4];
            matrix42.M[4] = matrix42.M[5];
            matrix42.M[5] = amount2;
            float amount3 = matrix42.M[8];
            matrix42.M[8] = matrix42.M[9];
            matrix42.M[9] = amount3;
            matrix42.definitelyIdentityMatrix = 0;
            float amount4 = matrix42.M[0xc];
            matrix42.M[0xc] = matrix42.M[0xd];
            matrix42.M[0xd] = amount4;
        }
        if ((number - 2U) <= 1) {
            matrix42.M[1] = -matrix42.M[1];
            matrix42.M[5] = -matrix42.M[5];
            matrix42.M[9] = -matrix42.M[9];
            matrix42.definitelyIdentityMatrix = 0;
            matrix42.M[0xd] = -matrix42.M[0xd];
        }
        if ((number - 1U) <= 1) {
            matrix42.M[0] = -matrix42.M[0];
            matrix42.M[4] = -matrix42.M[4];
            matrix42.M[8] = -matrix42.M[8];
            matrix42.definitelyIdentityMatrix = 0;
            matrix42.M[0xc] = -matrix42.M[0xc];
        }
    }
}
