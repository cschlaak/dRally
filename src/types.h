#ifndef __TYPES_H
#define __TYPES_H

#include <stdio.h>
#include <stdint.h>

typedef unsigned char   __BYTE__;
typedef signed char     __SIGNED_BYTE__;
typedef uint16_t        __WORD__;
typedef int16_t         __SIGNED_WORD__;
typedef uint32_t        __DWORD__;
typedef int32_t         __SIGNED_DWORD__;
typedef uint64_t        __QWORD__;
typedef int64_t         __SIGNED_QWORD__;
typedef __BYTE__ *      __POINTER__;
typedef int32_t         __BOOL__;

typedef uintptr_t       __UNSIGNED__;       // size_t
typedef intptr_t        __SIGNED__;         // ptrdiff_t

#endif // __TYPES_H
