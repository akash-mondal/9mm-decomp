// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cmath>
#include <strings.h>

namespace glitch { namespace collada {

CTimelineController::CTimelineController()
    : m_loop(true), m_unk_20(0.0f), m_unk_24(0.0f), m_unk_2C(0.0f), m_scale(1.0f), m_libraryAnimationClips(0), m_currentClipIndex(0), m_unk_3C(false), m_unk_3D(false)
{
}

void CTimelineController::update(int time)
{
    const float seconds = time / 1000.0f;
    const float lastSeconds = m_unk_28;
    const float scale = m_scale;
    float elapsed = 0.0f;
    if (!m_unk_3D)
        m_unk_3D = true;
    else
        elapsed = (seconds - lastSeconds) * scale;
    m_unk_2C += elapsed;
    m_unk_28 = seconds;

    float limit;
    float restart;
    bool isOver;
    if (elapsed < 0.0f) {
        limit = m_unk_10 / 1000.0f;
        restart = m_unk_20 + m_unk_24;
        m_unk_1C = -elapsed;
        isOver = m_unk_2C < limit;
    } else {
        limit = m_unk_14 / 1000.0f;
        restart = m_unk_20;
        m_unk_1C = elapsed;
        isOver = m_unk_2C > limit;
    }

    m_unk_40 = 0;
    if (isOver) {
        if (m_loop) {
            float rest = 0.0f;
            if (m_unk_24 != 0.0f) {
                const float excess = m_unk_2C - limit;
                rest = fmodf(excess, m_unk_24);
                m_unk_40 = static_cast<int>(excess / m_unk_24) + (elapsed < 0.0f ? -1 : 1);
            }
            m_unk_2C = restart + rest;
            if (m_unk_8)
                m_unk_8(this, m_unk_C);
        } else {
            m_unk_2C = limit;
            if (!m_unk_3C) {
                m_unk_3C = true;
                if (m_unk_8)
                    m_unk_8(this, m_unk_C);
            }
        }
    }
    m_unk_4 = static_cast<int>(m_unk_2C * 1000.0f);
}

int CTimelineController::getClipIndex(const char *name) const
{
    for (int i = 0, count = m_libraryAnimationClips->m_unk_0; i < count; ++i) {
        if (strcasecmp(m_libraryAnimationClips->m_unk_4[i].pad_0, name) == 0)
            return i;
    }
    return -1;
}

void CTimelineController::setClip(int index)
{
    if (!m_libraryAnimationClips) {
        m_currentClipIndex = index;
        return;
    }
    m_currentClipIndex = index;
    m_unk_3C = false;
    m_unk_3D = false;
    m_unk_10 = getCurrentClipStart();
    m_unk_14 = getCurrentClipEnd();
    m_unk_20 = m_unk_10 / 1000.0f;
    m_unk_24 = (m_unk_14 - m_unk_10) / 1000.0f;
    m_unk_2C = m_unk_10 / 1000.0f;
    m_unk_4 = m_unk_10;
}

int CTimelineController::setClip(const char *value)
{
    int number = getClipIndex(value);
    if (number >= 0) {
        setClip(number);
    }
    return number;
}

const char *CTimelineController::getClipName(int index) const
{
    return m_libraryAnimationClips->m_unk_4[index].pad_0;
}

CTimelineController::~CTimelineController()
{
}

int CTimelineController::getCurrentClipLength() const
{
    int number = m_currentClipIndex;
    return getClipLength(number);
}

int CTimelineController::getCurrentClipEnd() const
{
    int number = m_currentClipIndex;
    return getClipEnd(number);
}

int CTimelineController::getCurrentClipStart() const
{
    int number = m_currentClipIndex;
    return getClipStart(number);
}

int CTimelineController::getCurrentClipIndex() const
{
    return m_currentClipIndex;
}

void CTimelineController::setRange(int value, int value2, bool enabled)
{
    if (!m_libraryAnimationClips) {
        m_unk_10 = value;
        m_unk_14 = value2;
        m_unk_20 = static_cast<float>(value) / 1000.0f;
        m_unk_24 = static_cast<float>(value2 - value) / 1000.0f;
    }
    if (enabled) {
        jumpTo(m_unk_10);
    }
}

int CTimelineController::getClipLength(int value) const
{
    int number = getClipEnd(value);
    return number - getClipStart(value);
}

int CTimelineController::getClipEnd(int value) const
{
    return m_libraryAnimationClips->m_unk_4[value].m_unk_8;
}

int CTimelineController::getClipStart(int value) const
{
    return m_libraryAnimationClips->m_unk_4[value].m_unk_4;
}

int CTimelineController::getClipCount() const
{
    if (m_libraryAnimationClips) {
        return m_libraryAnimationClips->m_unk_0;
    }
    return 0;
}

void CTimelineController::setLoop(bool value)
{
    m_loop = value;
}

bool CTimelineController::getLoop() const
{
    return m_loop;
}

void CTimelineController::setScale(float value)
{
    m_scale = value;
}

float CTimelineController::getScale() const
{
    return m_scale;
}

void CTimelineController::jumpTo(int value)
{
    m_unk_4 = value;
    m_unk_2C = static_cast<float>(value) / 1000.0f;
    m_unk_3C = 0;
    m_unk_3D = 0;
}

}}

namespace glitch { namespace scene {

float ITimelineController::getScale() const
{
    return 1.0f;
}

void ITimelineController::setScale(float scale)
{
}

bool ITimelineController::getLoop() const
{
    return false;
}

void ITimelineController::jumpTo(int time)
{
    m_unk_4 = time;
}

ITimelineController::~ITimelineController()
{
}

void ITimeController::update(int time)
{
}

ITimeController::~ITimeController()
{
}

}}
