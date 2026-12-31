// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace collada {

void CAnimationTrackEx::getValue(const SAnimationAccessor &accessor, int time, void *value, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position) & isInterpolated)
        getKeyBasedValue(accessor, key, key + 1, position, value);
    else
        getKeyBasedValue(accessor, key, value);
}

void CAnimationTrackEx::getValue(const SAnimationAccessor &accessor, int time, void *value, float weight, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position) & isInterpolated)
        getKeyBasedValue(accessor, key, key + 1, position, value, weight);
    else
        getKeyBasedValue(accessor, key, value, weight);
}

void CAnimationTrackEx::applyValue(const SAnimationAccessor &accessor, int time, void *target, animation_track::CApplicatorInfo *applicatorInfo, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position) & isInterpolated)
        applyKeyBasedValue(accessor, key, key + 1, position, target, applicatorInfo);
    else
        applyKeyBasedValue(accessor, key, target, applicatorInfo);
}

void CAnimationTrackEx::applyValue(const SAnimationAccessor &accessor, int time, void *target, animation_track::CApplicatorInfo *applicatorInfo, float weight, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position) & isInterpolated)
        applyKeyBasedValue(accessor, key, key + 1, position, target, applicatorInfo, weight);
    else
        applyKeyBasedValue(accessor, key, target, applicatorInfo, weight);
}

void CAnimationTrackEx::getValue(const SAnimationAccessor &accessor, int trackTime, int time, void *value, int &lastKey, bool isInterpolated) const
{
    int key = 0;
    float position;
    const bool isBetweenKeys = accessor.findKeyFrameNo(0, time, key, position, lastKey);
    int trackKey = 0;
    accessor.findKeyFrameNo(0, trackTime, trackKey);
    if (isBetweenKeys & isInterpolated)
        getKeyBasedValue(accessor, trackKey, key, key + 1, position, value);
    else
        getKeyBasedValue(accessor, trackKey, key, value);
    lastKey = key;
}

void CAnimationTrackEx::applyValue(const SAnimationAccessor &accessor, int trackTime, int time, void *target, animation_track::CApplicatorInfo *applicatorInfo, int &lastKey, bool isInterpolated) const
{
    int key = 0;
    float position;
    const bool isBetweenKeys = accessor.findKeyFrameNo(0, time, key, position, lastKey);
    int trackKey = 0;
    accessor.findKeyFrameNo(0, trackTime, trackKey);
    if (isBetweenKeys & isInterpolated)
        applyKeyBasedValue(accessor, trackKey, key, key + 1, position, target);
    else
        applyKeyBasedValue(accessor, trackKey, key, target);
    lastKey = key;
}

void CAnimationTrackEx::getValue(const SAnimationAccessor &accessor, int time, void *value, int &lastKey, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position, lastKey) & isInterpolated)
        getKeyBasedValue(accessor, key, key + 1, position, value);
    else
        getKeyBasedValue(accessor, key, value);
    lastKey = key;
}

void CAnimationTrackEx::getValue(const SAnimationAccessor &accessor, int time, void *value, int &lastKey, float weight, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position, lastKey) & isInterpolated)
        getKeyBasedValue(accessor, key, key + 1, position, value, weight);
    else
        getKeyBasedValue(accessor, key, value, weight);
    lastKey = key;
}

void CAnimationTrackEx::applyValue(const SAnimationAccessor &accessor, int time, void *target, animation_track::CApplicatorInfo *applicatorInfo, int &lastKey, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position, lastKey) & isInterpolated)
        applyKeyBasedValue(accessor, key, key + 1, position, target, applicatorInfo);
    else
        applyKeyBasedValue(accessor, key, target, applicatorInfo);
    lastKey = key;
}

void CAnimationTrackEx::applyValue(const SAnimationAccessor &accessor, int time, void *target, animation_track::CApplicatorInfo *applicatorInfo, int &lastKey, float weight, bool isInterpolated) const
{
    int key = 0;
    float position;
    if (accessor.findKeyFrameNo(0, time, key, position, lastKey) & isInterpolated)
        applyKeyBasedValue(accessor, key, key + 1, position, target, applicatorInfo, weight);
    else
        applyKeyBasedValue(accessor, key, target, applicatorInfo, weight);
    lastKey = key;
}

void CAnimationTrackEx::retrieveValue(void *data, void *value) const
{
    memcpy(value, data, getValueSize());
}

}}
