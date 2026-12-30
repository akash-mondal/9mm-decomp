#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
// where the last search in a track ended
struct SAnimationCache {
    SAnimationCache() : m_block(-1), m_unk_D(false) {}

    int m_unk_0; // +0x0
    int m_block; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    bool m_unk_D; // +0xD
};
struct SAnimationAccessor {
    SAnimationAccessor() {}
    SAnimationAccessor(glitch::collada::SAnimation *animation, glitch::collada::SAnimationData *data, glitch::collada::SAnimationCache *cache)
        : m_unk_0(reinterpret_cast<int>(animation)), m_unk_4(reinterpret_cast<int>(data)), m_unk_8(reinterpret_cast<float *>(cache)) {}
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
    float findKeyFrameNo(int, int, int &) const; // 0x3c2d2a
    bool findKeyFrameNo(int, const glitch::res::vector<int> &, int, int &, float &) const; // 0x3c2d74
    bool findKeyFrameNo(int, int, int &, float &) const; // 0x3c2eee
    int getLength(int) const; // 0x3c2f3e
    template<typename M0, int M1> bool findKeyFrameNo(const glitch::res::vector<int> &, int, int &) const; // 0x3c2fea
    template<typename M0, int M1> bool findKeyFrameNo(const glitch::res::vector<int> &, int, int &, int) const; // 0x3c305e
    template<typename M0, int M1> bool findKeyFrameNoEx(int, const glitch::res::vector<int> &, int, int &, float &, int) const; // 0x3c3174
    template<typename M0, int M1> bool findKeyFrameNoEx(int, const glitch::res::vector<int> &, int, int &) const; // 0x3c34b2
    template<typename M0, int M1> bool findKeyFrameNoEx(int, const glitch::res::vector<int> &, int, int &, float &) const; // 0x3c3522

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    float *m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::SAnimationAccessor, 0xC); // estimated
AT(glitch::collada::SAnimationAccessor, m_unk_0, 0x0);
AT(glitch::collada::SAnimationAccessor, m_unk_8, 0x8);
