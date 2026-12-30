#include "glitch/ps/PDeflector.h"
#include "glitch/ps/PWind.h"
#include "functions.h"
#include "globals.h"

glitch::ps::PDeflector::PDeflector(glitch::ps::PDeflector::Parameters &parameters)
    : m_unk_4(2), m_parameters_type(reinterpret_cast<glitch::ps::PWind::parameters_type *>(&parameters))
{
    memcpy(&m_unk_4, reinterpret_cast<void *>(m_parameters_type->m_unk_0), 0x41);
}
