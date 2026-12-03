/*
 * pmgpi.h - the Graphics Programming Interface of the 32-bit Presentation
 * Manager (PMGPI), for clang-retro (i386-pc-os2): presentation spaces,
 * colors and mixes, lines, arcs, areas and paths, text and fonts,
 * bitmaps, regions and clipping, transforms, palettes, metafiles,
 * retained segments, and device contexts (DevOpenDC, DevEscape). Not
 * yet: the spooler (PMSPL).
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __PMGPI_H
#define __PMGPI_H

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef LONG FIXED, *PFIXED;
#define MAKEFIXED(intpart, fractpart) \
    ((FIXED)(((ULONG)(USHORT)(intpart) << 16) | (USHORT)(fractpart)))
#define FIXEDINT(fx)   ((SHORT)HIUSHORT(fx))
#define FIXEDFRAC(fx)  (LOUSHORT(fx))

typedef struct _SIZEF {
    FIXED cx;
    FIXED cy;
} SIZEF, *PSIZEF;

typedef struct _ARCPARAMS {
    LONG lP;
    LONG lQ;
    LONG lR;
    LONG lS;
} ARCPARAMS, *PARCPARAMS;

typedef struct _GRADIENTL {
    LONG x;
    LONG y;
} GRADIENTL, *PGRADIENTL;

#define GPI_ERROR 0L
#define GPI_OK    1L
#define GPI_ALTERROR (-1L)

/* Colors (GPI) */
#define CLR_FALSE      (-5L)
#define CLR_TRUE       (-4L)
#define CLR_ERROR      (-255L)
#define CLR_DEFAULT    (-3L)
#define CLR_WHITE      (-2L)
#define CLR_BLACK      (-1L)
#define CLR_BACKGROUND 0L
#define CLR_BLUE       1L
#define CLR_RED        2L
#define CLR_PINK       3L
#define CLR_GREEN      4L
#define CLR_CYAN       5L
#define CLR_YELLOW     6L
#define CLR_NEUTRAL    7L
#define CLR_DARKGRAY   8L
#define CLR_DARKBLUE   9L
#define CLR_DARKRED    10L
#define CLR_DARKPINK   11L
#define CLR_DARKGREEN  12L
#define CLR_DARKCYAN   13L
#define CLR_BROWN      14L
#define CLR_PALEGRAY   15L

/* GPI */
BOOL APIENTRY GpiSetColor(HPS hps, LONG lColor);
BOOL APIENTRY GpiSetBackColor(HPS hps, LONG lColor);
BOOL APIENTRY GpiSetBackMix(HPS hps, LONG lMixMode);
BOOL APIENTRY GpiMove(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiLine(HPS hps, PPOINTL pptlEndPoint);
LONG APIENTRY GpiBox(HPS hps, LONG lControl, PPOINTL pptlPoint, LONG lHRound, LONG lVRound);
LONG APIENTRY GpiCharString(HPS hps, LONG lCount, PCH pchString);
LONG APIENTRY GpiCharStringAt(HPS hps, PPOINTL pptlPoint, LONG lCount, PCH pchString);
BOOL APIENTRY GpiErase(HPS hps);
#define DRO_FILL        1L
#define DRO_OUTLINE     2L
#define DRO_OUTLINEFILL 3L
#define BM_LEAVEALONE   5L
#define BM_OVERPAINT    2L

#define RGB_ERROR (-255L)
#define RGB_BLACK 0x00000000L
#define RGB_BLUE  0x000000FFL
#define RGB_GREEN 0x0000FF00L
#define RGB_CYAN  0x0000FFFFL
#define RGB_RED   0x00FF0000L
#define RGB_PINK  0x00FF00FFL
#define RGB_YELLOW 0x00FFFF00L
#define RGB_WHITE 0x00FFFFFFL

/* Presentation spaces */
#define PU_ARBITRARY 0x0004L
#define PU_PELS      0x0008L
#define PU_LOMETRIC  0x000CL
#define PU_HIMETRIC  0x0010L
#define PU_LOENGLISH 0x0014L
#define PU_HIENGLISH 0x0018L
#define PU_TWIPS     0x001CL
#define GPIF_DEFAULT 0L
#define GPIF_SHORT   0x0100L
#define GPIF_LONG    0x0200L
#define GPIT_NORMAL  0L
#define GPIT_MICRO   0x1000L
#define GPIA_NOASSOC 0L
#define GPIA_ASSOC   0x4000L
HPS  APIENTRY GpiCreatePS(HAB hab, HDC hdc, PSIZEL psizlSize, ULONG flOptions);
BOOL APIENTRY GpiDestroyPS(HPS hps);
BOOL APIENTRY GpiAssociate(HPS hps, HDC hdc);
BOOL APIENTRY GpiResetPS(HPS hps, ULONG flOptions);
LONG APIENTRY GpiSavePS(HPS hps);
BOOL APIENTRY GpiRestorePS(HPS hps, LONG lPSid);
HDC  APIENTRY GpiQueryDevice(HPS hps);
#define GRES_ATTRS    0x0001L
#define GRES_SEGMENTS 0x0002L
#define GRES_ALL      0x0004L

/* Device contexts (PMGPI's Dev calls) */
#define OD_QUEUED   2L
#define OD_DIRECT   5L
#define OD_INFO     6L
#define OD_METAFILE 7L
#define OD_MEMORY   8L
#define OD_METAFILE_NOQUERY 9L
typedef PSZ *PDEVOPENDATA;
HDC  APIENTRY DevOpenDC(HAB hab, LONG lType, PCSZ pszToken, LONG lCount,
                        PDEVOPENDATA pdopData, HDC hdcComp);
HMF  APIENTRY DevCloseDC(HDC hdc);
BOOL APIENTRY DevQueryCaps(HDC hdc, LONG lStart, LONG lCount, PLONG alArray);
#define CAPS_FAMILY             0L
#define CAPS_IO_CAPS            1L
#define CAPS_TECHNOLOGY         2L
#define CAPS_DRIVER_VERSION     3L
#define CAPS_HEIGHT             5L
#define CAPS_WIDTH              4L
#define CAPS_HEIGHT_IN_CHARS    7L
#define CAPS_WIDTH_IN_CHARS     6L
#define CAPS_VERTICAL_RESOLUTION   9L
#define CAPS_HORIZONTAL_RESOLUTION 8L
#define CAPS_CHAR_HEIGHT        11L
#define CAPS_CHAR_WIDTH         10L
#define CAPS_SMALL_CHAR_HEIGHT  13L
#define CAPS_SMALL_CHAR_WIDTH   12L
#define CAPS_COLORS             14L
#define CAPS_COLOR_PLANES       15L
#define CAPS_COLOR_BITCOUNT     16L
#define CAPS_COLOR_TABLE_SUPPORT 17L
#define CAPS_MOUSE_BUTTONS      18L

/* Colors and mixes */
#define FM_ERROR       (-1L)
#define FM_DEFAULT     0L
#define FM_OR          1L
#define FM_OVERPAINT   2L
#define FM_XOR         4L
#define FM_LEAVEALONE  5L
#define FM_AND         6L
#define FM_SUBTRACT    7L
#define FM_MASKSRCNOT  8L
#define FM_ZERO        9L
#define FM_NOTMERGESRC 10L
#define FM_NOTXORSRC   11L
#define FM_INVERT      12L
#define FM_MERGESRCNOT 13L
#define FM_NOTCOPYSRC  14L
#define FM_MERGENOTSRC 15L
#define FM_NOTMASKSRC  16L
#define FM_ONE         17L
#define BM_ERROR       (-1L)
#define BM_DEFAULT     0L
#define BM_OR          1L
#define BM_XOR         4L
#define LCOL_RESET        0x0001L
#define LCOL_REALIZABLE   0x0002L
#define LCOL_PURECOLOR    0x0004L
#define LCOLF_DEFAULT     0L
#define LCOLF_INDRGB      1L
#define LCOLF_CONSECRGB   2L
#define LCOLF_RGB         3L
#define LCOLF_PALETTE     4L
LONG APIENTRY GpiQueryColor(HPS hps);
LONG APIENTRY GpiQueryBackColor(HPS hps);
BOOL APIENTRY GpiSetMix(HPS hps, LONG lMixMode);
LONG APIENTRY GpiQueryMix(HPS hps);
LONG APIENTRY GpiQueryBackMix(HPS hps);
BOOL APIENTRY GpiCreateLogColorTable(HPS hps, ULONG flOptions, LONG lFormat,
                                     LONG lStart, LONG lCount, PLONG alTable);
LONG APIENTRY GpiQueryRGBColor(HPS hps, ULONG flOptions, LONG lColorIndex);
LONG APIENTRY GpiQueryColorIndex(HPS hps, ULONG flOptions, LONG lRgbColor);

/* Lines and positions */
#define LINETYPE_DEFAULT       0L
#define LINETYPE_DOT           1L
#define LINETYPE_SHORTDASH     2L
#define LINETYPE_DASHDOT       3L
#define LINETYPE_DOUBLEDOT     4L
#define LINETYPE_LONGDASH      5L
#define LINETYPE_DASHDOUBLEDOT 6L
#define LINETYPE_SOLID         7L
#define LINETYPE_INVISIBLE     8L
#define LINETYPE_ALTERNATE     9L
#define LINEWIDTH_DEFAULT      0L
#define LINEWIDTH_NORMAL       0x00010000L
#define LINEWIDTH_THICK        0x00020000L
BOOL APIENTRY GpiSetLineType(HPS hps, LONG lLineType);
LONG APIENTRY GpiQueryLineType(HPS hps);
BOOL APIENTRY GpiSetLineWidth(HPS hps, FIXED fxLineWidth);
BOOL APIENTRY GpiSetLineWidthGeom(HPS hps, LONG lLineWidth);
BOOL APIENTRY GpiSetCurrentPosition(HPS hps, PPOINTL pptlPoint);
BOOL APIENTRY GpiQueryCurrentPosition(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiPolyLine(HPS hps, LONG lCount, PPOINTL aptlPoints);
LONG APIENTRY GpiPolyLineDisjoint(HPS hps, LONG lCount, PPOINTL aptlPoints);
LONG APIENTRY GpiPolyFillet(HPS hps, LONG lCount, PPOINTL aptlPoints);
LONG APIENTRY GpiPolySpline(HPS hps, LONG lCount, PPOINTL aptlPoints);
LONG APIENTRY GpiSetPel(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiQueryPel(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiMarker(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiPolyMarker(HPS hps, LONG lCount, PPOINTL aptlPoint);
BOOL APIENTRY GpiSetMarker(HPS hps, LONG lSymbol);

/* Arcs */
BOOL APIENTRY GpiSetArcParams(HPS hps, PARCPARAMS parcpArcParams);
BOOL APIENTRY GpiQueryArcParams(HPS hps, PARCPARAMS parcpArcParams);
LONG APIENTRY GpiFullArc(HPS hps, LONG lControl, FIXED fxMultiplier);
LONG APIENTRY GpiPartialArc(HPS hps, PPOINTL pptlCenter, FIXED fxMultiplier,
                            FIXED fxStartAngle, FIXED fxSweepAngle);
LONG APIENTRY GpiPointArc(HPS hps, PPOINTL pptl2);

/* Areas, patterns and paths */
#define PATSYM_ERROR     (-1L)
#define PATSYM_DEFAULT   0L
#define PATSYM_DENSE1    1L
#define PATSYM_DENSE2    2L
#define PATSYM_DENSE3    3L
#define PATSYM_DENSE4    4L
#define PATSYM_DENSE5    5L
#define PATSYM_DENSE6    6L
#define PATSYM_DENSE7    7L
#define PATSYM_DENSE8    8L
#define PATSYM_VERT      9L
#define PATSYM_HORIZ     10L
#define PATSYM_DIAG1     11L
#define PATSYM_DIAG2     12L
#define PATSYM_DIAG3     13L
#define PATSYM_DIAG4     14L
#define PATSYM_NOSHADE   15L
#define PATSYM_SOLID     16L
#define PATSYM_HALFTONE  17L
#define PATSYM_HATCH     18L
#define PATSYM_DIAGHATCH 19L
#define PATSYM_BLANK     64L
#define BA_NOBOUNDARY 0L
#define BA_BOUNDARY   0x0001L
#define BA_ALTERNATE  0L
#define BA_WINDING    0x0002L
#define BA_INCL       0L
#define BA_EXCL       0x0008L
#define FPATH_ALTERNATE 0L
#define FPATH_WINDING   0x0002L
#define FPATH_INCL      0L
#define FPATH_EXCL      0x0008L
BOOL APIENTRY GpiSetPattern(HPS hps, LONG lPatternSymbol);
LONG APIENTRY GpiQueryPattern(HPS hps);
BOOL APIENTRY GpiBeginArea(HPS hps, ULONG flOptions);
LONG APIENTRY GpiEndArea(HPS hps);
BOOL APIENTRY GpiBeginPath(HPS hps, LONG lPath);
BOOL APIENTRY GpiEndPath(HPS hps);
BOOL APIENTRY GpiCloseFigure(HPS hps);
LONG APIENTRY GpiFillPath(HPS hps, LONG lPath, LONG lOptions);
LONG APIENTRY GpiStrokePath(HPS hps, LONG lPath, ULONG flOptions);
LONG APIENTRY GpiOutlinePath(HPS hps, LONG lPath, LONG lOptions);
BOOL APIENTRY GpiModifyPath(HPS hps, LONG lPath, LONG lMode);
#define MPATH_STROKE 6L

/* Text and fonts */
#define FACESIZE 32
#define LCID_ALL     (-1L)
#define LCID_DEFAULT 0L
#define FATTR_SEL_ITALIC      0x0001
#define FATTR_SEL_UNDERSCORE  0x0002
#define FATTR_SEL_OUTLINE     0x0008
#define FATTR_SEL_STRIKEOUT   0x0010
#define FATTR_SEL_BOLD        0x0020
#define FATTR_TYPE_KERNING    0x0004
#define FATTR_TYPE_MBCS       0x0008
#define FATTR_TYPE_DBCS       0x0010
#define FATTR_TYPE_ANTIALIASED 0x0020
#define FATTR_FONTUSE_NOMIX         0x0002
#define FATTR_FONTUSE_OUTLINE       0x0004
#define FATTR_FONTUSE_TRANSFORMABLE 0x0008
#define FONT_DEFAULT 1L
#define FONT_MATCH   2L
#define CHS_OPAQUE   0x0001L
#define CHS_VECTOR   0x0002L
#define CHS_LEAVEPOS 0x0008L
#define CHS_CLIP     0x0010L
#define CHS_UNDERSCORE 0x0200L
#define CHS_STRIKEOUT  0x0400L
#define TXTBOX_TOPLEFT     0L
#define TXTBOX_BOTTOMLEFT  1L
#define TXTBOX_TOPRIGHT    2L
#define TXTBOX_BOTTOMRIGHT 3L
#define TXTBOX_CONCAT      4L
#define TXTBOX_COUNT       5L
#define QF_PUBLIC   0x0001L
#define QF_PRIVATE  0x0002L
typedef CHAR STR8[8];
typedef STR8 *PSTR8;
typedef struct _FATTRS {
    USHORT usRecordLength;
    USHORT fsSelection;
    LONG   lMatch;
    CHAR   szFacename[FACESIZE];
    USHORT idRegistry;
    USHORT usCodePage;
    LONG   lMaxBaselineExt;
    LONG   lAveCharWidth;
    USHORT fsType;
    USHORT fsFontUse;
} FATTRS, *PFATTRS;
typedef struct _PANOSE {
    BYTE bFamilyType;
    BYTE bSerifStyle;
    BYTE bWeight;
    BYTE bProportion;
    BYTE bContrast;
    BYTE bStrokeVariation;
    BYTE bArmStyle;
    BYTE bLetterform;
    BYTE bMidline;
    BYTE bXHeight;
    BYTE fbPassedISO;
    BYTE fbFailedISO;
} PANOSE, *PPANOSE;
typedef struct _FONTMETRICS {
    CHAR   szFamilyname[FACESIZE];
    CHAR   szFacename[FACESIZE];
    USHORT idRegistry;
    USHORT usCodePage;
    LONG   lEmHeight;
    LONG   lXHeight;
    LONG   lMaxAscender;
    LONG   lMaxDescender;
    LONG   lLowerCaseAscent;
    LONG   lLowerCaseDescent;
    LONG   lInternalLeading;
    LONG   lExternalLeading;
    LONG   lAveCharWidth;
    LONG   lMaxCharInc;
    LONG   lEmInc;
    LONG   lMaxBaselineExt;
    SHORT  sCharSlope;
    SHORT  sInlineDir;
    SHORT  sCharRot;
    USHORT usWeightClass;
    USHORT usWidthClass;
    SHORT  sXDeviceRes;
    SHORT  sYDeviceRes;
    SHORT  sFirstChar;
    SHORT  sLastChar;
    SHORT  sDefaultChar;
    SHORT  sBreakChar;
    SHORT  sNominalPointSize;
    SHORT  sMinimumPointSize;
    SHORT  sMaximumPointSize;
    USHORT fsType;
    USHORT fsDefn;
    USHORT fsSelection;
    USHORT fsCapabilities;
    LONG   lSubscriptXSize;
    LONG   lSubscriptYSize;
    LONG   lSubscriptXOffset;
    LONG   lSubscriptYOffset;
    LONG   lSuperscriptXSize;
    LONG   lSuperscriptYSize;
    LONG   lSuperscriptXOffset;
    LONG   lSuperscriptYOffset;
    LONG   lUnderscoreSize;
    LONG   lUnderscorePosition;
    LONG   lStrikeoutSize;
    LONG   lStrikeoutPosition;
    SHORT  sKerningPairs;
    SHORT  sFamilyClass;
    LONG   lMatch;
    LONG   FamilyNameAtom;
    LONG   FaceNameAtom;
    PANOSE panose;
} FONTMETRICS, *PFONTMETRICS;
LONG APIENTRY GpiCreateLogFont(HPS hps, PSTR8 pName, LONG lLcid, PFATTRS pfatAttrs);
BOOL APIENTRY GpiDeleteSetId(HPS hps, LONG lLcid);
BOOL APIENTRY GpiSetCharSet(HPS hps, LONG llcid);
LONG APIENTRY GpiQueryCharSet(HPS hps);
BOOL APIENTRY GpiSetCharBox(HPS hps, PSIZEF psizfxBox);
BOOL APIENTRY GpiQueryCharBox(HPS hps, PSIZEF psizfxSize);
BOOL APIENTRY GpiSetCharAngle(HPS hps, PGRADIENTL pgradlAngle);
BOOL APIENTRY GpiQueryFontMetrics(HPS hps, LONG lMetricsLength, PFONTMETRICS pfmMetrics);
LONG APIENTRY GpiQueryFonts(HPS hps, ULONG flOptions, PCSZ pszFacename,
                            PLONG plReqFonts, LONG lMetricsLength,
                            PFONTMETRICS afmMetrics);
BOOL APIENTRY GpiQueryTextBox(HPS hps, LONG lCount1, PCH pchString, LONG lCount2,
                              PPOINTL aptlPoints);
LONG APIENTRY GpiCharStringPos(HPS hps, PRECTL prclRect, ULONG flOptions, LONG lCount,
                               PCH pchString, PLONG alAdx);
LONG APIENTRY GpiCharStringPosAt(HPS hps, PPOINTL pptlStart, PRECTL prclRect,
                                 ULONG flOptions, LONG lCount, PCH pchString,
                                 PLONG alAdx);
BOOL APIENTRY GpiSetTextAlignment(HPS hps, LONG lHoriz, LONG lVert);
#define TA_NORMAL_HORIZ 0x0001L
#define TA_LEFT         0x0002L
#define TA_CENTER       0x0003L
#define TA_RIGHT        0x0004L
#define TA_STANDARD_HORIZ 0x0005L
#define TA_NORMAL_VERT  0x0100L
#define TA_TOP          0x0200L
#define TA_HALF         0x0300L
#define TA_BASE         0x0400L
#define TA_BOTTOM       0x0500L
#define TA_STANDARD_VERT 0x0600L

/* Bitmaps */
#define ROP_SRCCOPY     0x00CCL
#define ROP_SRCPAINT    0x00EEL
#define ROP_SRCAND      0x0088L
#define ROP_SRCINVERT   0x0066L
#define ROP_SRCERASE    0x0044L
#define ROP_NOTSRCCOPY  0x0033L
#define ROP_NOTSRCERASE 0x0011L
#define ROP_MERGECOPY   0x00C0L
#define ROP_MERGEPAINT  0x00BBL
#define ROP_PATCOPY     0x00F0L
#define ROP_PATPAINT    0x00FBL
#define ROP_PATINVERT   0x005AL
#define ROP_DSTINVERT   0x0055L
#define ROP_ZERO        0x0000L
#define ROP_ONE         0x00FFL
#define BBO_OR     0L
#define BBO_AND    1L
#define BBO_IGNORE 2L
#define BBO_PAL_COLORS 4L
#define BBO_NO_COLOR_INFO 8L
#define CBM_INIT 0x0004L
#define BCA_UNCOMP  0L
#define BCA_HUFFMAN1D 3L
#define BCA_RLE4    2L
#define BCA_RLE8    1L
#define BCA_RLE24   4L
typedef struct _BITMAPINFOHEADER2 {
    ULONG  cbFix;
    ULONG  cx;
    ULONG  cy;
    USHORT cPlanes;
    USHORT cBitCount;
    ULONG  ulCompression;
    ULONG  cbImage;
    ULONG  cxResolution;
    ULONG  cyResolution;
    ULONG  cclrUsed;
    ULONG  cclrImportant;
    USHORT usUnits;
    USHORT usReserved;
    USHORT usRecording;
    USHORT usRendering;
    ULONG  cSize1;
    ULONG  cSize2;
    ULONG  ulColorEncoding;
    ULONG  ulIdentifier;
} BITMAPINFOHEADER2, *PBITMAPINFOHEADER2;
typedef struct _RGB2 {
    BYTE bBlue;
    BYTE bGreen;
    BYTE bRed;
    BYTE fcOptions;
} RGB2, *PRGB2;
typedef struct _BITMAPINFO2 {
    ULONG  cbFix;
    ULONG  cx;
    ULONG  cy;
    USHORT cPlanes;
    USHORT cBitCount;
    ULONG  ulCompression;
    ULONG  cbImage;
    ULONG  cxResolution;
    ULONG  cyResolution;
    ULONG  cclrUsed;
    ULONG  cclrImportant;
    USHORT usUnits;
    USHORT usReserved;
    USHORT usRecording;
    USHORT usRendering;
    ULONG  cSize1;
    ULONG  cSize2;
    ULONG  ulColorEncoding;
    ULONG  ulIdentifier;
    RGB2   argbColor[1];
} BITMAPINFO2, *PBITMAPINFO2;
HBITMAP APIENTRY GpiLoadBitmap(HPS hps, HMODULE Resource, ULONG idBitmap, LONG lWidth,
                               LONG lHeight);
BOOL    APIENTRY GpiDeleteBitmap(HBITMAP hbm);
HBITMAP APIENTRY GpiSetBitmap(HPS hps, HBITMAP hbm);
HBITMAP APIENTRY GpiCreateBitmap(HPS hps, PBITMAPINFOHEADER2 pbmpNew, ULONG flOptions,
                                 PBYTE pbInitData, PBITMAPINFO2 pbmiInfoTable);
LONG    APIENTRY GpiBitBlt(HPS hpsTarget, HPS hpsSource, LONG lCount, PPOINTL aptlPoints,
                           LONG lRop, ULONG flOptions);
LONG    APIENTRY GpiWCBitBlt(HPS hpsTarget, HBITMAP hbmSource, LONG lCount,
                             PPOINTL aptlPoints, LONG lRop, ULONG flOptions);
LONG    APIENTRY GpiQueryBitmapBits(HPS hps, LONG lScanStart, LONG lScans,
                                    PBYTE pbBuffer, PBITMAPINFO2 pbmiInfoTable);
LONG    APIENTRY GpiSetBitmapBits(HPS hps, LONG lScanStart, LONG lScans,
                                  PBYTE pbBuffer, PBITMAPINFO2 pbmiInfoTable);
BOOL    APIENTRY GpiQueryBitmapInfoHeader(HBITMAP hbm, PBITMAPINFOHEADER2 pbmpData);

/* Regions */
#ifndef __PHRGN_DEFINED
#define __PHRGN_DEFINED
typedef HRGN *PHRGN;
#endif
#define CRGN_OR    1L
#define CRGN_COPY  2L
#define CRGN_XOR   4L
#define CRGN_AND   6L
#define CRGN_DIFF  7L
#define RGN_ERROR   0L
#define RGN_NULL    1L
#define RGN_RECT    2L
#define RGN_COMPLEX 3L
#define PRGN_ERROR   0L
#define PRGN_OUTSIDE 1L
#define PRGN_INSIDE  2L
#define RRGN_ERROR   0L
#define RRGN_OUTSIDE 1L
#define RRGN_PARTIAL 2L
#define RRGN_INSIDE  3L
#define EQRGN_ERROR    0L
#define EQRGN_NOTEQUAL 1L
#define EQRGN_EQUAL    2L
#define RECTDIR_LFRT_TOPBOT 1L
#define RECTDIR_RTLF_TOPBOT 2L
#define RECTDIR_LFRT_BOTTOP 3L
#define RECTDIR_RTLF_BOTTOP 4L
typedef struct _RGNRECT {
    ULONG ircStart;
    ULONG crc;
    ULONG crcReturned;
    ULONG ulDirection;
} RGNRECT, *PRGNRECT;
HRGN APIENTRY GpiCreateRegion(HPS hps, LONG lCount, PRECTL arclRectangles);
BOOL APIENTRY GpiDestroyRegion(HPS hps, HRGN hrgn);
LONG APIENTRY GpiCombineRegion(HPS hps, HRGN hrgnDest, HRGN hrgnSrc1,
                               HRGN hrgnSrc2, LONG lMode);
LONG APIENTRY GpiEqualRegion(HPS hps, HRGN hrgnSrc1, HRGN hrgnSrc2);
BOOL APIENTRY GpiOffsetRegion(HPS hps, HRGN hrgn, PPOINTL pptlOffset);
LONG APIENTRY GpiPaintRegion(HPS hps, HRGN hrgn);
LONG APIENTRY GpiFrameRegion(HPS hps, HRGN hrgn, PSIZEL thickness);
LONG APIENTRY GpiPtInRegion(HPS hps, HRGN hrgn, PPOINTL pptlPoint);
LONG APIENTRY GpiRectInRegion(HPS hps, HRGN hrgn, PRECTL prclRect);
LONG APIENTRY GpiQueryRegionBox(HPS hps, HRGN hrgn, PRECTL prclBound);
BOOL APIENTRY GpiQueryRegionRects(HPS hps, HRGN hrgn, PRECTL prclBound,
                                  PRGNRECT prgnrcControl, PRECTL prclRect);
BOOL APIENTRY GpiSetRegion(HPS hps, HRGN hrgn, LONG lcount, PRECTL arclRectangles);
HRGN APIENTRY GpiPathToRegion(HPS hps, LONG lPath, LONG lOptions);

/* Clipping regions and paths, and the visible area */
#define SCP_ALTERNATE 0L
#define SCP_WINDING   2L
#define SCP_AND       4L
#define SCP_RESET     0L
#define SCP_INCL      0L
#define SCP_EXCL      8L
#define PVIS_ERROR     0L
#define PVIS_INVISIBLE 1L
#define PVIS_VISIBLE   2L
#define RVIS_ERROR     0L
#define RVIS_INVISIBLE 1L
#define RVIS_PARTIAL   2L
#define RVIS_VISIBLE   3L
LONG APIENTRY GpiSetClipRegion(HPS hps, HRGN hrgn, PHRGN phrgnOld);
HRGN APIENTRY GpiQueryClipRegion(HPS hps);
LONG APIENTRY GpiQueryClipBox(HPS hps, PRECTL prclBound);
LONG APIENTRY GpiOffsetClipRegion(HPS hps, PPOINTL pptlPoint);
BOOL APIENTRY GpiSetClipPath(HPS hps, LONG lPath, LONG lOptions);
LONG APIENTRY GpiPtVisible(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiRectVisible(HPS hps, PRECTL prclRectangle);
BOOL APIENTRY GpiSetGraphicsField(HPS hps, PRECTL prclField);
BOOL APIENTRY GpiQueryGraphicsField(HPS hps, PRECTL prclField);
BOOL APIENTRY GpiSetViewingLimits(HPS hps, PRECTL prclLimits);
BOOL APIENTRY GpiQueryViewingLimits(HPS hps, PRECTL prclLimits);
BOOL APIENTRY GpiSetPageViewport(HPS hps, PRECTL prclViewport);
BOOL APIENTRY GpiQueryPageViewport(HPS hps, PRECTL prclViewport);

/* Transforms */
typedef struct _MATRIXLF {
    FIXED fxM11;
    FIXED fxM12;
    LONG  lM13;
    FIXED fxM21;
    FIXED fxM22;
    LONG  lM23;
    LONG  lM31;
    LONG  lM32;
    LONG  lM33;
} MATRIXLF, *PMATRIXLF;
#define TRANSFORM_REPLACE 0L
#define TRANSFORM_ADD     1L
#define TRANSFORM_PREEMPT 2L
#define CVTC_WORLD       1L
#define CVTC_MODEL       2L
#define CVTC_DEFAULTPAGE 3L
#define CVTC_PAGE        4L
#define CVTC_DEVICE      5L
BOOL APIENTRY GpiSetModelTransformMatrix(HPS hps, LONG lCount, PMATRIXLF pmatlfArray,
                                         LONG lOptions);
BOOL APIENTRY GpiQueryModelTransformMatrix(HPS hps, LONG lCount,
                                           PMATRIXLF pmatlfArray);
BOOL APIENTRY GpiSetDefaultViewMatrix(HPS hps, LONG lCount, PMATRIXLF pmatlfarray,
                                      LONG lOptions);
BOOL APIENTRY GpiQueryDefaultViewMatrix(HPS hps, LONG lCount, PMATRIXLF pmatlfArray);
BOOL APIENTRY GpiSetViewingTransformMatrix(HPS hps, LONG lCount,
                                           PMATRIXLF pmatlfArray, LONG lOptions);
BOOL APIENTRY GpiQueryViewingTransformMatrix(HPS hps, LONG lCount,
                                             PMATRIXLF pmatlfArray);
BOOL APIENTRY GpiSetSegmentTransformMatrix(HPS hps, LONG lSegid, LONG lCount,
                                           PMATRIXLF pmatlfArray, LONG lOptions);
BOOL APIENTRY GpiQuerySegmentTransformMatrix(HPS hps, LONG lSegid, LONG lCount,
                                             PMATRIXLF pmatlfArray);
BOOL APIENTRY GpiConvert(HPS hps, LONG lSrc, LONG lTarg, LONG lCount,
                         PPOINTL aptlPoints);
BOOL APIENTRY GpiConvertWithMatrix(HPS hps, LONG lCountp, PPOINTL aptlPoints,
                                   LONG lCount, PMATRIXLF pmatlfArray);
BOOL APIENTRY GpiTranslate(HPS hps, PMATRIXLF pmatlfArray, LONG lOptions,
                           PPOINTL pptlTranslation);
BOOL APIENTRY GpiScale(HPS hps, PMATRIXLF pmatlfArray, LONG lOptions,
                       PFIXED afxScale, PPOINTL pptlCenter);
BOOL APIENTRY GpiRotate(HPS hps, PMATRIXLF pmatlfArray, LONG lOptions,
                        FIXED fxAngle, PPOINTL pptlCenter);
BOOL APIENTRY GpiSetDefViewingLimits(HPS hps, PRECTL prclLimits);
BOOL APIENTRY GpiQueryDefViewingLimits(HPS hps, PRECTL prclLimits);
BOOL APIENTRY GpiSetDefArcParams(HPS hps, PARCPARAMS parcpArcParams);
BOOL APIENTRY GpiQueryDefArcParams(HPS hps, PARCPARAMS parcpArcParams);

/* Line, marker, pattern and character attributes */
#define LINEEND_DEFAULT  0L
#define LINEEND_FLAT     1L
#define LINEEND_SQUARE   2L
#define LINEEND_ROUND    3L
#define LINEJOIN_DEFAULT 0L
#define LINEJOIN_BEVEL   1L
#define LINEJOIN_ROUND   2L
#define LINEJOIN_MITRE   3L
BOOL  APIENTRY GpiSetLineEnd(HPS hps, LONG lLineEnd);
LONG  APIENTRY GpiQueryLineEnd(HPS hps);
BOOL  APIENTRY GpiSetLineJoin(HPS hps, LONG lLineJoin);
LONG  APIENTRY GpiQueryLineJoin(HPS hps);
FIXED APIENTRY GpiQueryLineWidth(HPS hps);
LONG  APIENTRY GpiQueryLineWidthGeom(HPS hps);
LONG  APIENTRY GpiQueryMarker(HPS hps);
BOOL  APIENTRY GpiSetMarkerBox(HPS hps, PSIZEF psizfxBox);
BOOL  APIENTRY GpiQueryMarkerBox(HPS hps, PSIZEF psizfxBox);
BOOL  APIENTRY GpiSetMarkerSet(HPS hps, LONG lSet);
LONG  APIENTRY GpiQueryMarkerSet(HPS hps);
BOOL  APIENTRY GpiSetPatternSet(HPS hps, LONG lSet);
LONG  APIENTRY GpiQueryPatternSet(HPS hps);
BOOL  APIENTRY GpiSetPatternRefPoint(HPS hps, PPOINTL pptlRefPoint);
BOOL  APIENTRY GpiQueryPatternRefPoint(HPS hps, PPOINTL pptlRefPoint);
LONG  APIENTRY GpiPolyFilletSharp(HPS hps, LONG lCount, PPOINTL aptlPoints,
                                  PFIXED afxPoints);
#define CHDIRN_DEFAULT    0L
#define CHDIRN_LEFTRIGHT  1L
#define CHDIRN_TOPBOTTOM  2L
#define CHDIRN_RIGHTLEFT  3L
#define CHDIRN_BOTTOMTOP  4L
#define CM_DEFAULT 0L
#define CM_MODE1   1L
#define CM_MODE2   2L
#define CM_MODE3   3L
BOOL  APIENTRY GpiSetCharDirection(HPS hps, LONG lDirection);
LONG  APIENTRY GpiQueryCharDirection(HPS hps);
BOOL  APIENTRY GpiSetCharMode(HPS hps, LONG lMode);
LONG  APIENTRY GpiQueryCharMode(HPS hps);
BOOL  APIENTRY GpiSetCharShear(HPS hps, PPOINTL pptlAngle);
BOOL  APIENTRY GpiQueryCharShear(HPS hps, PPOINTL pptlShear);
BOOL  APIENTRY GpiQueryCharAngle(HPS hps, PGRADIENTL pgradlAngle);
BOOL  APIENTRY GpiQueryDefCharBox(HPS hps, PSIZEL psizlSize);
BOOL  APIENTRY GpiSetCharExtra(HPS hps, FIXED Extra);
BOOL  APIENTRY GpiQueryCharExtra(HPS hps, PFIXED Extra);
BOOL  APIENTRY GpiSetCharBreakExtra(HPS hps, FIXED BreakExtra);
BOOL  APIENTRY GpiQueryCharBreakExtra(HPS hps, PFIXED BreakExtra);
BOOL  APIENTRY GpiSetCp(HPS hps, ULONG ulCodePage);
ULONG APIENTRY GpiQueryCp(HPS hps);
BOOL  APIENTRY GpiQueryCharStringPos(HPS hps, ULONG flOptions, LONG lCount,
                                     PCH pchString, PLONG alXincrements,
                                     PPOINTL aptlPositions);
BOOL  APIENTRY GpiQueryCharStringPosAt(HPS hps, PPOINTL pptlStart, ULONG flOptions,
                                       LONG lCount, PCH pchString,
                                       PLONG alXincrements, PPOINTL aptlPositions);
BOOL  APIENTRY GpiQueryWidthTable(HPS hps, LONG lFirstChar, LONG lCount,
                                  PLONG alData);
typedef struct _KERNINGPAIRS {
    SHORT sFirstChar;
    SHORT sSecondChar;
    LONG  lKerningAmount;
} KERNINGPAIRS, *PKERNINGPAIRS;
LONG  APIENTRY GpiQueryKerningPairs(HPS hps, LONG lCount, PKERNINGPAIRS akrnprData);
BOOL  APIENTRY GpiQueryLogicalFont(HPS hps, LONG lcid, PSTR8 name, PFATTRS pfat,
                                   LONG lLength);
LONG  APIENTRY GpiQueryNumberSetIds(HPS hps);
BOOL  APIENTRY GpiQuerySetIds(HPS hps, LONG lCount, PLONG alTypes, PSTR8 aNames,
                              PLONG allcids);
BOOL  APIENTRY GpiLoadFonts(HAB hab, PCSZ pszFilename);
BOOL  APIENTRY GpiUnloadFonts(HAB hab, PCSZ pszFilename);
BOOL  APIENTRY GpiLoadPublicFonts(HAB hab, PCSZ pszFilename);
BOOL  APIENTRY GpiUnloadPublicFonts(HAB hab, PCSZ pszFilename);
#define QFA_PUBLIC  1L
#define QFA_PRIVATE 2L
ULONG APIENTRY GpiQueryFontAction(HAB anchor, ULONG options);

/* The attribute stack, tags and the drawing state */
#define AM_ERROR      (-1L)
#define AM_PRESERVE   0L
#define AM_NOPRESERVE 1L
BOOL APIENTRY GpiSetAttrMode(HPS hps, LONG lMode);
LONG APIENTRY GpiQueryAttrMode(HPS hps);
BOOL APIENTRY GpiPop(HPS hps, LONG lCount);
BOOL APIENTRY GpiSetTag(HPS hps, LONG lTag);
BOOL APIENTRY GpiQueryTag(HPS hps, PLONG plTag);
BOOL APIENTRY GpiSetDefTag(HPS hps, LONG lTag);
BOOL APIENTRY GpiQueryDefTag(HPS hps, PLONG plTag);
#define DM_ERROR         0L
#define DM_DRAW          1L
#define DM_RETAIN        2L
#define DM_DRAWANDRETAIN 3L
#define DCTL_ERASE     1L
#define DCTL_DISPLAY   2L
#define DCTL_BOUNDARY  3L
#define DCTL_DYNAMIC   4L
#define DCTL_CORRELATE 5L
#define DCTL_ERROR     (-1L)
#define DCTL_OFF       0L
#define DCTL_ON        1L
BOOL APIENTRY GpiSetDrawingMode(HPS hps, LONG lMode);
LONG APIENTRY GpiQueryDrawingMode(HPS hps);
BOOL APIENTRY GpiSetDrawControl(HPS hps, LONG lControl, LONG lValue);
LONG APIENTRY GpiQueryDrawControl(HPS hps, LONG lControl);
BOOL APIENTRY GpiSetStopDraw(HPS hps, LONG lValue);
LONG APIENTRY GpiQueryStopDraw(HPS hps);
BOOL APIENTRY GpiResetBoundaryData(HPS hps);
BOOL APIENTRY GpiQueryBoundaryData(HPS hps, PRECTL prclBoundary);
BOOL APIENTRY GpiSetPS(HPS hps, PSIZEL psizlsize, ULONG flOptions);
ULONG APIENTRY GpiQueryPS(HPS hps, PSIZEL psizlSize);
LONG APIENTRY GpiComment(HPS hps, LONG lLength, PBYTE pbData);

/* Retained segments and elements */
#define ATTR_ERROR           (-1L)
#define ATTR_DETECTABLE      1L
#define ATTR_VISIBLE         2L
#define ATTR_CHAINED         6L
#define ATTR_DYNAMIC         8L
#define ATTR_FASTCHAIN       9L
#define ATTR_PROP_DETECTABLE 10L
#define ATTR_PROP_VISIBLE    11L
#define ATTR_OFF             0L
#define ATTR_ON              1L
BOOL APIENTRY GpiOpenSegment(HPS hps, LONG lSegment);
BOOL APIENTRY GpiCloseSegment(HPS hps);
BOOL APIENTRY GpiDeleteSegment(HPS hps, LONG lSegid);
BOOL APIENTRY GpiDeleteSegments(HPS hps, LONG lFirstSegment, LONG lLastSegment);
BOOL APIENTRY GpiDrawSegment(HPS hps, LONG lSegment);
BOOL APIENTRY GpiDrawChain(HPS hps);
BOOL APIENTRY GpiDrawFrom(HPS hps, LONG lFirstSegment, LONG lLastSegment);
BOOL APIENTRY GpiDrawDynamics(HPS hps);
BOOL APIENTRY GpiRemoveDynamics(HPS hps, LONG lFirstSegid, LONG lLastSegid);
BOOL APIENTRY GpiSetInitialSegmentAttrs(HPS hps, LONG lAttribute, LONG lValue);
LONG APIENTRY GpiQueryInitialSegmentAttrs(HPS hps, LONG lAttribute);
BOOL APIENTRY GpiSetSegmentAttrs(HPS hps, LONG lSegid, LONG lAttribute, LONG lValue);
LONG APIENTRY GpiQuerySegmentAttrs(HPS hps, LONG lSegid, LONG lAttribute);
BOOL APIENTRY GpiLabel(HPS hps, LONG lLabel);
BOOL APIENTRY GpiBeginElement(HPS hps, LONG lType, PCSZ pszDesc);
BOOL APIENTRY GpiEndElement(HPS hps);
LONG APIENTRY GpiElement(HPS hps, LONG lType, PCSZ pszDesc, LONG lLength,
                         PBYTE pbData);
BOOL APIENTRY GpiSetElementPointer(HPS hps, LONG lElement);
LONG APIENTRY GpiQueryElementPointer(HPS hps);
BOOL APIENTRY GpiOffsetElementPointer(HPS hps, LONG loffset);
BOOL APIENTRY GpiSetElementPointerAtLabel(HPS hps, LONG lLabel);
BOOL APIENTRY GpiDeleteElement(HPS hps);
BOOL APIENTRY GpiDeleteElementRange(HPS hps, LONG lFirstElement, LONG lLastElement);
BOOL APIENTRY GpiDeleteElementsBetweenLabels(HPS hps, LONG lFirstLabel,
                                             LONG lLastLabel);
BOOL APIENTRY GpiSetEditMode(HPS hps, LONG lMode);
LONG APIENTRY GpiQueryEditMode(HPS hps);

/* Colors and palettes */
typedef LHANDLE HPAL, *PHPAL;
#define PC_RESERVED   0x01
#define PC_EXPLICIT   0x02
#define PC_NOCOLLAPSE 0x04
LONG APIENTRY GpiQueryNearestColor(HPS hps, ULONG flOptions, LONG lRgbIn);
LONG APIENTRY GpiQueryRealColors(HPS hps, ULONG flOptions, LONG lStart, LONG lCount,
                                 PLONG alColors);
BOOL APIENTRY GpiQueryColorData(HPS hps, LONG lCount, PLONG alArray);
LONG APIENTRY GpiQueryLogColorTable(HPS hps, ULONG flOptions, LONG lStart,
                                    LONG lCount, PLONG alArray);
HPAL APIENTRY GpiCreatePalette(HAB hab, ULONG flOptions, ULONG ulFormat,
                               ULONG ulCount, PULONG aulTable);
BOOL APIENTRY GpiDeletePalette(HPAL hpal);
HPAL APIENTRY GpiSelectPalette(HPS hps, HPAL hpal);
HPAL APIENTRY GpiQueryPalette(HPS hps);
BOOL APIENTRY GpiAnimatePalette(HPAL hpal, ULONG ulFormat, ULONG ulStart,
                                ULONG ulCount, PULONG aulTable);
BOOL APIENTRY GpiSetPaletteEntries(HPAL hpal, ULONG ulFormat, ULONG ulStart,
                                   ULONG ulCount, PULONG aulTable);
LONG APIENTRY GpiQueryPaletteInfo(HPAL hpal, HPS hps, ULONG flOptions, ULONG ulStart,
                                  ULONG ulCount, PULONG aulArray);
LONG APIENTRY GpiQueryNearestPaletteIndex(HPAL hpal, ULONG color);
BOOL APIENTRY GpiResizePalette(HPAL pal, ULONG newsize);

/* Metafiles */
HMF  APIENTRY GpiLoadMetaFile(HAB hab, PCSZ pszFilename);
BOOL APIENTRY GpiSaveMetaFile(HMF hmf, PCSZ pszFilename);
BOOL APIENTRY GpiDeleteMetaFile(HMF hmf);
HMF  APIENTRY GpiCopyMetaFile(HMF hmf);
LONG APIENTRY GpiQueryMetaFileLength(HMF hmf);
BOOL APIENTRY GpiQueryMetaFileBits(HMF hmf, LONG lOffset, LONG lLength,
                                   PBYTE pbData);
BOOL APIENTRY GpiSetMetaFileBits(HMF hmf, LONG lOffset, LONG lLength, PBYTE pbBuffer);
LONG APIENTRY GpiPlayMetaFile(HPS hps, HMF hmf, LONG lCount1, PLONG alOptarray,
                              PLONG plSegCount, LONG lCount2, PSZ pszDesc);

/* More bitmap calls */
#define FF_BOUNDARY 0L
#define FF_SURFACE  1L
BOOL    APIENTRY GpiQueryBitmapDimension(HBITMAP hbm, PSIZEL psizlBitmapDimension);
BOOL    APIENTRY GpiSetBitmapDimension(HBITMAP hbm, PSIZEL psizlBitmapDimension);
HBITMAP APIENTRY GpiQueryBitmapHandle(HPS hps, LONG lLcid);
BOOL    APIENTRY GpiSetBitmapId(HPS hps, HBITMAP hbm, LONG lLcid);
BOOL    APIENTRY GpiQueryDeviceBitmapFormats(HPS hps, LONG lCount, PLONG alArray);
LONG    APIENTRY GpiFloodFill(HPS hps, LONG lOptions, LONG lColor);
LONG    APIENTRY GpiDrawBits(HPS hps, PVOID pBits, PBITMAPINFO2 pbmiInfoTable,
                             LONG lCount, PPOINTL aptlPoints, LONG lRop,
                             ULONG flOptions);

/* More device calls */
typedef CHAR STR16[16], *PSTR16;
typedef CHAR STR32[32], *PSTR32;
typedef CHAR STR64[64], *PSTR64;
typedef struct _DRIVDATA {
    LONG cb;
    LONG lVersion;
    CHAR szDeviceName[32];
    CHAR abGeneralData[1];
} DRIVDATA, *PDRIVDATA;
typedef struct _HCINFO {
    CHAR szFormname[32];
    LONG cx;
    LONG cy;
    LONG xLeftClip;
    LONG yBottomClip;
    LONG xRightClip;
    LONG yTopClip;
    LONG xPels;
    LONG yPels;
    LONG flAttributes;
} HCINFO, *PHCINFO;
#define DEVESC_ERROR       (-1L)
#define DEVESC_NOTIMPLEMENTED 0L
#define DEVESC_QUERYESCSUPPORT 0L
#define DEVESC_STARTDOC    8150L
#define DEVESC_ENDDOC      8151L
#define DEVESC_NEXTBAND    8152L
#define DEVESC_ABORTDOC    8153L
#define DEVESC_NEWFRAME    16300L
#define DPDM_POSTJOBPROP   0L
#define DPDM_CHANGEPROP    1L
#define DPDM_QUERYJOBPROP  2L
LONG APIENTRY DevEscape(HDC hdc, LONG lCode, LONG lInCount, PBYTE pbInData,
                        PLONG plOutCount, PBYTE pbOutData);
LONG APIENTRY DevQueryHardcopyCaps(HDC hdc, LONG lStartForm, LONG lForms,
                                   PHCINFO phciHcInfo);
LONG APIENTRY DevPostDeviceModes(HAB hab, PDRIVDATA pdrivDriverData,
                                 PCSZ pszDriverName, PCSZ pszDeviceName,
                                 PCSZ pszName, ULONG flOptions);
BOOL APIENTRY DevQueryDeviceNames(HAB hab, PCSZ pszDriverName, PLONG pldn,
                                  PSTR32 aDeviceName, PSTR64 aDeviceDesc,
                                  PLONG pldt, PSTR16 aDataType);

/* Clipping */
LONG APIENTRY GpiIntersectClipRectangle(HPS hps, PRECTL prclRectangle);
LONG APIENTRY GpiExcludeClipRectangle(HPS hps, PRECTL prclRectangle);


/* ---- Attribute bundles, picking, segments and graphics data -------- */

/* GpiSetAttrs, GpiQueryAttrs: the primitive types. */
#define PRIM_LINE    1L
#define PRIM_CHAR    2L
#define PRIM_MARKER  3L
#define PRIM_AREA    4L
#define PRIM_IMAGE   5L

/* A bundle is a LINEBUNDLE, CHARBUNDLE, MARKERBUNDLE, AREABUNDLE or
   IMAGEBUNDLE. This file does not declare them. */
typedef PVOID PBUNDLE;

BOOL APIENTRY GpiSetAttrs(HPS hps, LONG lPrimType, ULONG flAttrMask,
                          ULONG flDefMask, PBUNDLE ppbunAttrs);
LONG APIENTRY GpiQueryAttrs(HPS hps, LONG lPrimType, ULONG flAttrMask,
                            PBUNDLE ppbunAttrs);
BOOL APIENTRY GpiSetDefAttrs(HPS hps, LONG lPrimType, ULONG flAttrMask,
                             PBUNDLE ppbunAttrs);
BOOL APIENTRY GpiQueryDefAttrs(HPS hps, LONG lPrimType, ULONG flAttrMask,
                               PBUNDLE ppbunAttrs);

/* Picking (correlation). */
#define PICKAP_DEFAULT  0L
#define PICKAP_REC      2L
#define PICKSEL_VISIBLE 0L
#define PICKSEL_ALL     1L

BOOL APIENTRY GpiSetPickApertureSize(HPS hps, LONG lOptions, PSIZEL psizlSize);
BOOL APIENTRY GpiQueryPickApertureSize(HPS hps, PSIZEL psizlSize);
BOOL APIENTRY GpiSetPickAperturePosition(HPS hps, PPOINTL pptlPick);
BOOL APIENTRY GpiQueryPickAperturePosition(HPS hps, PPOINTL pptlPoint);
LONG APIENTRY GpiCorrelateChain(HPS hps, LONG lType, PPOINTL pptlPick,
                                LONG lMaxHits, LONG lMaxDepth, PLONG pl2);
LONG APIENTRY GpiCorrelateFrom(HPS hps, LONG lFirstSegment, LONG lLastSegment,
                               LONG lType, PPOINTL pptlPick, LONG lMaxHits,
                               LONG lMaxDepth, PLONG plSegTag);
LONG APIENTRY GpiCorrelateSegment(HPS hps, LONG lSegment, LONG lType,
                                  PPOINTL pptlPick, LONG lMaxHits,
                                  LONG lMaxDepth, PLONG alSegTag);

/* Segments. */
#define LOWER_PRI  (-1L)
#define HIGHER_PRI 1L

LONG APIENTRY GpiQuerySegmentNames(HPS hps, LONG lFirstSegid, LONG lLastSegid,
                                   LONG lMax, PLONG alSegids);
BOOL APIENTRY GpiSetSegmentPriority(HPS hps, LONG lSegid, LONG lRefSegid,
                                    LONG lOrder);
LONG APIENTRY GpiQuerySegmentPriority(HPS hps, LONG lRefSegid, LONG lOrder);
BOOL APIENTRY GpiCallSegmentMatrix(HPS hps, LONG lSegment, LONG lCount,
                                   PMATRIXLF pmatlfArray, LONG lOptions);
LONG APIENTRY GpiErrorSegmentData(HPS hps, PLONG plSegment, PLONG plContext);
LONG APIENTRY GpiQueryElementType(HPS hps, PLONG plType, LONG lLength,
                                  PSZ pszData);
LONG APIENTRY GpiQueryElement(HPS hps, LONG lOff, LONG lMaxLength, PBYTE pbData);
BOOL APIENTRY GpiSuspendPlay(HPS hps);
BOOL APIENTRY GpiResumePlay(HPS hps);

/* Graphics orders. */
#define DFORM_NOCONV     0L
#define DFORM_S370SHORT  1L
#define DFORM_PCSHORT    2L
#define DFORM_PCLONG     4L

LONG APIENTRY GpiGetData(HPS hps, LONG lSegid, PLONG plOffset, LONG lFormat,
                         LONG lLength, PBYTE pbData);
LONG APIENTRY GpiPutData(HPS hps, LONG lFormat, PLONG plCount, PBYTE pbData);

/* An image: one bit for each pixel, in the current image colors. */
LONG APIENTRY GpiImage(HPS hps, LONG lFormat, PSIZEL psizlImageSize,
                       LONG lLength, PBYTE pbData);

/* The bitmap header of OS/2 1.x (12 bytes). */
typedef struct _BITMAPINFOHEADER {
    ULONG  cbFix;
    USHORT cx;
    USHORT cy;
    USHORT cPlanes;
    USHORT cBitCount;
} BITMAPINFOHEADER, *PBITMAPINFOHEADER;

BOOL APIENTRY GpiQueryBitmapParameters(HBITMAP hbm, PBITMAPINFOHEADER pbmpData);

/* GpiPolygons. */
#define POLYGON_NOBOUNDARY 0x0000L
#define POLYGON_BOUNDARY   0x0001L
#define POLYGON_ALTERNATE  0x0000L
#define POLYGON_WINDING    0x0002L
#define POLYGON_INCL       0x0000L
#define POLYGON_EXCL       0x0008L

typedef struct _POLYGON {
    ULONG   ulPoints;
    PPOINTL aPointl;
} POLYGON, *PPOLYGON;

LONG APIENTRY GpiPolygons(HPS hps, ULONG ulCount, PPOLYGON paplgn,
                          ULONG flOptions, ULONG flModel);
BOOL APIENTRY GpiQueryTextAlignment(HPS hps, PLONG plHoriz, PLONG plVert);
LONG APIENTRY GpiQueryTabbedTextExtent(HPS hps, LONG lCount, PCH pchString,
                                       LONG lTabCount, PULONG puTabStops);
LONG APIENTRY GpiTabbedCharStringAt(HPS hps, PPOINTL pPtStart, PRECTL prclRect,
                                    ULONG flOptions, LONG lCount, PCH pchString,
                                    LONG lTabCount, PULONG puTabStops,
                                    LONG lTabOrigin);

#ifdef __cplusplus
}
#endif

#endif /* __PMGPI_H */
