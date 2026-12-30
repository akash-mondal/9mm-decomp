#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/IAttributes.h"

namespace glitch { namespace io {
// size 0x48
struct CAttributes : glitch::io::IAttributes {
    struct SContext;
    // size 0x28
    struct SContext : glitch::IReferenceCounted {
        virtual ~SContext(); // slot +0x00 0x320f8c

        SContext(const char *); // 0x31de6a
        void clear(); // 0x31d44c
        glitch::io::CAttributes::SContext *getContext(const char *, bool); // 0x31df44

        glitch::core::stringc m_unk_8; // +0x8
        std::vector<glitch::io::IAttribute *, glitch::core::SAllocator<glitch::io::IAttribute *> > m_unk_C; // +0xC
        std::vector<glitch::io::CAttributes::SContext *, glitch::core::SAllocator<glitch::io::CAttributes::SContext *> > m_unk_18; // +0x18
        glitch::io::CAttributes::SContext *m_unk_24; // +0x24
    };
    virtual ~CAttributes(); // slot +0x00 0x320fd6
    virtual unsigned int getAttributeCount() const; // slot +0x0C 0x31c408
    virtual const char *getAttributeName(int); // slot +0x10 0x31c3e0
    virtual glitch::io::E_ATTRIBUTE_TYPE getAttributeType(const char *); // slot +0x14 0x31d8c6
    virtual glitch::io::E_ATTRIBUTE_TYPE getAttributeType(int); // slot +0x18 0x31c3ae
    virtual const wchar_t *getAttributeTypeString(const char *); // slot +0x1C 0x31d892
    virtual const wchar_t *getAttributeTypeString(int); // slot +0x20 0x31c37c
    virtual bool existsAttribute(const char *); // slot +0x24 0x31d870
    virtual int findAttribute(const char *); // slot +0x28 0x31d4fe
    virtual void clear(); // slot +0x2C 0x31d4d2
    virtual void push(const char *); // slot +0x30 0x320f2a
    virtual void push(const char *, int); // slot +0x34 0x321586
    virtual void push(int); // slot +0x38 0x3212f8
    virtual void pop(); // slot +0x3C 0x31c320
    virtual int getGroupsCount(); // slot +0x40 0x31d438
    virtual void setGroup(unsigned int); // slot +0x44 0x31d040
    virtual const glitch::core::stringc &getGroupName(); // slot +0x48 0x31c338
    virtual void addInt(const char *, int, bool); // slot +0x4C 0x320808
    virtual void addStringAsInt(const char *, const wchar_t *, bool); // slot +0x50 0x32078e
    virtual void setAttribute(const char *, int); // slot +0x54 0x32070c
    virtual int getInt(const char *); // slot +0x58 0x31ddbe
    virtual int getInt(int); // slot +0x5C 0x31c588
    virtual void setAttribute(int, int); // slot +0x60 0x31c8be
    virtual void addFloat(const char *, float, bool = false); // slot +0x64 0x3205b0
    virtual void addStringAsFloat(const char *, const wchar_t *, bool = false); // slot +0x68 0x320692
    virtual void setAttribute(const char *, float); // slot +0x6C 0x320608
    virtual float getFloat(const char *); // slot +0x70 0x31dd90
    virtual float getFloat(int); // slot +0x74 0x31c55c
    virtual void setAttribute(int, float); // slot +0x78 0x31c886
    virtual void addString(const char *, const char *, bool = false); // slot +0x7C 0x320a8c
    virtual void setAttribute(const char *, const char *); // slot +0x80 0x3209ba
    virtual glitch::core::stringc getString(const char *); // slot +0x84 0x3214cc
    virtual void getString(const char *, char *); // slot +0x88 0x32146a
    virtual glitch::core::stringc getString(int); // slot +0x8C 0x321400
    virtual void setAttribute(int, const char *); // slot +0x90 0x31c964
    virtual void addString(const char *, const wchar_t *, bool = false); // slot +0x94 0x321172
    virtual void setAttribute(const char *, const wchar_t *); // slot +0x98 0x3210a0
    virtual glitch::core::stringw getStringW(const char *); // slot +0x9C 0x32122e
    virtual void getStringW(const char *, wchar_t *); // slot +0xA0 0x3211ca
    virtual glitch::core::stringw getStringW(int); // slot +0xA4 0x31cf30
    virtual void setAttribute(int, const wchar_t *); // slot +0xA8 0x31c92e
    virtual void addBinary(const char *, void *, int, bool = false); // slot +0xAC 0x31e578
    virtual void addStringAsBinary(const char *, const wchar_t *, bool = false); // slot +0xB0 0x31e4ec
    virtual void setAttribute(const char *, void *, int); // slot +0xB4 0x31e454
    virtual void getBinaryData(const char *, void *, int); // slot +0xB8 0x31da1c
    virtual void getBinaryData(int, void *, int); // slot +0xBC 0x31c4be
    virtual void setAttribute(int, void *, int); // slot +0xC0 0x31c6dc
    virtual void addArray(const char *, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >, bool = false); // slot +0xC4 0x320bc8
    virtual void setAttribute(const char *, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >); // slot +0xC8 0x320c3e
    virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(const char *); // slot +0xCC 0x31de1a
    virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(int); // slot +0xD0 0x320b5a
    virtual void setAttribute(int, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >); // slot +0xD4 0x320af6
    virtual void addBool(const char *, bool, bool = false); // slot +0xD8 0x32095a
    virtual void addStringAsBool(const char *, const wchar_t *, bool = false); // slot +0xDC 0x3208e4
    virtual void setAttribute(const char *, bool); // slot +0xE0 0x320860
    virtual bool getBool(const char *); // slot +0xE4 0x31ddec
    virtual bool getBool(int); // slot +0xE8 0x31c346
    virtual void setAttribute(int, bool); // slot +0xEC 0x31c8f4
    virtual void addEnum(const char *, const char *, const char *const *, bool = false); // slot +0xF0 0x3216ba
    virtual void addEnum(const char *, int, const char *const *, bool = false); // slot +0xF4 0x31cc8e
    virtual void setAttribute(const char *, const char *, const char *const *); // slot +0xF8 0x32162a
    virtual const char *getEnum(const char *); // slot +0xFC 0x31d9ec
    virtual int getEnum(const char *, const char *const *); // slot +0x100 0x31d97e
    virtual int getEnum(int, const char *const *); // slot +0x104 0x31c41c
    virtual const char *getEnum(int); // slot +0x108 0x31c48e
    virtual void getAttributeEnumerationLiteralsOfEnumeration(const char *, std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > &); // slot +0x10C 0x321780
    virtual void getAttributeEnumerationLiteralsOfEnumeration(int, std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > &); // slot +0x110 0x321718
    virtual void setAttribute(int, const char *, const char *const *); // slot +0x114 0x31c68a
    virtual void addColor(const char *, glitch::video::SColor, bool = false); // slot +0x118 0x3204d0
    virtual void addStringAsColor(const char *, const wchar_t *, bool = false); // slot +0x11C 0x3203d8
    virtual void setAttribute(const char *, glitch::video::SColor); // slot +0x120 0x32009e
    virtual glitch::video::SColor getColor(const char *); // slot +0x124 0x31dd1c
    virtual glitch::video::SColor getColor(int); // slot +0x128 0x31cae2
    virtual void setAttribute(int, glitch::video::SColor); // slot +0x12C 0x31c850
    virtual void addColorf(const char *, glitch::video::SColorf, bool = false); // slot +0x130 0x32032e
    virtual void addStringAsColorf(const char *, const wchar_t *, bool = false); // slot +0x134 0x32029a
    virtual void setAttribute(const char *, glitch::video::SColorf); // slot +0x138 0x3201b2
    virtual glitch::video::SColorf getColorf(const char *); // slot +0x13C 0x31dcce
    virtual glitch::video::SColorf getColorf(int); // slot +0x140 0x31c50c
    virtual void setAttribute(int, glitch::video::SColorf); // slot +0x144 0x31c806
    virtual void addVector2di(const char *, const glitch::core::vector2di &, bool = false); // slot +0x148 0x31fbc0
    virtual void addStringAsVector2di(const char *, const wchar_t *, bool = false); // slot +0x14C 0x31fb30
    virtual void setAttribute(const char *, const glitch::core::vector2di &); // slot +0x150 0x31fa96
    virtual glitch::core::vector2di getVector2di(const char *); // slot +0x154 0x31db0e
    virtual glitch::core::vector2di getVector2di(int); // slot +0x158 0x31ccea
    virtual void setAttribute(int, const glitch::core::vector2di &); // slot +0x15C 0x31d122
    virtual void addVector3di(const char *, const glitch::core::vector3di &, bool = false); // slot +0x160 0x31fa34
    virtual void addStringAsVector3di(const char *, const wchar_t *, bool = false); // slot +0x164 0x31f99c
    virtual void setAttribute(const char *, const glitch::core::vector3di &); // slot +0x168 0x31f912
    virtual glitch::core::vector3di getVector3di(const char *); // slot +0x16C 0x31dabe
    virtual glitch::core::vector3di getVector3di(int); // slot +0x170 0x31ce40
    virtual void setAttribute(int, const glitch::core::vector3di &); // slot +0x174 0x31c764
    virtual void addVector4di(const char *, const glitch::core::vector4d<int> &, bool = false); // slot +0x178 0x31f8b0
    virtual void addStringAsVector4di(const char *, const wchar_t *, bool = false); // slot +0x17C 0x31f812
    virtual void setAttribute(const char *, const glitch::core::vector4d<int> &); // slot +0x180 0x31f788
    virtual glitch::core::vector4d<int> getVector4di(const char *); // slot +0x184 0x31da66
    virtual glitch::core::vector4d<int> getVector4di(int); // slot +0x188 0x31ced6
    virtual void setAttribute(int, const glitch::core::vector4d<int> &); // slot +0x18C 0x31c72e
    virtual void addVector2d(const char *, const glitch::core::vector2df &, bool = false); // slot +0x190 0x32003c
    virtual void addStringAsVector2d(const char *, const wchar_t *, bool = false); // slot +0x194 0x31ffb2
    virtual void setAttribute(const char *, const glitch::core::vector2df &); // slot +0x198 0x31ff18
    virtual glitch::core::vector2df getVector2d(const char *); // slot +0x19C 0x31dbe8
    virtual glitch::core::vector2df getVector2d(int); // slot +0x1A0 0x31ca54
    virtual void setAttribute(int, const glitch::core::vector2df &); // slot +0x1A4 0x31d0d8
    virtual void addVector3d(const char *, const glitch::core::vector3df &, bool = false); // slot +0x1A8 0x31feb6
    virtual void addStringAsVector3d(const char *, const wchar_t *, bool = false); // slot +0x1AC 0x31fe28
    virtual void setAttribute(const char *, const glitch::core::vector3df &); // slot +0x1B0 0x31fd9e
    virtual glitch::core::vector3df getVector3d(const char *); // slot +0x1B4 0x31dba2
    virtual glitch::core::vector3df getVector3d(int); // slot +0x1B8 0x31ca9a
    virtual void setAttribute(int, const glitch::core::vector3df &); // slot +0x1BC 0x31c7d0
    virtual void addVector4d(const char *, const glitch::core::vector4d<float> &, bool = false); // slot +0x1C0 0x31fd3c
    virtual void addStringAsVector4d(const char *, const wchar_t *, bool = false); // slot +0x1C4 0x31fcac
    virtual void setAttribute(const char *, const glitch::core::vector4d<float> &); // slot +0x1C8 0x31fc22
    virtual glitch::core::vector4d<float> getVector4d(const char *); // slot +0x1CC 0x31db58
    virtual glitch::core::vector4d<float> getVector4d(int); // slot +0x1D0 0x31cbf8
    virtual void setAttribute(int, const glitch::core::vector4d<float> &); // slot +0x1D4 0x31c79a
    virtual void addPosition2d(const char *, glitch::core::position2d<int>, bool = false); // slot +0x1D8 0x31f70c
    virtual void addStringAsPosition2d(const char *, const wchar_t *, bool = false); // slot +0x1DC 0x31f67c
    virtual void setAttribute(const char *, glitch::core::position2d<int>); // slot +0x1E0 0x31f5d0
    virtual glitch::core::position2d<int> getPosition2d(const char *); // slot +0x1E4 0x31dc84
    virtual glitch::core::position2d<int> getPosition2d(int); // slot +0x1E8 0x31ca08
    virtual void setAttribute(int, glitch::core::position2d<int>); // slot +0x1EC 0x31cc44
    virtual void addRect(const char *, glitch::core::recti, bool = false); // slot +0x1F0 0x31f53c
    virtual void addStringAsRect(const char *, const wchar_t *, bool = false); // slot +0x1F4 0x31f49e
    virtual void setAttribute(const char *, glitch::core::recti); // slot +0x1F8 0x31f3cc
    virtual glitch::core::recti getRect(const char *); // slot +0x1FC 0x31dc2c
    virtual glitch::core::recti getRect(int); // slot +0x200 0x31cb9e
    virtual void setAttribute(int, glitch::core::recti); // slot +0x204 0x31cd90
    virtual void addMatrix(const char *, const glitch::core::matrix4 &, bool = false); // slot +0x208 0x320e54
    virtual void addStringAsMatrix(const char *, const wchar_t *, bool = false); // slot +0x20C 0x320cf0
    virtual void setAttribute(const char *, const glitch::core::matrix4 &); // slot +0x210 0x320d96
    virtual glitch::core::matrix4 getMatrix(const char *); // slot +0x214 0x32139e
    virtual glitch::core::matrix4 getMatrix(int); // slot +0x218 0x321296
    virtual void setAttribute(int, const glitch::core::matrix4 &); // slot +0x21C 0x320eca
    virtual void addQuaternion(const char *, glitch::core::quaternion, bool = false); // slot +0x220 0x31f168
    virtual void addStringAsQuaternion(const char *, const wchar_t *, bool = false); // slot +0x224 0x31f322
    virtual void setAttribute(const char *, glitch::core::quaternion); // slot +0x228 0x31f226
    virtual glitch::core::quaternion getQuaternion(const char *); // slot +0x22C 0x31d80a
    virtual glitch::core::quaternion getQuaternion(int); // slot +0x230 0x31d1dc
    virtual void setAttribute(int, glitch::core::quaternion); // slot +0x234 0x31c5b4
    virtual void addBox3d(const char *, glitch::core::aabbox3df, bool = false); // slot +0x238 0x31ef7a
    virtual void addStringAsBox3d(const char *, const wchar_t *, bool = false); // slot +0x23C 0x31eedc
    virtual void setAttribute(const char *, glitch::core::aabbox3df); // slot +0x240 0x31f044
    virtual glitch::core::aabbox3df getBox3d(const char *); // slot +0x244 0x31d796
    virtual glitch::core::aabbox3df getBox3d(int); // slot +0x248 0x31d2b0
    virtual void setAttribute(int, glitch::core::aabbox3df); // slot +0x24C 0x31cf74
    virtual void addPlane3d(const char *, glitch::core::plane3df, bool = false); // slot +0x250 0x31ed42
    virtual void addStringAsPlane3d(const char *, const wchar_t *, bool = false); // slot +0x254 0x31ecaa
    virtual void setAttribute(const char *, glitch::core::plane3df); // slot +0x258 0x31edee
    virtual glitch::core::plane3df getPlane3d(const char *); // slot +0x25C 0x31d72c
    virtual glitch::core::plane3df getPlane3d(int); // slot +0x260 0x31d16c
    virtual void setAttribute(int, glitch::core::plane3df); // slot +0x264 0x31cde6
    virtual void addTriangle3d(const char *, glitch::core::triangle3df, bool = false); // slot +0x268 0x31ea96
    virtual void addStringAsTriangle3d(const char *, const wchar_t *, bool = false); // slot +0x26C 0x31ec12
    virtual void setAttribute(const char *, glitch::core::triangle3df); // slot +0x270 0x31eb22
    virtual glitch::core::triangle3df getTriangle3d(const char *); // slot +0x274 0x31d69e
    virtual glitch::core::triangle3df getTriangle3d(int); // slot +0x278 0x31d3a4
    virtual void setAttribute(int, glitch::core::triangle3df); // slot +0x27C 0x31d060
    virtual void addLine2d(const char *, glitch::core::line2df, bool = false); // slot +0x280 0x31e866
    virtual void addStringAsLine2d(const char *, const wchar_t *, bool = false); // slot +0x284 0x31ea00
    virtual void setAttribute(const char *, glitch::core::line2df); // slot +0x288 0x31e912
    virtual glitch::core::line2df getLine2d(const char *); // slot +0x28C 0x31d63c
    virtual glitch::core::line2df getLine2d(int); // slot +0x290 0x31d248
    virtual void setAttribute(int, glitch::core::line2df); // slot +0x294 0x31cd36
    virtual void addLine3d(const char *, glitch::core::line3df, bool = false); // slot +0x298 0x31e5dc
    virtual void addStringAsLine3d(const char *, const wchar_t *, bool = false); // slot +0x29C 0x31e7ca
    virtual void setAttribute(const char *, glitch::core::line3df); // slot +0x2A0 0x31e6a6
    virtual glitch::core::line3df getLine3d(const char *); // slot +0x2A4 0x31d5c8
    virtual glitch::core::line3df getLine3d(int); // slot +0x2A8 0x31d32a
    virtual void setAttribute(int, glitch::core::line3df); // slot +0x2AC 0x31cfda
    virtual void addTexture(const char *, boost::intrusive_ptr<glitch::video::ITexture>, bool = false); // slot +0x2B0 0x31e3f0
    virtual void addStringAsTexture(const char *, const wchar_t *, bool = false); // slot +0x2B4 0x31e354
    virtual void setAttribute(const char *, boost::intrusive_ptr<glitch::video::ITexture>); // slot +0x2B8 0x31e2cc
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(const char *); // slot +0x2BC 0x31d93c
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(int); // slot +0x2C0 0x31cb5a
    virtual void setAttribute(int, boost::intrusive_ptr<glitch::video::ITexture>); // slot +0x2C4 0x31c654
    virtual void addLight(const char *, boost::intrusive_ptr<glitch::video::CLight>, bool = false); // slot +0x2C8 0x31e268
    virtual void addStringAsLight(const char *, const wchar_t *, bool = false); // slot +0x2CC 0x31e1d4
    virtual void setAttribute(const char *, boost::intrusive_ptr<glitch::video::CLight>); // slot +0x2D0 0x31e134
    virtual boost::intrusive_ptr<glitch::video::CLight> getLight(const char *); // slot +0x2D4 0x31d8fa
    virtual boost::intrusive_ptr<glitch::video::CLight> getLight(int); // slot +0x2D8 0x31ce92
    virtual void setAttribute(int, boost::intrusive_ptr<glitch::video::CLight>); // slot +0x2DC 0x31c602
    virtual void addUserPointer(const char *, void *, bool = false); // slot +0x2E0 0x31dfe0
    virtual void addStringAsUserPointer(const char *, const wchar_t *, bool = false); // slot +0x2E4 0x31e0ba
    virtual void setAttribute(const char *, void *); // slot +0x2E8 0x31e038
    virtual void *getUserPointer(const char *); // slot +0x2EC 0x31d598
    virtual void *getUserPointer(int); // slot +0x2F0 0x31c9d4
    virtual void setAttribute(int, void *); // slot +0x2F4 0x31c99a

    CAttributes(glitch::video::IVideoDriver * = 0); // 0x31ded2
    glitch::io::IAttribute *getAttributeP(const char *); // 0x31d54a

    glitch::io::CAttributes::SContext m_context; // +0x8
    glitch::io::CAttributes::SContext *m_referenceCounted; // +0x30
    std::vector<glitch::io::IAttribute *, glitch::core::SAllocator<glitch::io::IAttribute *> > *m_unk_34; // +0x34
    std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > m_unk_38; // +0x38
    glitch::video::IVideoDriver *m_videoDriver; // +0x44
};
}}
SIZE_IS(glitch::io::CAttributes, 0x48);
AT(glitch::io::CAttributes, m_context, 0x8);
AT(glitch::io::CAttributes, m_unk_34, 0x34);
AT(glitch::io::CAttributes, m_videoDriver, 0x44);
SIZE_IS(glitch::io::CAttributes::SContext, 0x28);
AT(glitch::io::CAttributes::SContext, m_unk_8, 0x8);
AT(glitch::io::CAttributes::SContext, m_unk_24, 0x24);
