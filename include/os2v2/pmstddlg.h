/*
 * pmstddlg.h - the standard file dialog of the 32-bit Presentation
 * Manager (PMCTLS) and direct manipulation (drag and drop, PMDRAG), for
 * clang-retro (i386-pc-os2).
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __PMSTDDLG_H
#define __PMSTDDLG_H

#include <os2def.h>
#include <pmwin.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CCHMAXPATH
#define CCHMAXPATH     260
#define CCHMAXPATHCOMP 256
#endif

typedef PSZ APSZ[1];
typedef APSZ *PAPSZ;

#define FDS_CENTER          0x00000001L
#define FDS_CUSTOM          0x00000002L
#define FDS_FILTERUNION     0x00000004L
#define FDS_HELPBUTTON      0x00000008L
#define FDS_APPLYBUTTON     0x00000010L
#define FDS_PRELOAD_VOLINFO 0x00000020L
#define FDS_MODELESS        0x00000040L
#define FDS_INCLUDE_EAS     0x00000080L
#define FDS_OPEN_DIALOG     0x00000100L
#define FDS_SAVEAS_DIALOG   0x00000200L
#define FDS_MULTIPLESEL     0x00000400L
#define FDS_ENABLEFILELB    0x00000800L

#define FDS_EFSELECTION 0
#define FDS_LBSELECTION 1

#define FDS_SUCCESSFUL              0
#define FDS_ERR_DEALLOCATE_MEMORY   1
#define FDS_ERR_FILTER_TRUNC        2
#define FDS_ERR_INVALID_DIALOG      3
#define FDS_ERR_INVALID_DRIVE       4
#define FDS_ERR_INVALID_FILTER      5
#define FDS_ERR_INVALID_PATHFILE    6
#define FDS_ERR_OUT_OF_MEMORY       7
#define FDS_ERR_PATH_TOO_LONG       8
#define FDS_ERR_TOO_MANY_FILE_TYPES 9
#define FDS_ERR_INVALID_VERSION     10
#define FDS_ERR_INVALID_CUSTOM_HANDLE 11
#define FDS_ERR_DIALOG_LOAD_ERROR   12
#define FDS_ERR_DRIVE_ERROR         13

typedef struct _FILEDLG {
    ULONG   cbSize;
    ULONG   fl;
    ULONG   ulUser;
    LONG    lReturn;
    LONG    lSRC;
    PSZ     pszTitle;
    PSZ     pszOKButton;
    PFNWP   pfnDlgProc;
    PSZ     pszIType;
    PAPSZ   papszITypeList;
    PSZ     pszIDrive;
    PAPSZ   papszIDriveList;
    HMODULE hMod;
    CHAR    szFullFile[CCHMAXPATH];
    PAPSZ   papszFQFilename;
    ULONG   ulFQFCount;
    USHORT  usDlgId;
    SHORT   x;
    SHORT   y;
    SHORT   sEAType;
} FILEDLG, *PFILEDLG;

HWND    APIENTRY WinFileDlg(HWND hwndP, HWND hwndO, PFILEDLG pfild);
MRESULT APIENTRY WinDefFileDlgProc(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2);
BOOL    APIENTRY WinFreeFileDlgList(PAPSZ papszFQFilename);

/* Direct manipulation (drag and drop), PMDRAG. */

typedef LHANDLE HSTR, *PHSTR;

/* The messages to the source and to the target of a drag. */
#define DM_DISCARDOBJECT     0x031f
#define DM_PRINTOBJECT       0x0320
#define DM_DRAGOVERNOTIFY    0x0321
#define DM_RENDERFILE        0x0322
#define DM_FILERENDERED      0x0323
#define DM_DRAGERROR         0x0324
#define DM_EMPHASIZETARGET   0x0325
#define DM_DRAGFILECOMPLETE  0x0326
#define DM_RENDERPREPARE     0x0327
#define DM_RENDERCOMPLETE    0x0328
#define DM_RENDER            0x0329
#define DM_PRINT             0x032a
#define DM_ENDCONVERSATION   0x032b
#define DM_DROPHELP          0x032c
#define DM_DRAGLEAVE         0x032d
#define DM_DRAGOVER          0x032e
#define DM_DROP              0x032f

/* The operations (DRAGINFO.usOperation, DRAGITEM.fsSupportedOps). */
#define DO_COPYABLE          0x0001
#define DO_MOVEABLE          0x0002
#define DO_LINKABLE          0x0004
#define DO_COPY              0x0010
#define DO_LINK              0x0018
#define DO_MOVE              0x0020
#define DO_CREATE            0x0040
#define DO_DEFAULT           0xbffe
#define DO_UNKNOWN           0xbfff

/* The replies to DM_DRAGOVER (the low word of the result). */
#define DOR_NODROP           0x0000
#define DOR_DROP             0x0001
#define DOR_NODROPOP         0x0002
#define DOR_NEVERDROP        0x0003

/* DRAGITEM.fsControl. */
#define DC_OPEN              0x0001
#define DC_REF               0x0002
#define DC_GROUP             0x0004
#define DC_CONTAINER         0x0008
#define DC_PREPARE           0x0010
#define DC_REMOVEABLEMEDIA   0x0020

/* DRAGIMAGE.fl. */
#define DRG_ICON             0x00000001L
#define DRG_BITMAP           0x00000002L
#define DRG_POLYGON          0x00000004L
#define DRG_STRETCH          0x00000008L
#define DRG_TRANSPARENT      0x00000010L
#define DRG_CLOSED           0x00000020L

/* DRAGTRANSFER.fsReply and the flags of DM_ENDCONVERSATION. */
#define DMFL_TARGETSUCCESSFUL 0x0001
#define DMFL_TARGETFAIL       0x0002
#define DMFL_NATIVERENDER     0x0004
#define DMFL_RENDERRETRY      0x0008
#define DMFL_RENDEROK         0x0010
#define DMFL_RENDERFAIL       0x0020

/* Some standard types (DRT_) and rendering mechanisms (DRM_, DRF_). */
#define DRT_BITMAP           "Bitmap"
#define DRT_BINDATA          "Binary Data"
#define DRT_ICON             "Icon"
#define DRT_METAFILE         "Metafile"
#define DRT_TEXT             "Plain Text"
#define DRT_UNKNOWN          "Unknown"
#define DRM_OS2FILE          "DRM_OS2FILE"
#define DRM_PRINT            "DRM_PRINT"
#define DRM_DISCARD          "DRM_DISCARD"
#define DRF_UNKNOWN          "DRF_UNKNOWN"
#define DRF_TEXT             "DRF_TEXT"

/* One object of a drag (36 bytes). */
typedef struct _DRAGITEM {
    HWND   hwndItem;
    ULONG  ulItemID;
    HSTR   hstrType;
    HSTR   hstrRMF;
    HSTR   hstrContainerName;
    HSTR   hstrSourceName;
    HSTR   hstrTargetName;
    SHORT  cxOffset;
    SHORT  cyOffset;
    USHORT fsControl;
    USHORT fsSupportedOps;
} DRAGITEM, *PDRAGITEM;

/* The header of a drag (20 bytes). The DRAGITEMs follow it. */
typedef struct _DRAGINFO {
    ULONG  cbDraginfo;
    USHORT cbDragitem;
    USHORT usOperation;
    HWND   hwndSource;
    SHORT  xDrop;
    SHORT  yDrop;
    USHORT cditem;
    USHORT usReserved;
} DRAGINFO, *PDRAGINFO;

/* An image that the pointer moves during a drag (24 bytes). */
typedef struct _DRAGIMAGE {
    USHORT  cb;
    USHORT  cptl;
    LHANDLE hImage;
    SIZEL   sizlStretch;
    ULONG   fl;
    SHORT   cxOffset;
    SHORT   cyOffset;
} DRAGIMAGE, *PDRAGIMAGE;

/* The data of a rendering conversation (28 bytes). */
typedef struct _DRAGTRANSFER {
    ULONG     cb;
    HWND      hwndClient;
    PDRAGITEM pditem;
    HSTR      hstrSelectedRMF;
    HSTR      hstrRenderToName;
    ULONG     ulTargetInfo;
    USHORT    usOperation;
    USHORT    fsReply;
} DRAGTRANSFER, *PDRAGTRANSFER;

/* The parameter of DM_RENDERFILE (16 bytes). */
typedef struct _RENDERFILE {
    HWND   hwndDragFiles;
    HSTR   hstrSource;
    HSTR   hstrTarget;
    USHORT fMove;
    USHORT usRsvd;
} RENDERFILE, *PRENDERFILE;

BOOL          APIENTRY DrgAcceptDroppedFiles(HWND hwnd, PCSZ pszPath, PCSZ pszTypes,
                                             ULONG ulDefaultOp, ULONG ulRsvd);
BOOL          APIENTRY DrgAccessDraginfo(PDRAGINFO pdinfo);
HSTR          APIENTRY DrgAddStrHandle(PCSZ psz);
PDRAGINFO     APIENTRY DrgAllocDraginfo(ULONG cditem);
PDRAGTRANSFER APIENTRY DrgAllocDragtransfer(ULONG cdxfer);
BOOL          APIENTRY DrgCancelLazyDrag(VOID);
BOOL          APIENTRY DrgDeleteDraginfoStrHandles(PDRAGINFO pdinfo);
BOOL          APIENTRY DrgDeleteStrHandle(HSTR hstr);
HWND          APIENTRY DrgDrag(HWND hwndSource, PDRAGINFO pdinfo, PDRAGIMAGE pdimg,
                               ULONG cdimg, LONG vkTerminate, PVOID pRsvd);
BOOL          APIENTRY DrgDragFiles(HWND hwnd, PCSZ *apszFiles, PCSZ *apszTypes,
                                    PCSZ *apszTargets, ULONG cFiles, HPOINTER hptrDrag,
                                    ULONG vkTerm, BOOL fSourceRender, ULONG ulRsvd);
BOOL          APIENTRY DrgFreeDraginfo(PDRAGINFO pdinfo);
BOOL          APIENTRY DrgFreeDragtransfer(PDRAGTRANSFER pdxfer);
HPS           APIENTRY DrgGetPS(HWND hwnd);
BOOL          APIENTRY DrgLazyDrag(HWND hwndSource, PDRAGINFO pdinfo, PDRAGIMAGE pdimg,
                                   ULONG cdimg, PVOID pRsvd);
BOOL          APIENTRY DrgLazyDrop(HWND hwndTarget, ULONG ulOperation, PPOINTL pptlDrop);
BOOL          APIENTRY DrgPostTransferMsg(HWND hwnd, ULONG msg, PDRAGTRANSFER pdxfer,
                                          ULONG fl, ULONG ulRsvd, BOOL fRetry);
BOOL          APIENTRY DrgPushDraginfo(PDRAGINFO pdinfo, HWND hwndDest);
BOOL          APIENTRY DrgQueryDragitem(PDRAGINFO pdinfo, ULONG cbBuffer,
                                        PDRAGITEM pditem, ULONG iItem);
ULONG         APIENTRY DrgQueryDragitemCount(PDRAGINFO pdinfo);
PDRAGITEM     APIENTRY DrgQueryDragitemPtr(PDRAGINFO pdinfo, ULONG iItem);
PDRAGINFO     APIENTRY DrgQueryDraginfoPtr(PDRAGINFO pRsvd);
PDRAGINFO     APIENTRY DrgQueryDraginfoPtrFromHwnd(HWND hwndSource);
PDRAGINFO     APIENTRY DrgQueryDraginfoPtrFromDragitem(PDRAGITEM pditem);
ULONG         APIENTRY DrgQueryDragStatus(VOID);
BOOL          APIENTRY DrgQueryNativeRMF(PDRAGITEM pditem, ULONG cbBuffer, PCHAR pBuffer);
ULONG         APIENTRY DrgQueryNativeRMFLen(PDRAGITEM pditem);
ULONG         APIENTRY DrgQueryStrName(HSTR hstr, ULONG cbBuffer, PSZ pBuffer);
ULONG         APIENTRY DrgQueryStrNameLen(HSTR hstr);
BOOL          APIENTRY DrgQueryTrueType(PDRAGITEM pditem, ULONG cbBuffer, PSZ pBuffer);
ULONG         APIENTRY DrgQueryTrueTypeLen(PDRAGITEM pditem);
PDRAGINFO     APIENTRY DrgReallocDraginfo(PDRAGINFO pdinfoOld, ULONG cditem);
BOOL          APIENTRY DrgReleasePS(HPS hps);
MRESULT       APIENTRY DrgSendTransferMsg(HWND hwnd, ULONG msg, MPARAM mp1, MPARAM mp2);
BOOL          APIENTRY DrgSetDragImage(PDRAGINFO pdinfo, PDRAGIMAGE pdimg, ULONG cdimg,
                                       PVOID pRsvd);
BOOL          APIENTRY DrgSetDragitem(PDRAGINFO pdinfo, PDRAGITEM pditem, ULONG cbBuffer,
                                      ULONG iItem);
BOOL          APIENTRY DrgSetDragPointer(PDRAGINFO pdinfo, HPOINTER hptr);
BOOL          APIENTRY DrgVerifyNativeRMF(PDRAGITEM pditem, PCSZ pszRMF);
BOOL          APIENTRY DrgVerifyRMF(PDRAGITEM pditem, PCSZ pszMech, PCSZ pszFmt);
BOOL          APIENTRY DrgVerifyTrueType(PDRAGITEM pditem, PCSZ pszType);
BOOL          APIENTRY DrgVerifyType(PDRAGITEM pditem, PCSZ pszType);
BOOL          APIENTRY DrgVerifyTypeSet(PDRAGITEM pditem, PCSZ pszType, ULONG cbMatch,
                                        PSZ pszMatch);

#ifdef __cplusplus
}
#endif

#endif /* __PMSTDDLG_H */
