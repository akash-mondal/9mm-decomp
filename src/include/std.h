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
#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/scoped_array.hpp>
#include <boost/intrusive/list.hpp>
#include <boost/unordered_map.hpp>
#include <boost/pool/object_pool.hpp>
#include <boost/utility/enable_if.hpp>
#include <boost/type_traits.hpp>
// SIZE_IS(X,n): object size taken from the binary.  AT(X,field,off): field offset.
#define SIZE_IS(T,n) static_assert(sizeof(T)==(n),"size of " #T)
#define AT(T,f,o) static_assert(__builtin_offsetof(T,f)==(o),"offset of " #T "::" #f)
