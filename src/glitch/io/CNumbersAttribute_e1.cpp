#include "glitch/io/CNumbersAttribute.h"
#include "functions.h"
#include "globals.h"

int glitch::io::CNumbersAttribute::getInt()
{
    if (!m_unk_28) {
        return 0;
    }
    if (m_isFloat) {
        return static_cast<int>(*m_unk_1C.begin());
    }
    return *m_unk_10.begin();
}

bool glitch::io::CNumbersAttribute::isNumberList()
{
    return 1;
}
