/*
 * pmavio.h - Advanced VIO (AVIO) of the 16-bit Presentation Manager, for
 * clang-retro (i8086-pc-os2): a VIO presentation space of character
 * cells, shown in a PM window. os2.h includes this header.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __PMAVIO_H
#define __PMAVIO_H

#include <os2def.h>
#include <pmwin.h>
#include <pmgpi.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A VIO presentation space. */
typedef USHORT HVPS, FAR *PHVPS;

/* VioCreatePS: sFormat */
#define FORMAT_CGA   0x0001
#define FORMAT_4BYTE 0x0003

USHORT APIENTRY VioCreatePS(PHVPS phvps, SHORT sDepth, SHORT sWidth,
                            SHORT sFormat, SHORT sAttrs, HVPS hvpsReserved);
USHORT APIENTRY VioDestroyPS(HVPS hvps);
USHORT APIENTRY VioAssociate(HDC hdc, HVPS hvps);
USHORT APIENTRY VioShowPS(SHORT sDepth, SHORT sWidth, SHORT sCell,
                          HVPS hvps);
USHORT APIENTRY VioGetOrg(PSHORT psRow, PSHORT psColumn, HVPS hvps);
USHORT APIENTRY VioSetOrg(SHORT sRow, SHORT sColumn, HVPS hvps);
USHORT APIENTRY VioGetDeviceCellSize(PSHORT psHeight, PSHORT psWidth,
                                     HVPS hvps);
USHORT APIENTRY VioSetDeviceCellSize(SHORT sHeight, SHORT sWidth,
                                     HVPS hvps);
USHORT APIENTRY VioCreateLogFont(PFATTRS pfat, LONG lcid, PSTR8 pstr8Name,
                                 HVPS hvps);
USHORT APIENTRY VioDeleteSetId(LONG lcid, HVPS hvps);
USHORT APIENTRY VioQuerySetIds(PLONG allcids, PSTR8 pNames, PLONG alTypes,
                               LONG lcount, HVPS hvps);
USHORT APIENTRY VioQueryFonts(PLONG plRemfonts, PFONTMETRICS afmMetrics,
                              LONG lMetricsLength, PLONG plFonts,
                              PSZ pszFacename, ULONG flOptions, HVPS hvps);

/* The window procedure of an AVIO window: it handles WM_SIZE and the
   other messages that change the shown part of the presentation space. */
MRESULT APIENTRY WinDefAVioWindowProc(HWND hwnd, USHORT msg, MPARAM mp1,
                                      MPARAM mp2);

#ifdef __cplusplus
}
#endif

#endif /* __PMAVIO_H */
