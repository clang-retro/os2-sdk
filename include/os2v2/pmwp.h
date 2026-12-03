/*
 * pmwp.h - the Workplace Shell calls of PMWP.DLL for 32-bit OS/2, for
 * clang-retro (i386-pc-os2): create, find, change, open, move, copy
 * and destroy Workplace Shell objects, register object classes, keep
 * window positions and file icons, and shut down the system.
 *
 * The class objects of the Workplace Shell SOM classes (WPObject,
 * WPFolder and the others) are in wpclass.h. os2.h includes this header.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __PMWP_H
#define __PMWP_H

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A handle of a Workplace Shell object. */
typedef LHANDLE HOBJECT, *PHOBJECT;

/* ---- Object classes ------------------------------------------------ */

typedef struct _OBJCLASS {
    struct _OBJCLASS *pNext;
    PSZ               pszClassName;
    PSZ               pszModName;
} OBJCLASS, *POBJCLASS;

BOOL APIENTRY WinRegisterObjectClass(PCSZ pszClassName, PCSZ pszModName);
BOOL APIENTRY WinDeregisterObjectClass(PCSZ pszClassName);
BOOL APIENTRY WinReplaceObjectClass(PCSZ pszOldClassName,
                                    PCSZ pszNewClassName, BOOL fReplace);
BOOL APIENTRY WinEnumObjectClasses(POBJCLASS pObjClass, PULONG pulSize);

/* ---- Objects ------------------------------------------------------- */

/* WinCreateObject: what to do when the object exists */
#define CO_FAILIFEXISTS    0
#define CO_REPLACEIFEXISTS 1
#define CO_UPDATEIFEXISTS  2

/* WinOpenObject: the view to open */
#define OPEN_UNKNOWN     (-1)
#define OPEN_DEFAULT     0
#define OPEN_CONTENTS    1
#define OPEN_SETTINGS    2
#define OPEN_HELP        3
#define OPEN_RUNNING     4
#define OPEN_PROMPTDLG   5
#define OPEN_PALETTE     121
#define OPEN_USER        0x6500
#define CLOSED_ICON      1
#define OPEN_TREE        101
#define OPEN_DETAILS     102

/* WinMoveObject, WinCopyObject and WinCreateShadow: the flags */
#define CO_FAILIFEXISTS_MOVE 0
#define CO_UPDATEIFEXISTS_COPY 2

HOBJECT APIENTRY WinCreateObject(PCSZ pszClassName, PCSZ pszTitle,
                                 PCSZ pszSetupString, PCSZ pszLocation,
                                 ULONG ulFlags);
BOOL    APIENTRY WinSetObjectData(HOBJECT hObject, PCSZ pszSetupString);
BOOL    APIENTRY WinDestroyObject(HOBJECT hObject);
HOBJECT APIENTRY WinQueryObject(PCSZ pszObjectID);
BOOL    APIENTRY WinSaveObject(HOBJECT hObject, BOOL fAsync);
BOOL    APIENTRY WinOpenObject(HOBJECT hObject, ULONG ulView, BOOL fFlag);
HOBJECT APIENTRY WinMoveObject(HOBJECT hObjectofObject,
                               HOBJECT hObjectofDest, ULONG ulReserved);
HOBJECT APIENTRY WinCopyObject(HOBJECT hObjectofObject,
                               HOBJECT hObjectofDest, ULONG ulReserved);
HOBJECT APIENTRY WinCreateShadow(HOBJECT hObjectofObject,
                                 HOBJECT hObjectofDest, ULONG ulReserved);
BOOL    APIENTRY WinQueryActiveDesktopPathname(PSZ pszPathName,
                                               ULONG ulSize);
BOOL    APIENTRY WinQueryObjectPath(HOBJECT hobject, PSZ pszPathName,
                                    ULONG ulSize);

/* ---- Window positions and file icons ------------------------------- */

#ifndef ICON_FILE
/* WinSetFileIcon: where the icon is */
#define ICON_FILE     1
#define ICON_RESOURCE 2
#define ICON_DATA     3
#define ICON_CLEAR    4

typedef struct _ICONINFO {
    ULONG   cb;
    ULONG   fFormat;
    PSZ     pszFileName;
    HMODULE hmod;
    ULONG   resid;
    ULONG   cbIconData;
    PVOID   pIconData;
} ICONINFO, *PICONINFO;
#endif

BOOL     APIENTRY WinStoreWindowPos(PCSZ pszAppName, PCSZ pszKeyName,
                                    HWND hwnd);
BOOL     APIENTRY WinRestoreWindowPos(PCSZ pszAppName, PCSZ pszKeyName,
                                      HWND hwnd);
HPOINTER APIENTRY WinLoadFileIcon(PCSZ pszFileName, BOOL fPrivate);
BOOL     APIENTRY WinSetFileIcon(PCSZ pszFileName, PICONINFO pIconInfo);
BOOL     APIENTRY WinFreeFileIcon(HPOINTER hptr);

/* ---- The system ---------------------------------------------------- */

BOOL APIENTRY WinShutdownSystem(HAB hab, HMQ hmq);
BOOL APIENTRY WinLockupSystem(HAB hab);
BOOL APIENTRY WinUnlockSystem(HAB hab, PSZ pszPassword);

/* OS/2 Warp 4 and later: the distributed object servers */
BOOL APIENTRY WinRestartWPDServer(BOOL fState);
BOOL APIENTRY WinIsWPDServerReady(VOID);
BOOL APIENTRY WinRestartSOMDD(BOOL fState);
BOOL APIENTRY WinIsSOMDDReady(VOID);

/* OS/2 Warp 4.5 and later: wait until the desktop is ready */
#define WWFS_QUERY             0x80000000UL
#define WWFS_DESKTOPCREATED    1
#define WWFS_DESKTOPOPENED     2
#define WWFS_DESKTOPPOPULATED  3
BOOL APIENTRY WinWaitForShell(ULONG ulEvent);

#ifdef __cplusplus
}
#endif

#endif /* __PMWP_H */
