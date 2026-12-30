#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SChannel.h"
#include "functions.h"
#include "globals.h"

glitch::collada::SAnimation *glitch::collada::CColladaDatabase::getBlendableAnimation(const glitch::collada::SChannel *a_channel) const
{
    if (!a_channel) {
        return 0;
    }
    bool ok = a_channel->m_unk_C;
    unsigned int number = a_channel->m_unk_8;
    char *text = a_channel->m_unk_4;
    return getAnimation(text, static_cast<glitch::collada::SChannel::Type>(number), ok);
}
