/* cxx_rtti.h: the old g++ 2.x run-time type information the game's few C++ classes carry (research/feasibility.md:
 * CMemCard, CRLHMemCard, Graphics2D, CameraGraphics2D). Each class has a record and a function that builds it on
 * first use; the record constructors are the compiler's library (left as they are). Labels: verified, inferred. */
#ifndef CXX_RTTI_H
#define CXX_RTTI_H
#include "rlh.h"

typedef struct CxxTypeInfo {     /* a class with no base: 8 bytes (verified: the CMemCard record is gp-relative) */
    void *vtable;                /* +0x00 0 until the record is built (verified: the build-once test) */
    const char *name;            /* +0x04 the mangled class name, e.g. "8CMemCard" (verified) */
} CxxTypeInfo;

typedef struct CxxSiTypeInfo {   /* a class with one base: 12 bytes (inferred from cxx_si_type_info_ctor) */
    void *vtable;                /* +0x00 0 until built */
    const char *name;            /* +0x04 the mangled class name */
    CxxTypeInfo *base;           /* +0x08 the base class's record */
} CxxSiTypeInfo;

void cxx_user_type_info_ctor(CxxTypeInfo *info, const char *name);                     /* 0x1ed310 (library) */
void cxx_si_type_info_ctor(CxxSiTypeInfo *info, const char *name, CxxTypeInfo *base);  /* 0x1ed2f0 (library) */

#endif
