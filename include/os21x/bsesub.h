/*
 * bsesub.h - the OS/2 1.x video (VIOCALLS), keyboard (KBDCALLS) and mouse
 * (MOUCALLS) API, for clang-retro (i8086-pc-os2). OS/2 2.x keeps these as
 * 16-bit calls.
 */
#ifndef __BSESUB_H
#define __BSESUB_H

#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Video */
typedef struct _VIOMODEINFO {
    USHORT cb;
    UCHAR  fbType;
    UCHAR  color;
    USHORT col;
    USHORT row;
    USHORT hres;
    USHORT vres;
    UCHAR  fmt_ID;
    UCHAR  attrib;
} VIOMODEINFO, FAR *PVIOMODEINFO;
typedef struct _VIOCURSORINFO {
    USHORT yStart;
    USHORT cEnd;
    USHORT cx;
    USHORT attr;
} VIOCURSORINFO, FAR *PVIOCURSORINFO;

USHORT APIENTRY VioWrtTTY(PCH pch, USHORT cb, HVIO hvio);
USHORT APIENTRY VioGetMode(PVIOMODEINFO pvioModeInfo, HVIO hvio);
USHORT APIENTRY VioSetMode(PVIOMODEINFO pvioModeInfo, HVIO hvio);
USHORT APIENTRY VioGetCurPos(PUSHORT pusRow, PUSHORT pusColumn, HVIO hvio);
USHORT APIENTRY VioSetCurPos(USHORT usRow, USHORT usColumn, HVIO hvio);
USHORT APIENTRY VioGetCurType(PVIOCURSORINFO pvioCursorInfo, HVIO hvio);
USHORT APIENTRY VioSetCurType(PVIOCURSORINFO pvioCursorInfo, HVIO hvio);
USHORT APIENTRY VioScrollUp(USHORT usTopRow, USHORT usLeftCol, USHORT usBotRow,
                            USHORT usRightCol, USHORT cbLines, PBYTE pCell, HVIO hvio);
USHORT APIENTRY VioScrollDn(USHORT usTopRow, USHORT usLeftCol, USHORT usBotRow,
                            USHORT usRightCol, USHORT cbLines, PBYTE pCell, HVIO hvio);
USHORT APIENTRY VioWrtCharStr(PCH pchStr, USHORT cbStr, USHORT usRow, USHORT usColumn,
                              HVIO hvio);
USHORT APIENTRY VioWrtCharStrAtt(PCH pch, USHORT cb, USHORT usRow, USHORT usColumn,
                                 PBYTE pAttr, HVIO hvio);
USHORT APIENTRY VioWrtCellStr(PCH pchCellStr, USHORT cb, USHORT usRow, USHORT usColumn,
                              HVIO hvio);
USHORT APIENTRY VioWrtNCell(PBYTE pCell, USHORT usTimes, USHORT usRow, USHORT usColumn,
                            HVIO hvio);
USHORT APIENTRY VioWrtNAttr(PBYTE pAttr, USHORT usTimes, USHORT usRow, USHORT usColumn,
                            HVIO hvio);
USHORT APIENTRY VioWrtNChar(PCH pchChar, USHORT usTimes, USHORT usRow, USHORT usColumn,
                            HVIO hvio);
USHORT APIENTRY VioReadCellStr(PCH pchCellStr, PUSHORT pcb, USHORT usRow, USHORT usColumn,
                               HVIO hvio);
USHORT APIENTRY VioReadCharStr(PCH pch, PUSHORT pcb, USHORT usRow, USHORT usColumn,
                               HVIO hvio);

/* Keyboard */
typedef struct _KBDKEYINFO {
    UCHAR  chChar;
    UCHAR  chScan;
    UCHAR  fbStatus;
    UCHAR  bNlsShift;
    USHORT fsState;
    ULONG  time;
} KBDKEYINFO, FAR *PKBDKEYINFO;
typedef struct _STRINGINBUF {
    USHORT cb;
    USHORT cchIn;
} STRINGINBUF, FAR *PSTRINGINBUF;
typedef struct _KBDINFO {
    USHORT cb;
    USHORT fsMask;
    USHORT chTurnAround;
    USHORT fsInterim;
    USHORT fsState;
} KBDINFO, FAR *PKBDINFO;
#define IO_WAIT   0
#define IO_NOWAIT 1
#define KEYBOARD_ECHO_ON     0x0001
#define KEYBOARD_ECHO_OFF    0x0002
#define KEYBOARD_BINARY_MODE 0x0004
#define KEYBOARD_ASCII_MODE  0x0008
USHORT APIENTRY KbdCharIn(PKBDKEYINFO pkbci, USHORT fWait, HKBD hkbd);
USHORT APIENTRY KbdPeek(PKBDKEYINFO pkbci, HKBD hkbd);
USHORT APIENTRY KbdStringIn(PCH pch, PSTRINGINBUF pchIn, USHORT fsWait, HKBD hkbd);
USHORT APIENTRY KbdFlushBuffer(HKBD hkbd);
USHORT APIENTRY KbdGetStatus(PKBDINFO pkbdinfo, HKBD hkbd);
USHORT APIENTRY KbdSetStatus(PKBDINFO pkbdinfo, HKBD hkbd);

/* Mouse */
typedef struct _MOUEVENTINFO {
    USHORT fs;
    ULONG  time;
    SHORT  row;
    SHORT  col;
} MOUEVENTINFO, FAR *PMOUEVENTINFO;
typedef struct _NOPTRRECT {
    USHORT row, col, cRow, cCol;
} NOPTRRECT, FAR *PNOPTRRECT;
#define MOU_NOWAIT 0
#define MOU_WAIT   1
USHORT APIENTRY MouOpen(PSZ pszDvrName, PHMOU phmou);
USHORT APIENTRY MouClose(HMOU hmou);
USHORT APIENTRY MouDrawPtr(HMOU hmou);
USHORT APIENTRY MouRemovePtr(PNOPTRRECT pmourtRect, HMOU hmou);
USHORT APIENTRY MouReadEventQue(PMOUEVENTINFO pmouevEvent, PUSHORT pfWait, HMOU hmou);
USHORT APIENTRY MouGetNumQueEl(PVOID pmouqi, HMOU hmou);
USHORT APIENTRY MouSetEventMask(PUSHORT pfsEvents, HMOU hmou);
USHORT APIENTRY MouGetEventMask(PUSHORT pfsEvents, HMOU hmou);

/* ---- More video calls ---------------------------------------------- */

typedef struct _VIOPHYSBUF {
    PBYTE  pBuf;
    ULONG  cb;
    SEL    asel[1];
} VIOPHYSBUF, FAR *PVIOPHYSBUF;

typedef struct _VIOCONFIGINFO {
    USHORT cb;
    USHORT adapter;
    USHORT display;
    ULONG  cbMemory;
    USHORT Configuration;
    USHORT VDHVersion;
    USHORT Flags;
    ULONG  HWBufferSize;
    ULONG  FullSaveSize;
    ULONG  PartSaveSize;
    USHORT EMAdaptersOFF;
    USHORT EMDisplaysOFF;
} VIOCONFIGINFO, FAR *PVIOCONFIGINFO;

typedef struct _VIOFONTINFO {
    USHORT cb;
    USHORT type;
    USHORT cxCell;
    USHORT cyCell;
    PVOID  pbData;
    USHORT cbData;
} VIOFONTINFO, FAR *PVIOFONTINFO;

/* VioPopUp: fWait */
#define VP_NOWAIT      0x0000
#define VP_WAIT        0x0001
#define VP_OPAQUE      0x0000
#define VP_TRANSPARENT 0x0002

/* VioGetConfig: usConfigId */
#define VIO_CONFIG_CURRENT 0
#define VIO_CONFIG_PRIMARY 1
#define VIO_CONFIG_SECONDARY 2

USHORT APIENTRY VioPopUp(PUSHORT pfWait, HVIO hvio);
USHORT APIENTRY VioEndPopUp(HVIO hvio);
USHORT APIENTRY VioGetPhysBuf(PVIOPHYSBUF pvioPhysBuf, USHORT usReserved);
USHORT APIENTRY VioGetBuf(PULONG pLVB, PUSHORT pcbLVB, HVIO hvio);
USHORT APIENTRY VioShowBuf(USHORT offLVB, USHORT cb, HVIO hvio);
USHORT APIENTRY VioGetAnsi(PUSHORT pfAnsi, HVIO hvio);
USHORT APIENTRY VioSetAnsi(USHORT fAnsi, HVIO hvio);
USHORT APIENTRY VioGetCp(USHORT usReserved, PUSHORT pIdCodePage, HVIO hvio);
USHORT APIENTRY VioSetCp(USHORT usReserved, USHORT idCodePage, HVIO hvio);
USHORT APIENTRY VioGetConfig(USHORT usConfigId, PVIOCONFIGINFO pvioin,
                             HVIO hvio);
USHORT APIENTRY VioGetFont(PVIOFONTINFO pviofi, HVIO hvio);
USHORT APIENTRY VioSetFont(PVIOFONTINFO pviofi, HVIO hvio);
USHORT APIENTRY VioGetState(PVOID pState, HVIO hvio);
USHORT APIENTRY VioSetState(PVOID pState, HVIO hvio);
USHORT APIENTRY VioScrollLf(USHORT usTopRow, USHORT usLeftCol,
                            USHORT usBotRow, USHORT usRightCol,
                            USHORT cbCol, PBYTE pCell, HVIO hvio);
USHORT APIENTRY VioScrollRt(USHORT usTopRow, USHORT usLeftCol,
                            USHORT usBotRow, USHORT usRightCol,
                            USHORT cbCol, PBYTE pCell, HVIO hvio);
USHORT APIENTRY VioPrtSc(HVIO hvio);
USHORT APIENTRY VioPrtScToggle(HVIO hvio);
USHORT APIENTRY VioScrLock(USHORT fWait, PUCHAR pfNotLocked, HVIO hvio);
USHORT APIENTRY VioScrUnLock(HVIO hvio);
USHORT APIENTRY VioSavRedrawWait(USHORT usRedrawInd, PUSHORT pusNotifyType,
                                 USHORT usReserved);
USHORT APIENTRY VioSavRedrawUndo(USHORT usOwnerInd, USHORT usKillInd,
                                 USHORT usReserved);
USHORT APIENTRY VioModeWait(USHORT usReqType, PUSHORT pusNotifyType,
                            USHORT usReserved);
USHORT APIENTRY VioModeUndo(USHORT usOwnerInd, USHORT usKillInd,
                            USHORT usReserved);
USHORT APIENTRY VioRegister(PSZ pszModName, PSZ pszEntryName, ULONG flFun1,
                            ULONG flFun2);
USHORT APIENTRY VioDeRegister(VOID);
USHORT APIENTRY VioCheckCharType(PUSHORT pType, USHORT usRow,
                                 USHORT usColumn, HVIO hvio);

/* ---- More keyboard calls ------------------------------------------- */

typedef struct _KBDTRANS {
    UCHAR  chChar;
    UCHAR  chScan;
    UCHAR  fbStatus;
    UCHAR  bNlsShift;
    USHORT fsState;
    ULONG  time;
    USHORT fsDD;
    USHORT fsXlate;
    USHORT fsShift;
    USHORT sZero;
} KBDTRANS, FAR *PKBDTRANS;

typedef struct _KBDHWID {
    USHORT cb;
    USHORT idKbd;
    USHORT usReserved1;
    USHORT usReserved2;
} KBDHWID, FAR *PKBDHWID;

USHORT APIENTRY KbdOpen(PHKBD phkbd);
USHORT APIENTRY KbdClose(HKBD hkbd);
USHORT APIENTRY KbdGetFocus(USHORT fWait, HKBD hkbd);
USHORT APIENTRY KbdFreeFocus(HKBD hkbd);
USHORT APIENTRY KbdSynch(USHORT fsWait);
USHORT APIENTRY KbdSetFgnd(VOID);
USHORT APIENTRY KbdGetCp(ULONG ulReserved, PUSHORT pidCP, HKBD hkbd);
USHORT APIENTRY KbdSetCp(USHORT usReserved, USHORT pidCP, HKBD hkbd);
USHORT APIENTRY KbdXlate(PKBDTRANS pkbdtrans, HKBD hkbd);
USHORT APIENTRY KbdSetCustXt(PUSHORT usCodePage, HKBD hkbd);
USHORT APIENTRY KbdGetHWID(PKBDHWID pkbdhwid, HKBD hkbd);
USHORT APIENTRY KbdRegister(PSZ pszModName, PSZ pszEntryPt, ULONG FunMask);
USHORT APIENTRY KbdDeRegister(VOID);

/* ---- More mouse calls ---------------------------------------------- */

typedef struct _PTRLOC {
    USHORT row;
    USHORT col;
} PTRLOC, FAR *PPTRLOC;

typedef struct _PTRSHAPE {
    USHORT cb;
    USHORT col;
    USHORT row;
    USHORT colHot;
    USHORT rowHot;
} PTRSHAPE, FAR *PPTRSHAPE;

typedef struct _SCALEFACT {
    USHORT rowScale;
    USHORT colScale;
} SCALEFACT, FAR *PSCALEFACT;

USHORT APIENTRY MouFlushQue(HMOU hmou);
USHORT APIENTRY MouGetPtrPos(PPTRLOC pmouLoc, HMOU hmou);
USHORT APIENTRY MouSetPtrPos(PPTRLOC pmouLoc, HMOU hmou);
USHORT APIENTRY MouGetPtrShape(PBYTE pBuf, PPTRSHAPE pmoupsInfo, HMOU hmou);
USHORT APIENTRY MouSetPtrShape(PBYTE pBuf, PPTRSHAPE pmoupsInfo, HMOU hmou);
USHORT APIENTRY MouGetDevStatus(PUSHORT pfsDevStatus, HMOU hmou);
USHORT APIENTRY MouSetDevStatus(PUSHORT pfsDevStatus, HMOU hmou);
USHORT APIENTRY MouGetNumButtons(PUSHORT pcButtons, HMOU hmou);
USHORT APIENTRY MouGetNumMickeys(PUSHORT pcMickeys, HMOU hmou);
USHORT APIENTRY MouGetScaleFact(PSCALEFACT pmouscFactors, HMOU hmou);
USHORT APIENTRY MouSetScaleFact(PSCALEFACT pmouscFactors, HMOU hmou);
USHORT APIENTRY MouGetHotKey(PUSHORT pfsButtons, HMOU hmou);
USHORT APIENTRY MouSetHotKey(PUSHORT pfsButtons, HMOU hmou);
USHORT APIENTRY MouSynch(USHORT fWait);
USHORT APIENTRY MouRegister(PSZ pszModName, PSZ pszEntryName, ULONG flFuns);
USHORT APIENTRY MouDeRegister(VOID);
USHORT APIENTRY MouInitReal(PSZ pszDvrName);

#ifdef __cplusplus
}
#endif

#endif /* __BSESUB_H */
