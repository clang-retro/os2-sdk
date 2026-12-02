/*
 * mcios2.h - the Media Control Interface of MDM.DLL and MCIAPI.DLL for
 * 32-bit OS/2 (MMPM/2, OS/2 Warp and later), for clang-retro
 * (i386-pc-os2): send commands and command strings to multimedia
 * devices, device groups, the multimedia system values, and the simple
 * play and record calls.
 *
 * This header has the common MCI messages, flags and parameter blocks.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __MCIOS2_H
#define __MCIOS2_H

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- MCI messages -------------------------------------------------- */

#define MCI_OPEN                 1
#define MCI_CLOSE                2
#define MCI_ESCAPE               3
#define MCI_PLAY                 4
#define MCI_SEEK                 5
#define MCI_STOP                 6
#define MCI_PAUSE                7
#define MCI_INFO                 8
#define MCI_GETDEVCAPS           9
#define MCI_STATUS               10
#define MCI_SPIN                 11
#define MCI_SET                  12
#define MCI_STEP                 13
#define MCI_RECORD               14
#define MCI_SYSINFO              15
#define MCI_SAVE                 16
#define MCI_CUE                  17
#define MCI_UPDATE               18
#define MCI_SET_CUEPOINT         19
#define MCI_SET_POSITION_ADVISE  20
#define MCI_SET_SYNC_OFFSET      21
#define MCI_LOAD                 22
#define MCI_ACQUIREDEVICE        23
#define MCI_RELEASEDEVICE        24
#define MCI_MASTERAUDIO          25
#define MCI_GETTOC               26
#define MCI_DEVICESETTINGS       27
#define MCI_CONNECTOR            28
#define MCI_RESUME               29
#define MCI_CONNECTORINFO        31
#define MCI_DEFAULT_CONNECTION   32
#define MCI_CONNECTION           33
#define MCI_GROUP                34

/* ---- Flags of all messages ----------------------------------------- */

#define MCI_NOTIFY               0x00000001UL
#define MCI_WAIT                 0x00000002UL
#define MCI_FROM                 0x00000004UL
#define MCI_TO                   0x00000008UL
#define MCI_MILLISECONDS         0x00000010UL
#define MCI_TRACK                0x00000020UL
#define MCI_OVER                 0x00000040UL
#define MCI_TEST                 0x00000080UL
#define MCI_TO_BUFFER            0x00000100UL
#define MCI_FROM_BUFFER          0x00000200UL
#define MCI_CONVERT_FORMAT       0x00000400UL

/* MCI_OPEN */
#define MCI_OPEN_ELEMENT         0x00000100UL
#define MCI_OPEN_ALIAS           0x00000200UL
#define MCI_OPEN_ELEMENT_ID      0x00000400UL
#define MCI_OPEN_PLAYLIST        0x00000800UL
#define MCI_OPEN_TYPE_ID         0x00001000UL
#define MCI_OPEN_SHAREABLE       0x00002000UL
#define MCI_OPEN_MMIO            0x00004000UL
#define MCI_READONLY             0x00008000UL

/* The notification message that a device sends to hwndCallback */
#define MM_MCINOTIFY             0x0500
#define MM_MCIPASSDEVICE         0x0501
#define MM_MCIPOSITIONCHANGE     0x0502
#define MM_MCICUEPOINT           0x0503
#define MM_MCIPLAYLISTMESSAGE    0x0504
#define MM_MCIEVENT              0x0505
#define MM_MCISYNCH              0x0506

/* The notification codes (SHORT1FROMMP of mp1 of MM_MCINOTIFY) */
#define MCI_NOTIFY_SUCCESSFUL    0x0000
#define MCI_NOTIFY_SUPERSEDED    0x0001
#define MCI_NOTIFY_ABORTED       0x0002
#define MCI_NOTIFY_ERROR         0x0003

/* The return code of mciSendCommand: the error in the low word */
#define MCIERR_SUCCESS           0
#define MCIERR_BASE              5000
#define ULONG_LOWD(ul)           ((USHORT)(ul))
#define ULONG_HIWD(ul)           ((USHORT)((ULONG)(ul) >> 16))

/* ---- Parameter blocks ---------------------------------------------- */

typedef struct _MCI_GENERIC_PARMS {
    HWND hwndCallback;
} MCI_GENERIC_PARMS, *PMCI_GENERIC_PARMS;

typedef struct _MCI_OPEN_PARMS {
    HWND   hwndCallback;
    USHORT usDeviceID;
    USHORT usReserved0;
    PSZ    pszDeviceType;
    PSZ    pszElementName;
    PSZ    pszAlias;
} MCI_OPEN_PARMS, *PMCI_OPEN_PARMS;

typedef struct _MCI_PLAY_PARMS {
    HWND  hwndCallback;
    ULONG ulFrom;
    ULONG ulTo;
} MCI_PLAY_PARMS, *PMCI_PLAY_PARMS;

typedef struct _MCI_SEEK_PARMS {
    HWND  hwndCallback;
    ULONG ulTo;
} MCI_SEEK_PARMS, *PMCI_SEEK_PARMS;

typedef struct _MCI_STATUS_PARMS {
    HWND  hwndCallback;
    ULONG ulReturn;
    ULONG ulItem;
    ULONG ulValue;
} MCI_STATUS_PARMS, *PMCI_STATUS_PARMS;

/* MCI_STATUS: the items */
#define MCI_STATUS_ITEM          0x00000100UL
#define MCI_STATUS_START         0x00000200UL
#define MCI_STATUS_CURRENT_TRACK 0x00000001UL
#define MCI_STATUS_LENGTH        0x00000002UL
#define MCI_STATUS_MODE          0x00000003UL
#define MCI_STATUS_NUMBER_OF_TRACKS 0x00000004UL
#define MCI_STATUS_POSITION      0x00000005UL
#define MCI_STATUS_POSITION_IN_TRACK 0x00000006UL
#define MCI_STATUS_MEDIA_PRESENT 0x00000007UL
#define MCI_STATUS_VOLUME        0x00000008UL
#define MCI_STATUS_READY         0x00000009UL
#define MCI_STATUS_TIME_FORMAT   0x0000000AUL

/* MCI_STATUS_MODE: the modes */
#define MCI_MODE_NOT_READY       0x00000001UL
#define MCI_MODE_PAUSE           0x00000002UL
#define MCI_MODE_PLAY            0x00000003UL
#define MCI_MODE_STOP            0x00000004UL
#define MCI_MODE_RECORD          0x00000005UL
#define MCI_MODE_SEEK            0x00000006UL

/* ---- MDM.DLL ------------------------------------------------------- */

ULONG APIENTRY mciSendCommand(USHORT usDeviceID, USHORT usMessage,
                              ULONG ulParam1, PVOID pParam2,
                              USHORT usUserParm);
ULONG APIENTRY mciSendString(PCSZ pszCommandBuf, PSZ pszReturnString,
                             USHORT usReturnLength, HWND hwndCallBack,
                             USHORT usUserParm);
ULONG APIENTRY mciGetErrorString(ULONG ulError, PSZ pszBuffer,
                                 USHORT usLength);
ULONG APIENTRY mciGetDeviceID(PCSZ pszName);
BOOL  APIENTRY mciQuerySysValue(ULONG iSysValue, PVOID pValue);
BOOL  APIENTRY mciSetSysValue(ULONG iSysValue, PVOID pValue);
ULONG APIENTRY mciMakeGroup(PUSHORT pusDeviceGroupID, USHORT usDeviceCount,
                            PUSHORT pausDeviceList, ULONG ulFlags,
                            ULONG ulMMTime);
ULONG APIENTRY mciDeleteGroup(USHORT usGroupID);

/* The system values of mciQuerySysValue and mciSetSysValue */
#define MSV_CLOSEDCAPTION        0
#define MSV_MASTERVOLUME         1
#define MSV_HEADPHONES           2
#define MSV_SPEAKERS             3
#define MSV_WORKPATH             4
#define MSV_SYSQOSVALUE          5
#define MSV_SYSQOSERRORFLAG      6

/* ---- MCIAPI.DLL: play and record with one call --------------------- */

ULONG APIENTRY mciPlayFile(HWND hwndOwner, PCSZ pszFile, ULONG ulFlags,
                           PCSZ pszTitle, HWND hwndViewport);
ULONG APIENTRY mciPlayResource(HWND hwndOwner, HMODULE hmod, ULONG resType,
                               ULONG idRes, ULONG ulFlags, PCSZ pszTitle,
                               HWND hwndViewport);
ULONG APIENTRY mciRecordAudioFile(HWND hwndOwner, PCSZ pszFile,
                                  PCSZ pszTitle, ULONG ulFlags);

#ifdef __cplusplus
}
#endif

#endif /* __MCIOS2_H */
