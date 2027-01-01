// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SChannel.h"
#include "glitch/core/irrMath.h"
#include "glitch/ps/PSConstants.h"

namespace glitch { namespace collada {

namespace {

enum ETimeType
{
	ETT_BYTE_FRAMES = 1,
	ETT_SHORT_FRAMES = 3,
	ETT_MILLISECONDS = 4
};

template<typename T> inline const T *getKeys(const res::vector<int> &times)
{
	return reinterpret_cast<const T *>(times.m_unk_4);
}

// The time of a key frame in milliseconds.
template<typename T, int KeysPerSecond> inline float getExactKeyTime(const res::vector<int> &times, int index)
{
	return static_cast<float>(getKeys<T>(times)[index]) * (1000.0f / KeysPerSecond);
}

template<typename T, int KeysPerSecond> inline int getKeyMilliseconds(const res::vector<int> &times, int index)
{
	return static_cast<int>(getExactKeyTime<T, KeysPerSecond>(times, index));
}

}

// Finds the last key frame that is not later than the time. False: no value between two key frames is needed.
template<typename T, int KeysPerSecond>
bool SAnimationAccessor::findKeyFrameNo(const res::vector<int> &times, int time, int &index) const
{
	const float exactTime = static_cast<float>(time);
	const float keyTime = exactTime / (1000.0f / KeysPerSecond);
	int high = times.m_unk_0 - 1;
	int low = 1;
	while (high >= low) {
		const int middle = (low + high) >> 1;
		if (static_cast<float>(getKeys<T>(times)[middle]) > keyTime)
			high = middle - 1;
		else
			low = middle + 1;
	}
	index = high;
	bool result = false;
	if (getExactKeyTime<T, KeysPerSecond>(times, high) != exactTime) {
		const int last = times.m_unk_0 - 1;
		result = high != last;
	}
	return result;
}

// The same, looks near the key frame found last time first.
template<typename T, int KeysPerSecond>
bool SAnimationAccessor::findKeyFrameNo(const res::vector<int> &times, int time, int &index, int hint) const
{
	const float exactTime = static_cast<float>(time);
	const float keyTime = exactTime / (1000.0f / KeysPerSecond);
	const int last = times.m_unk_0 - 1;
	int key = core::clamp(hint, 0, last);
	const T *keys = getKeys<T>(times);

	if (static_cast<float>(keys[key]) > keyTime && key > 0) {
		--key;
	} else if (key < last) {
		const int next = key + 1;
		if (keyTime > static_cast<float>(keys[next])) {
			key = next;
			if (key < last && keyTime > static_cast<float>(keys[key + 1]))
				++key;
		}
	}

	if (key < last && (static_cast<float>(keys[key]) > keyTime || keyTime > static_cast<float>(keys[key + 1])))
		return findKeyFrameNo<T, KeysPerSecond>(times, time, index);

	index = key;
	return getExactKeyTime<T, KeysPerSecond>(times, key) != exactTime && times.m_unk_0 - 1 != key;
}

template<typename T, int KeysPerSecond>
bool SAnimationAccessor::findKeyFrameNoEx(int channel, const res::vector<int> &times, int time, int &index) const
{
	const bool between = findKeyFrameNo<T, KeysPerSecond>(times, time, index);
	return (getInterpolationType(channel) != 0) & between;
}

template<typename T, int KeysPerSecond>
bool SAnimationAccessor::findKeyFrameNoEx(int channel, const res::vector<int> &times, int time, int &index, float &fraction) const
{
	const bool between = findKeyFrameNoEx<T, KeysPerSecond>(channel, times, time, index);
	if (between) {
		const int end = getKeyMilliseconds<T, KeysPerSecond>(times, index + 1);
		const int start = getKeyMilliseconds<T, KeysPerSecond>(times, index);
		fraction = static_cast<float>(time - start) / static_cast<float>(end - start);
		fraction = core::clamp(fraction, 0.0f, 1.0f);
	}
	return between;
}

template<typename T, int KeysPerSecond>
bool SAnimationAccessor::findKeyFrameNoEx(int channel, const res::vector<int> &times, int time, int &index, float &fraction, int hint) const
{
	const bool found = findKeyFrameNo<T, KeysPerSecond>(times, time, index, hint);
	const bool between = (getInterpolationType(channel) != 0) & found;
	if (between) {
		const int start = getKeyMilliseconds<T, KeysPerSecond>(times, index);
		const int length = getKeyMilliseconds<T, KeysPerSecond>(times, index + 1) - start;
		if (length == 0)
			return false;
		fraction = static_cast<float>(time - start) / static_cast<float>(length);
		fraction = core::clamp(fraction, 0.0f, 1.0f);
	}
	return between;
}

int SAnimationAccessor::getLength(int index) const
{
	const int timeIndex = m_unk_0->m_unk_8[index].m_timeIndex;
	const glitch::res::vector<int> &keys = m_unk_4->m_keys[timeIndex];
	return getKeyTime(index, keys.m_unk_0 - 1) - getKeyTime(index, 0);
}

bool SAnimationAccessor::findKeyFrameNo(int channel, int time, int &index, float &fraction) const
{
	return findKeyFrameNo(channel, getKeyTime(channel), time, index, fraction);
}

bool SAnimationAccessor::findKeyFrameNo(int channel, const res::vector<int> &times, int time, int &index, float &fraction) const
{
	if (m_unk_8->m_unk_D) {
		if (m_unk_8->m_block != time) {
			m_unk_8->m_block = time;
			switch (getTimeInternalType(0)) {
			case ETT_BYTE_FRAMES:
				m_unk_8->m_unk_C = findKeyFrameNoEx<unsigned char, 30>(channel, times, time, m_unk_8->m_unk_8, m_unk_8->m_unk_0);
				break;
			case ETT_SHORT_FRAMES:
				m_unk_8->m_unk_C = findKeyFrameNoEx<unsigned short, 30>(channel, times, time, m_unk_8->m_unk_8, m_unk_8->m_unk_0);
				break;
			case ETT_MILLISECONDS:
				m_unk_8->m_unk_C = findKeyFrameNoEx<int, 1000>(channel, times, time, m_unk_8->m_unk_8, m_unk_8->m_unk_0);
				break;
			}
		}
		fraction = m_unk_8->m_unk_0;
		index = m_unk_8->m_unk_8;
		return m_unk_8->m_unk_C;
	}

	switch (getTimeInternalType(0)) {
	case ETT_BYTE_FRAMES:
		return findKeyFrameNoEx<unsigned char, 30>(channel, times, time, index, fraction);
	case ETT_SHORT_FRAMES:
		return findKeyFrameNoEx<unsigned short, 30>(channel, times, time, index, fraction);
	case ETT_MILLISECONDS:
		return findKeyFrameNoEx<int, 1000>(channel, times, time, index, fraction);
	}
	return false;
}

bool SAnimationAccessor::findKeyFrameNo(int channel, int time, int &index) const
{
	return findKeyFrameNo(channel, getKeyTime(channel), time, index);
}

bool SAnimationAccessor::findKeyFrameNo(int channel, const res::vector<int> &times, int time, int &index) const
{
	if (m_unk_8->m_unk_D) {
		if (m_unk_8->m_block != time) {
			m_unk_8->m_block = time;
			switch (getTimeInternalType(0)) {
			case ETT_BYTE_FRAMES:
				m_unk_8->m_unk_C = findKeyFrameNoEx<unsigned char, 30>(channel, times, time, m_unk_8->m_unk_8);
				break;
			case ETT_SHORT_FRAMES:
				m_unk_8->m_unk_C = findKeyFrameNoEx<unsigned short, 30>(channel, times, time, m_unk_8->m_unk_8);
				break;
			case ETT_MILLISECONDS:
				m_unk_8->m_unk_C = findKeyFrameNoEx<int, 1000>(channel, times, time, m_unk_8->m_unk_8);
				break;
			}
		}
		index = m_unk_8->m_unk_8;
		return m_unk_8->m_unk_C;
	}

	switch (getTimeInternalType(0)) {
	case ETT_BYTE_FRAMES:
		return findKeyFrameNoEx<unsigned char, 30>(channel, times, time, index);
	case ETT_SHORT_FRAMES:
		return findKeyFrameNoEx<unsigned short, 30>(channel, times, time, index);
	case ETT_MILLISECONDS:
		return findKeyFrameNoEx<int, 1000>(channel, times, time, index);
	}
	return false;
}

bool SAnimationAccessor::findKeyFrameNo(int channel, int time, int &index, float &fraction, int hint) const
{
	return findKeyFrameNo(channel, getKeyTime(channel), time, index, fraction, hint);
}

bool SAnimationAccessor::findKeyFrameNo(int channel, const res::vector<int> &times, int time, int &index, float &fraction, int hint) const
{
	if (m_unk_8->m_unk_D) {
		if (m_unk_8->m_block != time) {
			m_unk_8->m_block = time;
			switch (getTimeInternalType(0)) {
			case ETT_BYTE_FRAMES:
				m_unk_8->m_unk_C = findKeyFrameNoEx<unsigned char, 30>(channel, times, time, m_unk_8->m_unk_8, m_unk_8->m_unk_0, hint);
				break;
			case ETT_SHORT_FRAMES:
				m_unk_8->m_unk_C = findKeyFrameNoEx<unsigned short, 30>(channel, times, time, m_unk_8->m_unk_8, m_unk_8->m_unk_0, hint);
				break;
			case ETT_MILLISECONDS:
				m_unk_8->m_unk_C = findKeyFrameNoEx<int, 1000>(channel, times, time, m_unk_8->m_unk_8, m_unk_8->m_unk_0, hint);
				break;
			}
		}
		fraction = m_unk_8->m_unk_0;
		index = m_unk_8->m_unk_8;
		return m_unk_8->m_unk_C;
	}

	switch (getTimeInternalType(0)) {
	case ETT_BYTE_FRAMES:
		return findKeyFrameNoEx<unsigned char, 30>(channel, times, time, index, fraction, hint);
	case ETT_SHORT_FRAMES:
		return findKeyFrameNoEx<unsigned short, 30>(channel, times, time, index, fraction, hint);
	case ETT_MILLISECONDS:
		return findKeyFrameNoEx<int, 1000>(channel, times, time, index, fraction, hint);
	}
	return false;
}

int SAnimationAccessor::getType(int index) const
{
	return m_unk_0->m_unk_10[index].m_unk_8;
}

void SAnimationAccessor::getValue(int firstTime, int secondTime, void *value, int &key, bool interpolate) const
{
	m_unk_0->m_trackEx->getValue(*this, firstTime, secondTime, value, key, interpolate);
}

void SAnimationAccessor::applyValue(int time, void *target, animation_track::CApplicatorInfo *info, int &key, bool interpolate) const
{
	m_unk_0->m_trackEx->applyValue(*this, time, target, info, key, interpolate);
}

void SAnimationAccessor::applyValue(int firstTime, int secondTime, void *target, animation_track::CApplicatorInfo *info, int &key, bool interpolate) const
{
	m_unk_0->m_trackEx->applyValue(*this, firstTime, secondTime, target, info, key, interpolate);
}

void SAnimationAccessor::getValue(int time, void *value, int &key, bool interpolate) const
{
	m_unk_0->m_trackEx->getValue(*this, time, value, key, interpolate);
}

int SAnimationAccessor::getChannelsCount() const
{
	return m_unk_0->m_channelCount;
}

const void *SAnimationAccessor::getDefaultValue() const
{
	return m_unk_0->m_unk_18->m_defaultValue;
}

const SAnimationAccessor::SOutput &SAnimationAccessor::getOutput(int index) const
{
	return reinterpret_cast<const SOutput &>(m_unk_4->m_keys[m_unk_0->m_unk_8[index].m_outputIndex]);
}

const float *SAnimationAccessor::getScales() const
{
	return m_unk_0->m_unk_1C->m_scales;
}

const float *SAnimationAccessor::getOffsets() const
{
	return m_unk_0->m_unk_1C->m_offsets;
}

bool SAnimationAccessor::hasDefaultValue() const
{
	return m_unk_0->m_unk_18 != 0;
}

}}
