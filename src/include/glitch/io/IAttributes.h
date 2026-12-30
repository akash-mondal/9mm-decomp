#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x8 (never allocated alone)
struct IAttributes : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IAttributes() HEADER_EMPTY_BODY // slot +0x00 0x32228c
    virtual unsigned int getAttributeCount() const = 0; // slot +0x0C
    virtual const char *getAttributeName(int) = 0; // slot +0x10
    virtual glitch::io::E_ATTRIBUTE_TYPE getAttributeType(const char *) = 0; // slot +0x14
    virtual glitch::io::E_ATTRIBUTE_TYPE getAttributeType(int) = 0; // slot +0x18
    virtual const wchar_t *getAttributeTypeString(const char *) = 0; // slot +0x1C
    virtual const wchar_t *getAttributeTypeString(int) = 0; // slot +0x20
    virtual bool existsAttribute(const char *) = 0; // slot +0x24
    virtual int findAttribute(const char *) = 0; // slot +0x28
    virtual void clear() = 0; // slot +0x2C
    virtual void push(const char *) = 0; // slot +0x30
    virtual void push(const char *, int) = 0; // slot +0x34
    virtual void push(int) = 0; // slot +0x38
    virtual void pop() = 0; // slot +0x3C
    virtual int getGroupsCount() = 0; // slot +0x40
    virtual void setGroup(unsigned int) = 0; // slot +0x44
    virtual glitch::IReferenceCounted *getGroupName() = 0; // slot +0x48
    virtual void addInt(const char *, int, bool = false) = 0; // slot +0x4C
    virtual void addStringAsInt(const char *, const wchar_t *, bool = false) = 0; // slot +0x50
    virtual void setAttribute(const char *, int) = 0; // slot +0x54
    virtual int getInt(const char *) = 0; // slot +0x58
    virtual int getInt(int) = 0; // slot +0x5C
    virtual void setAttribute(int, int) = 0; // slot +0x60
    virtual void addFloat(const char *, float, bool = false) = 0; // slot +0x64
    virtual void addStringAsFloat(const char *, const wchar_t *, bool = false) = 0; // slot +0x68
    virtual void setAttribute(const char *, float) = 0; // slot +0x6C
    virtual float getFloat(const char *) = 0; // slot +0x70
    virtual float getFloat(int) = 0; // slot +0x74
    virtual void setAttribute(int, float) = 0; // slot +0x78
    virtual void addString(const char *, const char *, bool = false) = 0; // slot +0x7C
    virtual void setAttribute(const char *, const char *) = 0; // slot +0x80
    virtual glitch::core::stringc getString(const char *) = 0; // slot +0x84
    virtual void getString(const char *, char *) = 0; // slot +0x88
    virtual glitch::core::stringc getString(int) = 0; // slot +0x8C
    virtual void setAttribute(int, const char *) = 0; // slot +0x90
    virtual void addString(const char *, const wchar_t *, bool = false) = 0; // slot +0x94
    virtual void setAttribute(const char *, const wchar_t *) = 0; // slot +0x98
    virtual glitch::core::stringw getStringW(const char *) = 0; // slot +0x9C
    virtual void getStringW(const char *, wchar_t *) = 0; // slot +0xA0
    virtual glitch::core::stringw getStringW(int) = 0; // slot +0xA4
    virtual void setAttribute(int, const wchar_t *) = 0; // slot +0xA8
    virtual void addBinary(const char *, void *, int, bool = false) = 0; // slot +0xAC
    virtual void addStringAsBinary(const char *, const wchar_t *, bool = false) = 0; // slot +0xB0
    virtual void setAttribute(const char *, void *, int) = 0; // slot +0xB4
    virtual void getBinaryData(const char *, void *, int) = 0; // slot +0xB8
    virtual void getBinaryData(int, void *, int) = 0; // slot +0xBC
    virtual void setAttribute(int, void *, int) = 0; // slot +0xC0
    virtual void addArray(const char *, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >, bool = false) = 0; // slot +0xC4
    virtual void setAttribute(const char *, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >) = 0; // slot +0xC8
    virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(const char *) = 0; // slot +0xCC
    virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(int) = 0; // slot +0xD0
    virtual void setAttribute(int, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >) = 0; // slot +0xD4
    virtual void addBool(const char *, bool, bool = false) = 0; // slot +0xD8
    virtual void addStringAsBool(const char *, const wchar_t *, bool = false) = 0; // slot +0xDC
    virtual void setAttribute(const char *, bool) = 0; // slot +0xE0
    virtual bool getBool(const char *) = 0; // slot +0xE4
    virtual bool getBool(int) = 0; // slot +0xE8
    virtual void setAttribute(int, bool) = 0; // slot +0xEC
    virtual void addEnum(const char *, const char *, const char *const *, bool = false) = 0; // slot +0xF0
    virtual void addEnum(const char *, int, const char *const *, bool = false) = 0; // slot +0xF4
    virtual void setAttribute(const char *, const char *, const char *const *) = 0; // slot +0xF8
    virtual const char *getEnum(const char *) = 0; // slot +0xFC
    virtual int getEnum(const char *, const char *const *) = 0; // slot +0x100
    virtual int getEnum(int, const char *const *) = 0; // slot +0x104
    virtual const char *getEnum(int) = 0; // slot +0x108
    virtual void getAttributeEnumerationLiteralsOfEnumeration(const char *, std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > &) = 0; // slot +0x10C
    virtual void getAttributeEnumerationLiteralsOfEnumeration(int, std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > &) = 0; // slot +0x110
    virtual void setAttribute(int, const char *, const char *const *) = 0; // slot +0x114
    virtual void addColor(const char *, glitch::video::SColor, bool = false) = 0; // slot +0x118
    virtual void addStringAsColor(const char *, const wchar_t *, bool = false) = 0; // slot +0x11C
    virtual void setAttribute(const char *, glitch::video::SColor) = 0; // slot +0x120
    virtual glitch::video::SColor getColor(const char *) = 0; // slot +0x124
    virtual glitch::video::SColor getColor(int) = 0; // slot +0x128
    virtual void setAttribute(int, glitch::video::SColor) = 0; // slot +0x12C
    virtual void addColorf(const char *, glitch::video::SColorf, bool = false) = 0; // slot +0x130
    virtual void addStringAsColorf(const char *, const wchar_t *, bool = false) = 0; // slot +0x134
    virtual void setAttribute(const char *, glitch::video::SColorf) = 0; // slot +0x138
    virtual glitch::video::SColorf getColorf(const char *) = 0; // slot +0x13C
    virtual glitch::video::SColorf getColorf(int) = 0; // slot +0x140
    virtual void setAttribute(int, glitch::video::SColorf) = 0; // slot +0x144
    virtual void addVector2di(const char *, const glitch::core::vector2di &, bool = false) = 0; // slot +0x148
    virtual void addStringAsVector2di(const char *, const wchar_t *, bool = false) = 0; // slot +0x14C
    virtual void setAttribute(const char *, const glitch::core::vector2di &) = 0; // slot +0x150
    virtual glitch::core::vector2di getVector2di(const char *) = 0; // slot +0x154
    virtual glitch::core::vector2di getVector2di(int) = 0; // slot +0x158
    virtual void setAttribute(int, const glitch::core::vector2di &) = 0; // slot +0x15C
    virtual void addVector3di(const char *, const glitch::core::vector3di &, bool = false) = 0; // slot +0x160
    virtual void addStringAsVector3di(const char *, const wchar_t *, bool = false) = 0; // slot +0x164
    virtual void setAttribute(const char *, const glitch::core::vector3di &) = 0; // slot +0x168
    virtual glitch::core::vector3di getVector3di(const char *) = 0; // slot +0x16C
    virtual glitch::core::vector3di getVector3di(int) = 0; // slot +0x170
    virtual void setAttribute(int, const glitch::core::vector3di &) = 0; // slot +0x174
    virtual void addVector4di(const char *, const glitch::core::vector4d<int> &, bool = false) = 0; // slot +0x178
    virtual void addStringAsVector4di(const char *, const wchar_t *, bool = false) = 0; // slot +0x17C
    virtual void setAttribute(const char *, const glitch::core::vector4d<int> &) = 0; // slot +0x180
    virtual glitch::core::vector4d<int> getVector4di(const char *) = 0; // slot +0x184
    virtual glitch::core::vector4d<int> getVector4di(int) = 0; // slot +0x188
    virtual void setAttribute(int, const glitch::core::vector4d<int> &) = 0; // slot +0x18C
    virtual void addVector2d(const char *, const glitch::core::vector2df &, bool = false) = 0; // slot +0x190
    virtual void addStringAsVector2d(const char *, const wchar_t *, bool = false) = 0; // slot +0x194
    virtual void setAttribute(const char *, const glitch::core::vector2df &) = 0; // slot +0x198
    virtual glitch::core::vector2df getVector2d(const char *) = 0; // slot +0x19C
    virtual glitch::core::vector2df getVector2d(int) = 0; // slot +0x1A0
    virtual void setAttribute(int, const glitch::core::vector2df &) = 0; // slot +0x1A4
    virtual void addVector3d(const char *, const glitch::core::vector3df &, bool = false) = 0; // slot +0x1A8
    virtual void addStringAsVector3d(const char *, const wchar_t *, bool = false) = 0; // slot +0x1AC
    virtual void setAttribute(const char *, const glitch::core::vector3df &) = 0; // slot +0x1B0
    virtual glitch::core::vector3df getVector3d(const char *) = 0; // slot +0x1B4
    virtual glitch::core::vector3df getVector3d(int) = 0; // slot +0x1B8
    virtual void setAttribute(int, const glitch::core::vector3df &) = 0; // slot +0x1BC
    virtual void addVector4d(const char *, const glitch::core::vector4d<float> &, bool = false) = 0; // slot +0x1C0
    virtual void addStringAsVector4d(const char *, const wchar_t *, bool = false) = 0; // slot +0x1C4
    virtual void setAttribute(const char *, const glitch::core::vector4d<float> &) = 0; // slot +0x1C8
    virtual glitch::core::vector4d<float> getVector4d(const char *) = 0; // slot +0x1CC
    virtual glitch::core::vector4d<float> getVector4d(int) = 0; // slot +0x1D0
    virtual void setAttribute(int, const glitch::core::vector4d<float> &) = 0; // slot +0x1D4
    virtual void addPosition2d(const char *, glitch::core::position2d<int>, bool = false) = 0; // slot +0x1D8
    virtual void addStringAsPosition2d(const char *, const wchar_t *, bool = false) = 0; // slot +0x1DC
    virtual void setAttribute(const char *, glitch::core::position2d<int>) = 0; // slot +0x1E0
    virtual glitch::core::position2d<int> getPosition2d(const char *) = 0; // slot +0x1E4
    virtual glitch::core::position2d<int> getPosition2d(int) = 0; // slot +0x1E8
    virtual void setAttribute(int, glitch::core::position2d<int>) = 0; // slot +0x1EC
    virtual void addRect(const char *, glitch::core::recti, bool = false) = 0; // slot +0x1F0
    virtual void addStringAsRect(const char *, const wchar_t *, bool = false) = 0; // slot +0x1F4
    virtual void setAttribute(const char *, glitch::core::recti) = 0; // slot +0x1F8
    virtual glitch::core::recti getRect(const char *) = 0; // slot +0x1FC
    virtual glitch::core::recti getRect(int) = 0; // slot +0x200
    virtual void setAttribute(int, glitch::core::recti) = 0; // slot +0x204
    virtual void addMatrix(const char *, const glitch::core::matrix4 &, bool = false) = 0; // slot +0x208
    virtual void addStringAsMatrix(const char *, const wchar_t *, bool = false) = 0; // slot +0x20C
    virtual void setAttribute(const char *, const glitch::core::matrix4 &) = 0; // slot +0x210
    virtual glitch::core::matrix4 getMatrix(const char *) = 0; // slot +0x214
    virtual glitch::core::matrix4 getMatrix(int) = 0; // slot +0x218
    virtual void setAttribute(int, const glitch::core::matrix4 &) = 0; // slot +0x21C
    virtual void addQuaternion(const char *, glitch::core::quaternion, bool = false) = 0; // slot +0x220
    virtual void addStringAsQuaternion(const char *, const wchar_t *, bool = false) = 0; // slot +0x224
    virtual void setAttribute(const char *, glitch::core::quaternion) = 0; // slot +0x228
    virtual glitch::core::quaternion getQuaternion(const char *) = 0; // slot +0x22C
    virtual glitch::core::quaternion getQuaternion(int) = 0; // slot +0x230
    virtual void setAttribute(int, glitch::core::quaternion) = 0; // slot +0x234
    virtual void addBox3d(const char *, glitch::core::aabbox3df, bool = false) = 0; // slot +0x238
    virtual void addStringAsBox3d(const char *, const wchar_t *, bool = false) = 0; // slot +0x23C
    virtual void setAttribute(const char *, glitch::core::aabbox3df) = 0; // slot +0x240
    virtual glitch::core::aabbox3df getBox3d(const char *) = 0; // slot +0x244
    virtual glitch::core::aabbox3df getBox3d(int) = 0; // slot +0x248
    virtual void setAttribute(int, glitch::core::aabbox3df) = 0; // slot +0x24C
    virtual void addPlane3d(const char *, glitch::core::plane3df, bool = false) = 0; // slot +0x250
    virtual void addStringAsPlane3d(const char *, const wchar_t *, bool = false) = 0; // slot +0x254
    virtual void setAttribute(const char *, glitch::core::plane3df) = 0; // slot +0x258
    virtual glitch::core::plane3df getPlane3d(const char *) = 0; // slot +0x25C
    virtual glitch::core::plane3df getPlane3d(int) = 0; // slot +0x260
    virtual void setAttribute(int, glitch::core::plane3df) = 0; // slot +0x264
    virtual void addTriangle3d(const char *, glitch::core::triangle3df, bool = false) = 0; // slot +0x268
    virtual void addStringAsTriangle3d(const char *, const wchar_t *, bool = false) = 0; // slot +0x26C
    virtual void setAttribute(const char *, glitch::core::triangle3df) = 0; // slot +0x270
    virtual glitch::core::triangle3df getTriangle3d(const char *) = 0; // slot +0x274
    virtual glitch::core::triangle3df getTriangle3d(int) = 0; // slot +0x278
    virtual void setAttribute(int, glitch::core::triangle3df) = 0; // slot +0x27C
    virtual void addLine2d(const char *, glitch::core::line2df, bool = false) = 0; // slot +0x280
    virtual void addStringAsLine2d(const char *, const wchar_t *, bool = false) = 0; // slot +0x284
    virtual void setAttribute(const char *, glitch::core::line2df) = 0; // slot +0x288
    virtual glitch::core::line2df getLine2d(const char *) = 0; // slot +0x28C
    virtual glitch::core::line2df getLine2d(int) = 0; // slot +0x290
    virtual void setAttribute(int, glitch::core::line2df) = 0; // slot +0x294
    virtual void addLine3d(const char *, glitch::core::line3df, bool = false) = 0; // slot +0x298
    virtual void addStringAsLine3d(const char *, const wchar_t *, bool = false) = 0; // slot +0x29C
    virtual void setAttribute(const char *, glitch::core::line3df) = 0; // slot +0x2A0
    virtual glitch::core::line3df getLine3d(const char *) = 0; // slot +0x2A4
    virtual glitch::core::line3df getLine3d(int) = 0; // slot +0x2A8
    virtual void setAttribute(int, glitch::core::line3df) = 0; // slot +0x2AC
    virtual void addTexture(const char *, boost::intrusive_ptr<glitch::video::ITexture>, bool = false) = 0; // slot +0x2B0
    virtual void addStringAsTexture(const char *, const wchar_t *, bool = false) = 0; // slot +0x2B4
    virtual void setAttribute(const char *, boost::intrusive_ptr<glitch::video::ITexture>) = 0; // slot +0x2B8
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(const char *) = 0; // slot +0x2BC
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(int) = 0; // slot +0x2C0
    virtual void setAttribute(int, boost::intrusive_ptr<glitch::video::ITexture>) = 0; // slot +0x2C4
    virtual void addLight(const char *, boost::intrusive_ptr<glitch::video::CLight>, bool = false) = 0; // slot +0x2C8
    virtual void addStringAsLight(const char *, const wchar_t *, bool = false) = 0; // slot +0x2CC
    virtual void setAttribute(const char *, boost::intrusive_ptr<glitch::video::CLight>) = 0; // slot +0x2D0
    virtual boost::intrusive_ptr<glitch::video::CLight> getLight(const char *) = 0; // slot +0x2D4
    virtual boost::intrusive_ptr<glitch::video::CLight> getLight(int) = 0; // slot +0x2D8
    virtual void setAttribute(int, boost::intrusive_ptr<glitch::video::CLight>) = 0; // slot +0x2DC
    virtual void addUserPointer(const char *, void *, bool = false) = 0; // slot +0x2E0
    virtual void addStringAsUserPointer(const char *, const wchar_t *, bool = false) = 0; // slot +0x2E4
    virtual void setAttribute(const char *, void *) = 0; // slot +0x2E8
    virtual void *getUserPointer(const char *) = 0; // slot +0x2EC
    virtual void *getUserPointer(int) = 0; // slot +0x2F0
    virtual void setAttribute(int, void *) = 0; // slot +0x2F4
    template<typename M0> typename boost::disable_if<boost::is_integral<M0>, void>::type addEnum(const char *, M0, bool); // 0x2eb9c4
    template<typename M0> M0 getEnum(const char *); // 0x36c090
};
}}
SIZE_IS(glitch::io::IAttributes, 0x8); // estimated
