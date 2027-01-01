// The attributes of glitch::io: attribute classes, then the attribute lists.
// They follow CAttributeImpl.h and CAttributes.cpp of the Irrlicht Engine 1.5 (zlib licence).
#include <cstring>
#include <sstream>
#include "functions.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/line2d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/position2d.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/rect.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/io/CAttributes.h"
#include "glitch/io/CBBoxAttribute.h"
#include "glitch/io/CBinaryAttribute.h"
#include "glitch/io/CBoolAttribute.h"
#include "glitch/io/CColorAttribute.h"
#include "glitch/io/CColorfAttribute.h"
#include "glitch/io/CEnumAttribute.h"
#include "glitch/io/CFloatAttribute.h"
#include "glitch/io/CIntAttribute.h"
#include "glitch/io/CLightAttribute.h"
#include "glitch/io/CLine2dAttribute.h"
#include "glitch/io/CLine3dAttribute.h"
#include "glitch/io/CMatrixAttribute.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/io/CPlaneAttribute.h"
#include "glitch/io/CPosition2DAttribute.h"
#include "glitch/io/CQuaternionAttribute.h"
#include "glitch/io/CRectAttribute.h"
#include "glitch/io/CStringAttribute.h"
#include "glitch/io/CStringWArrayAttribute.h"
#include "glitch/io/CTextureAttribute.h"
#include "glitch/io/CTriangleAttribute.h"
#include "glitch/io/CUserPointerAttribute.h"
#include "glitch/io/CVector2DAttribute.h"
#include "glitch/io/CVector2DIAttribute.h"
#include "glitch/io/CVector3DAttribute.h"
#include "glitch/io/CVector3DIAttribute.h"
#include "glitch/io/CVector4DAttribute.h"
#include "glitch/io/CVector4DIAttribute.h"
#include "glitch/video/CLight.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColorf.h"

namespace glitch { namespace core {

inline float fast_atof(const char *text)
{
    float value;
    fast_atof_move(text, value);
    return value;
}

}}

namespace glitch { namespace io {

namespace {

// colours as one number: the bytes alpha, red, green, blue
inline unsigned int colorToInt(video::SColor color)
{
    unsigned char bytes[4];
    bytes[0] = color.getAlpha();
    bytes[1] = color.getRed();
    bytes[2] = color.getGreen();
    bytes[3] = color.getBlue();
    return *reinterpret_cast<unsigned int *>(bytes);
}

inline video::SColor colorFromInt(unsigned int value)
{
    video::SColor color;
    color.setAlpha(value & 0xff);
    color.setRed((value >> 8) & 0xff);
    color.setGreen((value >> 16) & 0xff);
    color.setBlue(value >> 24);
    return color;
}

}

namespace {

inline int getByteFromHex(char digit)
{
    if (digit >= '0' && digit <= '9')
        return digit - '0';
    if (digit >= 'a' && digit <= 'f')
        return digit - 'a' + 10;
    return 0;
}

inline void getHexStrFromByte(char byte, char *out)
{
    int digit = (byte & 0xf0) >> 4;
    for (int i = 0; i < 2; ++i)
    {
        if (digit >= 0 && digit <= 9)
            out[i] = digit + '0';
        if (digit >= 10 && digit <= 15)
            out[i] = (digit - 10) + 'a';
        digit = byte & 0x0f;
    }
}

}

CEnumAttribute::CEnumAttribute(const char *name, const char *value, const char *const *literals, bool userDefined)
    : IAttribute(userDefined)
{
    m_unk_8 = name;
    setEnum(value, literals);
}

void CEnumAttribute::setEnum(const char *enumValue, const char *const *enumerationLiterals)
{
    int literalCount = 0;
    if (enumerationLiterals)
    {
        int i;
        for (i = 0; enumerationLiterals[i]; ++i)
            ++literalCount;
        m_unk_14.reserve(literalCount);
        for (i = 0; enumerationLiterals[i]; ++i)
            m_unk_14.push_back(enumerationLiterals[i]);
    }
    setString(enumValue);
}

float CStringAttribute::getFloat()
{
    if (m_bool)
        return core::fast_atof(core::stringw2stringc(m_unk_14).c_str());
    return core::fast_atof(m_unk_10.c_str());
}

bool CStringAttribute::getBool()
{
    if (m_bool)
        return strcasecmp(core::stringw2stringc(m_unk_14).c_str(), "true") == 0;
    return strcasecmp(m_unk_10.c_str(), "true") == 0;
}

core::stringw CTextureAttribute::getStringW()
{
    return m_texture ? core::stringc2stringw(getString()) : core::stringc2stringw("");
}

void CStringAttribute::setInt(int intValue)
{
    if (m_bool)
        m_unk_14 = core::int2stringw(intValue);
    else
        m_unk_10 = core::int2stringc(intValue);
}

void CStringAttribute::setFloat(float floatValue)
{
    if (m_bool)
    {
        std::ostringstream stream;
        stream << floatValue;
        m_unk_14 = core::stringc2stringw(stream.str().c_str());
    }
    else
    {
        std::ostringstream stream;
        stream << floatValue;
        m_unk_10 = core::stringc(stream.str().c_str());
    }
}

void CTextureAttribute::getString(char *target)
{
    if (m_texture)
        strcpy(target, getString().c_str());
    else
        target[0] = 0;
}

void CTextureAttribute::setString(const char *text)
{
    boost::intrusive_ptr<video::ITexture> texture;
    if (text && *text)
        texture = fromString(text, m_videoDriver);
    setTexture(texture);
}

void IAttribute::setString(const wchar_t *value)
{
    setString(core::stringw2stringc(value).c_str());
}

core::stringc CNumbersAttribute::getString()
{
    core::stringc text;
    for (unsigned int i = 0; i < m_unk_28; ++i)
    {
        if (m_isFloat)
        {
            std::ostringstream stream;
            stream << m_unk_1C[i];
            text += stream.str().c_str();
        }
        else
            text += core::int2stringc(m_unk_10[i]);
        if (i < m_unk_28 - 1)
            text += ", ";
    }
    return text;
}

core::matrix4 IAttribute::getMatrix()
{
    return core::matrix4();
}

int CStringAttribute::getInt()
{
    if (m_bool)
        return atoi(core::stringw2stringc(m_unk_14).c_str());
    return atoi(m_unk_10.c_str());
}

core::matrix4 CNumbersAttribute::getMatrix()
{
    core::matrix4 ret;
    if (m_isFloat)
    {
        for (unsigned int r=0; r<4; ++r)
            for (unsigned int c=0; c<4; ++c)
                if (m_unk_28 > c+r*4) 
                    ret(r,c) = m_unk_1C[c+r*4];
    }
    else
    {
        for (unsigned int r=0; r<4; ++r)
            for (unsigned int c=0; c<4; ++c)
                if (m_unk_28 > c+r*4) 
                    ret(r,c) = static_cast<float>(m_unk_10[c+r*4]);
    }
    return ret;
}

core::matrix4 CQuaternionAttribute::getMatrix()
{
    return getQuaternion().getMatrix();
}

CStringAttribute::CStringAttribute(const char *name, const wchar_t *value, bool userDefined)
    : IAttribute(userDefined)
{
    m_bool = true;
    m_unk_8 = name;
    setString(value);
}

void CStringAttribute::setString(const wchar_t *text)
{
    if (m_bool)
        m_unk_14 = text;
    else
        m_unk_10 = core::stringw2stringc(text);
}

CBinaryAttribute::~CBinaryAttribute()
{
}

CStringAttribute::~CStringAttribute()
{
}

CLine3dAttribute::~CLine3dAttribute()
{
}

CLine2dAttribute::~CLine2dAttribute()
{
}

CTriangleAttribute::~CTriangleAttribute()
{
}

CPlaneAttribute::~CPlaneAttribute()
{
}

CBBoxAttribute::~CBBoxAttribute()
{
}

CQuaternionAttribute::~CQuaternionAttribute()
{
}

CMatrixAttribute::~CMatrixAttribute()
{
}

CRectAttribute::~CRectAttribute()
{
}

CPosition2DAttribute::~CPosition2DAttribute()
{
}

CVector4DIAttribute::~CVector4DIAttribute()
{
}

CVector3DIAttribute::~CVector3DIAttribute()
{
}

CVector2DIAttribute::~CVector2DIAttribute()
{
}

CVector4DAttribute::~CVector4DAttribute()
{
}

CVector3DAttribute::~CVector3DAttribute()
{
}

CVector2DAttribute::~CVector2DAttribute()
{
}

CColorAttribute::~CColorAttribute()
{
}

CColorfAttribute::~CColorfAttribute()
{
}

CNumbersAttribute::~CNumbersAttribute()
{
}

CTextureAttribute::~CTextureAttribute()
{
    if (m_videoDriver)
        m_videoDriver->drop();
}

CLightAttribute::~CLightAttribute()
{
    if (m_videoDriver)
        m_videoDriver->drop();
}

CUserPointerAttribute::~CUserPointerAttribute()
{
}

CStringWArrayAttribute::~CStringWArrayAttribute()
{
}

CEnumAttribute::~CEnumAttribute()
{
}

CFloatAttribute::~CFloatAttribute()
{
}

CIntAttribute::~CIntAttribute()
{
}

CBoolAttribute::~CBoolAttribute()
{
}

IAttribute::~IAttribute()
{
}

core::stringc IAttribute::getString()
{
    return core::stringw2stringc(getStringW());
}

core::stringw CNumbersAttribute::getStringW()
{
    core::stringw text;
    for (unsigned int i = 0; i < m_unk_28; ++i)
    {
        if (m_isFloat)
        {
            std::ostringstream stream;
            stream << m_unk_1C[i];
            text += core::stringc2stringw(stream.str().c_str());
        }
        else
            text += core::int2stringw(m_unk_10[i]);
        if (i < m_unk_28 - 1)
            text += L", ";
    }
    return text;
}

CMatrixAttribute::CMatrixAttribute(const char *name, core::matrix4 value, bool userDefined)
    : CNumbersAttribute(name, value, userDefined)
{
}

CStringWArrayAttribute::CStringWArrayAttribute(const char *name, std::vector<core::stringw, core::SAllocator<core::stringw> > value, bool userDefined)
    : IAttribute(userDefined)
{
    m_unk_8 = name;
    setArray(value);
}

void CStringWArrayAttribute::setArray(std::vector<core::stringw, core::SAllocator<core::stringw> > value)
{
    m_unk_10 = value;
}

core::stringw CFloatAttribute::getStringW()
{
    std::ostringstream stream;
    stream << m_float;
    return core::stringc2stringw(stream.str().c_str());
}

core::matrix4 CVector3DAttribute::getMatrix()
{
    core::matrix4 ret;
    ret.makeIdentity();
    ret.setTranslation( core::vector3df(m_unk_1C[0],m_unk_1C[1],m_unk_1C[2]) );
    return ret;
}

core::stringw CColorAttribute::getStringW()
{
    char text[10];
    const video::SColor color = getColor();
    sprintf(text, "%02x%02x%02x%02x", color.getAlpha(), color.getRed(), color.getGreen(), color.getBlue());
    return core::stringc2stringw(text);
}

CStringAttribute::CStringAttribute(const char *name, const char *value, bool userDefined)
    : IAttribute(userDefined)
{
    m_bool=false;
    m_unk_8 = name;
    setString(value);
}

void CStringAttribute::setString(const char *text)
{
    if (m_bool)
        m_unk_14 = core::stringc2stringw(text);
    else
        m_unk_10 = text;
}

void CEnumAttribute::setString(const char *text)
{
    m_enum = text;
}

CBoolAttribute::CBoolAttribute(const char *name, bool value, bool userDefined)
    : IAttribute(userDefined)
{
    m_unk_8 = name;
    setBool(value);
}

CIntAttribute::CIntAttribute(const char *name, int value, bool userDefined)
    : IAttribute(userDefined)
{
    m_unk_8 = name;
    setInt(value);
}

CFloatAttribute::CFloatAttribute(const char *name, float value, bool userDefined)
    : IAttribute(userDefined)
{
    m_unk_8 = name;
    setFloat(value);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const video::SColorf &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.m_unk_0);
    m_unk_1C.push_back(value.m_unk_4);
    m_unk_1C.push_back(value.m_unk_8);
    m_unk_1C.push_back(value.m_unk_C);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const core::vector2df &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(2), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.X);
    m_unk_1C.push_back(value.Y);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const core::vector3df &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(3), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.X);
    m_unk_1C.push_back(value.Y);
    m_unk_1C.push_back(value.Z);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const core::vector4d<float> &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(true)
{
    m_unk_8 = name;
    float x = value.X;
    m_unk_1C.push_back(x);
    float y = value.Y;
    m_unk_1C.push_back(y);
    float z = value.Z;
    m_unk_1C.push_back(z);
    float w = value.W;
    m_unk_1C.push_back(w);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const core::vector4d<int> &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(false)
{
    m_unk_8 = name;
    int x = value.X;
    m_unk_10.push_back(x);
    int y = value.Y;
    m_unk_10.push_back(y);
    int z = value.Z;
    m_unk_10.push_back(z);
    int w = value.W;
    m_unk_10.push_back(w);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const core::vector3di &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(3), m_isFloat(false)
{
    m_unk_8 = name;
    m_unk_10.push_back(value.X);
    m_unk_10.push_back(value.Y);
    m_unk_10.push_back(value.Z);
}

CNumbersAttribute::CNumbersAttribute(const char *name, const core::vector2di &value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(2), m_isFloat(false)
{
    m_unk_8 = name;
    m_unk_10.push_back(value.X);
    m_unk_10.push_back(value.Y);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::position2d<int> value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(2), m_isFloat(false)
{
    m_unk_8 = name;
    m_unk_10.push_back(value.X);
    m_unk_10.push_back(value.Y);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::recti value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(false)
{
    m_unk_8 = name;
    m_unk_10.push_back(value.UpperLeftCorner.X);
    m_unk_10.push_back(value.UpperLeftCorner.Y);
    m_unk_10.push_back(value.LowerRightCorner.X);
    m_unk_10.push_back(value.LowerRightCorner.Y);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::matrix4 value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(16), m_isFloat(true)
{
    m_unk_8 = name;
    for (int r=0; r<4; ++r)
        for (int c=0; c<4; ++c)
            m_unk_1C.push_back(value(r,c));
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::quaternion value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(true)
{
    const float x = value.X;
    const float y = value.Y;
    m_unk_8 = name;
    const float z = value.Z;
    const float w = value.W;
    float tx = x;
    m_unk_1C.push_back(tx);
    float ty = y;
    m_unk_1C.push_back(ty);
    float tz = z;
    m_unk_1C.push_back(tz);
    float tw = w;
    m_unk_1C.push_back(tw);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::aabbox3df value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(6), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.MinEdge.X);
    m_unk_1C.push_back(value.MinEdge.Y);
    m_unk_1C.push_back(value.MinEdge.Z);
    m_unk_1C.push_back(value.MaxEdge.X);
    m_unk_1C.push_back(value.MaxEdge.Y);
    m_unk_1C.push_back(value.MaxEdge.Z);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::plane3df value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.Normal.X);
    m_unk_1C.push_back(value.Normal.Y);
    m_unk_1C.push_back(value.Normal.Z);
    m_unk_1C.push_back(value.D);
}

CTriangleAttribute::CTriangleAttribute(const char *name, core::triangle3df value, bool userDefined)
    : CNumbersAttribute(name, value, userDefined)
{
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::triangle3df value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(9), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.pointA.X);
    m_unk_1C.push_back(value.pointA.Y);
    m_unk_1C.push_back(value.pointA.Z);
    m_unk_1C.push_back(value.pointB.X);
    m_unk_1C.push_back(value.pointB.Y);
    m_unk_1C.push_back(value.pointB.Z);
    m_unk_1C.push_back(value.pointC.X);
    m_unk_1C.push_back(value.pointC.Y);
    m_unk_1C.push_back(value.pointC.Z);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::line2df value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(4), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.start.X);
    m_unk_1C.push_back(value.start.Y);
    m_unk_1C.push_back(value.end.X);
    m_unk_1C.push_back(value.end.Y);
}

CNumbersAttribute::CNumbersAttribute(const char *name, core::line3df value, bool userDefined)
    : IAttribute(userDefined), m_unk_28(6), m_isFloat(true)
{
    m_unk_8 = name;
    m_unk_1C.push_back(value.start.X);
    m_unk_1C.push_back(value.start.Y);
    m_unk_1C.push_back(value.start.Z);
    m_unk_1C.push_back(value.end.X);
    m_unk_1C.push_back(value.end.Y);
    m_unk_1C.push_back(value.end.Z);
}

CStringAttribute::CStringAttribute(const char *name, void *binaryData, int lenghtInBytes, bool userDefined)
    : IAttribute(userDefined)
{
    m_bool=false;
    m_unk_8 = name;
    setBinary(binaryData, lenghtInBytes);
}

void CStringAttribute::setBinary(void *data, int length)
{
    char *bytes = static_cast<char *>(data);
    char text[3];
    text[2] = 0;
    m_unk_10 = "";
    for (int i = 0; i < length; ++i)
    {
        getHexStrFromByte(bytes[i], text);
        m_unk_10.append(text);
    }
}

CTextureAttribute::CTextureAttribute(const char *name, const boost::intrusive_ptr<video::ITexture> &value, video::IVideoDriver *driver, bool userDefined)
    : IAttribute(userDefined), m_videoDriver(driver)
{
    if (m_videoDriver)
        m_videoDriver->grab();
    m_unk_8 = name;
    setTexture(value);
}

CLightAttribute::CLightAttribute(const char *name, const boost::intrusive_ptr<video::CLight> &value, video::IVideoDriver *driver, bool userDefined)
    : IAttribute(userDefined), m_videoDriver(driver)
{
    if (m_videoDriver)
        m_videoDriver->grab();
    m_unk_8 = name;
    setLight(value);
}

CUserPointerAttribute::CUserPointerAttribute(const char *name, void *value, bool userDefined)
    : IAttribute(userDefined)
{
    m_unk_8 = name;
    m_userPointer = value;
}

void CEnumAttribute::setInt(int intValue)
{
    if (intValue>=0 && intValue<static_cast<int>(m_unk_14.size()))
        m_enum = m_unk_14[intValue];
    else
        m_enum = "";
}

core::stringw CIntAttribute::getStringW()
{
    return core::int2stringw(m_int);
}

core::stringw CBoolAttribute::getStringW()
{
    return core::stringw(m_bool ? L"true" : L"false");
}

core::stringw CStringAttribute::getStringW()
{
    if (m_bool)
        return m_unk_14;
    return core::stringc2stringw(m_unk_10);
}

std::vector<core::stringw, core::SAllocator<core::stringw> > CStringWArrayAttribute::getArray()
{
    return m_unk_10;
}

core::stringc CStringAttribute::getString()
{
    if (m_bool)
        return core::stringw2stringc(m_unk_14);
    return m_unk_10;
}

core::stringc CEnumAttribute::getString()
{
    return m_enum;
}

void CTextureAttribute::setTexture(const boost::intrusive_ptr<video::ITexture> &value)
{
    m_texture = value;
}

core::plane3df CTriangleAttribute::getPlane()
{
    return getTriangle().getPlane();
}

void CLightAttribute::setLight(const boost::intrusive_ptr<video::CLight> &value)
{
    m_light = value;
}

std::vector<float, core::SAllocator<float> > CNumbersAttribute::getFloatArray()
{
    if (!m_isFloat)
    {
        m_unk_1C.clear();
        for (unsigned int i=0; i<m_unk_28; ++i)
            m_unk_1C.push_back( static_cast<float>(m_unk_10[i]) );
    }
    return m_unk_1C;
}

std::vector<int, core::SAllocator<int> > CNumbersAttribute::getIntArray()
{
    if (m_isFloat)
    {
        m_unk_10.clear();
        for (unsigned int i=0; i<m_unk_28; ++i)
            m_unk_10.push_back( static_cast<int>(m_unk_1C[i]) );
    }
    return m_unk_10;
}

int CEnumAttribute::getInt()
{
    for (int i = 0; m_unk_14.size(); ++i)
        if (strcasecmp(m_enum.c_str(), m_unk_14[i].c_str()) == 0)
            return i;
    return -1;
}

core::plane3df CNumbersAttribute::getPlane()
{
    core::plane3df ret;
    if (m_isFloat)
    {
        ret.Normal.X = m_unk_28 > 0 ? m_unk_1C[0] : 0.0f;
        ret.Normal.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0.0f;
        ret.Normal.Z = m_unk_28 > 2 ? m_unk_1C[2] : 0.0f;
        ret.D         = m_unk_28 > 3 ? m_unk_1C[3] : 0.0f;
    }
    else
    {
        ret.Normal.X = m_unk_28 > 0 ? static_cast<float>(m_unk_10[0]) : 0.0f;
        ret.Normal.Y = m_unk_28 > 1 ? static_cast<float>(m_unk_10[1]) : 0.0f;
        ret.Normal.Z = m_unk_28 > 2 ? static_cast<float>(m_unk_10[2]) : 0.0f;
        ret.D         = m_unk_28 > 3 ? static_cast<float>(m_unk_10[3]) : 0.0f;
    }
    return ret;
}

void CStringAttribute::getBinary(void *outData, int maxLength)
{
    char *data = static_cast<char *>(outData);
    int position = 0;
    const char *text = m_unk_10.c_str();
    for (int i = 0; i < maxLength; ++i)
        data[i] = 0;
    while (text[position] && position < maxLength)
    {
        int value = getByteFromHex(text[position * 2]) * 16;
        if (text[position * 2 + 1])
            value += getByteFromHex(text[position * 2 + 1]);
        data[position] = value;
        ++position;
    }
}

void CColorAttribute::setInt(int intValue)
{
    union { unsigned int u; unsigned char b[4]; } c;
    const unsigned int u = static_cast<unsigned int>(intValue);
    const unsigned char b0 = static_cast<unsigned char>(u);
    const unsigned char b1 = static_cast<unsigned char>(u >> 8);
    const unsigned char b2 = static_cast<unsigned char>(u >> 16);
    const unsigned char b3 = static_cast<unsigned char>(u >> 24);
    c.b[3] = b0;
    c.b[2] = b3;
    c.b[1] = b2;
    c.b[0] = b1;
    const float r1 = static_cast<float>(c.b[1]) * 0.003921569f;
    const float r2 = static_cast<float>(c.b[2]) * 0.003921569f;
    const float r3 = static_cast<float>(c.b[3]) * 0.003921569f;
    const float r0 = static_cast<float>(c.b[0]) * 0.003921569f;
    m_unk_1C[0] = r0;
    m_unk_1C[1] = r1;
    m_unk_1C[2] = r2;
    m_unk_1C[3] = r3;
}

void CNumbersAttribute::setVector4d(const core::vector4d<float> &v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = v.X;
        if (m_unk_28 > 1) m_unk_1C[1] = v.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = v.Z;
        if (m_unk_28 > 3) m_unk_1C[3] = v.W;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(v.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(v.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(v.Z);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(v.W);
    }
}

void CNumbersAttribute::setQuaternion(core::quaternion value)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = value.X;
        if (m_unk_28 > 1) m_unk_1C[1] = value.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = value.Z;
        if (m_unk_28 > 3) m_unk_1C[3] = value.W;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(value.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(value.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(value.Z);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(value.W);
    }
}

core::quaternion CNumbersAttribute::getQuaternion()
{
    core::quaternion ret;
    if (m_isFloat)
    {
        ret.X = m_unk_28 > 0 ? m_unk_1C[0] : 0.0f;
        ret.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0.0f;
        ret.Z = m_unk_28 > 2 ? m_unk_1C[2] : 0.0f;
        ret.W = m_unk_28 > 3 ? m_unk_1C[3] : 0.0f;
    }
    else
    {
        ret.X = m_unk_28 > 0 ? static_cast<float>(m_unk_10[0]) : 0.0f;
        ret.Y = m_unk_28 > 1 ? static_cast<float>(m_unk_10[1]) : 0.0f;
        ret.Z = m_unk_28 > 2 ? static_cast<float>(m_unk_10[2]) : 0.0f;
        ret.W = m_unk_28 > 3 ? static_cast<float>(m_unk_10[3]) : 0.0f;
    }
    return ret;
}

core::vector4d<float> CNumbersAttribute::getVector4d()
{
    core::vector4d<float> v;
    if (m_isFloat)
    {
        const float *a = &m_unk_1C[0];
        const int n = m_unk_28;
        v.X = n > 0 ? a[0] : 0;
        v.Y = n > 1 ? a[1] : 0;
        v.Z = n > 2 ? a[2] : 0;
        v.W = n > 3 ? a[3] : 0;
    }
    else
    {
        v.X = static_cast<float>(m_unk_28 > 0 ? m_unk_10[0] : 0);
        v.Y = static_cast<float>(m_unk_28 > 1 ? m_unk_10[1] : 0);
        v.Z = static_cast<float>(m_unk_28 > 2 ? m_unk_10[2] : 0);
        v.W = static_cast<float>(m_unk_28 > 3 ? m_unk_10[3] : 0);
    }
    return v;
}

core::aabbox3df CNumbersAttribute::getBBox()
{
    core::aabbox3df ret;
    if (m_isFloat)
    {
        ret.MinEdge.X = m_unk_28 > 0 ? m_unk_1C[0] : 0.0f;
        ret.MinEdge.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0.0f;
        ret.MinEdge.Z = m_unk_28 > 2 ? m_unk_1C[2] : 0.0f;
        ret.MaxEdge.X = m_unk_28 > 3 ? m_unk_1C[3] : 0.0f;
        ret.MaxEdge.Y = m_unk_28 > 4 ? m_unk_1C[4] : 0.0f;
        ret.MaxEdge.Z = m_unk_28 > 5 ? m_unk_1C[5] : 0.0f;
    }
    else
    {
        ret.MinEdge.X = m_unk_28 > 0 ? static_cast<float>(m_unk_10[0]) : 0.0f;
        ret.MinEdge.Y = m_unk_28 > 1 ? static_cast<float>(m_unk_10[1]) : 0.0f;
        ret.MinEdge.Z = m_unk_28 > 2 ? static_cast<float>(m_unk_10[2]) : 0.0f;
        ret.MaxEdge.X = m_unk_28 > 3 ? static_cast<float>(m_unk_10[3]) : 0.0f;
        ret.MaxEdge.Y = m_unk_28 > 4 ? static_cast<float>(m_unk_10[4]) : 0.0f;
        ret.MaxEdge.Z = m_unk_28 > 5 ? static_cast<float>(m_unk_10[5]) : 0.0f;
    }
    return ret;
}

core::line3df CNumbersAttribute::getLine3d()
{
    core::line3df ret;
    if (m_isFloat)
    {
        ret.start.X = m_unk_28 > 0 ? m_unk_1C[0] : 0.0f;
        ret.start.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0.0f;
        ret.start.Z = m_unk_28 > 2 ? m_unk_1C[2] : 0.0f;
        ret.end.X   = m_unk_28 > 3 ? m_unk_1C[3] : 0.0f;
        ret.end.Y   = m_unk_28 > 4 ? m_unk_1C[4] : 0.0f;
        ret.end.Z   = m_unk_28 > 5 ? m_unk_1C[5] : 0.0f;
    }
    else
    {
        ret.start.X = m_unk_28 > 0 ? static_cast<float>(m_unk_10[0]) : 0.0f;
        ret.start.Y = m_unk_28 > 1 ? static_cast<float>(m_unk_10[1]) : 0.0f;
        ret.start.Z = m_unk_28 > 2 ? static_cast<float>(m_unk_10[2]) : 0.0f;
        ret.end.X   = m_unk_28 > 3 ? static_cast<float>(m_unk_10[3]) : 0.0f;
        ret.end.Y   = m_unk_28 > 4 ? static_cast<float>(m_unk_10[4]) : 0.0f;
        ret.end.Z   = m_unk_28 > 5 ? static_cast<float>(m_unk_10[5]) : 0.0f;
    }
    return ret;
}

core::line2df IAttribute::getLine2d()
{
    return core::line2df();
}

boost::intrusive_ptr<video::CLight> CLightAttribute::getLight()
{
    return m_light;
}

float CColorfAttribute::getFloat()
{
    return static_cast<float>(colorToInt(getColor()));
}

int CColorAttribute::getInt()
{
    return colorToInt(getColor());
}

float CColorAttribute::getFloat()
{
    return static_cast<float>(colorToInt(getColor()));
}

core::triangle3df IAttribute::getTriangle()
{
    return core::triangle3df(core::vector3df(0, 0, 0), core::vector3df(0, 0, 0), core::vector3df(0, 0, 0));
}

std::vector<core::stringw, core::SAllocator<core::stringw> > IAttribute::getArray()
{
    return std::vector<core::stringw, core::SAllocator<core::stringw> >();
}

void CNumbersAttribute::setPosition(core::position2d<int> v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = static_cast<float>(v.X);
        if (m_unk_28 > 1) m_unk_1C[1] = static_cast<float>(v.Y);
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = v.X;
        if (m_unk_28 > 1) m_unk_10[1] = v.Y;
    }
}

void CNumbersAttribute::setVector3d(const core::vector3df &v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = v.X;
        if (m_unk_28 > 1) m_unk_1C[1] = v.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = v.Z;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(v.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(v.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(v.Z);
    }
}

void CNumbersAttribute::setColor(video::SColorf color)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = color.m_unk_0;
        if (m_unk_28 > 1) m_unk_1C[1] = color.m_unk_4;
        if (m_unk_28 > 2) m_unk_1C[2] = color.m_unk_8;
        if (m_unk_28 > 3) m_unk_1C[3] = color.m_unk_C;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(color.m_unk_0 * 255);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(color.m_unk_4 * 255);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(color.m_unk_8 * 255);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(color.m_unk_C * 255);
    }
}

void CNumbersAttribute::setColor(video::SColor color)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = static_cast<float>(color.getRed()) / 255.0f;
        if (m_unk_28 > 1) m_unk_1C[1] = static_cast<float>(color.getGreen()) / 255.0f;
        if (m_unk_28 > 2) m_unk_1C[2] = static_cast<float>(color.getBlue()) / 255.0f;
        if (m_unk_28 > 3) m_unk_1C[3] = static_cast<float>(color.getAlpha()) / 255.0f;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = color.getRed();
        if (m_unk_28 > 1) m_unk_10[1] = color.getGreen();
        if (m_unk_28 > 2) m_unk_10[2] = color.getBlue();
        if (m_unk_28 > 3) m_unk_10[3] = color.getAlpha();
    }
}

void CNumbersAttribute::setRect(core::recti value)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = static_cast<float>(value.UpperLeftCorner.X);
        if (m_unk_28 > 1) m_unk_1C[1] = static_cast<float>(value.UpperLeftCorner.Y);
        if (m_unk_28 > 2) m_unk_1C[2] = static_cast<float>(value.LowerRightCorner.X);
        if (m_unk_28 > 3) m_unk_1C[3] = static_cast<float>(value.LowerRightCorner.Y);
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = value.UpperLeftCorner.X;
        if (m_unk_28 > 1) m_unk_10[1] = value.UpperLeftCorner.Y;
        if (m_unk_28 > 2) m_unk_10[2] = value.LowerRightCorner.X;
        if (m_unk_28 > 3) m_unk_10[3] = value.LowerRightCorner.Y;
    }
}

void CNumbersAttribute::setMatrix(core::matrix4 value)
{
    reset();
    if (m_isFloat)
    {
        for (unsigned int r=0; r<4; ++r)
            for (unsigned int c=0; c<4; ++c)
                if (m_unk_28 > c+r*4) 
                    m_unk_1C[c+r*4] = value(r,c);
    }
    else
    {
        for (unsigned int r=0; r<4; ++r)
            for (unsigned int c=0; c<4; ++c)
                if (m_unk_28 > c+r*4) 
                    m_unk_10[c+r*4] = static_cast<int>(value(r,c));
    }
}

void CNumbersAttribute::setBoundingBox(core::aabbox3df value)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = value.MinEdge.X;
        if (m_unk_28 > 1) m_unk_1C[1] = value.MinEdge.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = value.MinEdge.Z;
        if (m_unk_28 > 3) m_unk_1C[3] = value.MaxEdge.X;
        if (m_unk_28 > 4) m_unk_1C[4] = value.MaxEdge.Y;
        if (m_unk_28 > 5) m_unk_1C[5] = value.MaxEdge.Z;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(value.MinEdge.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(value.MinEdge.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(value.MinEdge.Z);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(value.MaxEdge.X);
        if (m_unk_28 > 4) m_unk_10[4] = static_cast<int>(value.MaxEdge.Y);
        if (m_unk_28 > 5) m_unk_10[5] = static_cast<int>(value.MaxEdge.Z);
    }
}

void CNumbersAttribute::setPlane(core::plane3df value)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = value.Normal.X;
        if (m_unk_28 > 1) m_unk_1C[1] = value.Normal.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = value.Normal.Z;
        if (m_unk_28 > 3) m_unk_1C[3] = value.D;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(value.Normal.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(value.Normal.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(value.Normal.Z);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(value.D);
    }
}

void CNumbersAttribute::setTriangle3d(core::triangle3df value)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = value.pointA.X;
        if (m_unk_28 > 1) m_unk_1C[1] = value.pointA.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = value.pointA.Z;
        if (m_unk_28 > 3) m_unk_1C[3] = value.pointB.X;
        if (m_unk_28 > 4) m_unk_1C[4] = value.pointB.Y;
        if (m_unk_28 > 5) m_unk_1C[5] = value.pointB.Z;
        if (m_unk_28 > 6) m_unk_1C[6] = value.pointC.X;
        if (m_unk_28 > 7) m_unk_1C[7] = value.pointC.Y;
        if (m_unk_28 > 8) m_unk_1C[8] = value.pointC.Z;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(value.pointA.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(value.pointA.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(value.pointA.Z);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(value.pointB.X);
        if (m_unk_28 > 4) m_unk_10[4] = static_cast<int>(value.pointB.Y);
        if (m_unk_28 > 5) m_unk_10[5] = static_cast<int>(value.pointB.Z);
        if (m_unk_28 > 6) m_unk_10[6] = static_cast<int>(value.pointC.X);
        if (m_unk_28 > 7) m_unk_10[7] = static_cast<int>(value.pointC.Y);
        if (m_unk_28 > 8) m_unk_10[8] = static_cast<int>(value.pointC.Z);
    }
}

void CNumbersAttribute::setVector2d(core::vector2df v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = v.X;
        if (m_unk_28 > 1) m_unk_1C[1] = v.Y;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(v.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(v.Y);
    }
}

void CNumbersAttribute::setVector2d(core::vector2di v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = static_cast<float>(v.X);
        if (m_unk_28 > 1) m_unk_1C[1] = static_cast<float>(v.Y);
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = v.X;
        if (m_unk_28 > 1) m_unk_10[1] = v.Y;
    }
}

void CNumbersAttribute::setLine2d(core::line2d<int> v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = static_cast<float>(v.start.X);
        if (m_unk_28 > 1) m_unk_1C[1] = static_cast<float>(v.start.Y);
        if (m_unk_28 > 2) m_unk_1C[2] = static_cast<float>(v.end.X);
        if (m_unk_28 > 3) m_unk_1C[3] = static_cast<float>(v.end.Y);
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = v.start.X;
        if (m_unk_28 > 1) m_unk_10[1] = v.start.Y;
        if (m_unk_28 > 2) m_unk_10[2] = v.end.X;
        if (m_unk_28 > 3) m_unk_10[3] = v.end.Y;
    }
}

void CNumbersAttribute::setLine2d(core::line2df v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = v.start.X;
        if (m_unk_28 > 1) m_unk_1C[1] = v.start.Y;
        if (m_unk_28 > 2) m_unk_1C[2] = v.end.X;
        if (m_unk_28 > 3) m_unk_1C[3] = v.end.Y;
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = static_cast<int>(v.start.X);
        if (m_unk_28 > 1) m_unk_10[1] = static_cast<int>(v.start.Y);
        if (m_unk_28 > 2) m_unk_10[2] = static_cast<int>(v.end.X);
        if (m_unk_28 > 3) m_unk_10[3] = static_cast<int>(v.end.Y);
    }
}

void CNumbersAttribute::setDimension2d(core::dimension2di v)
{
    reset();
    if (m_isFloat)
    {
        if (m_unk_28 > 0) m_unk_1C[0] = static_cast<float>(v.Width);
        if (m_unk_28 > 1) m_unk_1C[1] = static_cast<float>(v.Height);
    }
    else
    {
        if (m_unk_28 > 0) m_unk_10[0] = v.Width;
        if (m_unk_28 > 1) m_unk_10[1] = v.Height;
    }
}

void CNumbersAttribute::setFloatArray(std::vector<float, core::SAllocator<float> > &vals)
{
    reset();
    for (unsigned int i=0; i<vals.size() && i<m_unk_28; ++i)
    {
        if (m_isFloat)
            m_unk_1C[i] = vals[i];
        else
            m_unk_10[i] = static_cast<int>(vals[i]);
    }
}

void CNumbersAttribute::setIntArray(std::vector<int, core::SAllocator<int> > &vals)
{
    reset();
    for (unsigned int i=0; i<vals.size() && i<m_unk_28; ++i)
    {
        if (m_isFloat)
            m_unk_1C[i] = static_cast<float>(vals[i]);
        else
            m_unk_10[i] = vals[i];
    }
}

core::recti CNumbersAttribute::getRect()
{
    core::recti r;
    if (m_isFloat)
    {
        r.UpperLeftCorner.X  = static_cast<int>(m_unk_28 > 0 ? m_unk_1C[0] : 0);
        r.UpperLeftCorner.Y  = static_cast<int>(m_unk_28 > 1 ? m_unk_1C[1] : 0);
        r.LowerRightCorner.X = static_cast<int>(m_unk_28 > 2 ? m_unk_1C[2] : r.UpperLeftCorner.X);
        r.LowerRightCorner.Y = static_cast<int>(m_unk_28 > 3 ? m_unk_1C[3] : r.UpperLeftCorner.Y);
    }
    else
    {
        r.UpperLeftCorner.X  = m_unk_28 > 0 ? m_unk_10[0] : 0;
        r.UpperLeftCorner.Y  = m_unk_28 > 1 ? m_unk_10[1] : 0;
        r.LowerRightCorner.X = m_unk_28 > 2 ? m_unk_10[2] : r.UpperLeftCorner.X;
        r.LowerRightCorner.Y = m_unk_28 > 3 ? m_unk_10[3] : r.UpperLeftCorner.Y;
    }
    return r;
}

core::vector4d<float> IAttribute::getVector4d()
{
    return core::vector4d<float>(0, 0, 0, 0);
}

void CColorAttribute::setString(const char *text)
{
    unsigned int alpha;
    unsigned int red;
    unsigned int green;
    unsigned int blue;
    sscanf(text, "%02x%02x%02x%02x", &alpha, &red, &green, &blue);
    setColor(video::SColor(alpha, red, green, blue));
}

core::vector3df IAttribute::getVector3d()
{
    return core::vector3df(0, 0, 0);
}

core::vector3df CNumbersAttribute::getVector3d()
{
    core::vector3df v(0, 0, 0);
    if (m_isFloat)
    {
        v.X = m_unk_28 > 0 ? m_unk_1C[0] : 0;
        v.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0;
        v.Z = m_unk_28 > 2 ? m_unk_1C[2] : 0;
    }
    else
    {
        v.X = static_cast<float>(m_unk_28 > 0 ? m_unk_10[0] : 0);
        v.Y = static_cast<float>(m_unk_28 > 1 ? m_unk_10[1] : 0);
        v.Z = static_cast<float>(m_unk_28 > 2 ? m_unk_10[2] : 0);
    }
    return v;
}

core::vector2df CNumbersAttribute::getVector2d()
{
    core::vector2df v;
    if (m_isFloat)
    {
        v.X = m_unk_28 > 0 ? m_unk_1C[0] : 0;
        v.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0;
    }
    else
    {
        v.X = static_cast<float>(m_unk_28 > 0 ? m_unk_10[0] : 0);
        v.Y = static_cast<float>(m_unk_28 > 1 ? m_unk_10[1] : 0);
    }
    return v;
}

core::position2d<int> CNumbersAttribute::getPosition()
{
    core::position2d<int> p;
    if (m_isFloat)
    {
        p.X = static_cast<int>(m_unk_28 > 0 ? m_unk_1C[0] : 0);
        p.Y = static_cast<int>(m_unk_28 > 1 ? m_unk_1C[1] : 0);
    }
    else
    {
        p.X = m_unk_28 > 0 ? m_unk_10[0] : 0;
        p.Y = m_unk_28 > 1 ? m_unk_10[1] : 0;
    }
    return p;
}

video::SColorf IAttribute::getColorf()
{
    return video::SColorf(1.0f, 1.0f, 1.0f, 1.0f);
}

video::SColorf CNumbersAttribute::getColorf()
{
    video::SColorf c;
    if (m_isFloat)
    {
        c.m_unk_0 = 0;
        if (m_unk_28 > 0) c.m_unk_0 = m_unk_1C[0];
        c.m_unk_4 = 0;
        if (m_unk_28 > 1) c.m_unk_4 = m_unk_1C[1];
        c.m_unk_8 = 0;
        if (m_unk_28 > 2) c.m_unk_8 = m_unk_1C[2];
        c.m_unk_C = 0;
        if (m_unk_28 > 3) c.m_unk_C = m_unk_1C[3];
    }
    else
    {
        const float b0 = static_cast<float>(m_unk_10[0]) / 255.0f;
        const float b1 = static_cast<float>(m_unk_10[1]) / 255.0f;
        const float b2 = static_cast<float>(m_unk_10[2]) / 255.0f;
        const float b3 = static_cast<float>(m_unk_10[3]) / 255.0f;
        c.m_unk_0 = (m_unk_28 > 0 ? b0 : 0);
        c.m_unk_4 = (m_unk_28 > 1 ? b1 : 0);
        c.m_unk_8 = (m_unk_28 > 2 ? b2 : 0);
        c.m_unk_C = (m_unk_28 > 3 ? b3 : 0);
    }
    return c;
}

core::line2df CNumbersAttribute::getLine2d()
{
    core::line2df ret;
    if (m_isFloat)
    {
        ret.start.X = m_unk_28 > 0 ? m_unk_1C[0] : 0.0f;
        ret.start.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0.0f;
        ret.end.X   = m_unk_28 > 2 ? m_unk_1C[2] : 0.0f;
        ret.end.Y   = m_unk_28 > 3 ? m_unk_1C[3] : 0.0f;
    }
    else
    {
        ret.start.X = m_unk_28 > 0 ? static_cast<float>(m_unk_10[0]) : 0.0f;
        ret.start.Y = m_unk_28 > 1 ? static_cast<float>(m_unk_10[1]) : 0.0f;
        ret.end.X   = m_unk_28 > 2 ? static_cast<float>(m_unk_10[2]) : 0.0f;
        ret.end.Y   = m_unk_28 > 3 ? static_cast<float>(m_unk_10[3]) : 0.0f;
    }
    return ret;
}

const char *CEnumAttribute::getEnum()
{
    return m_enum.c_str();
}

core::triangle3df CNumbersAttribute::getTriangle()
{
    core::triangle3df ret(core::vector3df(0, 0, 0), core::vector3df(0, 0, 0), core::vector3df(0, 0, 0));
    if (m_isFloat)
    {
        ret.pointA.X = m_unk_28 > 0 ? m_unk_1C[0] : 0.0f;
        ret.pointA.Y = m_unk_28 > 1 ? m_unk_1C[1] : 0.0f;
        ret.pointA.Z = m_unk_28 > 2 ? m_unk_1C[2] : 0.0f;
        ret.pointB.X = m_unk_28 > 3 ? m_unk_1C[3] : 0.0f;
        ret.pointB.Y = m_unk_28 > 4 ? m_unk_1C[4] : 0.0f;
        ret.pointB.Z = m_unk_28 > 5 ? m_unk_1C[5] : 0.0f;
        ret.pointC.X = m_unk_28 > 6 ? m_unk_1C[6] : 0.0f;
        ret.pointC.Y = m_unk_28 > 7 ? m_unk_1C[7] : 0.0f;
        ret.pointC.Z = m_unk_28 > 8 ? m_unk_1C[8] : 0.0f;
    }
    else
    {
        ret.pointA.X = m_unk_28 > 0 ? static_cast<float>(m_unk_10[0]) : 0.0f;
        ret.pointA.Y = m_unk_28 > 1 ? static_cast<float>(m_unk_10[1]) : 0.0f;
        ret.pointA.Z = m_unk_28 > 2 ? static_cast<float>(m_unk_10[2]) : 0.0f;
        ret.pointB.X = m_unk_28 > 3 ? static_cast<float>(m_unk_10[3]) : 0.0f;
        ret.pointB.Y = m_unk_28 > 4 ? static_cast<float>(m_unk_10[4]) : 0.0f;
        ret.pointB.Z = m_unk_28 > 5 ? static_cast<float>(m_unk_10[5]) : 0.0f;
        ret.pointC.X = m_unk_28 > 6 ? static_cast<float>(m_unk_10[6]) : 0.0f;
        ret.pointC.Y = m_unk_28 > 7 ? static_cast<float>(m_unk_10[7]) : 0.0f;
        ret.pointC.Z = m_unk_28 > 8 ? static_cast<float>(m_unk_10[8]) : 0.0f;
    }
    return ret;
}

float CNumbersAttribute::getFloat()
{
    if (m_unk_28==0) 
        return 0.0f;
    if (m_isFloat)
        return m_unk_1C[0];
    else
        return static_cast<float>(m_unk_10[0]);
}

bool CNumbersAttribute::getBool()
{
    bool ret=false;
    for (unsigned int i=0; i < m_unk_28; ++i)
        if ( m_isFloat ? (m_unk_1C[i] != 0) : (m_unk_10[i] != 0) )
        {
            ret=true;
            break;
        }
    return ret;
}

void CNumbersAttribute::setInt(int intValue)
{
    for (unsigned int i=0; i < m_unk_28; ++i)
        if (m_isFloat)
            m_unk_1C[i] = static_cast<float>(intValue);
        else
            m_unk_10[i] = intValue;
}

void CNumbersAttribute::setFloat(float floatValue)
{
    for (unsigned int i=0; i < m_unk_28; ++i)
        if (m_isFloat)
            m_unk_1C[i] = floatValue;
        else
            m_unk_10[i] = static_cast<int>(floatValue);
}

void CNumbersAttribute::setString(const char *text)
{
    const char* P = (const char*)text;
    reset();
    unsigned int i=0;
    for ( i=0; i<m_unk_28 && *P; ++i )
    {
        while(*P && P[0]!='-' && ( P[0]==' ' || (P[0] < '0' || P[0] > '9') ) )
            ++P;
        if ( *P)
        {
            if (m_isFloat)
            {
                float c = 0;
                P = core::fast_atof_move(P, c);
                m_unk_1C[i] = c;
            }
            else
            {
                float c = 0;
                P = core::fast_atof_move(P, c);
                m_unk_10[i] = static_cast<int>(c);
            }
        }
    }
}

void CColorfAttribute::setInt(int intValue)
{
    const unsigned int v = static_cast<unsigned int>(intValue);
    const video::SColorf color((video::SColor(static_cast<unsigned char>(v), static_cast<unsigned char>(v >> 8), static_cast<unsigned char>(v >> 16), static_cast<unsigned char>(v >> 24))));
    m_unk_1C[0] = color.m_unk_0;
    m_unk_1C[1] = color.m_unk_4;
    m_unk_1C[2] = color.m_unk_8;
    m_unk_1C[3] = color.m_unk_C;
}

int CNumbersAttribute::getInt()
{
    if (m_unk_28==0)
        return 0;
    if (m_isFloat)
        return static_cast<int>(m_unk_1C[0]);
    else
        return m_unk_10[0];
}

void CBoolAttribute::setString(const char *string)
{
    m_bool = strcmp(string, "true") == 0;
}

void CIntAttribute::setString(const char *text)
{
    m_int = atoi(text);
}

core::stringc CTextureAttribute::getString()
{
    return toString(m_texture, m_videoDriver);
}

core::quaternion CMatrixAttribute::getQuaternion()
{
    return core::quaternion(getMatrix());
}

void CFloatAttribute::setString(const char *text)
{
    m_float = core::fast_atof(text);
}

void CUserPointerAttribute::setString(const char *text)
{
    sscanf(text, "0x%x", (unsigned int*)(&m_userPointer));
}

void CUserPointerAttribute::getString(char *target)
{
    sprintf(target, "0x%x", *(int*)(&m_userPointer));
}

core::stringw CEnumAttribute::getStringW()
{
    return core::stringc2stringw(m_enum);
}

bool CLightAttribute::getBool()
{
    return m_light;
}

boost::intrusive_ptr<video::CLight> IAttribute::getLight()
{
    return boost::intrusive_ptr<video::CLight>();
}

boost::intrusive_ptr<video::ITexture> IAttribute::getTexture()
{
    return boost::intrusive_ptr<video::ITexture>();
}

core::plane3df IAttribute::getPlane()
{
    return core::plane3df();
}

core::dimension2di IAttribute::getDimension2d()
{
    return core::dimension2di();
}

core::line3d<int> IAttribute::getLine3di()
{
    return core::line3d<int>();
}

core::line3df IAttribute::getLine3d()
{
    return core::line3df();
}

core::line2d<int> IAttribute::getLine2di()
{
    return core::line2d<int>();
}

core::vector4d<int> IAttribute::getVector4di()
{
    return core::vector4d<int>(0, 0, 0, 0);
}

core::vector3di IAttribute::getVector3di()
{
    return core::vector3di(0, 0, 0);
}

core::vector2di IAttribute::getVector2di()
{
    return core::vector2di();
}

core::vector2df IAttribute::getVector2d()
{
    return core::vector2df();
}

core::recti IAttribute::getRect()
{
    return core::recti(0, 0, 0, 0);
}

core::position2d<int> IAttribute::getPosition()
{
    return core::position2d<int>();
}

core::stringw IAttribute::getStringW()
{
    return core::stringw();
}

core::aabbox3df IAttribute::getBBox()
{
    return core::aabbox3df();
}

boost::intrusive_ptr<video::ITexture> CTextureAttribute::getTexture()
{
    return m_texture;
}

bool CTextureAttribute::getBool()
{
    return (m_texture != 0);
}

const wchar_t *CUserPointerAttribute::getTypeString() const
{
    return L"userPointer";
}

void *CUserPointerAttribute::getUserPointer()
{
    return m_userPointer;
}

void CUserPointerAttribute::setUserPointer(void *v)
{
    m_userPointer = v;
}

E_ATTRIBUTE_TYPE CUserPointerAttribute::getType() const
{
    return EAT_USER_POINTER;
}

bool CUserPointerAttribute::getBool()
{ 
    return (m_userPointer != 0);
}

int CUserPointerAttribute::getInt()
{ 
    return *(int*)(&m_userPointer);
}

const wchar_t *CStringWArrayAttribute::getTypeString() const
{
    return L"stringwarray";
}

E_ATTRIBUTE_TYPE CStringWArrayAttribute::getType() const
{
    return EAT_STRINGWARRAY;
}

const wchar_t *CLightAttribute::getTypeString() const
{
    return L"light";
}

E_ATTRIBUTE_TYPE CLightAttribute::getType() const
{
    return EAT_LIGHT;
}

void CLightAttribute::setString(const char *value)
{
}

const wchar_t *CTextureAttribute::getTypeString() const
{
    return L"texture";
}

E_ATTRIBUTE_TYPE CTextureAttribute::getType() const
{
    return EAT_TEXTURE;
}

const wchar_t *CBinaryAttribute::getTypeString() const
{
    return L"binary";
}

E_ATTRIBUTE_TYPE CBinaryAttribute::getType() const
{
    return EAT_BINARY;
}

const wchar_t *CStringAttribute::getTypeString() const
{
    return L"string";
}

E_ATTRIBUTE_TYPE CStringAttribute::getType() const
{
    return EAT_STRING;
}

const wchar_t *CEnumAttribute::getTypeString() const
{
    return L"enum";
}

E_ATTRIBUTE_TYPE CEnumAttribute::getType() const
{
    return EAT_ENUM;
}

void CEnumAttribute::setFloat(float floatValue)
{
    setInt(static_cast<int>(floatValue));
}

bool CEnumAttribute::getBool()
{
    return (getInt() != 0); // does not make a lot of sense, I know
}

float CEnumAttribute::getFloat()
{
    return static_cast<float>(getInt());
}

const wchar_t *CLine3dAttribute::getTypeString() const
{
    return L"line3d";
}

E_ATTRIBUTE_TYPE CLine3dAttribute::getType() const
{
    return EAT_LINE3D;
}

const wchar_t *CLine2dAttribute::getTypeString() const
{
    return L"line2d";
}

E_ATTRIBUTE_TYPE CLine2dAttribute::getType() const
{
    return EAT_LINE2D;
}

const wchar_t *CTriangleAttribute::getTypeString() const
{
    return L"triangle";
}

E_ATTRIBUTE_TYPE CTriangleAttribute::getType() const
{
    return EAT_TRIANGLE3D;
}

const wchar_t *CPlaneAttribute::getTypeString() const
{
    return L"plane";
}

E_ATTRIBUTE_TYPE CPlaneAttribute::getType() const
{
    return EAT_PLANE;
}

const wchar_t *CBBoxAttribute::getTypeString() const
{
    return L"box3d";
}

E_ATTRIBUTE_TYPE CBBoxAttribute::getType() const
{
    return EAT_BBOX;
}

const wchar_t *CQuaternionAttribute::getTypeString() const
{
    return L"quaternion";
}

E_ATTRIBUTE_TYPE CQuaternionAttribute::getType() const
{
    return EAT_QUATERNION;
}

const wchar_t *CMatrixAttribute::getTypeString() const
{
    return L"matrix";
}

E_ATTRIBUTE_TYPE CMatrixAttribute::getType() const
{
    return EAT_MATRIX;
}

const wchar_t *CRectAttribute::getTypeString() const
{
    return L"rect";
}

E_ATTRIBUTE_TYPE CRectAttribute::getType() const
{
    return EAT_RECT;
}

const wchar_t *CPosition2DAttribute::getTypeString() const
{
    return L"position";
}

E_ATTRIBUTE_TYPE CPosition2DAttribute::getType() const
{
    return EAT_POSITION2D;
}

const wchar_t *CVector4DIAttribute::getTypeString() const
{
    return L"vector4di";
}

E_ATTRIBUTE_TYPE CVector4DIAttribute::getType() const
{
    return EAT_VECTOR4DI;
}

const wchar_t *CVector3DIAttribute::getTypeString() const
{
    return L"vector3di";
}

E_ATTRIBUTE_TYPE CVector3DIAttribute::getType() const
{
    return EAT_VECTOR3DI;
}

const wchar_t *CVector2DIAttribute::getTypeString() const
{
    return L"vector2di";
}

E_ATTRIBUTE_TYPE CVector2DIAttribute::getType() const
{
    return EAT_VECTOR2DI;
}

const wchar_t *CVector4DAttribute::getTypeString() const
{
    return L"vector4d";
}

E_ATTRIBUTE_TYPE CVector4DAttribute::getType() const
{
    return EAT_VECTOR4D;
}

const wchar_t *CVector3DAttribute::getTypeString() const
{
    return L"vector3d";
}

E_ATTRIBUTE_TYPE CVector3DAttribute::getType() const
{
    return EAT_VECTOR3D;
}

const wchar_t *CVector2DAttribute::getTypeString() const
{
    return L"vector2d";
}

E_ATTRIBUTE_TYPE CVector2DAttribute::getType() const
{
    return EAT_VECTOR2D;
}

const wchar_t *CColorAttribute::getTypeString() const
{
    return L"color";
}

E_ATTRIBUTE_TYPE CColorAttribute::getType() const
{
    return EAT_COLOR;
}

void CColorAttribute::setFloat(float floatValue)
{
    setInt(static_cast<int>(floatValue));
}

const wchar_t *CColorfAttribute::getTypeString() const
{
    return L"colorf";
}

E_ATTRIBUTE_TYPE CColorfAttribute::getType() const
{
    return EAT_COLORF;
}

void CColorfAttribute::setFloat(float floatValue)
{
    setInt(static_cast<int>(floatValue));
}

int CColorfAttribute::getInt()
{
    return colorToInt(getColor());
}

const wchar_t *CNumbersAttribute::getTypeString() const
{
    if (m_isFloat)
        return L"floatlist";
    else
        return L"intlist";
}

E_ATTRIBUTE_TYPE CNumbersAttribute::getType() const
{
    if (m_isFloat)
        return EAT_FLOATARRAY;
    else
        return EAT_INTARRAY;
}

bool CNumbersAttribute::isFloat()
{
    return m_isFloat;
}

bool CNumbersAttribute::isNumberList()
{
    return true;
}

void CNumbersAttribute::setBool(bool boolValue)
{
    setInt( boolValue ? 1 : 0);
}

video::SColor CNumbersAttribute::getColor()
{
    return getColorf().toSColor();
}

const wchar_t *CFloatAttribute::getTypeString() const
{
    return L"float";
}

E_ATTRIBUTE_TYPE CFloatAttribute::getType() const
{
    return EAT_FLOAT;
}

void CFloatAttribute::setFloat(float floatValue)
{
    m_float = floatValue;
}

void CFloatAttribute::setInt(int intValue)
{
    m_float = static_cast<float>(intValue);
}

bool CFloatAttribute::getBool()
{
    return (m_float != 0);
}

float CFloatAttribute::getFloat()
{
    return m_float;
}

int CFloatAttribute::getInt()
{
    return static_cast<int>(m_float);
}

const wchar_t *CIntAttribute::getTypeString() const
{
    return L"int";
}

E_ATTRIBUTE_TYPE CIntAttribute::getType() const
{
    return EAT_INT;
}

void CIntAttribute::setFloat(float floatValue)
{
    m_int = static_cast<int>(floatValue);
}

void CIntAttribute::setInt(int intValue)
{
    m_int = intValue;
}

bool CIntAttribute::getBool()
{
    return (m_int != 0);
}

float CIntAttribute::getFloat()
{
    return static_cast<float>(m_int);
}

int CIntAttribute::getInt()
{
    return m_int;
}

const wchar_t *CBoolAttribute::getTypeString() const
{
    return L"bool";
}

E_ATTRIBUTE_TYPE CBoolAttribute::getType() const
{
    return EAT_BOOL;
}

void CBoolAttribute::setBool(bool boolValue)
{
    m_bool = boolValue;
}

void CBoolAttribute::setFloat(float floatValue)
{
    m_bool = (floatValue != 0);
}

void CBoolAttribute::setInt(int intValue)
{
    m_bool = (intValue != 0);
}

bool CBoolAttribute::getBool()
{
    return m_bool;
}

float CBoolAttribute::getFloat()
{
    return m_bool ? 1.0f : 0.0f;
}

int CBoolAttribute::getInt()
{
    return m_bool ? 1 : 0;
}

void IAttribute::setLight(boost::intrusive_ptr<video::CLight> value)
{
}

void IAttribute::setTexture(const boost::intrusive_ptr<video::ITexture> &value)
{
}

void IAttribute::setEnum(const char *value, const char *const *literals)
{
}

void IAttribute::setUserPointer(void *value)
{
}

void IAttribute::setPlane(core::plane3df value)
{
}

void IAttribute::setBBox(core::aabbox3df value)
{
}

void IAttribute::setDimension2d(core::dimension2di value)
{
}

void IAttribute::setLine3d(core::line3d<int> value)
{
}

void IAttribute::setLine3d(core::line3df value)
{
}

void IAttribute::setLine2d(core::line2d<int> value)
{
}

void IAttribute::setLine2d(core::line2df value)
{
}

void IAttribute::setVector4di(const core::vector4d<int> &value)
{
}

void IAttribute::setVector3di(const core::vector3di &value)
{
}

void IAttribute::setVector2di(core::vector2di value)
{
}

void IAttribute::setTriangle(core::triangle3df value)
{
}

void IAttribute::setMatrix(core::matrix4 value)
{
}

void IAttribute::setQuaternion(core::quaternion value)
{
}

void IAttribute::setRect(core::recti value)
{
}

void IAttribute::setPosition(core::position2d<int> value)
{
}

void IAttribute::setVector4d(const core::vector4d<float> &value)
{
}

void IAttribute::setVector3d(const core::vector3df &value)
{
}

void IAttribute::setVector2d(core::vector2df value)
{
}

void IAttribute::setBinary(void *value, int size)
{
}

void IAttribute::setBool(bool value)
{
}

void IAttribute::setColor(video::SColor value)
{
}

void IAttribute::setColor(video::SColorf value)
{
}

void IAttribute::setArray(std::vector<core::stringw, core::SAllocator<core::stringw> > value)
{
}

void IAttribute::setString(const char *value)
{
}

void IAttribute::setFloat(float value)
{
}

void IAttribute::setInt(int value)
{
}

void *IAttribute::getUserPointer()
{
    return 0;
}

const char *IAttribute::getEnum()
{
    return 0;
}

core::quaternion IAttribute::getQuaternion()
{
    return core::quaternion();
}

void IAttribute::getBinary(void *value, int size)
{
}

bool IAttribute::getBool()
{
    return false;
}

video::SColor IAttribute::getColor()
{
    return video::SColor(255, 255, 255, 255);
}

float IAttribute::getFloat()
{
    return 0.0f;
}

int IAttribute::getInt()
{
    return 0;
}

void CAttributes::getAttributeEnumerationLiteralsOfEnumeration(const char *name, std::vector<core::stringc, core::SAllocator<core::stringc> > &literals)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute && attribute->getType() == EAT_ENUM) {
        literals = static_cast<CEnumAttribute *>(attribute)->m_unk_14;
    }
}

void CAttributes::getAttributeEnumerationLiteralsOfEnumeration(int index, std::vector<core::stringc, core::SAllocator<core::stringc> > &literals)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size() && (*m_unk_34)[index]->getType() == EAT_ENUM) {
        literals = static_cast<CEnumAttribute *>((*m_unk_34)[index])->m_unk_14;
    }
}

void CAttributes::addEnum(const char *name, const char *value, const char *const *literals, bool userDefined)
{
    m_unk_34->push_back(new CEnumAttribute(name, value, literals, userDefined));
}

void CAttributes::setAttribute(const char *name, const char *value, const char *const *literals)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setEnum(value, literals);
    } else {
        m_unk_34->push_back(new CEnumAttribute(name, value, literals, false));
    }
}

void CAttributes::push(const char *name, int number)
{
    core::stringc group(name);
    group += core::int2stringc(number);
    m_referenceCounted = m_referenceCounted->getContext(group.c_str(), true);
    m_unk_34 = &m_referenceCounted->m_unk_C;
}

core::stringc CAttributes::getString(const char *name)
{
    core::stringc text;
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getString();
    }
    return text;
}

void CAttributes::getString(const char *name, char *target)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        core::stringc text = attribute->getString();
        strcpy(target, text.c_str());
    } else {
        target[0] = 0;
    }
}

core::stringc CAttributes::getString(int index)
{
    core::stringc text;
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getString();
    }
    return text;
}

core::matrix4 CAttributes::getMatrix(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getMatrix();
    }
    return core::matrix4();
}

void CAttributes::push(int number)
{
    core::stringc group("group");
    group += core::int2stringc(number);
    m_referenceCounted = m_referenceCounted->getContext(group.c_str(), true);
    m_unk_34 = &m_referenceCounted->m_unk_C;
}

core::matrix4 CAttributes::getMatrix(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getMatrix();
    }
    return core::matrix4();
}

core::stringw CAttributes::getStringW(const char *name)
{
    core::stringw text;
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        text = attribute->getStringW();
    }
    return text;
}

void CAttributes::getStringW(const char *name, wchar_t *target)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        core::stringw text = attribute->getStringW();
        wcscpy(target, text.c_str());
    } else {
        target[0] = 0;
    }
}

void CAttributes::addString(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CStringAttribute(name, value, userDefined));
}

void CAttributes::setAttribute(const char *name, const wchar_t *value)
{
    for (unsigned int i = 0; i < m_unk_34->size(); ++i) {
        IAttribute *attribute = (*m_unk_34)[i];
        if (attribute->m_unk_8 == name) {
            if (!value) {
                attribute->drop();
                m_unk_34->erase(m_unk_34->begin() + i);
            } else {
                attribute->setString(value);
            }
            return;
        }
    }
    if (value) {
        m_unk_34->push_back(new CStringAttribute(name, value, false));
    }
}

CAttributes::~CAttributes()
{
    clear();
    if (m_videoDriver) {
        m_videoDriver->drop();
    }
}

CAttributes::SContext::~SContext()
{
    clear();
}

void CAttributes::push(const char *name)
{
    core::stringc group(name);
    m_referenceCounted = m_referenceCounted->getContext(group.c_str(), true);
    m_unk_34 = &m_referenceCounted->m_unk_C;
}

void CAttributes::setAttribute(int index, const core::matrix4 &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setMatrix(value);
    }
}

void CAttributes::addMatrix(const char *name, const core::matrix4 &value, bool userDefined)
{
    m_unk_34->push_back(new CMatrixAttribute(name, value, userDefined));
}

void CAttributes::setAttribute(const char *name, const core::matrix4 &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setMatrix(value);
    } else {
        m_unk_34->push_back(new CMatrixAttribute(name, value, false));
    }
}

void CAttributes::addStringAsMatrix(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CMatrixAttribute(name, core::matrix4(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, std::vector<core::stringw, core::SAllocator<core::stringw> > value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setArray(value);
    } else {
        m_unk_34->push_back(new CStringWArrayAttribute(name, value, false));
    }
}

void CAttributes::addArray(const char *name, std::vector<core::stringw, core::SAllocator<core::stringw> > value, bool userDefined)
{
    m_unk_34->push_back(new CStringWArrayAttribute(name, value, userDefined));
}

std::vector<core::stringw, core::SAllocator<core::stringw> > CAttributes::getArray(int index)
{
    std::vector<core::stringw, core::SAllocator<core::stringw> > texts;
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        texts = (*m_unk_34)[index]->getArray();
    }
    return texts;
}

void CAttributes::setAttribute(int index, std::vector<core::stringw, core::SAllocator<core::stringw> > value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setArray(value);
    }
}

void CAttributes::addString(const char *name, const char *value, bool userDefined)
{
    m_unk_34->push_back(new CStringAttribute(name, value ? value : "", userDefined));
}

void CAttributes::setAttribute(const char *name, const char *value)
{
    for (unsigned int i = 0; i < m_unk_34->size(); ++i) {
        IAttribute *attribute = (*m_unk_34)[i];
        if (attribute->m_unk_8 == name) {
            if (!value) {
                attribute->drop();
                m_unk_34->erase(m_unk_34->begin() + i);
            } else {
                attribute->setString(value);
            }
            return;
        }
    }
    if (value) {
        m_unk_34->push_back(new CStringAttribute(name, value, false));
    }
}

void CAttributes::addBool(const char *name, bool value, bool userDefined)
{
    m_unk_34->push_back(new CBoolAttribute(name, value, userDefined));
}

void CAttributes::addStringAsBool(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CBoolAttribute(name, false, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, bool value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setBool(value);
    } else {
        m_unk_34->push_back(new CBoolAttribute(name, value, false));
    }
}



void CAttributes::addInt(const char *name, int value, bool userDefined)
{
    m_unk_34->push_back(new CIntAttribute(name, value, userDefined));
}

void CAttributes::addStringAsInt(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CIntAttribute(name, 0, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, int value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setInt(value);
    } else {
        m_unk_34->push_back(new CIntAttribute(name, value, false));
    }
}

void CAttributes::addStringAsFloat(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CFloatAttribute(name, 0.0f, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, float value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setFloat(value);
    } else {
        m_unk_34->push_back(new CFloatAttribute(name, value, false));
    }
}

void CAttributes::addFloat(const char *name, float value, bool userDefined)
{
    m_unk_34->push_back(new CFloatAttribute(name, value, userDefined));
}

void CAttributes::addColor(const char *name, video::SColor value, bool userDefined)
{
    m_unk_34->push_back(new CColorAttribute(name, value, userDefined));
}

void CAttributes::addStringAsColor(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CColorAttribute(name, video::SColor(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::addColorf(const char *name, video::SColorf value, bool userDefined)
{
    m_unk_34->push_back(new CColorfAttribute(name, value, userDefined));
}

void CAttributes::addStringAsColorf(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CColorfAttribute(name, video::SColorf(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, video::SColorf value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setColor(value);
    } else {
        m_unk_34->push_back(new CColorfAttribute(name, value, false));
    }
}

void CAttributes::setAttribute(const char *name, video::SColor value)
{
    const unsigned char r = static_cast<unsigned char>(value.getRed());
    const unsigned char g = static_cast<unsigned char>(value.getGreen());
    const unsigned char b = static_cast<unsigned char>(value.getBlue());
    const unsigned char a = static_cast<unsigned char>(value.getAlpha());
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        value.setAlpha(a);
        value.setBlue(b);
        value.setGreen(g);
        value.setRed(r);
        attribute->setColor(value);
    } else {
        video::SColorf colorf(r * (1.0f / 255.0f), g * (1.0f / 255.0f), b * (1.0f / 255.0f), a * (1.0f / 255.0f));
        m_unk_34->push_back(new CColorfAttribute(name, colorf, false));
    }
}

void CAttributes::addVector2d(const char *name, const core::vector2df &value, bool userDefined)
{
    m_unk_34->push_back(new CVector2DAttribute(name, value, userDefined));
}

void CAttributes::addStringAsVector2d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CVector2DAttribute(name, core::vector2df(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, const core::vector2df &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setVector2d(value);
    } else {
        m_unk_34->push_back(new CVector2DAttribute(name, value, false));
    }
}

void CAttributes::addVector3d(const char *name, const core::vector3df &value, bool userDefined)
{
    m_unk_34->push_back(new CVector3DAttribute(name, value, userDefined));
}

void CAttributes::addStringAsVector3d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CVector3DAttribute(name, core::vector3df(0, 0, 0), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, const core::vector3df &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setVector3d(value);
    } else {
        m_unk_34->push_back(new CVector3DAttribute(name, value, false));
    }
}

void CAttributes::addVector4d(const char *name, const core::vector4d<float> &value, bool userDefined)
{
    m_unk_34->push_back(new CVector4DAttribute(name, value, userDefined));
}

void CAttributes::addStringAsVector4d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CVector4DAttribute(name, core::vector4d<float>(0, 0, 0, 0), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, const core::vector4d<float> &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setVector4d(value);
    } else {
        m_unk_34->push_back(new CVector4DAttribute(name, value, false));
    }
}

void CAttributes::addVector2di(const char *name, const core::vector2di &value, bool userDefined)
{
    m_unk_34->push_back(new CVector2DIAttribute(name, value, userDefined));
}

void CAttributes::addStringAsVector2di(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CVector2DIAttribute(name, core::vector2di(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, const core::vector2di &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setVector2di(value);
    } else {
        m_unk_34->push_back(new CVector2DIAttribute(name, value, false));
    }
}

void CAttributes::addVector3di(const char *name, const core::vector3di &value, bool userDefined)
{
    m_unk_34->push_back(new CVector3DIAttribute(name, value, userDefined));
}

void CAttributes::addStringAsVector3di(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CVector3DIAttribute(name, core::vector3di(0, 0, 0), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, const core::vector3di &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setVector3di(value);
    } else {
        m_unk_34->push_back(new CVector3DIAttribute(name, value, false));
    }
}

void CAttributes::addVector4di(const char *name, const core::vector4d<int> &value, bool userDefined)
{
    m_unk_34->push_back(new CVector4DIAttribute(name, value, userDefined));
}

void CAttributes::addStringAsVector4di(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CVector4DIAttribute(name, core::vector4d<int>(0, 0, 0, 0), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, const core::vector4d<int> &value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setVector4di(value);
    } else {
        m_unk_34->push_back(new CVector4DIAttribute(name, value, false));
    }
}

void CAttributes::addPosition2d(const char *name, core::position2d<int> value, bool userDefined)
{
    m_unk_34->push_back(new CPosition2DAttribute(name, value, userDefined));
}

void CAttributes::addStringAsPosition2d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CPosition2DAttribute(name, core::position2d<int>(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::position2d<int> value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setPosition(value);
    } else {
        m_unk_34->push_back(new CPosition2DAttribute(name, value, false));
    }
}

void CAttributes::addRect(const char *name, core::recti value, bool userDefined)
{
    m_unk_34->push_back(new CRectAttribute(name, value, userDefined));
}

void CAttributes::addStringAsRect(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CRectAttribute(name, core::recti(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::recti value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setRect(value);
    } else {
        m_unk_34->push_back(new CRectAttribute(name, value, false));
    }
}

void CAttributes::addStringAsQuaternion(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CQuaternionAttribute(name, core::quaternion(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::quaternion value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setQuaternion(value);
    } else {
        m_unk_34->push_back(new CQuaternionAttribute(name, value, false));
    }
}

void CAttributes::addQuaternion(const char *name, core::quaternion value, bool userDefined)
{
    m_unk_34->push_back(new CQuaternionAttribute(name, value, userDefined));
}

void CAttributes::setAttribute(const char *name, core::aabbox3df value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setBBox(value);
    } else {
        m_unk_34->push_back(new CBBoxAttribute(name, value, false));
    }
}

void CAttributes::addBox3d(const char *name, core::aabbox3df value, bool userDefined)
{
    m_unk_34->push_back(new CBBoxAttribute(name, value, userDefined));
}

void CAttributes::addStringAsBox3d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CBBoxAttribute(name, core::aabbox3df(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::plane3df value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setPlane(value);
    } else {
        m_unk_34->push_back(new CPlaneAttribute(name, value, false));
    }
}

void CAttributes::addPlane3d(const char *name, core::plane3df value, bool userDefined)
{
    m_unk_34->push_back(new CPlaneAttribute(name, value, userDefined));
}

void CAttributes::addStringAsPlane3d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CPlaneAttribute(name, core::plane3df(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::addStringAsTriangle3d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CTriangleAttribute(name, core::triangle3df(core::vector3df(0, 0, 0), core::vector3df(0, 0, 0), core::vector3df(0, 0, 0)), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::triangle3df value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setTriangle(value);
    } else {
        m_unk_34->push_back(new CTriangleAttribute(name, value, false));
    }
}

void CAttributes::addTriangle3d(const char *name, core::triangle3df value, bool userDefined)
{
    m_unk_34->push_back(new CTriangleAttribute(name, value, userDefined));
}

void CAttributes::addStringAsLine2d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CLine2dAttribute(name, core::line2df(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::line2df value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setLine2d(value);
    } else {
        m_unk_34->push_back(new CLine2dAttribute(name, value, false));
    }
}

void CAttributes::addLine2d(const char *name, core::line2df value, bool userDefined)
{
    m_unk_34->push_back(new CLine2dAttribute(name, value, userDefined));
}

void CAttributes::addStringAsLine3d(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CLine3dAttribute(name, core::line3df(), userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, core::line3df value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setLine3d(value);
    } else {
        m_unk_34->push_back(new CLine3dAttribute(name, value, false));
    }
}

void CAttributes::addLine3d(const char *name, core::line3df value, bool userDefined)
{
    m_unk_34->push_back(new CLine3dAttribute(name, value, userDefined));
}

void CAttributes::addBinary(const char *name, void *data, int size, bool userDefined)
{
    m_unk_34->push_back(new CBinaryAttribute(name, data, size, userDefined));
}

void CAttributes::addStringAsBinary(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CBinaryAttribute(name, 0, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, void *data, int size)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setBinary(data, size);
    } else {
        m_unk_34->push_back(new CBinaryAttribute(name, data, size, false));
    }
}

void CAttributes::addTexture(const char *name, boost::intrusive_ptr<video::ITexture> value, bool userDefined)
{
    m_unk_34->push_back(new CTextureAttribute(name, value, m_videoDriver, userDefined));
}

void CAttributes::addStringAsTexture(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CTextureAttribute(name, 0, m_videoDriver, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, boost::intrusive_ptr<video::ITexture> value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setTexture(value);
    } else {
        m_unk_34->push_back(new CTextureAttribute(name, value, m_videoDriver, false));
    }
}

void CAttributes::addLight(const char *name, boost::intrusive_ptr<video::CLight> value, bool userDefined)
{
    m_unk_34->push_back(new CLightAttribute(name, value, m_videoDriver, userDefined));
}

void CAttributes::addStringAsLight(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CLightAttribute(name, 0, m_videoDriver, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, boost::intrusive_ptr<video::CLight> value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setLight(value);
    } else {
        m_unk_34->push_back(new CLightAttribute(name, value, m_videoDriver, false));
    }
}

void CAttributes::addStringAsUserPointer(const char *name, const wchar_t *value, bool userDefined)
{
    m_unk_34->push_back(new CUserPointerAttribute(name, 0, userDefined));
    m_unk_34->back()->setString(value);
}

void CAttributes::setAttribute(const char *name, void *value)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->setUserPointer(value);
    } else {
        m_unk_34->push_back(new CUserPointerAttribute(name, value, false));
    }
}

void CAttributes::addUserPointer(const char *name, void *value, bool userDefined)
{
    m_unk_34->push_back(new CUserPointerAttribute(name, value, userDefined));
}

CAttributes::SContext *CAttributes::SContext::getContext(const char *name, bool create)
{
    for (unsigned int i = 0; i < m_unk_18.size(); ++i) {
        SContext *context = m_unk_18[i];
        if (context->m_unk_8 == name) {
            return context;
        }
    }
    if (create) {
        SContext *context = new SContext(name);
        m_unk_18.push_back(context);
        context->m_unk_24 = this;
        return context;
    }
    return 0;
}

CAttributes::CAttributes(video::IVideoDriver *driver)
    : m_context(""), m_videoDriver(driver)
{
    m_referenceCounted = &m_context;
    m_unk_34 = &m_referenceCounted->m_unk_C;
    if (m_videoDriver) {
        m_videoDriver->grab();
    }
}

CAttributes::SContext::SContext(const char *name)
    : m_unk_8(name), m_unk_24(0)
{
}

std::vector<core::stringw, core::SAllocator<core::stringw> > CAttributes::getArray(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getArray();
    }
    return std::vector<core::stringw, core::SAllocator<core::stringw> >();
}

bool CAttributes::getBool(const char *name)
{
    bool result = false;
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getBool();
    }
    return result;
}

int CAttributes::getInt(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getInt();
    }
    return 0;
}

float CAttributes::getFloat(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getFloat();
    }
    return 0.0f;
}

video::SColor CAttributes::getColor(const char *name)
{
    video::SColor result(0, 0, 0, 0);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getColor();
    }
    return result;
}

video::SColorf CAttributes::getColorf(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getColorf();
    }
    return video::SColorf();
}

core::position2d<int> CAttributes::getPosition2d(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getPosition();
    }
    return core::position2d<int>();
}

core::recti CAttributes::getRect(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getRect();
    }
    return core::recti();
}

core::vector2df CAttributes::getVector2d(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getVector2d();
    }
    return core::vector2df();
}

core::vector3df CAttributes::getVector3d(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getVector3d();
    }
    return core::vector3df(0, 0, 0);
}

core::vector4d<float> CAttributes::getVector4d(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getVector4d();
    }
    return core::vector4d<float>(0, 0, 0, 0);
}

core::vector2di CAttributes::getVector2di(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getVector2di();
    }
    return core::vector2di();
}

core::vector3di CAttributes::getVector3di(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getVector3di();
    }
    return core::vector3di(0, 0, 0);
}

core::vector4d<int> CAttributes::getVector4di(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getVector4di();
    }
    return core::vector4d<int>(0, 0, 0, 0);
}

void CAttributes::getBinaryData(const char *name, void *data, int size)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        attribute->getBinary(data, size);
    }
}

const char *CAttributes::getEnum(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getEnum();
    }
    return 0;
}

int CAttributes::getEnum(const char *name, const char *const *literals)
{
    IAttribute *attribute = getAttributeP(name);
    if (literals && attribute) {
        const char *value = attribute->getEnum();
        if (value) {
            for (int i = 0; literals[i]; ++i) {
                if (!strcmp(value, literals[i])) {
                    return i;
                }
            }
        }
    }
    return -1;
}

boost::intrusive_ptr<video::ITexture> CAttributes::getTexture(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getTexture();
    }
    return 0;
}

boost::intrusive_ptr<video::CLight> CAttributes::getLight(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getLight();
    }
    return 0;
}

E_ATTRIBUTE_TYPE CAttributes::getAttributeType(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getType();
    }
    return EAT_UNKNOWN;
}

const wchar_t *CAttributes::getAttributeTypeString(const char *name)
{
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        return attribute->getTypeString();
    }
    return L"unknown";
}

bool CAttributes::existsAttribute(const char *name)
{
    return getAttributeP(name) != 0;
}

core::quaternion CAttributes::getQuaternion(const char *name)
{
    core::quaternion result(0.0f, 1.0f, 0.0f, 0.0f);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getQuaternion();
    }
    return result;
}

core::aabbox3df CAttributes::getBox3d(const char *name)
{
    core::aabbox3df result(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getBBox();
    }
    return result;
}

core::plane3df CAttributes::getPlane3d(const char *name)
{
    core::plane3df result(0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getPlane();
    }
    return result;
}

core::triangle3df CAttributes::getTriangle3d(const char *name)
{
    core::triangle3df result(core::vector3df(0, 0, 0), core::vector3df(0, 0, 0), core::vector3df(0, 0, 0));
    result.pointA = result.pointB = result.pointC = core::vector3df(0.0f, 0.0f, 0.0f);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getTriangle();
    }
    return result;
}

core::line2df CAttributes::getLine2d(const char *name)
{
    core::line2df result(0.0f, 0.0f, 0.0f, 0.0f);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getLine2d();
    }
    return result;
}

core::line3df CAttributes::getLine3d(const char *name)
{
    core::line3df result(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getLine3d();
    }
    return result;
}

void *CAttributes::getUserPointer(const char *name)
{
    void *result = 0;
    IAttribute *attribute = getAttributeP(name);
    if (attribute) {
        result = attribute->getUserPointer();
    }
    return result;
}

IAttribute *CAttributes::getAttributeP(const char *name)
{
    for (unsigned int i = 0; i < m_unk_34->size(); ++i) {
        IAttribute *attribute = (*m_unk_34)[i];
        if (attribute->m_unk_8 == name) {
            return attribute;
        }
    }
    return 0;
}

int CAttributes::findAttribute(const char *name)
{
    for (unsigned int i = 0; i < m_unk_34->size(); ++i) {
        if ((*m_unk_34)[i]->m_unk_8 == name) {
            return i;
        }
    }
    return -1;
}

void CAttributes::clear()
{
    m_context.clear();
    m_referenceCounted = &m_context;
    m_unk_34 = &m_context.m_unk_C;
}

void CAttributes::SContext::clear()
{
    for (unsigned int i = 0; i < m_unk_18.size(); ++i) {
        m_unk_18[i]->drop();
    }
    m_unk_18.resize(0);
    for (unsigned int i = 0; i < m_unk_C.size(); ++i) {
        m_unk_C[i]->drop();
    }
    m_unk_C.resize(0);
}

int CAttributes::getGroupsCount()
{
    return m_referenceCounted->m_unk_18.size();
}

core::triangle3df CAttributes::getTriangle3d(int index)
{
    core::triangle3df result(core::vector3df(0, 0, 0), core::vector3df(0, 0, 0), core::vector3df(0, 0, 0));
    result.pointA = result.pointB = result.pointC = core::vector3df(0.0f, 0.0f, 0.0f);
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getTriangle();
    }
    return result;
}

core::line3df CAttributes::getLine3d(int index)
{
    core::line3df result(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getLine3d();
    }
    return result;
}

core::aabbox3df CAttributes::getBox3d(int index)
{
    core::aabbox3df result(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getBBox();
    }
    return result;
}

core::line2df CAttributes::getLine2d(int index)
{
    core::line2df result(0.0f, 0.0f, 0.0f, 0.0f);
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getLine2d();
    }
    return result;
}

core::quaternion CAttributes::getQuaternion(int index)
{
    core::quaternion result(0.0f, 1.0f, 0.0f, 0.0f);
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getQuaternion();
    }
    return result;
}

core::plane3df CAttributes::getPlane3d(int index)
{
    core::plane3df result(0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getPlane();
    }
    return result;
}

void CAttributes::setAttribute(int index, const core::vector2di &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setVector2di(value);
    }
}

void CAttributes::setAttribute(int index, const core::vector2df &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setVector2d(value);
    }
}

void CAttributes::setAttribute(int index, core::triangle3df value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setTriangle(value);
    }
}

void CAttributes::setGroup(unsigned int index)
{
    m_referenceCounted = m_referenceCounted->m_unk_18[index];
    m_unk_34 = &m_referenceCounted->m_unk_C;
}

void CAttributes::setAttribute(int index, core::line3df value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setLine3d(value);
    }
}

void CAttributes::setAttribute(int index, core::aabbox3df value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setBBox(value);
    }
}

core::stringw CAttributes::getStringW(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getStringW();
    }
    return core::stringw();
}

core::vector4d<int> CAttributes::getVector4di(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getVector4di();
    }
    return core::vector4d<int>(0, 0, 0, 0);
}

boost::intrusive_ptr<video::CLight> CAttributes::getLight(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getLight();
    }
    return 0;
}

core::vector3di CAttributes::getVector3di(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getVector3di();
    }
    return core::vector3di(0, 0, 0);
}

void CAttributes::setAttribute(int index, core::plane3df value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setPlane(value);
    }
}

void CAttributes::setAttribute(int index, core::recti value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setRect(value);
    }
}

void CAttributes::setAttribute(int index, core::line2df value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setLine2d(value);
    }
}

core::vector2di CAttributes::getVector2di(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getVector2di();
    }
    return core::vector2di();
}

void CAttributes::addEnum(const char *name, int value, const char *const *literals, bool userDefined)
{
    addEnum(name, "", literals, userDefined);
    m_unk_34->back()->setInt(value);
}

void CAttributes::setAttribute(int index, core::position2d<int> value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setPosition(value);
    }
}

core::vector4d<float> CAttributes::getVector4d(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getVector4d();
    }
    return core::vector4d<float>(0, 0, 0, 0);
}

core::recti CAttributes::getRect(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getRect();
    }
    return core::recti();
}

boost::intrusive_ptr<video::ITexture> CAttributes::getTexture(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getTexture();
    }
    return 0;
}

video::SColor CAttributes::getColor(int index)
{
    video::SColor result(0, 0, 0, 0);
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        result = (*m_unk_34)[index]->getColor();
    }
    return result;
}

core::vector3df CAttributes::getVector3d(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getVector3d();
    }
    return core::vector3df(0, 0, 0);
}

core::vector2df CAttributes::getVector2d(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getVector2d();
    }
    return core::vector2df();
}

core::position2d<int> CAttributes::getPosition2d(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getPosition();
    }
    return core::position2d<int>();
}

void *CAttributes::getUserPointer(int index)
{
    void *result = 0;
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        result = (*m_unk_34)[index]->getUserPointer();
    }
    return result;
}

void CAttributes::setAttribute(int index, void *value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setUserPointer(value);
    }
}

void CAttributes::setAttribute(int index, const char *value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setString(value);
    }
}

void CAttributes::setAttribute(int index, const wchar_t *value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setString(value);
    }
}

void CAttributes::setAttribute(int index, bool value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setBool(value);
    }
}

void CAttributes::setAttribute(int index, int value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setInt(value);
    }
}

void CAttributes::setAttribute(int index, float value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setFloat(value);
    }
}

void CAttributes::setAttribute(int index, video::SColor value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setColor(value);
    }
}

void CAttributes::setAttribute(int index, video::SColorf value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setColor(value);
    }
}

void CAttributes::setAttribute(int index, const core::vector3df &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setVector3d(value);
    }
}

void CAttributes::setAttribute(int index, const core::vector4d<float> &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setVector4d(value);
    }
}

void CAttributes::setAttribute(int index, const core::vector3di &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setVector3di(value);
    }
}

void CAttributes::setAttribute(int index, const core::vector4d<int> &value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setVector4di(value);
    }
}

void CAttributes::setAttribute(int index, void *data, int size)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setBinary(data, size);
    }
}

void CAttributes::setAttribute(int index, const char *value, const char *const *literals)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setEnum(value, literals);
    }
}

void CAttributes::setAttribute(int index, boost::intrusive_ptr<video::ITexture> value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setTexture(value);
    }
}

void CAttributes::setAttribute(int index, boost::intrusive_ptr<video::CLight> value)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->setLight(value);
    }
}

void CAttributes::setAttribute(int index, core::quaternion value)
{
    if (index >= 0 && index < static_cast<int>(m_unk_34->size())) {
        (*m_unk_34)[index]->setQuaternion(value);
    }
}

int CAttributes::getInt(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getInt();
    }
    return 0;
}

float CAttributes::getFloat(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getFloat();
    }
    return 0.0f;
}

video::SColorf CAttributes::getColorf(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getColorf();
    }
    return video::SColorf();
}

void CAttributes::getBinaryData(int index, void *data, int size)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        (*m_unk_34)[index]->getBinary(data, size);
    }
}

const char *CAttributes::getEnum(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getEnum();
    }
    return 0;
}

int CAttributes::getEnum(int index, const char *const *literals)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        IAttribute *attribute = (*m_unk_34)[index];
        if (literals && attribute) {
            const char *value = attribute->getEnum();
            if (value) {
                for (int i = 0; literals[i]; ++i) {
                    if (!strcmp(value, literals[i])) {
                        return i;
                    }
                }
            }
        }
    }
    return -1;
}

unsigned int CAttributes::getAttributeCount() const
{
    return m_unk_34->size();
}

const char *CAttributes::getAttributeName(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->m_unk_8.c_str();
    }
    return 0;
}

E_ATTRIBUTE_TYPE CAttributes::getAttributeType(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getType();
    }
    return EAT_UNKNOWN;
}

const wchar_t *CAttributes::getAttributeTypeString(int index)
{
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        return (*m_unk_34)[index]->getTypeString();
    }
    return L"unknown";
}

bool CAttributes::getBool(int index)
{
    bool result = false;
    if (static_cast<unsigned int>(index) < m_unk_34->size()) {
        result = (*m_unk_34)[index]->getBool();
    }
    return result;
}

const core::stringc &CAttributes::getGroupName()
{
    return m_referenceCounted->m_unk_8;
}

void CAttributes::pop()
{
    m_referenceCounted = m_referenceCounted->m_unk_24;
    m_unk_34 = &m_referenceCounted->m_unk_C;
}

core::stringw CLightAttribute::getStringW()
{
    if (m_light.get())
        return core::stringc2stringw("light");
    return core::stringc2stringw("");
}

core::matrix4 CVector4DAttribute::getMatrix()
{
    core::matrix4 m;
    m.makeIdentity();
    m.setTranslation(core::vector3df(m_unk_1C[0], m_unk_1C[1], m_unk_1C[2]));
    m.M[15] = m_unk_1C[3];
    return m;
}

}}

namespace glitch { namespace core {
static const float fast_atof_table[] = {1.0f, 0.1f, 0.01f, 0.001f, 0.0001f, 0.00001f, 0.000001f, 0.0000001f, 0.00000001f, 0.000000001f};
} }

const char *glitch::core::fast_atof_move(const char *p, float &out)
{
    bool neg = false;
    if (*p == '-') { neg = true; p = p + 1; }
    unsigned int ip = 0;
    for (; static_cast<unsigned char>(*p - '0') <= 9u; ++p) {
        ip = *p + 10 * ip - '0';
    }
    const char *q = p;
    float f = static_cast<float>(ip);
    if (*p == '.') {
        const char *start = p + 1;
        unsigned int fp = 0;
        q = start;
        for (; static_cast<unsigned char>(*q - '0') <= 9u; ++q) {
            fp = *q + 10 * fp - '0';
        }
        f = f + static_cast<float>(fp) * glitch::core::fast_atof_table[q - start];
        p = q;
        if (*p == 'e') {
            bool eneg = (p[1] == '-');
            q = p + 1;
            if (eneg) q = p + 2;
            unsigned int ev = 0;
            for (; static_cast<unsigned char>(*q - '0') <= 9u; ++q) {
                ev = *q + 10 * ev - '0';
            }
            float e = static_cast<float>(ev);
            if (eneg) e = -e;
            f = f * static_cast<float>(pow(10.0, static_cast<double>(e)));
            p = q;
        }
    }
    if (neg) f = -f;
    out = f;
    return p;
}
