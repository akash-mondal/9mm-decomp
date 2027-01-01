#pragma once
// Everything the class headers need from outside: the C++ library (stl/), boost 1.39 (libs/), small macros.
#ifndef BOOST_NO_TYPEID
#define BOOST_NO_TYPEID
#endif
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#pragma clang diagnostic ignored "-Winconsistent-missing-override"
#pragma clang diagnostic ignored "-Wundefined-internal"
#pragma clang diagnostic ignored "-Wundefined-var-template"
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <queue>
#include <stack>
#include <bitset>
#include <memory>
#include <iosfwd>
#include <sstream>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#define BOOST_DISABLE_ASSERTS // the program has no text of a boost assertion
#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/scoped_array.hpp>
#include <boost/intrusive/list.hpp>
#include <boost/unordered_map.hpp>
#include <boost/pool/pool.hpp>
#ifndef __EXCEPTIONS
#define throw // object_pool::construct() throws again, the engine is built without exceptions
#endif
#include <boost/pool/object_pool.hpp>
#undef throw
#include <boost/utility/enable_if.hpp>
#include <boost/type_traits.hpp>
// FORCE_INLINE: a helper that has no copy of its own in the program, so it must never become a call
// HIDDEN: the original's game code was built with -fvisibility-inlines-hidden (its inline methods are private symbols), so the compiler
// may see that such a method is pure. The engine has no exceptions and was built with -fvisibility=hidden: everything is hidden there anyway.
// It is an attribute of its own, because m9.py takes always_inline out only when that stands alone.
#if defined(__EXCEPTIONS) && !defined(__clang__)
#define HIDDEN __attribute__((visibility("hidden")))
#else
#define HIDDEN
#endif
#define FORCE_INLINE HIDDEN __attribute__((always_inline)) inline
// SIZE_IS(X,n): object size taken from the binary.  AT(X,field,off): field offset.
#define SIZE_IS(T,n) static_assert(sizeof(T)==(n),"size of " #T)
#define AT(T,f,o) static_assert(__builtin_offsetof(T,f)==(o),"offset of " #T "::" #f)
// inline in a header of the original (weak symbol), but written in a .cpp here; the tester's compiler needs it as a normal function
#ifdef __clang__
#define HEADER_INLINE
#else
#define HEADER_INLINE HIDDEN __attribute__((used)) inline
#endif
// a method with its body in the header, as in the original: no copy unless somebody calls it ("used" would put one into every file)
// The .cpp file of the class defines COPIES_OF_HEADER_BODIES first: it carries the copies.
#ifdef COPIES_OF_HEADER_BODIES
#define BODY_INLINE HIDDEN __attribute__((used)) inline
#else
#define BODY_INLINE HIDDEN inline
#endif
// the body {} that the original had in the header; the tester's compiler gets a declaration only, it runs the original there
#ifdef __clang__
#define HEADER_EMPTY_BODY ;
#else
#define HEADER_EMPTY_BODY {}
#endif
// a body that the original had in the header: HEADER_INLINE f(bool) HEADER_BODY({ ... }). Constructors need it: only with the
// body in sight a constant bool argument is stored as a byte, as in the original
#ifdef __clang__
#define HEADER_BODY(...) ;
#else
#define HEADER_BODY(...) __VA_ARGS__
#endif
// our definition of a function whose body {} already stands in the header (HEADER_EMPTY_BODY): only the tester's compiler needs it
#ifdef __clang__
#define DEFINED_IN_HEADER(...) __VA_ARGS__
#else
#define DEFINED_IN_HEADER(...)
#endif
// a destructor that the original class did not declare: GCC makes it by itself (and then it stores the class's own vtable, an empty {} does not)
#ifdef __clang__
#define HEADER_IMPLICIT(declaration) declaration
#else
#define HEADER_IMPLICIT(declaration)
#endif

// The original reads some members twice where one read would do: its compiler could not see that both give the same value.
// How its source was written there is not known (a getter, a cast, a base class); this reads the member through another type.
#define AGAIN_ static inline __attribute__((always_inline))
template<class T> AGAIN_ T *read_again(T *const &p) { return (T *)*(const long *)&p; }
template<class T> AGAIN_ T *read_again(const boost::intrusive_ptr<T> &p) { return (T *)*(const long *)&p; }
template<class T> AGAIN_ T read_again(const T &p) { typedef char only_for_words[sizeof(T) == 4 ? 1 : -1]; return (T)*(const long *)&p; }
template<> AGAIN_ bool read_again<bool>(const bool &p) { return *(const signed char *)&p != 0; }
#undef AGAIN_
