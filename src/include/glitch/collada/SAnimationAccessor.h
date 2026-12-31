#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/vector.h"
#include "glitch/collada/SAnimation.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
// where the last search in a track ended
struct SAnimationCache {
    SAnimationCache() : m_block(-1), m_unk_D(false) {}
    SAnimationCache(bool isShared) : m_block(-1), m_unk_D(isShared) {}

    float m_unk_0; // +0x0, position between two key frames
    int m_block; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    bool m_unk_D; // +0xD
};
const double MillisecondsPerFrame = 33.333332;
// the times and values of all key frames of a file
struct SAnimationData {
    int m_unk_0; // +0x0
    glitch::res::vector<int> m_keys[1]; // +0x4
};
struct SAnimationAccessor {
    SAnimationAccessor() {}
    SAnimationAccessor(glitch::collada::SAnimation *animation, glitch::collada::SAnimationData *data, glitch::collada::SAnimationCache *cache)
        : m_unk_0(animation), m_unk_4(data), m_unk_8(cache) {}
    struct SOutput {
        int m_count; // +0x0
        const void *m_data; // +0x4
    };
    bool hasDefaultValue() const; // 0x3c2824
    const float *getOffsets() const; // 0x3c283a
    const float *getScales() const; // 0x3c284a
    const SOutput &getOutput(int) const; // 0x3c285a
    const void *getDefaultValue() const; // 0x3c2878
    int getChannelsCount() const; // 0x3c2888
    void getValue(int, void *, int &, bool) const; // 0x3c2896
    void applyValue(int, int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, bool) const; // 0x3c28d4
    void applyValue(int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, bool) const; // 0x3c2924
    void getValue(int, int, void *, int &, bool) const; // 0x3c296a
    int getType(int) const; // 0x3c29b0
    bool findKeyFrameNo(int, const glitch::res::vector<int> &, int, int &, float &, int) const; // 0x3c29c8
    bool findKeyFrameNo(int, int, int &, float &, int) const; // 0x3c2b74
    bool findKeyFrameNo(int, const glitch::res::vector<int> &, int, int &) const; // 0x3c2bcc
    bool findKeyFrameNo(int, int, int &) const; // 0x3c2d2a
    bool findKeyFrameNo(int, const glitch::res::vector<int> &, int, int &, float &) const; // 0x3c2d74
    bool findKeyFrameNo(int, int, int &, float &) const; // 0x3c2eee
    int getLength(int) const; // 0x3c2f3e
    template<typename M0, int M1> bool findKeyFrameNo(const glitch::res::vector<int> &, int, int &) const; // 0x3c2fea
    template<typename M0, int M1> bool findKeyFrameNo(const glitch::res::vector<int> &, int, int &, int) const; // 0x3c305e
    template<typename M0, int M1> bool findKeyFrameNoEx(int, const glitch::res::vector<int> &, int, int &, float &, int) const; // 0x3c3174
    template<typename M0, int M1> bool findKeyFrameNoEx(int, const glitch::res::vector<int> &, int, int &) const; // 0x3c34b2
    template<typename M0, int M1> bool findKeyFrameNoEx(int, const glitch::res::vector<int> &, int, int &, float &) const; // 0x3c3522

    // inlined everywhere in the original
    FORCE_INLINE int getInterpolationType(int index) const { return m_unk_0->m_unk_8[index].m_interpolation; }
    FORCE_INLINE int getTimeInternalType(int index) const { return m_unk_0->m_unk_8[index].m_timeType; }
    FORCE_INLINE const glitch::res::vector<int> &getKeyTime(int index) const { return m_unk_4->m_keys[m_unk_0->m_unk_8[index].m_timeIndex]; }
    FORCE_INLINE int getKeyTime(int index, int key) const
    {
        const glitch::res::vector<int> &keys = getKeyTime(index);
        switch (getTimeInternalType(0)) {
        case 1: return static_cast<int>(reinterpret_cast<const unsigned char *>(keys.m_unk_4)[key] * MillisecondsPerFrame);
        case 3: return static_cast<int>(reinterpret_cast<const unsigned short *>(keys.m_unk_4)[key] * MillisecondsPerFrame);
        case 4: return keys.m_unk_4[key];
        }
        return 0;
    }
    FORCE_INLINE int getStart(int index) const { return getKeyTime(index, 0); }
    FORCE_INLINE int getEnd(int index) const { return getKeyTime(index, getKeyTime(index).m_unk_0 - 1); }

    const glitch::collada::SAnimation *m_unk_0; // +0x0
    const glitch::collada::SAnimationData *m_unk_4; // +0x4
    glitch::collada::SAnimationCache *m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::SAnimationAccessor, 0xC); // estimated
AT(glitch::collada::SAnimationAccessor, m_unk_0, 0x0);
AT(glitch::collada::SAnimationAccessor, m_unk_8, 0x8);
