/*
 * som.h - the base types of the System Object Model (SOM 2.x) for 32-bit
 * OS/2, for clang-retro (i386-pc-os2). The Workplace Shell classes
 * (wpclass.h) use these types.
 *
 * Not yet: the SOM runtime calls (SOM.DLL), the method bindings and the
 * class definitions of SOMObject and SOMClass. A SOMObject or SOMClass
 * pointer is an opaque handle here.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __SOM_H
#define __SOM_H

#ifdef __cplusplus
extern "C" {
#endif

/* The linkage of SOM functions and data. On OS/2, a SOM function uses
   the _System convention, which is the C convention. */
#ifndef SOMLINK
#define SOMLINK
#endif
#ifndef SOMDLINK
#define SOMDLINK
#endif
#ifndef SOMEXTERN
#ifdef __cplusplus
#define SOMEXTERN extern "C"
#else
#define SOMEXTERN extern
#endif
#endif

typedef long           integer4;
typedef unsigned long  uinteger4;
typedef short          integer2;
typedef unsigned short uinteger2;
typedef char           boolean;
typedef char          *string;

/* An object. The first field of each object points to the method table
   of its class. */
typedef struct SOMAny_struct {
    struct somMethodTabStruct *mtab;
} SOMAny;
typedef SOMAny SOMObject;
typedef SOMAny SOMClass;

/* A method token, and a data token. */
typedef void *somMToken;
typedef void *somDToken;

/* A list of the method tables of the parents of a class. */
typedef struct somMethodTabList *somMethodTabs;

#ifdef __cplusplus
}
#endif

#endif /* __SOM_H */
