#include "glitch/collada/ISceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ISceneNode.h"

int glitch::collada::ISceneNodeAnimator::getLength() const
{
    return m_length;
}

glitch::scene::ISceneNodeAnimator *glitch::collada::ISceneNodeAnimator::createClone()
{
    return 0;
}

void glitch::collada::ISceneNodeAnimator::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
}

void glitch::collada::ISceneNodeAnimator::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
}

void glitch::collada::ISceneNodeAnimator::onUnbindAll()
{
    forceUnbindAll();
}

bool glitch::collada::ISceneNodeAnimator::isTrackEnabled(int value)
{
    return 1;
}

void glitch::collada::ISceneNodeAnimator::forceUnbindAll()
{
    int i;
    int number = getTargetCount();
    for (i = 0; i < number; i = i + 1) {
        setTarget(i, 0, 0);
    }
    m_rootSceneNode = 0;
}

void glitch::collada::ISceneNodeAnimator::setTarget(const char *text, void *data)
{
    int i;
    int number = getTargetCount();
    for (i = 0; i < number; i = i + 1) {
        char *s1 = getBindURI(i);
        if (!strcmp(s1, text)) {
            setTarget(i, data, 0);
            break;
        }
    }
}

void glitch::collada::ISceneNodeAnimator::onUnbind(glitch::scene::ISceneNode *sceneNode)
{
    forceUnbind(sceneNode->getUID());
}
