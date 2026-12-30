#include "glitch/collada/CAnimationSet.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::CAnimationSet::setMismatchBehavior(glitch::collada::CAnimationSet::E_MISMATCH_BEHAVIOR value)
{
    m_mismatchBehavior = value;
}
