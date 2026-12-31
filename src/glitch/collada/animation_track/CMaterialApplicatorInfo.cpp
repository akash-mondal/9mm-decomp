#include "glitch/collada/animation_track/CMaterialApplicatorInfo.h"
#include "functions.h"
#include "globals.h"

glitch::collada::animation_track::CMaterialApplicatorInfo::~CMaterialApplicatorInfo()
{
}

glitch::collada::animation_track::CMaterialApplicatorInfo *glitch::collada::animation_track::CMaterialApplicatorInfo::clone() const
{
    return new CMaterialApplicatorInfo(*this);
}
