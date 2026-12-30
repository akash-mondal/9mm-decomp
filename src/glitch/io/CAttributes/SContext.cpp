#include "glitch/io/CAttributes.h"
#include "glitch/io/IAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CAttributes::SContext::clear()
{
    unsigned int i;
    unsigned int i2;
    glitch::io::IAttribute **attribute;
    glitch::io::CAttributes::SContext **context;
    for (i2 = 0; context = &*m_unk_18.begin(), i2 < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_18.end()) - reinterpret_cast<int>(context)) >> 2); i2 = i2 + 1) {
        context[i2]->drop();
    }
    m_unk_18.resize(0, 0);
    for (i = 0; attribute = &*m_unk_C.begin(), i < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_C.end()) - reinterpret_cast<int>(attribute)) >> 2); i = i + 1) {
        attribute[i]->drop();
    }
    m_unk_C.resize(0, 0);
}
