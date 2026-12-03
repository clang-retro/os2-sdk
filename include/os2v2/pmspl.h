/*
 * pmspl.h - the spooler of the 32-bit Presentation Manager (PMSPL), for
 * clang-retro (i386-pc-os2): the queue manager calls (SplQm), the
 * standard spool file calls (SplStd), the print device calls (Prt) and
 * the calls that control the queues, jobs and devices.
 *
 * The calls that enumerate or query take a level and a buffer. This file
 * does not declare the structures of the levels (PRQINFO3, PRJINFO2 and
 * the others).
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __PMSPL_H
#define __PMSPL_H

#include <os2def.h>
#include <pmgpi.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef LHANDLE HSPL;          /* a queue manager handle */
typedef LHANDLE HSTD;          /* a standard spool file */
typedef PDEVOPENDATA PQMOPENDATA;
typedef ULONG SPLERR;          /* 0, or an error code */

/* SplControlDevice. */
#define PRD_DELETE           0
#define PRD_PAUSE            1
#define PRD_CONT             2
#define PRD_RESTART          3

/* The queue manager. */
HSPL   APIENTRY SplQmOpen(PCSZ pszToken, LONG lCount, PQMOPENDATA pqmdopData);
BOOL   APIENTRY SplQmStartDoc(HSPL hspl, PCSZ pszDocName);
ULONG  APIENTRY SplQmEndDoc(HSPL hspl);
BOOL   APIENTRY SplQmWrite(HSPL hspl, LONG lCount, PVOID pData);
BOOL   APIENTRY SplQmAbort(HSPL hspl);
BOOL   APIENTRY SplQmAbortDoc(HSPL hspl);
BOOL   APIENTRY SplQmClose(HSPL hspl);
ULONG  APIENTRY SplMessageBox(PCSZ pszLogAddr, ULONG fErrInfo, ULONG fErrData,
                              PCSZ pszText, PCSZ pszCaption, ULONG idWindow,
                              ULONG fStyle);

/* The standard spool file of a device context (a metafile). */
BOOL   APIENTRY SplStdOpen(HDC hdc);
BOOL   APIENTRY SplStdClose(HDC hdc);
BOOL   APIENTRY SplStdStart(HDC hdc);
HSTD   APIENTRY SplStdStop(HDC hdc);
BOOL   APIENTRY SplStdDelete(HSTD hMetaFile);
BOOL   APIENTRY SplStdGetBits(HSTD hMetaFile, LONG offData, LONG cbData,
                              PCH pchData);
LONG   APIENTRY SplStdQueryLength(HSTD hMetaFile);

/* The print devices, with the arguments of DosOpen, DosWrite and
 * DosDevIOCtl. */
ULONG  APIENTRY PrtOpen(PCSZ pszDeviceName, PHFILE phDevice, PULONG pActionTaken,
                        ULONG cbFileSize, ULONG uFileAttr, ULONG openFlag,
                        ULONG openMode, ULONG reserved);
ULONG  APIENTRY PrtWrite(HFILE hDevice, PVOID pchData, ULONG cbData,
                         PULONG pcbWritten);
ULONG  APIENTRY PrtDevIOCtl(PVOID pData, PVOID pParms, ULONG uFunction,
                            ULONG uCategory, HFILE hDevice);
ULONG  APIENTRY PrtClose(HFILE hDevice);
ULONG  APIENTRY PrtAbort(HFILE hDevice);

/* The devices. A null pszComputerName is the local computer. */
SPLERR APIENTRY SplControlDevice(PCSZ pszComputerName, PCSZ pszPortName,
                                 ULONG ulControl);
SPLERR APIENTRY SplCreateDevice(PCSZ pszComputerName, ULONG ulLevel, PVOID pBuf,
                                ULONG cbBuf);
SPLERR APIENTRY SplDeleteDevice(PCSZ pszComputerName, PCSZ pszPrintDeviceName);
SPLERR APIENTRY SplQueryDevice(PCSZ pszComputerName, PCSZ pszPrintDeviceName,
                               ULONG ulLevel, PVOID pBuf, ULONG cbBuf,
                               PULONG pcbNeeded);
SPLERR APIENTRY SplSetDevice(PCSZ pszComputerName, PCSZ pszPrintDeviceName,
                             ULONG ulLevel, PVOID pBuf, ULONG cbBuf,
                             ULONG ulParmNum);
SPLERR APIENTRY SplEnumDevice(PCSZ pszComputerName, ULONG ulLevel, PVOID pBuf,
                              ULONG cbBuf, PULONG pcReturned, PULONG pcTotal,
                              PULONG pcbNeeded, PVOID pReserved);

/* The jobs. */
SPLERR APIENTRY SplReleaseJob(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulJob);
SPLERR APIENTRY SplHoldJob(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulJob);
SPLERR APIENTRY SplDeleteJob(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulJob);
SPLERR APIENTRY SplQueryJob(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulJob,
                            ULONG ulLevel, PVOID pBuf, ULONG cbBuf,
                            PULONG pcbNeeded);
SPLERR APIENTRY SplSetJob(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulJob,
                          ULONG ulLevel, PVOID pBuf, ULONG cbBuf, ULONG ulParmNum);
SPLERR APIENTRY SplEnumJob(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulLevel,
                           PVOID pBuf, ULONG cbBuf, PULONG pcReturned,
                           PULONG pcTotal, PULONG pcbNeeded, PVOID pReserved);
SPLERR APIENTRY SplCopyJob(PCSZ pszSrcComputerName, PCSZ pszSrcQueueName,
                           ULONG ulSrcJob, PCSZ pszTrgComputerName,
                           PCSZ pszTrgQueueName, PULONG pulTrgJob);

/* The queues. */
SPLERR APIENTRY SplCreateQueue(PCSZ pszComputerName, ULONG ulLevel, PVOID pBuf,
                               ULONG cbBuf);
SPLERR APIENTRY SplDeleteQueue(PCSZ pszComputerName, PCSZ pszQueueName);
SPLERR APIENTRY SplHoldQueue(PCSZ pszComputerName, PCSZ pszQueueName);
SPLERR APIENTRY SplReleaseQueue(PCSZ pszComputerName, PCSZ pszQueueName);
SPLERR APIENTRY SplPurgeQueue(PCSZ pszComputerName, PCSZ pszQueueName);
SPLERR APIENTRY SplQueryQueue(PCSZ pszComputerName, PCSZ pszQueueName,
                              ULONG ulLevel, PVOID pBuf, ULONG cbBuf,
                              PULONG pcbNeeded);
SPLERR APIENTRY SplSetQueue(PCSZ pszComputerName, PCSZ pszQueueName, ULONG ulLevel,
                            PVOID pBuf, ULONG cbBuf, ULONG ulParmNum);
SPLERR APIENTRY SplEnumQueue(PCSZ pszComputerName, ULONG ulLevel, PVOID pBuf,
                             ULONG cbBuf, PULONG pcReturned, PULONG pcTotal,
                             PULONG pcbNeeded, PVOID pReserved);

/* The drivers, queue processors, ports and printers. */
SPLERR APIENTRY SplEnumDriver(PCSZ pszComputerName, ULONG ulLevel, PVOID pBuf,
                              ULONG cbBuf, PULONG pcReturned, PULONG pcTotal,
                              PULONG pcbNeeded, PVOID pReserved);
SPLERR APIENTRY SplEnumQueueProcessor(PCSZ pszComputerName, ULONG ulLevel,
                                      PVOID pBuf, ULONG cbBuf, PULONG pcReturned,
                                      PULONG pcTotal, PULONG pcbNeeded,
                                      PVOID pReserved);
SPLERR APIENTRY SplEnumPort(PCSZ pszComputerName, ULONG ulLevel, PVOID pBuf,
                            ULONG cbBuf, PULONG pcReturned, PULONG pcTotal,
                            PULONG pcbNeeded, PVOID pReserved);
SPLERR APIENTRY SplEnumPrinter(PCSZ pszComputerName, ULONG uLevel, ULONG flType,
                               PVOID pBuf, ULONG cbBuf, PULONG pcReturned,
                               PULONG pcTotal, PULONG pcbNeeded, PVOID pReserved);

#ifdef __cplusplus
}
#endif

#endif /* __PMSPL_H */
