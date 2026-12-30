// The few declarations of Cocoa and IOKit that DDHidLib needs, i386. Written by us, no headers of Apple.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
typedef signed char BOOL;
typedef struct objc_selector *SEL;
#define YES ((BOOL)1)
#define NO ((BOOL)0)
#define nil ((id)0)
typedef int NSComparisonResult;
enum {NSOrderedAscending=-1, NSOrderedSame=0, NSOrderedDescending=1, NSNotFound=2147483647};
typedef struct {unsigned location,length;} NSRange;
static inline NSRange NSMakeRange(unsigned p,unsigned n){return (NSRange){p,n};}
@interface NSObject { Class isa; }
+ (id)alloc;
+ (Class)class;
- (Class)class;
- (id)init;
- (id)retain;
- (void)release;
- (id)autorelease;
- (void)dealloc;
- (BOOL)respondsToSelector:(SEL)s;
- (BOOL)isKindOfClass:(Class)c;
- (BOOL)isEqual:(id)o;
@end
@interface NSString:NSObject
- (unsigned)length;
- (NSRange)rangeOfString:(NSString*)s;
- (BOOL)isEqualToString:(NSString*)s;
+ (id)stringWithFormat:(NSString*)format, ...;
@end
@interface NSMutableString:NSString
- (void)appendString:(NSString*)s;
@end
@interface NSDictionary:NSObject
- (id)objectForKey:(id)key;
@end
@interface NSMutableDictionary:NSDictionary
- (void)setObject:(id)o forKey:(id)key;
@end
@interface NSEnumerator:NSObject
- (id)nextObject;
@end
@interface NSArray:NSObject
- (NSEnumerator*)objectEnumerator;
- (unsigned)count;
- (id)objectAtIndex:(unsigned)i;
@end
@interface NSMutableArray:NSArray
- (void)addObject:(id)o;
@end
@interface NSNumber:NSObject
- (BOOL)boolValue;
- (long)longValue;
- (unsigned)unsignedIntValue;
- (int)intValue;
@end
@class NSError,NSRunLoop,NSTimer,NSAutoreleasePool,NSBundle,NSException,NSAssertionHandler;
#define NSAssert(e,desc,...) do { if(!(e)) [[NSAssertionHandler currentHandler] handleFailureInMethod:_cmd object:self file:[NSString stringWithUTF8String:__FILE__] lineNumber:__LINE__ description:desc, ##__VA_ARGS__]; }while(0)
extern void NSLog(NSString *,...);
typedef unsigned long UInt32;
typedef uint32_t IOOptionBits,io_object_t,mach_port_t,io_iterator_t;
typedef long SInt32;
typedef int32_t IOReturn;
typedef unsigned char Boolean;
typedef struct UnsignedWide {uint32_t lo,hi;} AbsoluteTime;
typedef char io_name_t[128];
typedef struct __CFRunLoopSource *CFRunLoopSourceRef;
typedef const struct __CFDictionary *CFDictionaryRef;
typedef struct __CFDictionary *CFMutableDictionaryRef;
typedef const struct __CFArray *CFArrayRef;
typedef const struct __CFAllocator *CFAllocatorRef;
typedef void *LPVOID;
typedef struct {unsigned char byte0,byte1,byte2,byte3,byte4,byte5,byte6,byte7,byte8,byte9,byte10,byte11,byte12,byte13,byte14,byte15;} CFUUIDBytes;
extern CFUUIDBytes CFUUIDGetUUIDBytes(void*);
extern void* CFUUIDGetConstantUUIDWithBytes(void*,...);
#define IUNKNOWN_C_GUTS void *reserved; int (*QueryInterface)(void*,CFUUIDBytes,LPVOID); unsigned (*AddRef)(void*); unsigned (*Release)(void*)
typedef struct { IUNKNOWN_C_GUTS; } IOCFPlugInInterface;
extern const CFAllocatorRef kCFAllocatorDefault;
extern const mach_port_t kIOMasterPortDefault;
#define kNilOptions 0
#define kIOReturnSuccess 0
#define MACH_PORT_NULL 0
extern void * const kCFRunLoopDefaultMode;
#define kIOCFPlugInInterfaceID CFUUIDGetConstantUUIDWithBytes(NULL,0xC2,0x44,0xE8,0x58,0x10,0x9C,0x11,0xD4,0x91,0xD4,0x00,0x50,0xE4,0xC6,0x42,0x6F)
extern IOReturn IOObjectGetClass(io_object_t,io_name_t);
extern io_object_t IOIteratorNext(io_iterator_t);
extern CFMutableDictionaryRef IOServiceMatching(const char*);
