/*
 * wpclass.h - the class objects of the Workplace Shell SOM classes in
 * PMWP.DLL (WPObject, WPFolder, WPDataFile and the others, and their
 * metaclasses M_WPObject and the others), for clang-retro (i386-pc-os2).
 * Written by tools/gen-wpclass.py.
 *
 * For each class X there is:
 *   XNewClass(major, minor)  makes the class object, and returns it;
 *   XClassData.classObject   the class object (the macro _X gives it);
 *   XCClassData              the parent method tables and the data token.
 * The method tokens follow classObject in XClassData, in the release
 * order of the class. This file does not give their names yet, and it
 * does not have the method calls.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __WPCLASS_H
#define __WPCLASS_H

#include <som.h>

#ifdef __cplusplus
extern "C" {
#endif

/* WPFileSystem */
SOMEXTERN struct WPFileSystemClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPFileSystemClassData;
SOMEXTERN struct WPFileSystemCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPFileSystemCClassData;
SOMEXTERN SOMClass * SOMLINK WPFileSystemNewClass(integer4 majorVersion,
                                                  integer4 minorVersion);
#define _WPFileSystem WPFileSystemClassData.classObject

/* WPFolder */
SOMEXTERN struct WPFolderClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPFolderClassData;
SOMEXTERN struct WPFolderCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPFolderCClassData;
SOMEXTERN SOMClass * SOMLINK WPFolderNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPFolder WPFolderClassData.classObject

/* WPDataFile */
SOMEXTERN struct WPDataFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPDataFileClassData;
SOMEXTERN struct WPDataFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPDataFileCClassData;
SOMEXTERN SOMClass * SOMLINK WPDataFileNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _WPDataFile WPDataFileClassData.classObject

/* WPObject */
SOMEXTERN struct WPObjectClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPObjectClassData;
SOMEXTERN struct WPObjectCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPObjectCClassData;
SOMEXTERN SOMClass * SOMLINK WPObjectNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPObject WPObjectClassData.classObject

/* WPAbstract */
SOMEXTERN struct WPAbstractClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPAbstractClassData;
SOMEXTERN struct WPAbstractCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPAbstractCClassData;
SOMEXTERN SOMClass * SOMLINK WPAbstractNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _WPAbstract WPAbstractClassData.classObject

/* WPTemplates */
SOMEXTERN struct WPTemplatesClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPTemplatesClassData;
SOMEXTERN struct WPTemplatesCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPTemplatesCClassData;
SOMEXTERN SOMClass * SOMLINK WPTemplatesNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _WPTemplates WPTemplatesClassData.classObject

/* WPShadow */
SOMEXTERN struct WPShadowClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPShadowClassData;
SOMEXTERN struct WPShadowCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPShadowCClassData;
SOMEXTERN SOMClass * SOMLINK WPShadowNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPShadow WPShadowClassData.classObject

/* WPDisk */
SOMEXTERN struct WPDiskClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPDiskClassData;
SOMEXTERN struct WPDiskCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPDiskCClassData;
SOMEXTERN SOMClass * SOMLINK WPDiskNewClass(integer4 majorVersion,
                                            integer4 minorVersion);
#define _WPDisk WPDiskClassData.classObject

/* WPStartup */
SOMEXTERN struct WPStartupClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPStartupClassData;
SOMEXTERN struct WPStartupCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPStartupCClassData;
SOMEXTERN SOMClass * SOMLINK WPStartupNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _WPStartup WPStartupClassData.classObject

/* WPTransient */
SOMEXTERN struct WPTransientClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPTransientClassData;
SOMEXTERN struct WPTransientCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPTransientCClassData;
SOMEXTERN SOMClass * SOMLINK WPTransientNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _WPTransient WPTransientClassData.classObject

/* WPDrives */
SOMEXTERN struct WPDrivesClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPDrivesClassData;
SOMEXTERN struct WPDrivesCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPDrivesCClassData;
SOMEXTERN SOMClass * SOMLINK WPDrivesNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPDrives WPDrivesClassData.classObject

/* WPProgram */
SOMEXTERN struct WPProgramClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPProgramClassData;
SOMEXTERN struct WPProgramCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPProgramCClassData;
SOMEXTERN SOMClass * SOMLINK WPProgramNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _WPProgram WPProgramClassData.classObject

/* WPProgramFile */
SOMEXTERN struct WPProgramFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPProgramFileClassData;
SOMEXTERN struct WPProgramFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPProgramFileCClassData;
SOMEXTERN SOMClass * SOMLINK WPProgramFileNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _WPProgramFile WPProgramFileClassData.classObject

/* WPShredder */
SOMEXTERN struct WPShredderClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPShredderClassData;
SOMEXTERN struct WPShredderCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPShredderCClassData;
SOMEXTERN SOMClass * SOMLINK WPShredderNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _WPShredder WPShredderClassData.classObject

/* WPDesktop */
SOMEXTERN struct WPDesktopClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPDesktopClassData;
SOMEXTERN struct WPDesktopCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPDesktopCClassData;
SOMEXTERN SOMClass * SOMLINK WPDesktopNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _WPDesktop WPDesktopClassData.classObject

/* WPRootFolder */
SOMEXTERN struct WPRootFolderClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPRootFolderClassData;
SOMEXTERN struct WPRootFolderCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPRootFolderCClassData;
SOMEXTERN SOMClass * SOMLINK WPRootFolderNewClass(integer4 majorVersion,
                                                  integer4 minorVersion);
#define _WPRootFolder WPRootFolderClassData.classObject

/* WPIcon */
SOMEXTERN struct WPIconClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPIconClassData;
SOMEXTERN struct WPIconCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPIconCClassData;
SOMEXTERN SOMClass * SOMLINK WPIconNewClass(integer4 majorVersion,
                                            integer4 minorVersion);
#define _WPIcon WPIconClassData.classObject

/* WPPointer */
SOMEXTERN struct WPPointerClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPPointerClassData;
SOMEXTERN struct WPPointerCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPPointerCClassData;
SOMEXTERN SOMClass * SOMLINK WPPointerNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _WPPointer WPPointerClassData.classObject

/* WPBitmap */
SOMEXTERN struct WPBitmapClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPBitmapClassData;
SOMEXTERN struct WPBitmapCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPBitmapCClassData;
SOMEXTERN SOMClass * SOMLINK WPBitmapNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPBitmap WPBitmapClassData.classObject

/* WPCommandFile */
SOMEXTERN struct WPCommandFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPCommandFileClassData;
SOMEXTERN struct WPCommandFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPCommandFileCClassData;
SOMEXTERN SOMClass * SOMLINK WPCommandFileNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _WPCommandFile WPCommandFileClassData.classObject

/* WPClassManager */
SOMEXTERN struct WPClassManagerClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPClassManagerClassData;
SOMEXTERN struct WPClassManagerCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPClassManagerCClassData;
SOMEXTERN SOMClass * SOMLINK WPClassManagerNewClass(integer4 majorVersion,
                                                    integer4 minorVersion);
#define _WPClassManager WPClassManagerClassData.classObject

/* WPPif */
SOMEXTERN struct WPPifClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPPifClassData;
SOMEXTERN struct WPPifCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPPifCClassData;
SOMEXTERN SOMClass * SOMLINK WPPifNewClass(integer4 majorVersion,
                                           integer4 minorVersion);
#define _WPPif WPPifClassData.classObject

/* WPMet */
SOMEXTERN struct WPMetClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPMetClassData;
SOMEXTERN struct WPMetCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPMetCClassData;
SOMEXTERN SOMClass * SOMLINK WPMetNewClass(integer4 majorVersion,
                                           integer4 minorVersion);
#define _WPMet WPMetClassData.classObject

/* M_WPFileSystem */
SOMEXTERN struct M_WPFileSystemClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPFileSystemClassData;
SOMEXTERN struct M_WPFileSystemCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPFileSystemCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPFileSystemNewClass(integer4 majorVersion,
                                                    integer4 minorVersion);
#define _M_WPFileSystem M_WPFileSystemClassData.classObject

/* M_WPFolder */
SOMEXTERN struct M_WPFolderClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPFolderClassData;
SOMEXTERN struct M_WPFolderCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPFolderCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPFolderNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPFolder M_WPFolderClassData.classObject

/* M_WPDataFile */
SOMEXTERN struct M_WPDataFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPDataFileClassData;
SOMEXTERN struct M_WPDataFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPDataFileCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPDataFileNewClass(integer4 majorVersion,
                                                  integer4 minorVersion);
#define _M_WPDataFile M_WPDataFileClassData.classObject

/* M_WPTemplates */
SOMEXTERN struct M_WPTemplatesClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPTemplatesClassData;
SOMEXTERN struct M_WPTemplatesCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPTemplatesCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPTemplatesNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _M_WPTemplates M_WPTemplatesClassData.classObject

/* M_WPObject */
SOMEXTERN struct M_WPObjectClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPObjectClassData;
SOMEXTERN struct M_WPObjectCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPObjectCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPObjectNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPObject M_WPObjectClassData.classObject

/* M_WPAbstract */
SOMEXTERN struct M_WPAbstractClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPAbstractClassData;
SOMEXTERN struct M_WPAbstractCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPAbstractCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPAbstractNewClass(integer4 majorVersion,
                                                  integer4 minorVersion);
#define _M_WPAbstract M_WPAbstractClassData.classObject

/* M_WPShadow */
SOMEXTERN struct M_WPShadowClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPShadowClassData;
SOMEXTERN struct M_WPShadowCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPShadowCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPShadowNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPShadow M_WPShadowClassData.classObject

/* M_WPDisk */
SOMEXTERN struct M_WPDiskClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPDiskClassData;
SOMEXTERN struct M_WPDiskCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPDiskCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPDiskNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _M_WPDisk M_WPDiskClassData.classObject

/* M_WPStartup */
SOMEXTERN struct M_WPStartupClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPStartupClassData;
SOMEXTERN struct M_WPStartupCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPStartupCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPStartupNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _M_WPStartup M_WPStartupClassData.classObject

/* M_WPTransient */
SOMEXTERN struct M_WPTransientClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPTransientClassData;
SOMEXTERN struct M_WPTransientCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPTransientCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPTransientNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _M_WPTransient M_WPTransientClassData.classObject

/* M_WPDrives */
SOMEXTERN struct M_WPDrivesClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPDrivesClassData;
SOMEXTERN struct M_WPDrivesCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPDrivesCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPDrivesNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPDrives M_WPDrivesClassData.classObject

/* M_WPProgram */
SOMEXTERN struct M_WPProgramClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPProgramClassData;
SOMEXTERN struct M_WPProgramCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPProgramCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPProgramNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _M_WPProgram M_WPProgramClassData.classObject

/* M_WPProgramFile */
SOMEXTERN struct M_WPProgramFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPProgramFileClassData;
SOMEXTERN struct M_WPProgramFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPProgramFileCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPProgramFileNewClass(integer4 majorVersion,
                                                     integer4 minorVersion);
#define _M_WPProgramFile M_WPProgramFileClassData.classObject

/* M_WPShredder */
SOMEXTERN struct M_WPShredderClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPShredderClassData;
SOMEXTERN struct M_WPShredderCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPShredderCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPShredderNewClass(integer4 majorVersion,
                                                  integer4 minorVersion);
#define _M_WPShredder M_WPShredderClassData.classObject

/* M_WPDesktop */
SOMEXTERN struct M_WPDesktopClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPDesktopClassData;
SOMEXTERN struct M_WPDesktopCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPDesktopCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPDesktopNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _M_WPDesktop M_WPDesktopClassData.classObject

/* M_WPRootFolder */
SOMEXTERN struct M_WPRootFolderClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPRootFolderClassData;
SOMEXTERN struct M_WPRootFolderCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPRootFolderCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPRootFolderNewClass(integer4 majorVersion,
                                                    integer4 minorVersion);
#define _M_WPRootFolder M_WPRootFolderClassData.classObject

/* M_WPIcon */
SOMEXTERN struct M_WPIconClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPIconClassData;
SOMEXTERN struct M_WPIconCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPIconCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPIconNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _M_WPIcon M_WPIconClassData.classObject

/* M_WPPointer */
SOMEXTERN struct M_WPPointerClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPPointerClassData;
SOMEXTERN struct M_WPPointerCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPPointerCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPPointerNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _M_WPPointer M_WPPointerClassData.classObject

/* M_WPBitmap */
SOMEXTERN struct M_WPBitmapClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPBitmapClassData;
SOMEXTERN struct M_WPBitmapCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPBitmapCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPBitmapNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPBitmap M_WPBitmapClassData.classObject

/* M_WPCommandFile */
SOMEXTERN struct M_WPCommandFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPCommandFileClassData;
SOMEXTERN struct M_WPCommandFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPCommandFileCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPCommandFileNewClass(integer4 majorVersion,
                                                     integer4 minorVersion);
#define _M_WPCommandFile M_WPCommandFileClassData.classObject

/* M_WPNetwork */
SOMEXTERN struct M_WPNetworkClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPNetworkClassData;
SOMEXTERN struct M_WPNetworkCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPNetworkCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPNetworkNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _M_WPNetwork M_WPNetworkClassData.classObject

/* M_WPNetgrp */
SOMEXTERN struct M_WPNetgrpClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPNetgrpClassData;
SOMEXTERN struct M_WPNetgrpCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPNetgrpCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPNetgrpNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPNetgrp M_WPNetgrpClassData.classObject

/* M_WPServer */
SOMEXTERN struct M_WPServerClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPServerClassData;
SOMEXTERN struct M_WPServerCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPServerCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPServerNewClass(integer4 majorVersion,
                                                integer4 minorVersion);
#define _M_WPServer M_WPServerClassData.classObject

/* M_WPSharedDir */
SOMEXTERN struct M_WPSharedDirClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPSharedDirClassData;
SOMEXTERN struct M_WPSharedDirCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPSharedDirCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPSharedDirNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _M_WPSharedDir M_WPSharedDirClassData.classObject

/* M_WPNetLink */
SOMEXTERN struct M_WPNetLinkClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPNetLinkClassData;
SOMEXTERN struct M_WPNetLinkCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPNetLinkCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPNetLinkNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _M_WPNetLink M_WPNetLinkClassData.classObject

/* M_WPPif */
SOMEXTERN struct M_WPPifClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPPifClassData;
SOMEXTERN struct M_WPPifCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPPifCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPPifNewClass(integer4 majorVersion,
                                             integer4 minorVersion);
#define _M_WPPif M_WPPifClassData.classObject

/* M_WPMet */
SOMEXTERN struct M_WPMetClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPMetClassData;
SOMEXTERN struct M_WPMetCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPMetCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPMetNewClass(integer4 majorVersion,
                                             integer4 minorVersion);
#define _M_WPMet M_WPMetClassData.classObject

/* WPNetwork */
SOMEXTERN struct WPNetworkClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPNetworkClassData;
SOMEXTERN struct WPNetworkCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPNetworkCClassData;
SOMEXTERN SOMClass * SOMLINK WPNetworkNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _WPNetwork WPNetworkClassData.classObject

/* WPSharedDir */
SOMEXTERN struct WPSharedDirClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPSharedDirClassData;
SOMEXTERN struct WPSharedDirCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPSharedDirCClassData;
SOMEXTERN SOMClass * SOMLINK WPSharedDirNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _WPSharedDir WPSharedDirClassData.classObject

/* WPServer */
SOMEXTERN struct WPServerClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPServerClassData;
SOMEXTERN struct WPServerCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPServerCClassData;
SOMEXTERN SOMClass * SOMLINK WPServerNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPServer WPServerClassData.classObject

/* WPNetLink */
SOMEXTERN struct WPNetLinkClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPNetLinkClassData;
SOMEXTERN struct WPNetLinkCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPNetLinkCClassData;
SOMEXTERN SOMClass * SOMLINK WPNetLinkNewClass(integer4 majorVersion,
                                               integer4 minorVersion);
#define _WPNetLink WPNetLinkClassData.classObject

/* WPNetgrp */
SOMEXTERN struct WPNetgrpClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPNetgrpClassData;
SOMEXTERN struct WPNetgrpCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPNetgrpCClassData;
SOMEXTERN SOMClass * SOMLINK WPNetgrpNewClass(integer4 majorVersion,
                                              integer4 minorVersion);
#define _WPNetgrp WPNetgrpClassData.classObject

/* WPMinWinViewer */
SOMEXTERN struct WPMinWinViewerClassDataStructure {
    SOMClass *classObject;
} SOMDLINK _WPMinWinViewerClassData;
SOMEXTERN struct WPMinWinViewerCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK _WPMinWinViewerCClassData;
#define WPMinWinViewerClassData  _WPMinWinViewerClassData
#define WPMinWinViewerCClassData _WPMinWinViewerCClassData
SOMEXTERN SOMClass * SOMLINK WPMinWinViewerNewClass(integer4 majorVersion,
                                                    integer4 minorVersion);
#define _WPMinWinViewer WPMinWinViewerClassData.classObject

/* WPLaunchPad */
SOMEXTERN struct WPLaunchPadClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPLaunchPadClassData;
SOMEXTERN struct WPLaunchPadCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPLaunchPadCClassData;
SOMEXTERN SOMClass * SOMLINK WPLaunchPadNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _WPLaunchPad WPLaunchPadClassData.classObject

/* M_WPLaunchPad */
SOMEXTERN struct M_WPLaunchPadClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPLaunchPadClassData;
SOMEXTERN struct M_WPLaunchPadCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPLaunchPadCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPLaunchPadNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _M_WPLaunchPad M_WPLaunchPadClassData.classObject

/* WPImageFile */
SOMEXTERN struct WPImageFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK WPImageFileClassData;
SOMEXTERN struct WPImageFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK WPImageFileCClassData;
SOMEXTERN SOMClass * SOMLINK WPImageFileNewClass(integer4 majorVersion,
                                                 integer4 minorVersion);
#define _WPImageFile WPImageFileClassData.classObject

/* M_WPImageFile */
SOMEXTERN struct M_WPImageFileClassDataStructure {
    SOMClass *classObject;
} SOMDLINK M_WPImageFileClassData;
SOMEXTERN struct M_WPImageFileCClassDataStructure {
    somMethodTabs parentMtab;
    somDToken     instanceDataToken;
} SOMDLINK M_WPImageFileCClassData;
SOMEXTERN SOMClass * SOMLINK M_WPImageFileNewClass(integer4 majorVersion,
                                                   integer4 minorVersion);
#define _M_WPImageFile M_WPImageFileClassData.classObject

#ifdef __cplusplus
}
#endif

#endif /* __WPCLASS_H */
