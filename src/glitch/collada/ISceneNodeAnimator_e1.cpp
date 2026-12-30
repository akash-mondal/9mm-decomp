#include "glitch/collada/ISceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::ISceneNodeAnimator::onUnbindAll()
{
    forceUnbindAll();
}

bool glitch::collada::ISceneNodeAnimator::isTrackEnabled(int value)
{
    return 1;
}
