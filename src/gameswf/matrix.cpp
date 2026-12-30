#include "gameswf/matrix.h"
#include "functions.h"
#include "globals.h"

float gameswf::matrix::get_max_scale() const
{
    float amount = m_unk_0;
    float amount2 = m_unk_4;
    float amount3 = m_unk_C;
    float amount4 = m_unk_10;
    return sqrtf(static_cast<float>(fmax(static_cast<double>(amount * amount + amount2 * amount2), static_cast<double>(amount3 * amount3 + amount4 * amount4))));
}
