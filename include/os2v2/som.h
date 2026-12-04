/*
 * som.h - the base types of the System Object Model (SOM 2.x) for 32-bit
 * OS/2, for clang-retro (i386-pc-os2). The Workplace Shell classes
 * (wpclass.h) use these types.
 *
 * The runtime calls of SOM.DLL are here: the environment, method
 * resolution (somResolve, somResolveByName), IDs, output and exceptions,
 * and the class objects of SOMObject, SOMClass and SOMClassMgr. The
 * imports are in lib/som.lnk, by ordinal, and os2.lnk of the sysroot
 * has them.
 *
 * Not yet: the method bindings of SOMObject, SOMClass and SOMClassMgr.
 * A SOMObject or SOMClass pointer is an opaque handle here. To call a
 * method, get its address with somResolveByName, and call it with the
 * object as the first argument.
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

typedef SOMAny SOMClassMgr;
typedef void  *somToken;
typedef char **somId;
typedef void (SOMLINK *somMethodPtr)(void);

/* ---- Exceptions ----------------------------------------------------- */

typedef enum exception_type {
    NO_EXCEPTION, USER_EXCEPTION, SYSTEM_EXCEPTION
} exception_type;

/* The exception state of a call (16 bytes). */
typedef struct Environment {
    exception_type _major;
    struct {
        char *_exception_name;
        void *_params;
    } exception;
    void *_somdAnchor;
} Environment;

/* ---- The runtime calls of SOM.DLL ----------------------------------- */

SOMEXTERN SOMClassMgr * SOMLINK somEnvironmentNew(void);
SOMEXTERN boolean SOMLINK somIsObj(somToken obj);
SOMEXTERN SOMObject * SOMLINK somTestCls(SOMObject *obj, SOMClass *classObj,
                                         string fileName, int lineNumber);

/* Method and data resolution. */
SOMEXTERN somMethodPtr SOMLINK somResolve(SOMObject *obj, somMToken mdata);
SOMEXTERN somMethodPtr SOMLINK somParentResolve(somMethodTabs parentMtabs,
                                                somMToken mToken);
SOMEXTERN somMethodPtr SOMLINK somParentNumResolve(somMethodTabs parentMtabs,
                                                   int parentNum,
                                                   somMToken mToken);
SOMEXTERN somMethodPtr SOMLINK somClassResolve(SOMClass *classObj,
                                               somMToken mdata);
SOMEXTERN somMethodPtr SOMLINK somResolveByName(SOMObject *obj,
                                                char *methodName);
SOMEXTERN somToken SOMLINK somDataResolve(SOMObject *obj, somDToken dataId);
SOMEXTERN SOMClass * SOMLINK somGetClassFromMToken(somMToken mToken);

/* IDs. */
SOMEXTERN somId SOMLINK somIdFromString(string aString);
SOMEXTERN string SOMLINK somStringFromId(somId id);
SOMEXTERN somId SOMLINK somCheckId(somId id);
SOMEXTERN int SOMLINK somRegisterId(somId id);
SOMEXTERN int SOMLINK somCompareIds(somId id1, somId id2);
SOMEXTERN unsigned long SOMLINK somTotalRegIds(void);
SOMEXTERN void SOMLINK somSetExpectedIds(unsigned long numIds);
SOMEXTERN unsigned long SOMLINK somUniqueKey(somId id);
SOMEXTERN void SOMLINK somBeginPersistentIds(void);
SOMEXTERN void SOMLINK somEndPersistentIds(void);

/* Output. */
SOMEXTERN int SOMLINK somPrintf(string fmt, ...);
SOMEXTERN void SOMLINK somPrefixLevel(long level);
SOMEXTERN int SOMLINK somLPrintf(int level, string fmt, ...);

/* Exceptions. */
SOMEXTERN Environment * SOMLINK somGetGlobalEnvironment(void);
SOMEXTERN string SOMLINK somExceptionId(Environment *ev);
SOMEXTERN somToken SOMLINK somExceptionValue(Environment *ev);
SOMEXTERN void SOMLINK somExceptionFree(Environment *ev);
SOMEXTERN void SOMLINK somSetException(Environment *ev, exception_type major,
                                       string exception_name, somToken params);

/* The class objects of the SOM kernel. */
SOMEXTERN struct SOMObjectClassDataStructure {
    SOMClass *classObject;
} SOMDLINK SOMObjectClassData;
SOMEXTERN SOMClass * SOMLINK SOMObjectNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _SOMObject SOMObjectClassData.classObject
SOMEXTERN struct SOMClassClassDataStructure {
    SOMClass *classObject;
} SOMDLINK SOMClassClassData;
SOMEXTERN SOMClass * SOMLINK SOMClassNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _SOMClass SOMClassClassData.classObject
SOMEXTERN struct SOMClassMgrClassDataStructure {
    SOMClass *classObject;
} SOMDLINK SOMClassMgrClassData;
SOMEXTERN SOMClass * SOMLINK SOMClassMgrNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _SOMClassMgr SOMClassMgrClassData.classObject

/* The class manager that somEnvironmentNew makes. */
SOMEXTERN SOMClassMgr * SOMDLINK SOMClassMgrObject;

#ifdef __cplusplus
}
#endif

#endif /* __SOM_H */
