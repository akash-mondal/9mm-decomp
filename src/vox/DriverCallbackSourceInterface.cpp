// vox/DriverCallbackSourceInterface.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DriverCallbackInterface.h"
#include "vox/DriverCallbackSourceInterface.h"
#include "vox/ScopedLock.h"
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void *VoxAlloc(unsigned long size);

namespace vox {

namespace {

// Gains, pitches and positions between two samples are fixed point numbers with 14 bits behind the point.
enum { FIXED_SHIFT = 14, FIXED_ONE = 1 << FIXED_SHIFT, FIXED_MASK = FIXED_ONE - 1 };

enum SourceState { STATE_ERROR = -1, STATE_INITIAL, STATE_PLAYING, STATE_PAUSED, STATE_STOPPED };

enum DistanceModel {
    INVERSE_DISTANCE = 1,
    INVERSE_DISTANCE_CLAMPED,
    LINEAR_DISTANCE,
    LINEAR_DISTANCE_CLAMPED,
    EXPONENT_DISTANCE,
    EXPONENT_DISTANCE_CLAMPED
};

const float PI_IN_DEGREES = 180.0f;

}

int DriverCallbackSourceInterface::s_driverSampleRate;
ListenerParameters DriverCallbackSourceInterface::s_listenerParameters;
WorkBuffer DriverCallbackInterface::m_sWorkBuffer = WorkBuffer();
WorkBuffer DriverCallbackInterface::m_sMixingBuffer = WorkBuffer();
int DriverCallbackSourceInterface::s_distanceModel = INVERSE_DISTANCE_CLAMPED + 2;
float DriverCallbackSourceInterface::s_dopplerFactor = 1.0f;
float DriverCallbackSourceInterface::s_alteredSpeedOfSound = 343.3f;
int DriverCallbackSourceInterface::s_enable3dSimulation = 0;
int DriverCallbackSourceInterface::s_driverCallbackPeriod = 0x7fffffff;
bool DriverCallbackSourceInterface::enableNeon = false;

DriverCallbackInterface::~DriverCallbackInterface()
{
    m_mutex.Lock();
    m_sWorkBuffer.m_size = 0;
    if (m_sWorkBuffer.m_data)
        VoxFree(m_sWorkBuffer.m_data);
    m_sWorkBuffer.m_data = 0;
    m_sMixingBuffer.m_size = 0;
    if (m_sMixingBuffer.m_data)
        VoxFree(m_sMixingBuffer.m_data);
    m_sMixingBuffer.m_data = 0;
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::Stop()
{
    m_mutex.Lock();
    if (m_unk_7C != STATE_ERROR) {
        m_unk_7C = STATE_STOPPED;
        for (int i = 0; i < m_bufferCount; ++i) {
            m_unk_8C[i].m_unk_14 = true;
            m_unk_78 = 0;
            m_unk_74 = 0;
        }
        m_unk_84 = 0;
        m_unk_5C = 0;
        m_unk_58 = 0;
    }
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::Reset()
{
    m_mutex.Lock();
    if (m_unk_8C.size() != 0) {
        m_unk_7C = STATE_INITIAL;
        for (int i = 0; i < m_bufferCount; ++i) {
            m_unk_8C[i].m_unk_14 = true;
            m_unk_78 = 0;
            m_unk_74 = 0;
        }
        m_unk_84 = 0;
    }
    m_mutex.Unlock();
}

// Takes data back that was uploaded, but will not be needed by the next callbacks.
void DriverCallbackSourceInterface::FreeDisposableData(int byteCount, int &freeBuffers, int &freeBytes)
{
    m_mutex.Lock();
    freeBytes = 0;
    freeBuffers = 0;
    if (byteCount > 0) {
        int blockSize = m_unk_88;
        int samplesNeeded = (((s_driverCallbackPeriod + 1) * s_driverSampleRate) >> FIXED_SHIFT) + 1;
        int bytesNeeded = ((samplesNeeded * m_unk_6C) >> FIXED_SHIFT) + 1;
        bytesNeeded *= 3 * blockSize;

        int lastBuffer = -1;
        int lastSize = 0;
        int index = m_unk_78;
        int available = 0;
        int previouslyAvailable = 0;
        for (int i = 0; i < m_bufferCount; ++i) {
            if (!m_unk_8C[index].m_unk_14) {
                int consumed = blockSize * m_unk_8C[index].m_unk_10;
                available += m_unk_8C[index].m_unk_4 - consumed;
                if (available > bytesNeeded) {
                    lastSize = consumed + bytesNeeded - previouslyAvailable;
                    lastBuffer = index;
                    break;
                }
            }
            index = (index + 1) % m_bufferCount;
            previouslyAvailable = available;
        }

        index = m_unk_78 == 0 ? m_bufferCount - 1 : m_unk_78 - 1;
        int found = 0;
        for (int i = 0; i < m_bufferCount; ++i) {
            vox::DriverBuffer &buffer = m_unk_8C[index];
            if (!buffer.m_unk_14) {
                int size = buffer.m_unk_4;
                int consumed = buffer.m_unk_10 * m_unk_88;
                found += size - consumed;
                if (index == lastBuffer) {
                    int rest = consumed + found - byteCount;
                    if (lastSize > rest) {
                        buffer.m_unk_4 = lastSize;
                        if (lastSize == 0) {
                            buffer.m_unk_14 = true;
                            ++freeBuffers;
                            m_unk_74 = index;
                        } else {
                            m_unk_74 = (index + 1) % m_bufferCount;
                        }
                    } else {
                        buffer.m_unk_4 = rest;
                        m_unk_74 = (index + 1) % m_bufferCount;
                    }
                    freeBytes = freeBytes - m_unk_8C[index].m_unk_4 + size;
                    break;
                }
                if (byteCount > found) {
                    buffer.m_unk_14 = true;
                    ++freeBuffers;
                    freeBytes += size;
                } else {
                    buffer.m_unk_4 = consumed + found - byteCount;
                    freeBytes = freeBytes - m_unk_8C[index].m_unk_4 + size;
                    m_unk_74 = (index + 1) % m_bufferCount;
                    break;
                }
            }
            index = index == 0 ? m_bufferCount - 1 : index - 1;
        }
    }
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::FillBuffer(int *output, int sampleCount)
{
    m_mutex.Lock();
    if (m_unk_7C == STATE_PLAYING && !m_unk_8C[m_unk_78].m_unk_14) {
        const int cur = m_unk_64;
        const int target = m_unk_60;
        if (cur != target) {
            if (__builtin_abs(target - cur) < __builtin_abs(m_unk_68))
                m_unk_64 = target;
            else
                m_unk_64 = cur + m_unk_68;
        }
        if (m_unk_3C == 1)
            m_unk_DC = GetDopplerPitch();
        m_unk_6C = (((m_unk_64 * m_unk_38) >> FIXED_SHIFT) * m_unk_DC) >> FIXED_SHIFT;
        if (m_unk_6C == 0)
            m_unk_6C = 1;

        if (m_unk_6C == FIXED_ONE) {
            if (m_unk_3C == 1) {
                if (m_unk_44 == 8) {
                } else if (m_unk_44 == 16) {
                    FillBufferMono16NoInter(output, sampleCount);
                }
            } else if (m_unk_3C == 2) {
                if (m_unk_44 == 8) {
                } else if (m_unk_44 == 16) {
                    FillBufferStereo16NoInter(output, sampleCount);
                }
            }
        } else {
            if (m_unk_3C == 1) {
                if (m_unk_44 == 8) {
                } else if (m_unk_44 == 16) {
                    FillBufferMono16(output, sampleCount);
                }
            } else if (m_unk_3C == 2) {
                if (m_unk_44 == 8) {
                } else if (m_unk_44 == 16) {
                    FillBufferStereo16(output, sampleCount);
                }
            }
        }
    }
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::Init()
{
    m_mutex.Lock();
    m_unk_54 = FIXED_ONE;
    m_unk_60 = FIXED_ONE;
    m_unk_38 = (m_unk_40 << FIXED_SHIFT) / s_driverSampleRate;
    m_unk_98 = 0.0f;
    m_unk_9C = 0.0f;
    m_unk_A0 = 0.0f;
    m_unk_A4 = 0.0f;
    m_unk_A8 = 0.0f;
    m_unk_AC = 0.0f;
    m_unk_B0 = 0.0f;
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_BC = 0;
    m_unk_C0 = FLT_MAX;
    m_unk_C4 = 1.0f;
    m_unk_C8 = 1.0f;
    m_unk_CC = 360.0f;
    m_unk_D0 = 360.0f;
    m_unk_D4 = 0.0f;
    m_unk_D8 = FLT_MAX;
    m_unk_DC = FIXED_ONE;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_4 = false;

    // a quarter of a second in whole samples
    int size = m_unk_3C * m_unk_40 * 250 * (m_unk_44 >> 3) / 1000;
    size -= size % ((m_unk_44 >> 3) * m_unk_3C);
    if (m_unk_80) {
        for (int i = 0; i < m_bufferCount; ++i) {
            DriverBuffer buffer;
            buffer.m_unk_14 = true;
            buffer.m_unk_C = 0;
            buffer.m_unk_10 = 0;
            buffer.m_unk_8 = size;
            buffer.m_unk_4 = 0;
            m_unk_8C.push_back(buffer);
        }
        if (m_bufferCount != static_cast<int>(m_unk_8C.size()))
            printf("[VOX W%d] Could not allocate all buffer for source % d : %d allocated on %d\n", 3, m_unk_80,
                   static_cast<int>(m_unk_8C.size()), m_bufferCount);
        m_bufferCount = m_unk_8C.size();
        if (m_bufferCount <= 0)
            m_unk_7C = STATE_ERROR;
    }
    m_unk_84 = 0;
    m_mutex.Unlock();
}

bool DriverCallbackSourceInterface::NeedData()
{
    m_mutex.Lock();
    bool needed = false;
    if (m_unk_7C != STATE_ERROR && m_unk_8C.size() != 0)
        needed = m_unk_8C[m_unk_74].m_unk_14;
    m_mutex.Unlock();
    return needed;
}

void DriverCallbackInterface::SetDefaultParameter()
{
    float value = 1.0f;
    _Set3DParameter(0, &value);
    value = 343.3f;
    _Set3DParameter(1, &value);
    int number = LINEAR_DISTANCE_CLAMPED;
    _Set3DParameter(2, &number);
    number = 0;
    _Set3DParameter(3, &number);
    float position[3] = {0.0f, 0.0f, 0.0f};
    _Set3DParameter(4, position);
    float velocity[3] = {0.0f, 0.0f, 0.0f};
    _Set3DParameter(5, velocity);
    ListenerOrientation orientation(VoxVector3f(0.0f, 0.0f, -1.0f), VoxVector3f(0.0f, 1.0f, 0.0f));
    _Set3DParameter(6, &orientation);
}

void DriverCallbackSourceInterface::UploadData(void *data, int size)
{
    m_mutex.Lock();
    if (m_unk_7C == STATE_ERROR || size <= 0) {
        m_mutex.Unlock();
        return;
    }
    if (!m_unk_8C[m_unk_74].m_unk_14) {
        printf("[VOX W%d] Trying to upload to source %d, but no buffer free\n", 3, m_unk_80);
    } else {
        m_unk_8C[m_unk_74].m_unk_0 = data;
        m_unk_8C[m_unk_74].m_unk_4 = size;
        m_unk_8C[m_unk_74].m_unk_8 = size;
        m_unk_8C[m_unk_74].m_unk_14 = false;
        m_unk_8C[m_unk_74].m_unk_C = 0;
        m_unk_8C[m_unk_74].m_unk_10 = 0;
        m_unk_74 = (m_unk_74 + 1) % m_bufferCount;
    }
    m_mutex.Unlock();
}

int DriverCallbackSourceInterface::GetState()
{
    m_mutex.Lock();
    int state = m_unk_7C;
    if (state == STATE_PLAYING && m_unk_8C[m_unk_78].m_unk_14)
        state = STATE_STOPPED;
    m_mutex.Unlock();
    return state;
}

void DriverCallbackSourceInterface::FillBufferMono16(int *output, int sampleCount)
{
    int gain;
    int rightGain;
    int distanceGain;
    int span;
    int samplesNeeded;
    short *samples;
    int mixCount;
    int fadeOutStart;
    int fadeOutLength;
    int fadeInEnd;
    int currentLeft;
    int currentRight;
    int leftStep;
    int rightStep;
    int leftGain;
    int directionalGain;
    if (m_unk_7C != STATE_PLAYING)
        return;
    if (m_unk_8C[m_unk_78].m_unk_14)
        return;

    gain = m_unk_54;
    distanceGain = GetDistanceGain();
    directionalGain = GetDirectionalGain();
    int leftPan;
    int rightPan;
    GetStereoPanning(&leftPan, &rightPan);
    gain = (gain * distanceGain) >> FIXED_SHIFT;
    gain = (gain * directionalGain) >> FIXED_SHIFT;
    rightGain = (rightPan * gain) >> FIXED_SHIFT;
    leftGain = (leftPan * gain) >> FIXED_SHIFT;

    span = sampleCount * m_unk_6C;
    samplesNeeded = (span >> FIXED_SHIFT) + 3;
    int position = m_unk_8C[m_unk_78].m_unk_C;
    WorkBuffer *work = DriverCallbackInterface::GetWorkBuffer(samplesNeeded * 4);
    if (work->m_size == 0) {
        m_unk_7C = STATE_ERROR;
        return;
    }
    int byteCount = GetWorkData(static_cast<unsigned char *>(work->m_data), samplesNeeded * 2, span);
    int available = ((byteCount / 2) << FIXED_SHIFT) / m_unk_6C;
    samples = static_cast<short *>(work->m_data);

    if (sampleCount <= available) {
        fadeOutStart = sampleCount + 1;
        mixCount = sampleCount;
        fadeOutLength = 0;
    } else {
        mixCount = available - 1;
        fadeOutLength = m_unk_4C;
        fadeOutStart = mixCount - m_unk_4C;
        if (fadeOutStart < 0) {
            fadeOutLength = mixCount;
            fadeOutStart = 0;
        }
    }
    fadeInEnd = fadeOutStart;
    if (fadeOutStart >= m_unk_4C)
        fadeInEnd = m_unk_4C < sampleCount ? m_unk_4C : sampleCount;

    currentLeft = m_unk_58;
    currentRight = m_unk_5C;
    if (m_unk_50) {
        leftStep = 0;
        rightStep = 0;
        if (fadeInEnd > 0) {
            leftStep = (leftGain - currentLeft) / fadeInEnd;
            rightStep = (rightGain - currentRight) / fadeInEnd;
        }
    } else {
        m_unk_50 = true;
        currentLeft = leftGain;
        currentRight = rightGain;
        leftStep = 0;
        rightStep = 0;
    }

    if (leftStep != 0 || rightStep != 0 || fadeOutLength > 0) {
        for (int i = 0; i < mixCount; ++i) {
            if (i == fadeOutStart) {
                leftStep = -__builtin_abs(currentLeft / fadeOutLength);
                rightStep = -__builtin_abs(currentRight / fadeOutLength);
            }
            if (i < fadeInEnd || i >= fadeOutStart) {
                currentLeft += leftStep;
                currentRight += rightStep;
            }
            int index = position >> FIXED_SHIFT;
            int sample = samples[index];
            sample += ((samples[index + 1] - sample) * (position & FIXED_MASK)) >> FIXED_SHIFT;
            output[2 * i] += (sample * currentLeft) >> FIXED_SHIFT;
            output[2 * i + 1] += (sample * currentRight) >> FIXED_SHIFT;
            position += m_unk_6C;
        }
        currentLeft = leftGain;
        currentRight = rightGain;
    } else {
        for (int i = 0; i < mixCount; ++i) {
            int index = position >> FIXED_SHIFT;
            int sample = samples[index];
            sample += ((samples[index + 1] - sample) * (position & FIXED_MASK)) >> FIXED_SHIFT;
            output[2 * i] += (sample * currentLeft) >> FIXED_SHIFT;
            output[2 * i + 1] += (sample * currentRight) >> FIXED_SHIFT;
            position += m_unk_6C;
        }
    }
    m_unk_58 = currentLeft;
    m_unk_5C = currentRight;
}

void DriverCallbackSourceInterface::FillBufferMono16NoInter(int *output, int sampleCount)
{
    int mixCount;
    int bufferSamples;
    int rightGain;
    int fadeOutStart;
    int fadeOutLength;
    int fadeInEnd;
    int currentLeft;
    int currentRight;
    int leftStep;
    int rightStep;
    int mixed;
    int leftGain;
    if (m_unk_7C != STATE_PLAYING)
        return;
    if (m_unk_8C[m_unk_78].m_unk_14)
        return;
    int gain = m_unk_54;
    if (m_unk_8C[m_unk_78].m_unk_C != 0) {
        ++m_unk_8C[m_unk_78].m_unk_10;
        m_unk_8C[m_unk_78].m_unk_C = 0;
    }

    int distanceGain = GetDistanceGain();
    int directionalGain = GetDirectionalGain();
    gain = (gain * distanceGain) >> FIXED_SHIFT;
    gain = (gain * directionalGain) >> FIXED_SHIFT;
    int leftPan;
    int rightPan;
    GetStereoPanning(&leftPan, &rightPan);
    rightGain = (gain * rightPan) >> FIXED_SHIFT;
    leftGain = (gain * leftPan) >> FIXED_SHIFT;

    int available = GetNbAvailableSamples(sampleCount);
    if (sampleCount <= available) {
        fadeOutStart = sampleCount + 1;
        fadeOutLength = 0;
    } else {
        fadeOutLength = m_unk_4C;
        fadeOutStart = available - m_unk_4C;
        if (fadeOutStart < 0) {
            fadeOutLength = available;
            fadeOutStart = 0;
        }
    }
    fadeInEnd = fadeOutStart;
    if (fadeOutStart >= m_unk_4C)
        fadeInEnd = m_unk_4C < sampleCount ? m_unk_4C : sampleCount;

    mixed = 0;
    currentLeft = m_unk_58;
    currentRight = m_unk_5C;
    if (m_unk_50) {
        leftStep = 0;
        rightStep = 0;
        if (fadeInEnd > 0) {
            leftStep = (leftGain - currentLeft) / fadeInEnd;
            rightStep = (rightGain - currentRight) / fadeInEnd;
        }
    } else {
        m_unk_50 = true;
        currentLeft = leftGain;
        currentRight = rightGain;
        leftStep = 0;
        rightStep = 0;
    }

    while (sampleCount > 0) {
        DriverBuffer *buffer = &m_unk_8C[m_unk_78];
        bufferSamples = (buffer->m_unk_4 >> 1) - buffer->m_unk_10;
        mixCount = bufferSamples < sampleCount ? bufferSamples : sampleCount;
        short *samples = static_cast<short *>(buffer->m_unk_0) + buffer->m_unk_10;
        if (leftStep != 0 || rightStep != 0 || fadeOutLength > 0) {
            for (int i = 0; i < mixCount; ++i) {
                if (mixed == fadeOutStart) {
                    leftStep = -__builtin_abs(currentLeft / fadeOutLength);
                    rightStep = -__builtin_abs(currentRight / fadeOutLength);
                }
                if (mixed < fadeInEnd || mixed >= fadeOutStart) {
                    currentLeft += leftStep;
                    currentRight += rightStep;
                }
                output[0] += (samples[i] * currentLeft) >> FIXED_SHIFT;
                output[1] += (samples[i] * currentRight) >> FIXED_SHIFT;
                output += 2;
                ++mixed;
            }
            currentLeft = leftGain;
            currentRight = rightGain;
        } else {
            for (int i = 0; i < mixCount; ++i) {
                output[0] += (samples[i] * currentLeft) >> FIXED_SHIFT;
                output[1] += (samples[i] * currentRight) >> FIXED_SHIFT;
                output += 2;
            }
        }
        m_unk_84 += mixCount * 2;
        if (bufferSamples == mixCount) {
            m_unk_8C[m_unk_78].m_unk_14 = true;
            m_unk_78 = (m_unk_78 + 1) % m_bufferCount;
            if (m_unk_8C[m_unk_78].m_unk_14)
                break;
        } else {
            m_unk_8C[m_unk_78].m_unk_10 += mixCount;
        }
        sampleCount -= mixCount;
    }
    m_unk_58 = currentLeft;
    m_unk_5C = currentRight;
}

template<typename T, typename U> inline __typeof__(T() - U()) hMinus(T a, U b) { return a - b; }

int DriverCallbackSourceInterface::GetDirectionalGain()
{
    if (m_unk_CC < 360.0f && (m_unk_B0 != 0.0f || m_unk_B4 != 0.0f || m_unk_B8 != 0.0f)) {
        float x;
        float y;
        float z;
        if (m_unk_BC) {
            x = -m_unk_98;
            y = -m_unk_9C;
            z = -m_unk_A0;
        } else {
            x = s_listenerParameters.m_position.x - m_unk_98;
            y = s_listenerParameters.m_position.y - m_unk_9C;
            z = s_listenerParameters.m_position.z - m_unk_A0;
        }
        float product = x * m_unk_B0 + y * m_unk_B4 + z * m_unk_B8;
        float squares = (x * x + y * y + z * z) * (m_unk_B0 * m_unk_B0 + m_unk_B4 * m_unk_B4 + m_unk_B8 * m_unk_B8);
        float angle = acos(sqrt(product * product / squares));
        angle = angle * PI_IN_DEGREES / 3.14159265358979323846;
        if (product < 0.0f)
            angle = PI_IN_DEGREES - angle;

        float innerAngle = m_unk_CC * 0.5f;
        if (angle > innerAngle) {
            float outerAngle = m_unk_D0 * 0.5f;
            if (outerAngle > angle) {
                float outerGain = m_unk_D4;
                float range = outerAngle - innerAngle;
                if (range > 0.0f) {
                    float num = (hMinus(outerAngle, angle)) + outerGain * (hMinus(angle, innerAngle));
                    return static_cast<int>((num / range) * 16384.0f);
                }
            } else {
                return static_cast<int>(m_unk_D4 * 16384.0f);
            }
        }
    }
    return FIXED_ONE;
}

int DriverCallbackSourceInterface::GetDistanceGain()
{
    float x;
    float y;
    float z;
    if (m_unk_BC) {
        x = m_unk_98;
        y = m_unk_9C;
        z = m_unk_A0;
    } else {
        x = m_unk_98 - s_listenerParameters.m_position.x;
        y = m_unk_9C - s_listenerParameters.m_position.y;
        z = m_unk_A0 - s_listenerParameters.m_position.z;
    }
    float distance = sqrtf(x * x + y * y + z * z);

    if (s_distanceModel == INVERSE_DISTANCE) {
        float divisor = (distance - m_unk_C4) * m_unk_C8 + m_unk_C4;
        if (divisor > 0.0f)
            return static_cast<int>(m_unk_C4 / divisor * 16384.0f);
    } else if (s_distanceModel == INVERSE_DISTANCE_CLAMPED) {
        if (m_unk_C4 > distance)
            distance = m_unk_C4;
        else
            distance = m_unk_C0 < distance ? m_unk_C0 : distance;
        float divisor = (distance - m_unk_C4) * m_unk_C8 + m_unk_C4;
        if (divisor > 0.0f)
            return static_cast<int>(m_unk_C4 / divisor * 16384.0f);
    } else if (s_distanceModel == LINEAR_DISTANCE) {
        float refDist = m_unk_C4;
        float rolloff = m_unk_C8;
        float range = m_unk_C0 - refDist;
        if (range > 0.0f) {
            float gain = 1.0f - (distance - refDist) * rolloff / range;
            if (gain < 0.0f) gain = 0.0f;
            return static_cast<int>(gain * 16384.0f);
        }
    } else if (s_distanceModel == LINEAR_DISTANCE_CLAMPED) {
        if (m_unk_C4 > distance)
            distance = m_unk_C4;
        else
            distance = m_unk_C0 < distance ? m_unk_C0 : distance;
        float rolloff = m_unk_C8;
        float range = m_unk_C0 - m_unk_C4;
        if (range > 0.0f) {
            float gain = 1.0f - (distance - m_unk_C4) * rolloff / range;
            if (gain < 0.0f) gain = 0.0f;
            return static_cast<int>(gain * 16384.0f);
        }
    } else if (s_distanceModel == EXPONENT_DISTANCE) {
        if (m_unk_C8 > 0.0f && m_unk_C4 > 0.0f) {
            float gain = pow(distance / m_unk_C4, -m_unk_C8);
            return static_cast<int>(gain * 16384.0f);
        }
    } else if (s_distanceModel == EXPONENT_DISTANCE_CLAMPED) {
        if (m_unk_C8 > 0.0f && m_unk_C4 > 0.0f) {
            if (m_unk_C4 > distance)
                distance = m_unk_C4;
            else
                distance = m_unk_C0 < distance ? m_unk_C0 : distance;
            float gain = pow(distance / m_unk_C4, -m_unk_C8);
            return static_cast<int>(gain * 16384.0f);
        }
    }
    return FIXED_ONE;
}

int DriverCallbackSourceInterface::GetDopplerPitch()
{
    if (s_dopplerFactor > 0.0f) {
        float x;
        float y;
        float z;
        float listenerSpeed;
        if (m_unk_BC) {
            x = -m_unk_98;
            y = -m_unk_9C;
            z = -m_unk_A0;
            listenerSpeed = 0.0f;
        } else {
            x = s_listenerParameters.m_position.x - m_unk_98;
            y = s_listenerParameters.m_position.y - m_unk_9C;
            z = s_listenerParameters.m_position.z - m_unk_A0;
            listenerSpeed = x * s_listenerParameters.m_velocity.x + y * s_listenerParameters.m_velocity.y
                            + z * s_listenerParameters.m_velocity.z;
        }
        float sourceSpeed = x * m_unk_A4 + y * m_unk_A8 + z * m_unk_AC;
        float soundSpeed = sqrtf(x * x + y * y + z * z) * s_alteredSpeedOfSound;
        listenerSpeed = soundSpeed < listenerSpeed ? soundSpeed : listenerSpeed;
        float divisor = soundSpeed - sourceSpeed;
        if (divisor > 0.0f) {
            float pitch = (sourceSpeed - listenerSpeed) / divisor + 1.0f;
            if (pitch > 2.9f)
                pitch = 2.9f;
            else
                pitch = 0.001f > pitch ? 0.001f : pitch;
            return static_cast<int>(pitch * 16384.0f);
        }
    }
    return FIXED_ONE;
}

void DriverCallbackSourceInterface::GetStereoPanning(int *left, int *right)
{
    float cosine;
    float x, y, z, distance;
    if (m_unk_BC) {
        cosine = 0.0f;
        x = m_unk_98;
        y = m_unk_9C;
        z = m_unk_A0;
        distance = sqrtf(x * x + y * y + z * z);
        if (distance > 0.0f)
            cosine = x / distance;
    } else {
        cosine = 0.0f;
        x = m_unk_98 - s_listenerParameters.m_position.x;
        y = m_unk_9C - s_listenerParameters.m_position.y;
        z = m_unk_A0 - s_listenerParameters.m_position.z;
        distance = sqrtf(x * x + y * y + z * z);
        const float frontY = s_listenerParameters.m_orientation.m_front.y;
        const float upZ = s_listenerParameters.m_orientation.m_up.z;
        const float frontZ = s_listenerParameters.m_orientation.m_front.z;
        const float upY = s_listenerParameters.m_orientation.m_up.y;
        const float upX = s_listenerParameters.m_orientation.m_up.x;
        const float frontX = s_listenerParameters.m_orientation.m_front.x;
        if (distance > 0.0f) {
            float sideX = frontY * upZ - upY * frontZ;
            float sideY = frontZ * upX - upZ * frontX;
            float sideZ = upY * frontX - frontY * upX;
            float sideLength = sqrtf(sideX * sideX + sideY * sideY + sideZ * sideZ);
            if (sideLength > 0.0f)
                cosine = x / distance * (sideX / sideLength) + y / distance * (sideY / sideLength)
                         + z / distance * (sideZ / sideLength);
        }
    }
    float rightGain = sqrtf(cosine * 0.5f + 0.5f);
    float leftGain = sqrtf(1.0f - rightGain * rightGain);
    *left = static_cast<int>(leftGain * 16384.0f);
    *right = static_cast<int>(rightGain * 16384.0f);
}

void DriverCallbackSourceInterface::FillBufferStereo16(int *output, int sampleCount)
{
    if (m_unk_7C != STATE_PLAYING)
        return;
    if (m_unk_8C[m_unk_78].m_unk_14)
        return;

    int span = sampleCount * m_unk_6C;
    int bytesNeeded = ((span >> FIXED_SHIFT) + 3) * 4;
    int position = m_unk_8C[m_unk_78].m_unk_C;
    WorkBuffer *work = DriverCallbackInterface::GetWorkBuffer(bytesNeeded);
    if (work->m_size == 0) {
        m_unk_7C = STATE_ERROR;
        return;
    }
    int byteCount = GetWorkData(static_cast<unsigned char *>(work->m_data), bytesNeeded, span);
    int available = ((byteCount / 4) << FIXED_SHIFT) / m_unk_6C;
    short *samples = static_cast<short *>(work->m_data);

    int mixCount;
    int fadeOutStart;
    int fadeOutLength;
    if (sampleCount <= available) {
        fadeOutStart = sampleCount + 1;
        mixCount = sampleCount;
        fadeOutLength = 0;
    } else {
        mixCount = available - 1;
        fadeOutLength = m_unk_4C;
        fadeOutStart = mixCount - m_unk_4C;
        if (fadeOutStart < 0) {
            fadeOutLength = mixCount;
            fadeOutStart = 0;
        }
    }
    int fadeInEnd = fadeOutStart;
    if (fadeOutStart >= m_unk_4C)
        fadeInEnd = m_unk_4C < sampleCount ? m_unk_4C : sampleCount;

    int gain = m_unk_58;
    int step;
    if (m_unk_50) {
        step = 0;
        if (fadeInEnd > 0)
            step = (m_unk_54 - gain) / fadeInEnd;
    } else {
        m_unk_50 = true;
        gain = m_unk_54;
        step = 0;
    }

    if (step != 0 || fadeOutLength > 0) {
        for (int i = 0; i < mixCount; ++i) {
            if (i == fadeOutStart)
                step = -__builtin_abs(gain / fadeOutLength);
            if (i < fadeInEnd || i >= fadeOutStart)
                gain += step;
            int index = position >> FIXED_SHIFT;
            int fraction = position & FIXED_MASK;
            int left = samples[2 * index];
            left += ((samples[2 * (index + 1)] - left) * fraction) >> FIXED_SHIFT;
            output[2 * i] += (left * gain) >> FIXED_SHIFT;
            int right = samples[2 * index + 1];
            right += ((samples[2 * (index + 1) + 1] - right) * fraction) >> FIXED_SHIFT;
            output[2 * i + 1] += (right * gain) >> FIXED_SHIFT;
            position += m_unk_6C;
        }
        gain = m_unk_54;
    } else if (gain != 0) {
        for (int i = 0; i < mixCount; ++i) {
            int index = position >> FIXED_SHIFT;
            int fraction = position & FIXED_MASK;
            int left = samples[2 * index];
            left += ((samples[2 * (index + 1)] - left) * fraction) >> FIXED_SHIFT;
            output[2 * i] += (left * gain) >> FIXED_SHIFT;
            int right = samples[2 * index + 1];
            right += ((samples[2 * (index + 1) + 1] - right) * fraction) >> FIXED_SHIFT;
            output[2 * i + 1] += (right * gain) >> FIXED_SHIFT;
            position += m_unk_6C;
        }
    }
    m_unk_58 = gain;
}

unsigned int DriverCallbackSourceInterface::GetWorkData(unsigned char *output, int byteCount, int step)
{
    int bytesLeft = byteCount;
    if (m_unk_8C[m_unk_78].m_unk_14)
        return 0;

    while (bytesLeft > 0) {
        unsigned int consumed = m_unk_8C[m_unk_78].m_unk_10 * m_unk_88;
        int available = m_unk_8C[m_unk_78].m_unk_4 - consumed;
        const int done = byteCount - bytesLeft;
        if (bytesLeft < available) {
            memcpy(output + done, static_cast<char *>(m_unk_8C[m_unk_78].m_unk_0) + consumed,
                   bytesLeft);
            m_unk_8C[m_unk_78].m_unk_C += step;
            m_unk_8C[m_unk_78].m_unk_10 += m_unk_8C[m_unk_78].m_unk_C >> FIXED_SHIFT;
            m_unk_8C[m_unk_78].m_unk_C &= FIXED_MASK;
            bytesLeft = 0;
            break;
        }

        unsigned char *target = output + done;
        memcpy(target, static_cast<char *>(m_unk_8C[m_unk_78].m_unk_0) + consumed, available);
        bytesLeft -= available;
        m_unk_8C[m_unk_78].m_unk_C += step;
        m_unk_8C[m_unk_78].m_unk_10 += m_unk_8C[m_unk_78].m_unk_C >> FIXED_SHIFT;
        m_unk_8C[m_unk_78].m_unk_C &= FIXED_MASK;

        unsigned int position = m_unk_8C[m_unk_78].m_unk_10;
        unsigned int bufferSamples = m_unk_8C[m_unk_78].m_unk_4 / m_unk_88;
        if (position < bufferSamples) {
            // the sample after the last one is needed for the interpolation
            int next = (m_unk_78 + 1) % m_bufferCount;
            if (m_unk_8C[next].m_unk_14) {
                m_unk_78 = (m_unk_78 + 1) % m_bufferCount;
                m_unk_8C[m_unk_78].m_unk_14 = true;
            } else if (bytesLeft > 0) {
                memcpy(target + available, m_unk_8C[next].m_unk_0, m_unk_88);
                bytesLeft -= m_unk_88;
            }
            break;
        }
        step = m_unk_8C[m_unk_78].m_unk_C + ((position - bufferSamples) << FIXED_SHIFT);
        m_unk_8C[m_unk_78].m_unk_14 = true;
        m_unk_78 = (m_unk_78 + 1) % m_bufferCount;
        if (m_unk_8C[m_unk_78].m_unk_14)
            break;
    }
    m_unk_84 += byteCount - bytesLeft;
    return byteCount - bytesLeft;
}

DriverCallbackSourceInterface::DriverCallbackSourceInterface(void *format, void *bufferCount, unsigned int id)
    : m_unk_3C(0),
      m_unk_40(0),
      m_unk_44(0),
      m_unk_48(0),
      m_unk_50(false),
      m_unk_58(0),
      m_unk_5C(0),
      m_unk_60(FIXED_ONE),
      m_unk_64(FIXED_ONE),
      m_unk_68(0),
      m_unk_6C(FIXED_ONE),
      m_unk_7C(STATE_INITIAL),
      m_unk_80(id)
{
    m_unk_98 = 0.0f;
    m_unk_9C = 0.0f;
    m_unk_A0 = 0.0f;
    m_unk_A4 = 0.0f;
    m_unk_A8 = 0.0f;
    m_unk_AC = 0.0f;
    m_unk_B0 = 0.0f;
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_3C = static_cast<int *>(format)[0];
    m_unk_40 = static_cast<int *>(format)[1];
    m_unk_44 = static_cast<int *>(format)[2];
    m_unk_48 = static_cast<int *>(format)[3];
    m_unk_4C = static_cast<int>(m_unk_40 * 0.003f);
    if (bufferCount)
        m_bufferCount = *static_cast<int *>(bufferCount);
    else
        m_bufferCount = 3;
    m_unk_8 = static_cast<int>(0.1f * FIXED_ONE);
    m_unk_88 = (m_unk_44 >> 3) * m_unk_3C;
}

DriverCallbackInterface::DriverCallbackInterface()
    : m_unk_30(false), m_unk_34(1), m_unk_40(1.0f), m_unk_44(343.3f), m_unk_48(LINEAR_DISTANCE_CLAMPED), m_unk_4C(0)
{
}

DriverCallbackSourceInterface::~DriverCallbackSourceInterface()
{
    Cleanup();
}

void DriverCallbackSourceInterface::Set3DParameter(int parameter, void *data)
{
    m_mutex.Lock();
    if (m_unk_80) {
        float *values = static_cast<float *>(data);
        switch (parameter) {
        case 0:
            m_unk_BC = *static_cast<int *>(data);
            break;
        case 1:
            m_unk_C0 = values[0];
            break;
        case 2:
            m_unk_C4 = values[0];
            break;
        case 3:
            m_unk_C8 = values[0];
            break;
        case 4:
            m_unk_CC = values[0];
            break;
        case 5:
            m_unk_D0 = values[0];
            break;
        case 6:
            m_unk_D4 = values[0];
            break;
        case 8:
            m_unk_98 = values[0];
            m_unk_9C = values[1];
            m_unk_A0 = values[2];
            break;
        case 9:
            m_unk_A4 = values[0];
            m_unk_A8 = values[1];
            m_unk_AC = values[2];
            break;
        case 10:
            m_unk_B0 = values[0];
            m_unk_B4 = values[1];
            m_unk_B8 = values[2];
            break;
        default:
            printf("[VOX W%d] Remote IO source doesn't support property %d\n", 4, parameter);
        }
    }
    m_mutex.Unlock();
}

void DriverCallbackInterface::Set3DParameter(int parameter, void *data)
{
    m_mutex.Lock();
    _Set3DParameter(parameter, data);
    m_mutex.Unlock();
}

void DriverCallbackInterface::_Set3DParameter(int parameter, void *data)
{
    switch (parameter) {
    case 0:
        memcpy(&m_unk_40, data, sizeof(float));
        break;
    case 1:
        memcpy(&m_unk_44, data, sizeof(float));
        break;
    case 2:
        memcpy(&m_unk_48, data, sizeof(int));
        break;
    case 3:
        memcpy(&m_unk_4C, data, sizeof(int));
        break;
    case 4:
        m_unk_50.m_position = *static_cast<VoxVector3f *>(data);
        break;
    case 5:
        m_unk_50.m_velocity = *static_cast<VoxVector3f *>(data);
        break;
    case 6:
        memcpy(&m_unk_50.m_orientation, data, sizeof(m_unk_50.m_orientation));
        break;
    default:
        printf("[VOX W%d] Driver doesn't support property %d\n", 4, parameter);
    }
}

void DriverCallbackSourceInterface::Play()
{
    m_mutex.Lock();
    if (m_unk_7C != STATE_ERROR)
        m_unk_7C = STATE_PLAYING;
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::Pause()
{
    m_mutex.Lock();
    if (m_unk_7C == STATE_PLAYING) {
        m_unk_7C = STATE_PAUSED;
        m_unk_5C = 0;
        m_unk_58 = 0;
    }
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::SetGain(float gain)
{
    m_mutex.Lock();
    if (gain > 1.0f)
        m_unk_54 = FIXED_ONE;
    else if (gain < 0.0f)
        m_unk_54 = 0;
    else
        m_unk_54 = static_cast<int>(gain * 16384.0f);
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::SetPitch(float pitch)
{
    m_mutex.Lock();
    if (pitch > 2.0f)
        m_unk_60 = 2 * FIXED_ONE;
    else if (pitch <= 0.0f)
        m_unk_60 = 1;
    else
        m_unk_60 = static_cast<int>(pitch * 16384.0f);
    if (m_unk_7C == STATE_PLAYING) {
        int steps = FIXED_ONE;
        if (m_unk_8 > s_driverCallbackPeriod)
            steps = (s_driverCallbackPeriod << FIXED_SHIFT) / m_unk_8;
        m_unk_68 = (steps * (m_unk_60 - m_unk_64)) >> FIXED_SHIFT;
    } else {
        m_unk_64 = m_unk_60;
    }
    m_mutex.Unlock();
}

float DriverCallbackSourceInterface::GetGain()
{
    m_mutex.Lock();
    float gain = static_cast<float>(m_unk_54) * (1.0f / FIXED_ONE);
    m_mutex.Unlock();
    return gain;
}

float DriverCallbackSourceInterface::GetPitch()
{
    m_mutex.Lock();
    float pitch = static_cast<float>(m_unk_60) * (1.0f / FIXED_ONE);
    m_mutex.Unlock();
    return pitch;
}

int DriverCallbackSourceInterface::GetByteOffset()
{
    m_mutex.Lock();
    int offset = m_unk_84;
    m_mutex.Unlock();
    return offset;
}

void DriverCallbackSourceInterface::SetByteOffset(int offset)
{
    m_mutex.Lock();
    m_unk_84 = offset;
    m_mutex.Unlock();
}

void DriverCallbackSourceInterface::Cleanup()
{
    m_mutex.Lock();
    m_unk_8C.clear();
    m_mutex.Unlock();
}

void DriverCallbackInterface::FillBuffer(short *output, int sampleCount)
{
    m_mutex.Lock();
    if (m_unk_30)
        _FillBuffer(output, sampleCount);
    m_mutex.Unlock();
}

void DriverCallbackInterface::_FillBuffer(short *output, int sampleCount)
{
    int valueCount = sampleCount * 2;
    const ListenerParameters listener = m_unk_50;
    DriverCallbackSourceInterface::SetGeneral3DParameters(listener, m_unk_48, m_unk_40, m_unk_4C, m_unk_44);

    if (sampleCount > m_sMixingBuffer.m_size) {
        if (m_sMixingBuffer.m_data)
            VoxFree(m_sMixingBuffer.m_data);
        m_sMixingBuffer.m_data = VoxAlloc(valueCount * sizeof(int));
        if (m_sMixingBuffer.m_data) {
            m_sMixingBuffer.m_size = sampleCount;
        } else {
            m_sMixingBuffer.m_size = 0;
            return;
        }
    }
    if (m_sMixingBuffer.m_size > 0) {
        memset(m_sMixingBuffer.m_data, 0, valueCount * sizeof(int));
        typedef std::list<DriverCallbackSourceInterface *, SAllocator<DriverCallbackSourceInterface *> > SourceList;
        for (SourceList::iterator source = m_unk_38.begin(); source != m_unk_38.end(); ++source)
            (*source)->FillBuffer(static_cast<int *>(m_sMixingBuffer.m_data), sampleCount);

        int *mix = static_cast<int *>(m_sMixingBuffer.m_data);
        for (int i = 0; i < valueCount; ++i) {
            int value = mix[i];
            if (static_cast<unsigned int>(value + 0x8000) > 0xffff)
                output[i] = value < 0 ? -0x8000 : 0x7fff;
            else
                output[i] = value;
        }
    }
}

WorkBuffer *DriverCallbackInterface::GetWorkBuffer(int size)
{
    if (m_sWorkBuffer.m_size < size) {
        if (m_sWorkBuffer.m_data)
            VoxFree(m_sWorkBuffer.m_data);
        m_sWorkBuffer.m_data = VoxAlloc(size);
        int newSize = 0;
        if (m_sWorkBuffer.m_data)
            newSize = size;
        m_sWorkBuffer.m_size = newSize;
    }
    return &m_sWorkBuffer;
}

void DriverCallbackInterface::Init(void *)
{
    m_sWorkBuffer.m_size = 0;
    m_sWorkBuffer.m_data = 0;
    m_sMixingBuffer.m_size = 0;
    m_sMixingBuffer.m_data = 0;
    DriverCallbackSourceInterface::enableNeon = false;
}

void DriverCallbackSourceInterface::SetDriverSampleRate(int sampleRate)
{
    s_driverSampleRate = sampleRate;
}

void DriverCallbackSourceInterface::SetDriverCallbackPeriod(float period)
{
    s_driverCallbackPeriod = static_cast<int>(16384.0f * period);
}

void DriverCallbackSourceInterface::FillBufferStereo16NoInter(int *output, int sampleCount)
{
    int mixCount;
    if (m_unk_7C != STATE_PLAYING) {
        return;
    }
    if (m_unk_8C[m_unk_78].m_unk_14) {
        return;
    }
    if (m_unk_8C[m_unk_78].m_unk_C != 0) {
        ++m_unk_8C[m_unk_78].m_unk_10;
        m_unk_8C[m_unk_78].m_unk_C = 0;
    }

    int available = GetNbAvailableSamples(sampleCount);
    int fadeOutStart;
    int fadeOutLength;
    if (sampleCount <= available) {
        fadeOutStart = sampleCount + 1;
        fadeOutLength = 0;
    } else {
        fadeOutLength = m_unk_4C;
        fadeOutStart = available - m_unk_4C;
        if (fadeOutStart < 0) {
            fadeOutLength = available;
            fadeOutStart = 0;
        }
    }
    int fadeInEnd = fadeOutStart;
    if (fadeOutStart >= m_unk_4C) {
        fadeInEnd = m_unk_4C < sampleCount ? m_unk_4C : sampleCount;
    }

    int gain = m_unk_58;
    int step;
    if (m_unk_50) {
        step = 0;
        if (fadeInEnd > 0) {
            step = (m_unk_54 - gain) / fadeInEnd;
        }
    } else {
        m_unk_50 = true;
        gain = m_unk_54;
        step = 0;
    }

    int mixed = 0;
    while (sampleCount > 0) {
        DriverBuffer *buffer = &m_unk_8C[m_unk_78];
        const int &bufferSamples = (buffer->m_unk_4 >> 2) - buffer->m_unk_10;
        mixCount = bufferSamples < sampleCount ? bufferSamples : sampleCount;
        short *samples = static_cast<short *>(buffer->m_unk_0) + buffer->m_unk_10 * 2;
        if (step != 0 || fadeOutLength > 0) {
            for (int i = 0; i < mixCount; ++i) {
                if (mixed == fadeOutStart) {
                    step = -__builtin_abs(gain / fadeOutLength);
                }
                if (mixed < fadeInEnd || mixed >= fadeOutStart) {
                    gain += step;
                }
                output[0] += (samples[2 * i] * gain) >> FIXED_SHIFT;
                output[1] += (samples[2 * i + 1] * gain) >> FIXED_SHIFT;
                output += 2;
                ++mixed;
            }
            gain = m_unk_54;
        } else {
            for (int i = 0; i < mixCount; ++i) {
                output[0] += (samples[2 * i] * gain) >> FIXED_SHIFT;
                output[1] += (samples[2 * i + 1] * gain) >> FIXED_SHIFT;
                output += 2;
            }
        }
        m_unk_84 += mixCount * 4;
        if (bufferSamples == mixCount) {
            m_unk_8C[m_unk_78].m_unk_14 = true;
            m_unk_78 = (m_unk_78 + 1) % m_bufferCount;
            if (m_unk_8C[m_unk_78].m_unk_14) {
                break;
            }
        } else {
            m_unk_8C[m_unk_78].m_unk_10 += mixCount;
        }
        sampleCount -= mixCount;
    }
    m_unk_58 = gain;
}


// Samples in the uploaded buffers, at most the given number; -1 if all buffers are full.
int DriverCallbackSourceInterface::GetNbAvailableSamples(int maximum)
{
    int index = m_unk_78;
    int available = 0;
    for (int i = 0; i < m_bufferCount; ++i) {
        if (m_unk_8C[index].m_unk_14)
            return available;
        available += m_unk_8C[index].m_unk_4 / m_unk_88 - m_unk_8C[index].m_unk_10;
        if (available >= maximum)
            return maximum;
        index = (index + 1) % m_bufferCount;
    }
    return -1;
}

void DriverCallbackSourceInterface::Update(float interval)
{
    m_unk_8 = ((static_cast<int>(16384.0f * interval) - m_unk_8) >> 3) + m_unk_8;
}

}
