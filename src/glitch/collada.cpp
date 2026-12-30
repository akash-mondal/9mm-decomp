#include "glitch/collada/CAnimationBlock.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::intrusive_ptr_release(glitch::collada::CAnimationBlock *animationBlock)
{
    animationBlock->drop();
}
