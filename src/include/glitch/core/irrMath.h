#pragma once
// Small number helpers, from Irrlicht 1.5.1 irrMath.h. All of them were inlined in the original.
#include "std.h"
#include "fwd.h"

namespace glitch { namespace core {
const float ROUNDING_ERROR_32 = 0.000001f;
const double ROUNDING_ERROR_64 = 0.00000001;
const float PI = 3.14159265359f;
const float RECIPROCAL_PI = 1.0f/PI;
const float HALF_PI = PI/2.0f;
const double PI64 = 3.1415926535897932384626433832795028841971693993751;
const double RECIPROCAL_PI64 = 1.0/PI64;
const float DEGTORAD = PI / 180.0f;
const float RADTODEG = 180.0f / PI;
const double DEGTORAD64 = PI64 / 180.0;
const double RADTODEG64 = 180.0 / PI64;
FORCE_INLINE float radToDeg(float radians) { return RADTODEG * radians; }
FORCE_INLINE double radToDeg(double radians) { return RADTODEG64 * radians; }
FORCE_INLINE float degToRad(float degrees) { return DEGTORAD * degrees; }
FORCE_INLINE double degToRad(double degrees) { return DEGTORAD64 * degrees; }
template<typename T> FORCE_INLINE const T& min_(const T& a, const T& b) { return a < b ? a : b; }
template<typename T> FORCE_INLINE const T& min_(const T& a, const T& b, const T& c) { return a < b ? min_(a, c) : min_(b, c); }
template<typename T> FORCE_INLINE const T& max_(const T& a, const T& b) { return a < b ? b : a; }
template<typename T> FORCE_INLINE const T& max_(const T& a, const T& b, const T& c) { return a < b ? max_(b, c) : max_(a, c); }
template<typename T> FORCE_INLINE T abs_(const T& a) { return a < (T)0 ? -a : a; }
template<typename T> FORCE_INLINE const T clamp(const T& value, const T& low, const T& high) { return min_(max_(value,low), high); }
FORCE_INLINE bool equals(const double a, const double b, const double tolerance = ROUNDING_ERROR_64)
{
    return (a + tolerance >= b) && (a - tolerance <= b);
}
FORCE_INLINE bool equals(const float a, const float b, const float tolerance = ROUNDING_ERROR_32)
{
    return (a + tolerance >= b) && (a - tolerance <= b);
}
FORCE_INLINE bool equals(const int a, const int b, const int tolerance = 0) { return (a + tolerance >= b) && (a - tolerance <= b); }
FORCE_INLINE bool equals(const unsigned int a, const unsigned int b, const unsigned int tolerance = 0)
{
    return (a + tolerance >= b) && (a - tolerance <= b);
}
FORCE_INLINE bool iszero(const double a, const double tolerance = ROUNDING_ERROR_64) { return __builtin_fabs(a) <= tolerance; }
FORCE_INLINE bool iszero(const float a, const float tolerance = ROUNDING_ERROR_32) { return __builtin_fabsf(a) <= tolerance; }
FORCE_INLINE bool iszero(const int a, const int tolerance = 0) { return (a & 0x7ffffff) <= tolerance; }
FORCE_INLINE bool iszero(const unsigned int a, const unsigned int tolerance = 0) { return a <= tolerance; }
FORCE_INLINE int s32_min(int a, int b) { int mask = (a - b) >> 31; return (a & mask) | (b & ~mask); }
FORCE_INLINE int s32_max(int a, int b) { int mask = (a - b) >> 31; return (b & mask) | (a & ~mask); }
FORCE_INLINE int s32_clamp(int value, int low, int high) { return s32_min(s32_max(value,low), high); }
FORCE_INLINE unsigned int if_c_a_else_b(const int condition, const unsigned int a, const unsigned int b)
{
    return ((-condition >> 31) & (a ^ b)) ^ b;
}
FORCE_INLINE unsigned int if_c_a_else_0(const int condition, const unsigned int a) { return (-condition >> 31) & a; }
FORCE_INLINE void setbit_cond(unsigned int &state, int condition, unsigned int mask) { state ^= ((-condition >> 31) ^ state) & mask; }
FORCE_INLINE float round_(float x) { return floorf(x + 0.5f); }
FORCE_INLINE float reciprocal_squareroot(const float x) { return 1.f / sqrtf(x); }
FORCE_INLINE float reciprocal(const float f) { return 1.f / f; }
FORCE_INLINE float reciprocal_approxim(const float p) { return 1.f / p; }
FORCE_INLINE int floor32(float x) { return (int) floorf(x); }
FORCE_INLINE int ceil32(float x) { return (int) ceilf(x); }
FORCE_INLINE int round32(float x) { return (int) round_(x); }
FORCE_INLINE float f32_max3(const float a, const float b, const float c) { return a > b ? (a > c ? a : c) : (b > c ? b : c); }
FORCE_INLINE float f32_min3(const float a, const float b, const float c) { return a < b ? (a < c ? a : c) : (b < c ? b : c); }
FORCE_INLINE float fract(float x) { return x - floorf(x); }
FORCE_INLINE unsigned int IR(float x) { unsigned int u; __builtin_memcpy(&u, &x, 4); return u; }
FORCE_INLINE float FR(unsigned int x) { float f; __builtin_memcpy(&f, &x, 4); return f; }
FORCE_INLINE float FR(int x) { return FR((unsigned int)x); }
template<typename T> FORCE_INLINE T lerp(const T &a, const T &b, float t) { return a + (b - a) * t; }
template<> vector3d<float> lerp(const vector3d<float> &, const vector3d<float> &, float); // a real function of the program
}}
