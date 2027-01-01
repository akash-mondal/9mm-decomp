#pragma once
// Small comparison helpers: the operands reach the compiler in the order in which they are given.
template<typename T, typename U> inline bool isLess(T a, U b) { return a < b; }
template<typename T, typename U> inline bool isLessEqual(T a, U b) { return a <= b; }
template<typename T, typename U> inline bool isGreater(T a, U b) { return a > b; }
template<typename T, typename U> inline bool isGreaterEqual(T a, U b) { return a >= b; }
template<typename T, typename U> inline bool isEqual(T a, U b) { return a == b; }
template<typename T, typename U> inline bool isDifferent(T a, U b) { return a != b; }
template<typename T, typename U> inline bool isLessRef(const T &a, const U &b) { return a < b; }
template<typename T, typename U> inline bool isLessEqualRef(const T &a, const U &b) { return a <= b; }
template<typename T, typename U> inline bool isGreaterRef(const T &a, const U &b) { return a > b; }
template<typename T, typename U> inline bool isGreaterEqualRef(const T &a, const U &b) { return a >= b; }
template<typename T, typename U> inline bool isEqualRef(const T &a, const U &b) { return a == b; }
template<typename T, typename U> inline bool isDifferentRef(const T &a, const U &b) { return a != b; }
template<typename T> inline T getValue(const T &value) { return value; }
