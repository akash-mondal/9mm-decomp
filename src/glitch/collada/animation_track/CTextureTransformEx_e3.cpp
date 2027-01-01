// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/animation_track/CTextureTransformEx.h"
#include "glitch/collada/animation_track/CMaterialApplicatorInfo.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "functions.h"
#include <cstring>

namespace glitch { namespace collada { namespace animation_track {

// the channel types of a texture transform
enum {
    CHANNEL_TRANSLATE_U = 0x57,
    CHANNEL_TRANSLATE_V,
    CHANNEL_ROTATION,
    CHANNEL_SCALE_U,
    CHANNEL_SCALE_V
};

static inline void mul(CTextureTransformEx::SData &d, float w)
{
    d.m_unk_0 *= w;
    d.m_unk_4 *= w;
    d.m_unk_8 *= w;
    d.m_unk_C *= w;
    d.m_unk_10 *= w;
}
static inline void add(CTextureTransformEx::SData &d, const CTextureTransformEx::SData &s)
{
    d.m_unk_0 += s.m_unk_0;
    d.m_unk_4 += s.m_unk_4;
    d.m_unk_8 += s.m_unk_8;
    d.m_unk_C += s.m_unk_C;
    d.m_unk_10 += s.m_unk_10;
}
void CTextureTransformEx::getBlendedValueEx(void *values, float *weights, int count, void *result)
{
    SData *source = static_cast<SData *>(values);
    SData data;
    data.m_unk_0 = 0.0f;
    data.m_unk_4 = 0.0f;
    data.m_unk_8 = 0.0f;
    data.m_unk_C = 1.0f;
    data.m_unk_10 = 1.0f;
    for (int i = 0; i < count; ++i, ++source) {
        mul(*source, weights[i]);
        add(data, *source);
    }
    *static_cast<SData *>(result) = data;
}

void CTextureTransformEx::getIdentityValue(void *value) const
{
    SData *data = static_cast<SData *>(value);
    data->m_unk_10 = 1.0f;
    data->m_unk_C = 1.0f;
    data->m_unk_8 = 0.0f;
    data->m_unk_4 = 0.0f;
    data->m_unk_0 = 0.0f;
}

void CTextureTransformEx::applyValueEx(void *target, SData &data, CApplicatorInfo *applicatorInfo)
{
    const core::matrix4 matrix = core::buildTextureTransform<float>(data.m_unk_8 / 180.0f * 3.141596f, core::vector2d<float>(0.5f, 0.5f), core::vector2d<float>(data.m_unk_0, data.m_unk_4), core::vector2d<float>(data.m_unk_C, data.m_unk_10));
    typedef video::detail::IMaterialParameters<video::CMaterial, ISharedMemoryBlockHeader<video::CMaterial> > SParameters;
    static_cast<SParameters *>(target)->setParameter(static_cast<const CMaterialApplicatorInfo *>(applicatorInfo)->m_unk_8, 0, matrix);
}

void CTextureTransformEx::applyBlendedValueEx(void *values, float *weights, int count, void *target)
{
    SData data;
    data.m_unk_0 = 0.0f;
    data.m_unk_4 = 0.0f;
    data.m_unk_8 = 0.0f;
    data.m_unk_C = 1.0f;
    data.m_unk_10 = 1.0f;
    SData *source = static_cast<SData *>(values);
    for (int i = 0; i < count; ++i) {
        const float weight = weights[i];
        source[i].m_unk_0 *= weight;
        source[i].m_unk_4 *= weight;
        source[i].m_unk_8 *= weight;
        source[i].m_unk_C *= weight;
        source[i].m_unk_10 *= weight;
        data.m_unk_0 += source[i].m_unk_0;
        data.m_unk_4 += source[i].m_unk_4;
        data.m_unk_8 += source[i].m_unk_8;
        data.m_unk_C += source[i].m_unk_C;
        data.m_unk_10 += source[i].m_unk_10;
    }
    applyValueEx(target, data, 0);
}

void CTextureTransformEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int channel, int key, void *value)
{
    memcpy(value, static_cast<const float *>(accessor.getOutput(channel).m_data) + key, sizeof(float));
}

static inline void storeChannel(const SAnimationAccessor &accessor, int channel, float value, CTextureTransformEx::SData *data)
{
    switch (accessor.getType(channel)) {
    case CHANNEL_TRANSLATE_U:
        data->m_unk_0 = value;
        break;
    case CHANNEL_TRANSLATE_V:
        data->m_unk_4 = value;
        break;
    case CHANNEL_ROTATION:
        data->m_unk_8 = value;
        break;
    case CHANNEL_SCALE_U:
        data->m_unk_C = value;
        break;
    case CHANNEL_SCALE_V:
        data->m_unk_10 = value;
        break;
    }
}

void CTextureTransformEx::getValueEx(const SAnimationAccessor &accessor, int firstTime, int secondTime, void *out, int &, bool interpolate)
{
    SData *data = static_cast<SData *>(out);
    *data = *static_cast<const SData *>(accessor.getDefaultValue());
    const int channels = accessor.getChannelsCount();
    for (int channel = 0; channel < channels; ++channel) {
        float value;
        int key = 0;
        float ratio;
        interpolate = accessor.findKeyFrameNo(channel, secondTime, key, ratio) & interpolate;
        int baseKey = 0;
        accessor.findKeyFrameNo(channel, firstTime, baseKey);
        if (interpolate)
            getKeyBasedValueEx(accessor, channel, baseKey, key, key + 1, ratio, &value);
        else
            getKeyBasedValueEx(accessor, channel, baseKey, key, &value);
        switch (accessor.getType(channel)) {
        case 0x57: data->m_unk_0 = value; break;
        case 0x58: data->m_unk_4 = value; break;
        case 0x59: data->m_unk_C = value; break;
        case 0x5a: data->m_unk_10 = value; break;
        case 0x5b: data->m_unk_8 = value; break;
        }
    }
}

void CTextureTransformEx::getValueEx(const SAnimationAccessor &accessor, int time, void *out, int &, bool interpolate)
{
    SData *data = static_cast<SData *>(out);
    *data = *static_cast<const SData *>(accessor.getDefaultValue());
    const int channels = accessor.getChannelsCount();
    for (int channel = 0; channel < channels; ++channel) {
        float value;
        int key = 0;
        float ratio;
        interpolate = accessor.findKeyFrameNo(channel, time, key, ratio) & interpolate;
        if (interpolate)
            getKeyBasedValueEx(accessor, channel, key, key + 1, ratio, &value);
        else
            getKeyBasedValueEx(accessor, channel, key, &value);
        switch (accessor.getType(channel)) {
        case 0x57: data->m_unk_0 = value; break;
        case 0x58: data->m_unk_4 = value; break;
        case 0x59: data->m_unk_C = value; break;
        case 0x5a: data->m_unk_10 = value; break;
        case 0x5b: data->m_unk_8 = value; break;
        }
    }
}

void CTextureTransformEx::applyValueEx(const SAnimationAccessor &accessor, int time, void *target, CApplicatorInfo *applicatorInfo, int &keyIndex, bool interpolate)
{
    SData data;
    data.m_unk_0 = 0.0f;
    data.m_unk_4 = 0.0f;
    data.m_unk_8 = 0.0f;
    data.m_unk_C = 1.0f;
    data.m_unk_10 = 1.0f;
    getValueEx(accessor, time, &data, keyIndex, interpolate);
    applyValueEx(target, data, applicatorInfo);
}

}}}
