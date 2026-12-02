/*
 * dive.h - the Direct Interface Video Extensions (DIVE.DLL) for 32-bit
 * OS/2 (OS/2 Warp and later), for clang-retro (i386-pc-os2): fast blits
 * of image buffers to a window, with colour conversion and stretching,
 * and direct access to the frame buffer.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __DIVE_H
#define __DIVE_H

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _FOURCC_DEFINED
#define _FOURCC_DEFINED
/* A four-character code, such as 'LUT8' for 8-bit palette pixels. */
typedef ULONG FOURCC, *PFOURCC;
#endif

#ifndef mmioFOURCC
#define mmioFOURCC(c0, c1, c2, c3)                                  \
    ((ULONG)(BYTE)(c0) | ((ULONG)(BYTE)(c1) << 8) |                 \
     ((ULONG)(BYTE)(c2) << 16) | ((ULONG)(BYTE)(c3) << 24))
#endif

/* A DIVE instance. */
typedef ULONG HDIVE, *PHDIVE;

/* The colour formats */
#define FOURCC_SCRN 0UL
#define FOURCC_LUT8 mmioFOURCC('L', 'U', 'T', '8')
#define FOURCC_R565 mmioFOURCC('R', '5', '6', '5')
#define FOURCC_R555 mmioFOURCC('R', '5', '5', '5')
#define FOURCC_R664 mmioFOURCC('R', '6', '6', '4')
#define FOURCC_RGB3 mmioFOURCC('R', 'G', 'B', '3')
#define FOURCC_BGR3 mmioFOURCC('B', 'G', 'R', '3')
#define FOURCC_RGB4 mmioFOURCC('R', 'G', 'B', '4')
#define FOURCC_BGR4 mmioFOURCC('B', 'G', 'R', '4')
#define FOURCC_LUT4 mmioFOURCC('L', 'U', 'T', '4')
#define FOURCC_LT12 mmioFOURCC('L', 'T', '1', '2')
#define FOURCC_GREY mmioFOURCC('G', 'R', 'E', 'Y')
#define FOURCC_Y888 mmioFOURCC('Y', '8', '8', '8')
#define FOURCC_Y422 mmioFOURCC('Y', '4', '2', '2')
#define FOURCC_Y411 mmioFOURCC('Y', '4', '1', '1')
#define FOURCC_Y2X2 mmioFOURCC('Y', '2', 'X', '2')
#define FOURCC_Y4X4 mmioFOURCC('Y', '4', 'X', '4')
#define FOURCC_YUV9 mmioFOURCC('Y', 'U', 'V', '9')
#define FOURCC_YV12 mmioFOURCC('Y', 'V', '1', '2')

/* The buffer numbers of the screen */
#define DIVE_BUFFER_SCREEN          0
#define DIVE_BUFFER_GRAPHICS_PLANE  0
#define DIVE_BUFFER_ALTERNATE_PLANE 1

/* The return codes */
#define DIVE_SUCCESS                       0x00000000UL
#define DIVE_ERR_INVALID_INSTANCE          0x00001000UL
#define DIVE_ERR_SOURCE_FORMAT             0x00001001UL
#define DIVE_ERR_DESTINATION_FORMAT        0x00001002UL
#define DIVE_ERR_BLITTER_NOT_SETUP         0x00001003UL
#define DIVE_ERR_INSUFFICIENT_LENGTH       0x00001004UL
#define DIVE_ERR_TOO_MANY_INSTANCES        0x00001005UL
#define DIVE_ERR_NO_DIRECT_ACCESS          0x00001006UL
#define DIVE_ERR_NOT_BANK_SWITCHED         0x00001007UL
#define DIVE_ERR_INVALID_BANK_NUMBER       0x00001008UL
#define DIVE_ERR_FB_NOT_ACQUIRED           0x00001009UL
#define DIVE_ERR_FB_ALREADY_ACQUIRED       0x0000100aUL
#define DIVE_ERR_ACQUIRE_FAILED            0x0000100bUL
#define DIVE_ERR_BANK_SWITCH_FAILED        0x0000100cUL
#define DIVE_ERR_DEACQUIRE_FAILED          0x0000100dUL
#define DIVE_ERR_INVALID_PALETTE           0x0000100eUL
#define DIVE_ERR_INVALID_DESTINATION_RECTL 0x0000100fUL
#define DIVE_ERR_INVALID_BUFFER_NUMBER     0x00001010UL
#define DIVE_ERR_SSMDD_NOT_INSTALLED       0x00001011UL
#define DIVE_ERR_BUFFER_ALREADY_ACCESSED   0x00001012UL
#define DIVE_ERR_BUFFER_NOT_ACCESSED       0x00001013UL
#define DIVE_ERR_TOO_MANY_BUFFERS          0x00001014UL
#define DIVE_ERR_ALLOCATION_ERROR          0x00001015UL
#define DIVE_ERR_INVALID_LINESIZE          0x00001016UL
#define DIVE_ERR_FATAL_EXCEPTION           0x00001017UL
#define DIVE_ERR_INVALID_CONVERSION        0x00001018UL
#define DIVE_ERR_VSD_ERROR                 0x00001019UL
#define DIVE_ERR_COLOR_SUPPORT             0x0000101aUL
#define DIVE_ERR_OUT_OF_RANGE              0x0000101bUL
#define DIVE_WARN_NO_SIZE                  0x00001100UL

/* The capabilities of the display, from DiveQueryCaps */
typedef struct _DIVE_CAPS {
    ULONG  ulStructLen;
    ULONG  ulPlaneCount;
    BOOL   fScreenDirect;
    BOOL   fBankSwitched;
    ULONG  ulDepth;
    ULONG  ulHorizontalResolution;
    ULONG  ulVerticalResolution;
    ULONG  ulScanLineBytes;
    FOURCC fccColorEncoding;
    ULONG  ulApertureSize;
    ULONG  ulInputFormats;
    ULONG  ulOutputFormats;
    ULONG  ulFormatLength;
    PVOID  pFormatData;
} DIVE_CAPS, *PDIVE_CAPS;

/* How DiveBlitImage copies the source to the destination */
typedef struct _SETUP_BLITTER {
    ULONG  ulStructLen;
    ULONG  fInvert;
    FOURCC fccSrcColorFormat;
    ULONG  ulSrcWidth;
    ULONG  ulSrcHeight;
    ULONG  ulSrcPosX;
    ULONG  ulSrcPosY;
    ULONG  ulDitherType;
    FOURCC fccDstColorFormat;
    ULONG  ulDstWidth;
    ULONG  ulDstHeight;
    LONG   lDstPosX;
    LONG   lDstPosY;
    LONG   lScreenPosX;
    LONG   lScreenPosY;
    ULONG  ulNumDstRects;
    PRECTL pVisDstRects;
} SETUP_BLITTER, *PSETUP_BLITTER;

/* DiveSetTransparentBlitMode */
#define DIVE_TBM_NONE                     0x0
#define DIVE_TBM_EXCLUDE_SOURCE_VALUE     0x1
#define DIVE_TBM_EXCLUDE_SOURCE_RGB_RANGE 0x2
#define DIVE_TBM_INCLUDE_SOURCE_RGB_RANGE 0x3
#define DIVE_TBM_EXCLUDE_SOURCE_YUV_RANGE 0x4
#define DIVE_TBM_INCLUDE_SOURCE_YUV_RANGE 0x5

ULONG APIENTRY DiveQueryCaps(PDIVE_CAPS pDiveCaps, ULONG ulPlaneBufferNum);
ULONG APIENTRY DiveOpen(PHDIVE phDiveInst, BOOL fNonScreenInstance,
                        PVOID ppFrameBuffer);
ULONG APIENTRY DiveClose(HDIVE hDiveInst);
ULONG APIENTRY DiveSetupBlitter(HDIVE hDiveInst,
                                PSETUP_BLITTER pSetupBlitter);
ULONG APIENTRY DiveBlitImage(HDIVE hDiveInst, ULONG ulSrcBufNumber,
                             ULONG ulDstBufNumber);
ULONG APIENTRY DiveBlitImageLines(HDIVE hDiveInst, ULONG ulSrcBufNumber,
                                  ULONG ulDstBufNumber, PBYTE pbLineMask);
ULONG APIENTRY DiveAcquireFrameBuffer(HDIVE hDiveInst, PRECTL prectlDst);
ULONG APIENTRY DiveSwitchBank(HDIVE hDiveInst, ULONG ulBankNumber);
ULONG APIENTRY DiveDeacquireFrameBuffer(HDIVE hDiveInst);
ULONG APIENTRY DiveCalcFrameBufferAddress(HDIVE hDiveInst,
                                          PRECTL prectlDest,
                                          PBYTE *ppDestinationAddress,
                                          PULONG pulBankNumber,
                                          PULONG pulRemlinesInBank);
ULONG APIENTRY DiveAllocImageBuffer(HDIVE hDiveInst, PULONG pulBufferNumber,
                                    FOURCC fccColorSpace, ULONG ulWidth,
                                    ULONG ulHeight, ULONG ulLineSizeBytes,
                                    PBYTE pbImageBuffer);
ULONG APIENTRY DiveFreeImageBuffer(HDIVE hDiveInst, ULONG ulBufferNumber);
ULONG APIENTRY DiveBeginImageBufferAccess(HDIVE hDiveInst,
                                          ULONG ulBufferNumber,
                                          PBYTE *ppbImageBuffer,
                                          PULONG pulBufferScanLineBytes,
                                          PULONG pulBufferScanLines);
ULONG APIENTRY DiveEndImageBufferAccess(HDIVE hDiveInst,
                                        ULONG ulBufferNumber);
ULONG APIENTRY DiveSetDestinationPalette(HDIVE hDiveInst,
                                         ULONG ulStartIndex,
                                         ULONG ulNumEntries,
                                         PBYTE pbRGB2Entries);
ULONG APIENTRY DiveSetSourcePalette(HDIVE hDiveInst, ULONG ulStartIndex,
                                    ULONG ulNumEntries, PBYTE pbRGB2Entries);
ULONG APIENTRY DiveSetTransparentBlitMode(HDIVE hDiveInst,
                                          ULONG ulTransBlitMode,
                                          ULONG ulValue1, ULONG ulValue2);

#ifdef __cplusplus
}
#endif

#endif /* __DIVE_H */
