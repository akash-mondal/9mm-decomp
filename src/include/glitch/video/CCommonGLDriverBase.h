#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/rect.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IMultipleRenderTarget.h"
#include "glitch/video/IRenderBuffer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace video {
// size about 0x790 (never allocated alone)
struct CCommonGLDriverBase : glitch::video::IVideoDriver {
    struct CBufferBase;
    struct CFramebufferBase;
    struct CRenderBufferBase;
    struct CRenderTargetBase;
    struct CTextureBase;
    struct SShadowRenderState;
    // size about 0x20 (never allocated alone)
    struct CBufferBase : glitch::video::IBuffer {
        HEADER_INLINE virtual ~CBufferBase(); // slot +0x00 0x382906
        virtual int getMappedPtr() const; // slot +0x1C 0x366148

        CBufferBase(glitch::video::CCommonGLDriverBase *, glitch::video::E_BUFFER_TYPE, glitch::video::E_BUFFER_USAGE, unsigned int, void *, bool); // 0x3667ca

        glitch::video::CCommonGLDriverBase *m_commonGLDriverBase; // +0x14
        unsigned int m_unk_18; // +0x18
        int m_mappedPtr; // +0x1C
    };
    // size about 0x40 (never allocated alone)
    struct CFramebufferBase : glitch::video::IVideoDriver::IFramebuffer {
        HEADER_INLINE virtual ~CFramebufferBase(); // slot +0x00 0x3821bc
        virtual void unbind(); // slot +0x14 0x366162

        CFramebufferBase(glitch::video::CCommonGLDriverBase *, const glitch::core::dimension2di &); // 0x366596

        int m_unk_2C; // +0x2C
        int m_unk_30; // +0x30
        int m_unk_34; // +0x34
        int m_unk_38; // +0x38
        int m_unk_3C; // +0x3C
    };
    // size about 0x14 (never allocated alone)
    struct CRenderBufferBase : glitch::video::IRenderBuffer {
        HEADER_INLINE ~CRenderBufferBase(); // 0x382196
    };
    // size about 0x64 (never allocated alone)
    struct CRenderTargetBase : glitch::video::IMultipleRenderTarget {
        struct SAttachment;
        // size about 0x8 (never allocated alone)
        struct SAttachment {
            HEADER_INLINE ~SAttachment(); // 0x38138a

            unsigned short m_unk_0; // +0x0
            bool m_unk_2; // +0x2
            bool m_unk_3; // +0x3
            glitch::IReferenceCounted *m_referenceCounted; // +0x4
        };
        HEADER_INLINE virtual ~CRenderTargetBase(); // slot +0x00 0x3844fa
        virtual unsigned char getColorFormat() const; // slot +0x18 0x366168
        virtual bool addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &); // slot +0x1C 0x3670f2
        virtual bool addTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int); // slot +0x20 0x36708c
        virtual bool setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &, unsigned int); // slot +0x24 0x3670c6
        virtual bool setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int, unsigned int); // slot +0x28 0x367052
        virtual bool getTargetCount(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE) const; // slot +0x2C 0x366b5e
        virtual bool removeTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, unsigned int); // slot +0x30 0x36711e

        CRenderTargetBase(glitch::video::CCommonGLDriverBase *); // 0x3665e6
        unsigned short *setTarget(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, glitch::video::E_PIXEL_FORMAT, const glitch::core::dimension2di &, void *, unsigned int); // 0x366d8e
        HEADER_INLINE static void copyAttachment(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment &, const glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment &); // 0x36767f
        HEADER_INLINE bool setTargetInternal(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned int, unsigned int); // 0x367716
        HEADER_INLINE bool setTargetInternal(glitch::video::IRenderTarget::E_ATTACHMENT_TYPE, const boost::intrusive_ptr<glitch::video::IRenderBuffer> &, unsigned int); // 0x3677d2

        int m_unk_2C; // +0x2C
        char pad_30[4]; // +0x30
        glitch::video::ITexture *m_texture; // +0x34
        char pad_38[24]; // +0x38
        glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment m_unk_50; // +0x50
        glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment m_unk_58; // +0x58
        unsigned char m_colorFormat; // +0x60
        bool m_unk_61; // +0x61
        bool m_unk_62; // +0x62
        char pad_63[1]; // +0x63
    };
    // size about 0x44 (never allocated alone)
    struct CTextureBase : glitch::video::ITexture {
        HEADER_INLINE virtual ~CTextureBase(); // slot +0x00 0x382226
        virtual void *mapImpl(unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // slot +0x14 0x366680
        virtual void unmapImpl() const; // slot +0x18 0x36615c
        virtual bool getMappedPtr() const; // slot +0x1C 0x366154

        CTextureBase(const char *, glitch::video::CCommonGLDriverBase *, const glitch::video::STextureDesc &); // 0x366790

        int m_unk_40; // +0x40
    };
    // size about 0x90 (never allocated alone)
    struct SShadowRenderState {
        HEADER_INLINE SShadowRenderState(); // 0x3672c2
        template<typename M0> void getRenderState(M0 &) const; // 0x367402

        bool m_unk_0; // +0x0
        bool m_unk_1; // +0x1
        bool m_unk_2; // +0x2
        bool m_unk_3; // +0x3
        bool m_unk_4; // +0x4
        char pad_5[3]; // +0x5
        bool m_unk_8; // +0x8
        bool m_unk_9; // +0x9
        bool m_unk_A; // +0xA
        bool m_unk_B; // +0xB
        bool m_unk_C; // +0xC
        bool m_unk_D; // +0xD
        bool m_unk_E; // +0xE
        bool m_unk_F; // +0xF
        bool m_unk_10; // +0x10
        glitch::video::E_FACE_SIDE m_unk_14; // +0x14
        glitch::video::E_FACE_WINDING m_unk_18; // +0x18
        glitch::video::E_COMPARE_FUNC m_unk_1C; // +0x1C
        glitch::video::E_POLYGON_MODE m_unk_20; // +0x20
        glitch::video::E_POLYGON_MODE m_unk_24; // +0x24
        bool m_unk_28; // +0x28
        bool m_unk_29; // +0x29
        bool m_unk_2A; // +0x2A
        bool m_unk_2B; // +0x2B
        glitch::video::E_COMPARE_FUNC m_unk_2C; // +0x2C
        glitch::video::E_STENCIL_OP m_unk_30; // +0x30
        unsigned char m_unk_34; // +0x34
        unsigned char m_unk_35; // +0x35
        glitch::video::E_BLEND_EQUATION m_unk_38; // +0x38
        int m_unk_3C; // +0x3C
        int m_unk_40; // +0x40
        int m_unk_44; // +0x44
        float m_unk_48; // +0x48
        float m_unk_4C; // +0x4C
        float m_unk_50; // +0x50
        float m_unk_54; // +0x54
        float m_unk_58; // +0x58
        float m_unk_5C; // +0x5C
        float m_unk_60; // +0x60
        float m_unk_64; // +0x64
        glitch::core::recti m_unk_68; // +0x68
        glitch::video::E_ORIENTATION m_unk_78; // +0x78
        int m_unk_7C; // +0x7C
        int m_unk_80; // +0x80
        int m_unk_84; // +0x84
        int m_unk_88; // +0x88
        glitch::video::E_ORIENTATION m_unk_8C; // +0x8C
    };
    virtual ~CCommonGLDriverBase(); // slot +0x00 0x366352
    virtual int getColorFormat() const; // slot +0x48 0x366174
    virtual glitch::core::matrix4 *getTransform(glitch::video::E_TRANSFORMATION_STATE) const; // slot +0x50 0x366182
    virtual bool getBlendEnable() const; // slot +0x90 0x366820
    virtual int getBlendColor() const; // slot +0x98 0x36619a
    virtual bool getBlendEquation() const; // slot +0xA0 0x366ab2
    virtual void getBlendFunc(glitch::video::E_BLEND_FACTOR &, glitch::video::E_BLEND_FACTOR &) const; // slot +0xA8 0x366a92
    virtual void getColorMask(bool &, bool &, bool &, bool &) const; // slot +0xB0 0x366a5a
    virtual int getClearColor() const; // slot +0xB8 0x366a4c
    virtual bool getCullFaceEnable() const; // slot +0xC0 0x366a3c
    virtual bool getCullFace() const; // slot +0xC8 0x366a2e
    virtual bool getFrontFace() const; // slot +0xD0 0x366a20
    virtual bool getDepthTestEnable() const; // slot +0xD8 0x366a10
    virtual glitch::video::E_COMPARE_FUNC getDepthFunc() const; // slot +0xE0 0x366a02
    virtual bool getDepthMask() const; // slot +0xE8 0x3669f2
    virtual float getClearDepth() const; // slot +0xF0 0x3669e4
    virtual void getDepthRange(float &, float &) const; // slot +0xF8 0x3669c6
    virtual bool getDitherEnable() const; // slot +0x100 0x3669b6
    virtual float getLineWidth() const; // slot +0x108 0x3669a8
    virtual float getPointSize() const; // slot +0x110 0x36699a
    virtual bool getPolygonModeFront() const; // slot +0x118 0x36698c
    virtual bool getPolygonModeBack() const; // slot +0x120 0x36697e
    virtual bool getPolygonOffsetFillEnable() const; // slot +0x128 0x36696e
    virtual bool getPolygonOffsetLineEnable() const; // slot +0x130 0x36695e
    virtual bool getPolygonOffsetPointEnable() const; // slot +0x138 0x36694e
    virtual void getPolygonOffset(float &, float &) const; // slot +0x140 0x366930
    virtual bool getSampleAlphaToCoverageEnable() const; // slot +0x148 0x366920
    virtual bool getSampleCoverageEnable() const; // slot +0x150 0x366910
    virtual bool getSampleCoverageInvert() const; // slot +0x158 0x366900
    virtual float getSampleCoverageValue() const; // slot +0x160 0x3668f2
    virtual bool getScissorEnable() const; // slot +0x168 0x3668e2
    virtual int *getScissor() const; // slot +0x170 0x3668d4
    virtual bool getStencilTestEnable() const; // slot +0x178 0x3668c4
    virtual int getStencilFunc() const; // slot +0x180 0x3668b4
    virtual bool getStencilFuncRef(bool *) const; // slot +0x188 0x3668a4
    virtual int getStencilFuncMask(bool *) const; // slot +0x190 0x366894
    virtual bool getStencilOpFail() const; // slot +0x198 0x366884
    virtual bool getStencilOpZFail() const; // slot +0x1A0 0x366874
    virtual bool getStencilOpZPass() const; // slot +0x1A8 0x366864
    virtual unsigned char getStencilMask(bool *) const; // slot +0x1B0 0x366854
    virtual unsigned char getClearStencil() const; // slot +0x1B8 0x366844
    virtual void getRenderState(glitch::video::detail::driver::SRenderState &) const; // slot +0x1C0 0x366830

    CCommonGLDriverBase(glitch::IDevice *, glitch::video::IShaderManager *); // 0x366372
    int initExtensions(const unsigned char *); // 0x3661a8
    void set2DProjection(); // 0x3662b4
    void fixUpProjectionMatrix(glitch::core::matrix4 &) const; // 0x366ac0
    void drawQuads(const glitch::core::recti &, const glitch::core::rectf &, const glitch::video::SColor *); // 0x366bb8
    bool fixUpScreenArea(const glitch::core::recti &, int &, int &, int &, int &, bool, bool) const; // 0x3671da

    bool m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
    CGameObject *m_unk_144; // +0x144
    float m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    int m_unk_150; // +0x150
    float m_unk_154; // +0x154
    float m_unk_158; // +0x158
    CGameObject *m_unk_15C; // +0x15C
    float m_unk_160; // +0x160
    float m_unk_164; // +0x164
    int m_unk_168; // +0x168
    float m_unk_16C; // +0x16C
    float m_unk_170; // +0x170
    CGameObject *m_unk_174; // +0x174
    float m_unk_178; // +0x178
    float m_unk_17C; // +0x17C
    int m_unk_180; // +0x180
    float m_unk_184; // +0x184
    float m_unk_188; // +0x188
    CGameObject *m_unk_18C; // +0x18C
    float m_unk_190; // +0x190
    float m_unk_194; // +0x194
    int m_unk_198; // +0x198
    glitch::video::CCommonGLDriverBase::SShadowRenderState m_blendEnable; // +0x19C
    int m_unk_22C[63]; // +0x22C
    bool m_unk_328; // +0x328
    glitch::core::matrix4 m_unk_32C; // +0x32C
    glitch::core::matrix4 m_unk_370; // +0x370
    glitch::core::matrix4 m_unk_3B4; // +0x3B4
    char pad_3F8[128]; // +0x3F8
    bool m_unk_478; // +0x478
    bool m_unk_479; // +0x479
    unsigned int m_unk_47C; // +0x47C
    float m_unk_480; // +0x480
    unsigned short m_unk_484; // +0x484
    unsigned short m_unk_486; // +0x486
    int m_unk_488; // +0x488
    int m_unk_48C; // +0x48C
    int m_unk_490; // +0x490
    int m_unk_494; // +0x494
    unsigned short m_unk_498; // +0x498
    unsigned short m_unk_49A; // +0x49A
    int m_unk_49C; // +0x49C
    int m_unk_4A0; // +0x4A0
    int m_unk_4A4; // +0x4A4
    int m_unk_4A8; // +0x4A8
    unsigned short m_unk_4AC; // +0x4AC
    unsigned short m_unk_4AE; // +0x4AE
    int m_unk_4B0; // +0x4B0
    int m_unk_4B4; // +0x4B4
    int m_unk_4B8; // +0x4B8
    int m_unk_4BC; // +0x4BC
    unsigned short m_unk_4C0; // +0x4C0
    unsigned short m_unk_4C2; // +0x4C2
    int m_unk_4C4; // +0x4C4
    int m_unk_4C8; // +0x4C8
    int m_unk_4CC; // +0x4CC
    int m_unk_4D0; // +0x4D0
    unsigned short m_unk_4D4; // +0x4D4
    unsigned short m_unk_4D6; // +0x4D6
    int m_unk_4D8; // +0x4D8
    int m_unk_4DC; // +0x4DC
    int m_unk_4E0; // +0x4E0
    int m_unk_4E4; // +0x4E4
    unsigned short m_unk_4E8; // +0x4E8
    unsigned short m_unk_4EA; // +0x4EA
    int m_unk_4EC; // +0x4EC
    int m_unk_4F0; // +0x4F0
    int m_unk_4F4; // +0x4F4
    int m_unk_4F8; // +0x4F8
    unsigned short m_unk_4FC; // +0x4FC
    unsigned short m_unk_4FE; // +0x4FE
    int m_unk_500; // +0x500
    int m_unk_504; // +0x504
    int m_unk_508; // +0x508
    int m_unk_50C; // +0x50C
    unsigned short m_unk_510; // +0x510
    unsigned short m_unk_512; // +0x512
    int m_unk_514; // +0x514
    int m_unk_518; // +0x518
    int m_unk_51C; // +0x51C
    int m_unk_520; // +0x520
    unsigned short m_unk_524; // +0x524
    unsigned short m_unk_526; // +0x526
    int m_unk_528; // +0x528
    int m_unk_52C; // +0x52C
    int m_unk_530; // +0x530
    int m_unk_534; // +0x534
    unsigned short m_unk_538; // +0x538
    unsigned short m_unk_53A; // +0x53A
    int m_unk_53C; // +0x53C
    int m_unk_540; // +0x540
    int m_unk_544; // +0x544
    int m_unk_548; // +0x548
    unsigned short m_unk_54C; // +0x54C
    unsigned short m_unk_54E; // +0x54E
    int m_unk_550; // +0x550
    int m_unk_554; // +0x554
    int m_unk_558; // +0x558
    int m_unk_55C; // +0x55C
    unsigned short m_unk_560; // +0x560
    unsigned short m_unk_562; // +0x562
    int m_unk_564; // +0x564
    int m_unk_568; // +0x568
    int m_unk_56C; // +0x56C
    int m_unk_570; // +0x570
    unsigned short m_unk_574; // +0x574
    unsigned short m_unk_576; // +0x576
    int m_unk_578; // +0x578
    int m_unk_57C; // +0x57C
    int m_unk_580; // +0x580
    int m_unk_584; // +0x584
    unsigned short m_unk_588; // +0x588
    unsigned short m_unk_58A; // +0x58A
    int m_unk_58C; // +0x58C
    int m_unk_590; // +0x590
    int m_unk_594; // +0x594
    int m_unk_598; // +0x598
    unsigned short m_unk_59C; // +0x59C
    unsigned short m_unk_59E; // +0x59E
    int m_unk_5A0; // +0x5A0
    int m_unk_5A4; // +0x5A4
    int m_unk_5A8; // +0x5A8
    int m_unk_5AC; // +0x5AC
    unsigned short m_unk_5B0; // +0x5B0
    unsigned short m_unk_5B2; // +0x5B2
    int m_unk_5B4; // +0x5B4
    int m_unk_5B8; // +0x5B8
    int m_unk_5BC; // +0x5BC
    int m_unk_5C0; // +0x5C0
    unsigned short m_unk_5C4; // +0x5C4
    unsigned short m_unk_5C6; // +0x5C6
    int m_unk_5C8; // +0x5C8
    int m_unk_5CC; // +0x5CC
    int m_unk_5D0; // +0x5D0
    int m_unk_5D4; // +0x5D4
    unsigned short m_unk_5D8; // +0x5D8
    unsigned short m_unk_5DA; // +0x5DA
    int m_unk_5DC; // +0x5DC
    int m_unk_5E0; // +0x5E0
    int m_unk_5E4; // +0x5E4
    int m_unk_5E8; // +0x5E8
    unsigned short m_unk_5EC; // +0x5EC
    unsigned short m_unk_5EE; // +0x5EE
    int m_unk_5F0; // +0x5F0
    int m_unk_5F4; // +0x5F4
    int m_unk_5F8; // +0x5F8
    int m_unk_5FC; // +0x5FC
    unsigned short m_unk_600; // +0x600
    unsigned short m_unk_602; // +0x602
    int m_unk_604; // +0x604
    int m_unk_608; // +0x608
    int m_unk_60C; // +0x60C
    int m_unk_610; // +0x610
    unsigned short m_unk_614; // +0x614
    unsigned short m_unk_616; // +0x616
    int m_unk_618; // +0x618
    int m_unk_61C; // +0x61C
    int m_unk_620; // +0x620
    int m_unk_624; // +0x624
    unsigned short m_unk_628; // +0x628
    unsigned short m_unk_62A; // +0x62A
    int m_unk_62C; // +0x62C
    int m_unk_630; // +0x630
    int m_unk_634; // +0x634
    int m_unk_638; // +0x638
    unsigned short m_unk_63C; // +0x63C
    unsigned short m_unk_63E; // +0x63E
    int m_unk_640; // +0x640
    int m_unk_644; // +0x644
    int m_unk_648; // +0x648
    int m_unk_64C; // +0x64C
    unsigned short m_unk_650; // +0x650
    unsigned short m_unk_652; // +0x652
    int m_unk_654; // +0x654
    int m_unk_658; // +0x658
    int m_unk_65C; // +0x65C
    int m_unk_660; // +0x660
    unsigned short m_unk_664; // +0x664
    unsigned short m_unk_666; // +0x666
    int m_unk_668; // +0x668
    int m_unk_66C; // +0x66C
    int m_unk_670; // +0x670
    int m_unk_674; // +0x674
    unsigned short m_unk_678; // +0x678
    unsigned short m_unk_67A; // +0x67A
    int m_unk_67C; // +0x67C
    int m_unk_680; // +0x680
    int m_unk_684; // +0x684
    int m_unk_688; // +0x688
    unsigned short m_unk_68C; // +0x68C
    unsigned short m_unk_68E; // +0x68E
    int m_unk_690; // +0x690
    int m_unk_694; // +0x694
    int m_unk_698; // +0x698
    int m_unk_69C; // +0x69C
    unsigned short m_unk_6A0; // +0x6A0
    unsigned short m_unk_6A2; // +0x6A2
    int m_unk_6A4; // +0x6A4
    int m_unk_6A8; // +0x6A8
    int m_unk_6AC; // +0x6AC
    int m_unk_6B0; // +0x6B0
    unsigned short m_unk_6B4; // +0x6B4
    unsigned short m_unk_6B6; // +0x6B6
    int m_unk_6B8; // +0x6B8
    int m_unk_6BC; // +0x6BC
    int m_unk_6C0; // +0x6C0
    int m_unk_6C4; // +0x6C4
    unsigned short m_unk_6C8; // +0x6C8
    unsigned short m_unk_6CA; // +0x6CA
    int m_unk_6CC; // +0x6CC
    int m_unk_6D0; // +0x6D0
    int m_unk_6D4; // +0x6D4
    int m_unk_6D8; // +0x6D8
    unsigned short m_unk_6DC; // +0x6DC
    unsigned short m_unk_6DE; // +0x6DE
    int m_unk_6E0; // +0x6E0
    int m_unk_6E4; // +0x6E4
    int m_unk_6E8; // +0x6E8
    int m_unk_6EC; // +0x6EC
    unsigned short m_unk_6F0; // +0x6F0
    unsigned short m_unk_6F2; // +0x6F2
    int m_unk_6F4; // +0x6F4
    int m_unk_6F8; // +0x6F8
    int m_unk_6FC; // +0x6FC
    int m_unk_700; // +0x700
    unsigned short m_unk_704; // +0x704
    unsigned short m_unk_706; // +0x706
    int m_unk_708; // +0x708
    int m_unk_70C; // +0x70C
    int m_unk_710; // +0x710
    int m_unk_714; // +0x714
    unsigned short m_unk_718; // +0x718
    unsigned short m_unk_71A; // +0x71A
    int m_unk_71C; // +0x71C
    int m_unk_720; // +0x720
    int m_unk_724; // +0x724
    int m_unk_728; // +0x728
    unsigned short m_unk_72C; // +0x72C
    unsigned short m_unk_72E; // +0x72E
    int m_unk_730; // +0x730
    int m_unk_734; // +0x734
    int m_unk_738; // +0x738
    int m_unk_73C; // +0x73C
    unsigned short m_unk_740; // +0x740
    unsigned short m_unk_742; // +0x742
    int m_unk_744; // +0x744
    int m_unk_748; // +0x748
    int m_unk_74C; // +0x74C
    int m_unk_750; // +0x750
    char pad_754[3]; // +0x754
    bool m_unk_757; // +0x757
    bool m_unk_758; // +0x758
    char pad_759[5]; // +0x759
    bool m_unk_75E; // +0x75E
    char pad_75F[13]; // +0x75F
    bool m_unk_76C; // +0x76C
    char pad_76D[1]; // +0x76D
    bool m_unk_76E; // +0x76E
    char pad_76F[1]; // +0x76F
    bool m_unk_770; // +0x770
    char pad_771[4]; // +0x771
    bool m_unk_775; // +0x775
    char pad_776[2]; // +0x776
    bool m_unk_778; // +0x778
    char pad_779[9]; // +0x779
    bool m_unk_782; // +0x782
    int m_unk_784; // +0x784
    bool m_unk_788; // +0x788
    glitch::IDevice *m_device; // +0x78C
};
}}
SIZE_IS(glitch::video::CCommonGLDriverBase, 0x790); // estimated
AT(glitch::video::CCommonGLDriverBase, m_unk_138, 0x138);
AT(glitch::video::CCommonGLDriverBase, m_unk_5C4, 0x5C4);
AT(glitch::video::CCommonGLDriverBase, m_device, 0x78C);
SIZE_IS(glitch::video::CCommonGLDriverBase::CBufferBase, 0x20); // estimated
AT(glitch::video::CCommonGLDriverBase::CBufferBase, m_commonGLDriverBase, 0x14);
AT(glitch::video::CCommonGLDriverBase::CBufferBase, m_mappedPtr, 0x1C);
SIZE_IS(glitch::video::CCommonGLDriverBase::CFramebufferBase, 0x40); // estimated
AT(glitch::video::CCommonGLDriverBase::CFramebufferBase, m_unk_2C, 0x2C);
AT(glitch::video::CCommonGLDriverBase::CFramebufferBase, m_unk_34, 0x34);
AT(glitch::video::CCommonGLDriverBase::CFramebufferBase, m_unk_3C, 0x3C);
SIZE_IS(glitch::video::CCommonGLDriverBase::CRenderBufferBase, 0x14); // estimated
SIZE_IS(glitch::video::CCommonGLDriverBase::CRenderTargetBase, 0x64); // estimated
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase, m_unk_2C, 0x2C);
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase, m_unk_58, 0x58);
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase, m_unk_62, 0x62);
SIZE_IS(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment, 0x8); // estimated
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment, m_unk_0, 0x0);
AT(glitch::video::CCommonGLDriverBase::CRenderTargetBase::SAttachment, m_referenceCounted, 0x4);
SIZE_IS(glitch::video::CCommonGLDriverBase::CTextureBase, 0x44); // estimated
AT(glitch::video::CCommonGLDriverBase::CTextureBase, m_unk_40, 0x40);
SIZE_IS(glitch::video::CCommonGLDriverBase::SShadowRenderState, 0x90); // estimated
AT(glitch::video::CCommonGLDriverBase::SShadowRenderState, m_unk_0, 0x0);
AT(glitch::video::CCommonGLDriverBase::SShadowRenderState, m_unk_2C, 0x2C);
AT(glitch::video::CCommonGLDriverBase::SShadowRenderState, m_unk_8C, 0x8C);
