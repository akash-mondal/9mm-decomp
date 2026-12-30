#include "glitch/scene/ITimelineController.h"
#include "functions.h"
#include "globals.h"

float glitch::scene::ITimelineController::getScale() const
{
    return 1.0f;
}

bool glitch::scene::ITimelineController::getLoop() const
{
    return 0;
}

void glitch::scene::ITimelineController::setScale(float value)
{
}

void glitch::scene::ITimelineController::jumpTo(int value)
{
    m_unk_4 = value;
}

glitch::scene::ITimelineController::~ITimelineController()
{
}
