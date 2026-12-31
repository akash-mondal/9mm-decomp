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
#define FORCE_INLINE __attribute__((always_inline)) inline
// SIZE_IS(X,n): object size taken from the binary.  AT(X,field,off): field offset.
#define SIZE_IS(T,n) static_assert(sizeof(T)==(n),"size of " #T)
#define AT(T,f,o) static_assert(__builtin_offsetof(T,f)==(o),"offset of " #T "::" #f)
// inline in a header of the original (weak symbol), but written in a .cpp here; the tester's compiler needs it as a normal function
#ifdef __clang__
#define HEADER_INLINE
#else
#define HEADER_INLINE __attribute__((used)) inline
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
