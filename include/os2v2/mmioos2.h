/*
 * mmioos2.h - the multimedia file I/O of MMIO.DLL for 32-bit OS/2
 * (MMPM/2, OS/2 Warp and later), for clang-retro (i386-pc-os2): open,
 * read, write and seek multimedia files through I/O procedures, RIFF
 * chunks, and the file formats that the installed I/O procedures know.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __MMIOOS2_H
#define __MMIOOS2_H

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _FOURCC_DEFINED
#define _FOURCC_DEFINED
/* A four-character code, such as 'WAVE' for a RIFF wave file. */
typedef ULONG FOURCC, *PFOURCC;
#endif

#ifndef mmioFOURCC
#define mmioFOURCC(c0, c1, c2, c3)                                  \
    ((ULONG)(BYTE)(c0) | ((ULONG)(BYTE)(c1) << 8) |                 \
     ((ULONG)(BYTE)(c2) << 16) | ((ULONG)(BYTE)(c3) << 24))
#endif

typedef LHANDLE HMMIO, *PHMMIO;

/* An I/O procedure: it gets the MMIOINFO of the file and a message. */
typedef LONG APIENTRY MMIOPROC(PVOID pmmioinfo, USHORT usMsg,
                               LONG lParam1, LONG lParam2);
typedef MMIOPROC *PMMIOPROC;

typedef struct _MMIOINFO {
    ULONG     ulFlags;
    FOURCC    fccIOProc;
    PMMIOPROC pIOProc;
    ULONG     ulErrorRet;
    LONG      cchBuffer;
    PCHAR     pchBuffer;
    PCHAR     pchNext;
    PCHAR     pchEndRead;
    PCHAR     pchEndWrite;
    LONG      lBufOffset;
    LONG      lDiskOffset;
    ULONG     aulInfo[4];
    LONG      lLogicalFilePos;
    ULONG     ulTranslate;
    FOURCC    fccChildIOProc;
    PVOID     pExtraInfoStruct;
    HMMIO     hmmio;
} MMIOINFO, *PMMIOINFO;

/* A RIFF chunk */
typedef struct _MMCKINFO {
    FOURCC ckid;
    ULONG  ckSize;
    FOURCC fccType;
    ULONG  ulDataOffset;
    ULONG  ulFlags;
} MMCKINFO, *PMMCKINFO;

/* The chunk IDs of RIFF files */
#define FOURCC_RIFF mmioFOURCC('R', 'I', 'F', 'F')
#define FOURCC_LIST mmioFOURCC('L', 'I', 'S', 'T')
#define FOURCC_MEM  mmioFOURCC('M', 'E', 'M', ' ')
#define FOURCC_DOS  mmioFOURCC('D', 'O', 'S', ' ')
#define FOURCC_BND  mmioFOURCC('B', 'N', 'D', ' ')
#define FOURCC_CF   mmioFOURCC('C', 'F', ' ', ' ')

/* mmioSeek: the origin */
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif

/* mmioOpen: the open flags */
#define MMIO_TRANSLATEDATA   0x00000001UL
#define MMIO_TRANSLATEHEADER 0x00000002UL
#define MMIO_READ            0x00000004UL
#define MMIO_WRITE           0x00000008UL
#define MMIO_READWRITE       0x00000010UL
#define MMIO_COMPAT          0x00000000UL
#define MMIO_EXCLUSIVE       0x00000020UL
#define MMIO_DENYWRITE       0x00000040UL
#define MMIO_DENYREAD        0x00000080UL
#define MMIO_DENYNONE        0x00000100UL
#define MMIO_CREATE          0x00000200UL
#define MMIO_DELETE          0x00000400UL
#define MMIO_USE_TEMP        0x00000800UL
#define MMIO_ALLOCBUF        0x00010000UL
#define MMIO_BUFSHARED       0x00020000UL

/* mmioInstallIOProc */
#define MMIO_INSTALLPROC     0x00000001UL
#define MMIO_REMOVEPROC      0x00000002UL
#define MMIO_FINDPROC        0x00000004UL
#define MMIO_PUBLICPROC      0x00000008UL

/* mmioDescend, mmioCreateChunk */
#define MMIO_FINDCHUNK       0x0010
#define MMIO_FINDRIFF        0x0020
#define MMIO_FINDLIST        0x0040
#define MMIO_CREATERIFF      0x0020
#define MMIO_CREATELIST      0x0040

/* mmioFlush, mmioAdvance */
#define MMIO_EMPTYBUF        0x0010

/* mmioStringToFOURCC */
#define MMIO_TOUPPER         0x0010

/* The messages to an I/O procedure */
#define MMIOM_START          0x0E00
#define MMIOM_OPEN           (MMIOM_START + 1)
#define MMIOM_CLOSE          (MMIOM_START + 2)
#define MMIOM_READ           (MMIOM_START + 3)
#define MMIOM_WRITE          (MMIOM_START + 4)
#define MMIOM_SEEK           (MMIOM_START + 5)
#define MMIOM_WRITEFLUSH     (MMIOM_START + 6)
#define MMIOM_GETFORMATNAME  (MMIOM_START + 7)
#define MMIOM_IDENTIFYFILE   (MMIOM_START + 8)
#define MMIOM_GETHEADER      (MMIOM_START + 9)
#define MMIOM_SETHEADER      (MMIOM_START + 10)
#define MMIOM_QUERYHEADERLENGTH (MMIOM_START + 11)
#define MMIOM_USER           0x0F00

/* The return codes */
#define MMIO_SUCCESS         0L
#define MMIO_WARNING         2L
#define MMIO_ERROR           (-1L)
#define MMIOERR_UNSUPPORTED_MESSAGE (-2L)

/* ---- Files and chunks ---------------------------------------------- */

HMMIO     APIENTRY mmioOpen(PCSZ pszFileName, PMMIOINFO pmmioinfo,
                            ULONG ulOpenFlags);
USHORT    APIENTRY mmioClose(HMMIO hmmio, USHORT usFlags);
LONG      APIENTRY mmioRead(HMMIO hmmio, PCHAR pchBuffer, LONG cBytes);
LONG      APIENTRY mmioWrite(HMMIO hmmio, PCHAR pchBuffer, LONG cBytes);
LONG      APIENTRY mmioSeek(HMMIO hmmio, LONG lOffset, LONG lOrigin);
USHORT    APIENTRY mmioFlush(HMMIO hmmio, USHORT usFlags);
USHORT    APIENTRY mmioAdvance(HMMIO hmmio, PMMIOINFO pmmioinfo,
                               USHORT usFlags);
USHORT    APIENTRY mmioGetInfo(HMMIO hmmio, PMMIOINFO pmmioinfo,
                               USHORT usFlags);
USHORT    APIENTRY mmioSetInfo(HMMIO hmmio, PMMIOINFO pmmioinfo,
                               USHORT usFlags);
USHORT    APIENTRY mmioSetBuffer(HMMIO hmmio, PCHAR pchBuffer, LONG cBytes,
                                 USHORT usFlags);
ULONG     APIENTRY mmioGetLastError(HMMIO hmmio);
LONG      APIENTRY mmioSendMessage(HMMIO hmmio, USHORT usMsg,
                                   LONG lParam1, LONG lParam2);
PMMIOPROC APIENTRY mmioInstallIOProc(FOURCC fccIOProc, PMMIOPROC pIOProc,
                                     ULONG ulFlags);
FOURCC    APIENTRY mmioStringToFOURCC(PCSZ pszString, USHORT usFlags);

/* The standard I/O procedures of MMIO.DLL: DOS files (FOURCC_DOS), memory
   files (FOURCC_MEM), compound files (FOURCC_CF) and bundle files
   (FOURCC_BND). Give one to mmioInstallIOProc, or call it from an I/O
   procedure of your own. */
#ifndef FOURCC_CF
#define FOURCC_CF   mmioFOURCC('C', 'F', ' ', ' ')
#endif
#ifndef FOURCC_BND
#define FOURCC_BND  mmioFOURCC('B', 'N', 'D', ' ')
#endif
LONG APIENTRY DOSIOProc(PVOID pmmioinfo, USHORT usMsg, LONG lParam1, LONG lParam2);
LONG APIENTRY MEMIOProc(PVOID pmmioinfo, USHORT usMsg, LONG lParam1, LONG lParam2);
LONG APIENTRY CFIOProc(PVOID pmmioinfo, USHORT usMsg, LONG lParam1, LONG lParam2);
LONG APIENTRY BNDIOProc(PVOID pmmioinfo, USHORT usMsg, LONG lParam1, LONG lParam2);

USHORT APIENTRY mmioDescend(HMMIO hmmio, PMMCKINFO pckinfo,
                            PMMCKINFO pckinfoParent, USHORT usFlags);
USHORT APIENTRY mmioAscend(HMMIO hmmio, PMMCKINFO pckinfo, USHORT usFlags);
USHORT APIENTRY mmioCreateChunk(HMMIO hmmio, PMMCKINFO pckinfo,
                                USHORT usFlags);

/* ---- File formats (OS/2 Warp and later) ---------------------------- */

/* MMFORMATINFO.ulIOProcType */
#define MMIO_IOPROC_STORAGESYSTEM 0x00000001UL
#define MMIO_IOPROC_FILEFORMAT    0x00000002UL
#define MMIO_IOPROC_DATAFORMAT    0x00000004UL

/* MMFORMATINFO.ulMediaType */
#define MMIO_MEDIATYPE_IMAGE        0x00000001UL
#define MMIO_MEDIATYPE_AUDIO        0x00000002UL
#define MMIO_MEDIATYPE_MIDI         0x00000004UL
#define MMIO_MEDIATYPE_COMPOUND     0x00000008UL
#define MMIO_MEDIATYPE_OTHER        0x00000010UL
#define MMIO_MEDIATYPE_UNKNOWN      0x00000020UL
#define MMIO_MEDIATYPE_DIGITALVIDEO 0x00000040UL
#define MMIO_MEDIATYPE_ANIMATION    0x00000080UL
#define MMIO_MEDIATYPE_MOVIE        0x00000100UL

typedef struct _MMFORMATINFO {
    ULONG  ulStructLen;
    FOURCC fccIOProc;
    ULONG  ulIOProcType;
    ULONG  ulMediaType;
    ULONG  ulFlags;
    CHAR   szDefaultFormatExt[sizeof(FOURCC) + 1];
    ULONG  ulCodePage;
    ULONG  ulLanguage;
    LONG   lNameLength;
} MMFORMATINFO, *PMMFORMATINFO;

ULONG APIENTRY mmioQueryFormatCount(PMMFORMATINFO pmmformatinfo,
                                    PLONG plNumFormats, ULONG ulReserved,
                                    ULONG ulFlags);
ULONG APIENTRY mmioGetFormats(PMMFORMATINFO pmmformatinfo,
                              LONG lNumFormats, PVOID pFormatInfoList,
                              PLONG plFormatsRead, ULONG ulReserved,
                              ULONG ulFlags);
ULONG APIENTRY mmioGetFormatName(PMMFORMATINFO pmmformatinfo,
                                 PSZ pszFormatName, PLONG plBytesRead,
                                 ULONG ulReserved, ULONG ulFlags);
ULONG APIENTRY mmioIdentifyFile(PCSZ pszFileName, PMMIOINFO pmmioinfo,
                                PMMFORMATINFO pmmformatinfo,
                                PFOURCC pfccStorageSystem,
                                ULONG ulReserved, ULONG ulFlags);
ULONG APIENTRY mmioQueryHeaderLength(HMMIO hmmio, PLONG plHeaderLength,
                                     ULONG ulReserved, ULONG ulFlags);
ULONG APIENTRY mmioGetHeader(HMMIO hmmio, PVOID pHeader, LONG lHeaderLength,
                             PLONG plBytesRead, ULONG ulReserved,
                             ULONG ulFlags);
ULONG APIENTRY mmioSetHeader(HMMIO hmmio, PVOID pHeader, LONG lHeaderLength,
                             PLONG plBytesWritten, ULONG ulReserved,
                             ULONG ulFlags);
ULONG APIENTRY mmioQueryIOProcModuleHandle(PMMIOPROC pIOProc,
                                           PHMODULE phmodIOProc);

#ifdef __cplusplus
}
#endif

#endif /* __MMIOOS2_H */
