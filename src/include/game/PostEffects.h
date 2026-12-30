#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/vector4d.h"

// size 0x98
struct PostEffects {
    enum EPostEffects { EPOST_EFFECTS_N1 = -1, EPOST_EFFECTS_0 = 0, EPOST_EFFECTS_1 = 1, EPOST_EFFECTS_5 = 5, EPOST_EFFECTS_7 = 7, EPOST_EFFECTS_8 = 8, EPOST_EFFECTS_9 = 9 }; // values seen in the code, names unknown
    struct EffectParam;
    struct EffectParamBloom;
    struct EffectParamBloomHD;
    struct EffectParamBrightness;
    struct EffectParamBulletTime;
    struct EffectParamDepthOfField;
    struct EffectParamDesaturate;
    struct EffectParamFilter;
    struct EffectParamFlash;
    struct EffectParamKillCam;
    struct EffectParamLens;
    struct EffectParamNull;
    struct EffectParamPhoto;
    struct EffectParamRadialBlur;
    struct EffectParamShockWave;
    // size about 0x8 (never allocated alone)
    struct EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x11416a
        virtual void Apply(); // slot +0x04 0x113630
        HEADER_INLINE virtual void Activate(); // slot +0x08 0x117298
        HEADER_INLINE virtual bool NeedsBufferRefresh(); // slot +0x0C 0x11729e
        HEADER_INLINE virtual bool NeedsSceneRedraw(); // slot +0x10 0x1172a8
        HEADER_INLINE virtual float GetDownScaleFactor(); // slot +0x14 0x1172b2

        boost::intrusive_ptr<glitch::video::CMaterial> m_material; // +0x4
    };
    // size 0x4C
    struct EffectParamBloom : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116ec8
        virtual void Apply(); // slot +0x04 0x113bcc

        HEADER_INLINE EffectParamBloom(); // 0x1172de

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        glitch::core::vector4d<float> m_unk_10; // +0x10
        glitch::core::vector4d<float> m_unk_20; // +0x20
        glitch::core::vector4d<float> m_unk_30; // +0x30
        unsigned short m_unk_40; // +0x40
        unsigned short m_unk_42; // +0x42
        unsigned short m_unk_44; // +0x44
        unsigned short m_unk_46; // +0x46
        unsigned short m_unk_48; // +0x48
    };
    // size 0x4C
    struct EffectParamBloomHD : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116d68
        virtual void Apply(); // slot +0x04 0x113b12

        HEADER_INLINE EffectParamBloomHD(); // 0x11731a

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        glitch::core::vector4d<float> m_unk_10; // +0x10
        glitch::core::vector4d<float> m_unk_20; // +0x20
        glitch::core::vector4d<float> m_unk_30; // +0x30
        unsigned short m_unk_40; // +0x40
        unsigned short m_unk_42; // +0x42
        unsigned short m_unk_44; // +0x44
        unsigned short m_unk_46; // +0x46
        unsigned short m_unk_48; // +0x48
    };
    // size 0x10
    struct EffectParamBrightness : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x114190
        virtual void Apply(); // slot +0x04 0x113cda
        virtual void Activate(); // slot +0x08 0x113860
        HEADER_INLINE virtual float GetDownScaleFactor(); // slot +0x14 0x1172c6

        float m_unk_8; // +0x8
        bool m_unk_C; // +0xC
        unsigned short m_unk_E; // +0xE
    };
    // size 0x18
    struct EffectParamBulletTime : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116904
        virtual void Apply(); // slot +0x04 0x1138e8
        virtual void Activate(); // slot +0x08 0x113854
        HEADER_INLINE virtual float GetDownScaleFactor(); // slot +0x14 0x1172d2

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        bool m_unk_10; // +0x10
        unsigned short m_unk_12; // +0x12
        unsigned short m_unk_14; // +0x14
    };
    // size 0x14
    struct EffectParamDepthOfField : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x11719e
        virtual void Apply(); // slot +0x04 0x113dda

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        unsigned short m_unk_10; // +0x10
        unsigned short m_unk_12; // +0x12
    };
    // size 0x10
    struct EffectParamDesaturate : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116a0a
        virtual void Apply(); // slot +0x04 0x113648
        virtual void Activate(); // slot +0x08 0x11386c
        HEADER_INLINE virtual float GetDownScaleFactor(); // slot +0x14 0x1172ba

        float m_unk_8; // +0x8
        bool m_unk_C; // +0xC
        unsigned short m_unk_E; // +0xE
    };
    // size 0x48
    struct EffectParamFilter : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116a88
        virtual void Apply(); // slot +0x04 0x1139ba

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
        float m_unk_14; // +0x14
        glitch::core::vector3df m_unk_18; // +0x18
        glitch::core::vector3df m_unk_24; // +0x24
        glitch::core::vector3df m_unk_30; // +0x30
        unsigned short m_unk_3C; // +0x3C
        unsigned short m_unk_3E; // +0x3E
        unsigned short m_unk_40; // +0x40
        unsigned short m_unk_42; // +0x42
        unsigned short m_unk_44; // +0x44
        unsigned short m_unk_46; // +0x46
    };
    // size 0x28
    struct EffectParamFlash : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116c86
        virtual void Apply(); // slot +0x04 0x113940
        virtual void Activate(); // slot +0x08 0x113878
        virtual bool NeedsBufferRefresh(); // slot +0x0C 0x113636

        HEADER_INLINE EffectParamFlash(); // 0x117356

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        glitch::core::vector4d<float> m_unk_10; // +0x10
        bool m_unk_20; // +0x20
        unsigned short m_unk_22; // +0x22
        unsigned short m_unk_24; // +0x24
        unsigned short m_unk_26; // +0x26
    };
    // size 0x14
    struct EffectParamKillCam : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x11678e
        virtual void Apply(); // slot +0x04 0x1138b2
        virtual void Activate(); // slot +0x08 0x113844
        virtual bool NeedsBufferRefresh(); // slot +0x0C 0x11364e
        virtual bool NeedsSceneRedraw(); // slot +0x10 0x113660

        int m_unk_8; // +0x8
        float m_unk_C; // +0xC
        unsigned short m_unk_10; // +0x10
    };
    // size 0x20
    struct EffectParamLens : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x11680c
        virtual void Apply(); // slot +0x04 0x113e2e

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
        float m_unk_14; // +0x14
        unsigned short m_unk_18; // +0x18
        unsigned short m_unk_1A; // +0x1A
        unsigned short m_unk_1C; // +0x1C
        unsigned short m_unk_1E; // +0x1E
    };
    // size 0x8
    struct EffectParamNull : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x1169aa
        virtual void Apply(); // slot +0x04 0x11383e
    };
    // size 0x14
    struct EffectParamPhoto : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x116be0
        virtual void Apply(); // slot +0x04 0x113c86

        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        unsigned short m_unk_10; // +0x10
        unsigned short m_unk_12; // +0x12
    };
    // size 0x18
    struct EffectParamRadialBlur : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x117028
        virtual void Apply(); // slot +0x04 0x113d86

        glitch::core::vector2df m_unk_8; // +0x8
        float m_unk_10; // +0x10
        unsigned short m_unk_14; // +0x14
        unsigned short m_unk_16; // +0x16
    };
    // size 0x28
    struct EffectParamShockWave : PostEffects::EffectParam {
        virtual void Init(boost::intrusive_ptr<glitch::video::CMaterial>); // slot +0x00 0x1170c8
        virtual void Apply(); // slot +0x04 0x113d10

        glitch::core::vector2df m_unk_8; // +0x8
        float m_unk_10; // +0x10
        glitch::core::vector3df m_unk_14; // +0x14
        unsigned short m_unk_20; // +0x20
        unsigned short m_unk_22; // +0x22
        unsigned short m_unk_24; // +0x24
    };
    virtual ~PostEffects(); // slot +0x00 0x11420e

    PostEffects(glitch::scene::CSceneManager *); // 0x1143d6
    void DesactivateEffect(); // 0x113672
    void PreDraw_2(); // 0x11369a
    void ActivateEffect(PostEffects::EPostEffects); // 0x11375a
    bool SkipDraw(); // 0x113884
    void OnResize(const glitch::core::dimension2di &, const glitch::core::dimension2di &); // 0x113ec6
    void PreDraw(); // 0x113f92
    void PostDraw(bool); // 0x116252

    static int nTargetCounter;
    static glitch::core::dimension2di k_dstSize; // 0x58dd20
    static glitch::core::dimension2di k_srcSize; // 0x58dd18

    glitch::scene::CSceneManager *m_sceneManager; // +0x4
    PostEffects::EPostEffects m_unk_8; // +0x8
    PostEffects::EffectParam *m_unk_C[15]; // +0xC
    boost::intrusive_ptr<glitch::video::IRenderTarget> m_unk_48; // +0x48
    boost::intrusive_ptr<glitch::video::IRenderTarget> m_unk_4C; // +0x4C
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_50; // +0x50
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_54; // +0x54
    boost::intrusive_ptr<glitch::video::IRenderBuffer> m_unk_58; // +0x58
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_5C; // +0x5C
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_60; // +0x60
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_64; // +0x64
    glitch::core::recti m_unk_68; // +0x68, on the screen
    glitch::core::recti m_unk_78; // +0x78, in the texture
    glitch::core::vector2df m_unk_88; // +0x88
    glitch::core::dimension2di m_unk_90; // +0x90
};
SIZE_IS(PostEffects, 0x98);
AT(PostEffects, m_sceneManager, 0x4);
AT(PostEffects, m_unk_C, 0xC);
SIZE_IS(PostEffects::EffectParam, 0x8); // estimated
AT(PostEffects::EffectParam, m_material, 0x4);
SIZE_IS(PostEffects::EffectParamBloom, 0x4C);
AT(PostEffects::EffectParamBloom, m_unk_8, 0x8);
AT(PostEffects::EffectParamBloom, m_unk_40, 0x40);
AT(PostEffects::EffectParamBloom, m_unk_48, 0x48);
SIZE_IS(PostEffects::EffectParamBloomHD, 0x4C);
AT(PostEffects::EffectParamBloomHD, m_unk_8, 0x8);
AT(PostEffects::EffectParamBloomHD, m_unk_40, 0x40);
AT(PostEffects::EffectParamBloomHD, m_unk_48, 0x48);
SIZE_IS(PostEffects::EffectParamBrightness, 0x10);
AT(PostEffects::EffectParamBrightness, m_unk_8, 0x8);
AT(PostEffects::EffectParamBrightness, m_unk_E, 0xE);
SIZE_IS(PostEffects::EffectParamBulletTime, 0x18);
AT(PostEffects::EffectParamBulletTime, m_unk_8, 0x8);
AT(PostEffects::EffectParamBulletTime, m_unk_10, 0x10);
AT(PostEffects::EffectParamBulletTime, m_unk_14, 0x14);
SIZE_IS(PostEffects::EffectParamDepthOfField, 0x14);
AT(PostEffects::EffectParamDepthOfField, m_unk_8, 0x8);
AT(PostEffects::EffectParamDepthOfField, m_unk_12, 0x12);
SIZE_IS(PostEffects::EffectParamDesaturate, 0x10);
AT(PostEffects::EffectParamDesaturate, m_unk_8, 0x8);
AT(PostEffects::EffectParamDesaturate, m_unk_E, 0xE);
SIZE_IS(PostEffects::EffectParamFilter, 0x48);
AT(PostEffects::EffectParamFilter, m_unk_8, 0x8);
AT(PostEffects::EffectParamFilter, m_unk_24, 0x24);
AT(PostEffects::EffectParamFilter, m_unk_46, 0x46);
SIZE_IS(PostEffects::EffectParamFlash, 0x28);
AT(PostEffects::EffectParamFlash, m_unk_8, 0x8);
AT(PostEffects::EffectParamFlash, m_unk_20, 0x20);
AT(PostEffects::EffectParamFlash, m_unk_26, 0x26);
SIZE_IS(PostEffects::EffectParamKillCam, 0x14);
AT(PostEffects::EffectParamKillCam, m_unk_8, 0x8);
AT(PostEffects::EffectParamKillCam, m_unk_10, 0x10);
SIZE_IS(PostEffects::EffectParamLens, 0x20);
AT(PostEffects::EffectParamLens, m_unk_8, 0x8);
AT(PostEffects::EffectParamLens, m_unk_18, 0x18);
AT(PostEffects::EffectParamLens, m_unk_1E, 0x1E);
SIZE_IS(PostEffects::EffectParamNull, 0x8);
SIZE_IS(PostEffects::EffectParamPhoto, 0x14);
AT(PostEffects::EffectParamPhoto, m_unk_8, 0x8);
AT(PostEffects::EffectParamPhoto, m_unk_12, 0x12);
SIZE_IS(PostEffects::EffectParamRadialBlur, 0x18);
AT(PostEffects::EffectParamRadialBlur, m_unk_8, 0x8);
AT(PostEffects::EffectParamRadialBlur, m_unk_16, 0x16);
SIZE_IS(PostEffects::EffectParamShockWave, 0x28);
AT(PostEffects::EffectParamShockWave, m_unk_8, 0x8);
AT(PostEffects::EffectParamShockWave, m_unk_20, 0x20);
AT(PostEffects::EffectParamShockWave, m_unk_24, 0x24);
