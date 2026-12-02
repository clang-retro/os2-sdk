/*
 * rexxsaa.h - the REXX programming interface (REXX.DLL and REXXAPI.DLL)
 * of 32-bit OS/2, for clang-retro (i386-pc-os2): run a REXX program,
 * get and set its variables, and add subcommand handlers, exits,
 * external functions, queues and the macro space.
 *
 * Written from the published interface. The INCL_REXXSAA, INCL_RXSUBCOM,
 * INCL_RXSHV, INCL_RXFUNC, INCL_RXSYSEXIT, INCL_RXMACRO and INCL_RXQUEUE
 * macros are accepted, but all of the interface is declared always.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __REXXSAA_H
#define __REXXSAA_H

#include <os2def.h>
#include <bsedos.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A REXX string: a length and a pointer. The string is not always
   terminated by a NUL. */
typedef struct _RXSTRING {
    ULONG strlength;
    PCH   strptr;
} RXSTRING, *PRXSTRING;

typedef struct _RXSYSEXIT {
    PSZ  sysexit_name;
    LONG sysexit_code;
} RXSYSEXIT, *PRXSYSEXIT;

#define RXAUTOBUFLEN 256L

#define RXNULLSTRING(r)    (!(r).strptr)
#define RXZEROLENSTRING(r) ((r).strptr && !(r).strlength)
#define RXVALIDSTRING(r)   ((r).strptr && (r).strlength)
#define RXSTRLEN(r)        (RXNULLSTRING(r) ? 0L : (r).strlength)
#define RXSTRPTR(r)        ((r).strptr)
#define MAKERXSTRING(r, p, l) ((r).strptr = (PCH)(p), (r).strlength = (ULONG)(l))

/* RexxStart: how the program is called */
#define RXCOMMAND    0
#define RXSUBROUTINE 1
#define RXFUNCTION   2

/* Run a REXX program (REXX.DLL). */
LONG APIENTRY RexxStart(LONG ArgCount, PRXSTRING ArgList, PCSZ ProgramName,
                        PRXSTRING Instore, PCSZ EnvName, LONG CallType,
                        PRXSYSEXIT Exits, PSHORT ReturnCode,
                        PRXSTRING Result);

/* ---- Subcommand handlers ------------------------------------------- */

#define RXSUBCOM_DROPPABLE 0x00
#define RXSUBCOM_NONDROP   0x01
#define RXSUBCOM_ISREG     0x01
#define RXSUBCOM_ERROR     0x01
#define RXSUBCOM_FAILURE   0x02
#define RXSUBCOM_BADENTRY  1001
#define RXSUBCOM_NOEMEM    1002
#define RXSUBCOM_BADTYPE   1003
#define RXSUBCOM_NOTINIT   1004
#define RXSUBCOM_OK        0
#define RXSUBCOM_DUP       10
#define RXSUBCOM_MAXREG    20
#define RXSUBCOM_NOTREG    30
#define RXSUBCOM_NOCANDROP 40
#define RXSUBCOM_LOADERR   50
#define RXSUBCOM_NOPROC    127

typedef ULONG APIENTRY RexxSubcomHandler(PRXSTRING, PUSHORT, PRXSTRING);
typedef RexxSubcomHandler *PFNREXXSUBCOM;

typedef struct _SCBLOCK {
    struct _SCBLOCK *next;
    PSZ    scbname;
    PSZ    scbdll_name;
    PSZ    scbdll_proc;
    double scbuser;
    PFN    scbaddr;
    USHORT scbmod_handle;
    USHORT scbdrop_auth;
    PID    scbpid;
    USHORT scbsid;
} SCBLOCK, *PSCBLOCK;

APIRET APIENTRY RexxRegisterSubcomDll(PCSZ EnvName, PCSZ ModuleName,
                                      PCSZ EntryPoint, PUCHAR UserArea,
                                      ULONG DropAuth);
APIRET APIENTRY RexxRegisterSubcomExe(PCSZ EnvName, PFN EntryPoint,
                                      PUCHAR UserArea);
APIRET APIENTRY RexxQuerySubcom(PCSZ EnvName, PCSZ ModuleName, PUSHORT Flag,
                                PUCHAR UserWord);
APIRET APIENTRY RexxDeregisterSubcom(PCSZ EnvName, PCSZ ModuleName);
APIRET APIENTRY RexxLoadSubcom(PCSZ EnvName, PCSZ ModuleName);
APIRET APIENTRY RexxCallSubcom(PCSZ EnvName, PCSZ ModuleName, PRXSTRING Command,
                               PUSHORT Flags, PUSHORT ReturnCode,
                               PRXSTRING Result);

/* ---- The variable pool --------------------------------------------- */

#define RXSHV_SET    0x00
#define RXSHV_FETCH  0x01
#define RXSHV_DROPV  0x02
#define RXSHV_SYSET  0x03
#define RXSHV_SYFET  0x04
#define RXSHV_SYDRO  0x05
#define RXSHV_NEXTV  0x06
#define RXSHV_PRIV   0x07
#define RXSHV_EXIT   0x08

#define RXSHV_NOAVL  144

#define RXSHV_OK     0x00
#define RXSHV_NEWV   0x01
#define RXSHV_LVAR   0x02
#define RXSHV_TRUNC  0x04
#define RXSHV_BADN   0x08
#define RXSHV_MEMFL  0x10
#define RXSHV_BADF   0x80

typedef struct _SHVBLOCK {
    struct _SHVBLOCK *shvnext;
    RXSTRING shvname;
    RXSTRING shvvalue;
    ULONG    shvnamelen;
    ULONG    shvvaluelen;
    UCHAR    shvcode;
    UCHAR    shvret;
} SHVBLOCK, *PSHVBLOCK;

APIRET APIENTRY RexxVariablePool(PSHVBLOCK RequestBlockList);

/* ---- External functions -------------------------------------------- */

#define RXFUNC_DYNALINK 1
#define RXFUNC_CALLENTRY 2
#define RXFUNC_OK       0
#define RXFUNC_DEFINED  10
#define RXFUNC_NOMEM    20
#define RXFUNC_NOTREG   30
#define RXFUNC_MODNOTFND 40
#define RXFUNC_ENTNOTFND 50
#define RXFUNC_NOTINIT  60
#define RXFUNC_BADTYPE  70

typedef ULONG APIENTRY RexxFunctionHandler(PUCHAR, ULONG, PRXSTRING, PSZ,
                                           PRXSTRING);
typedef RexxFunctionHandler *PFNREXXFUNC;

APIRET APIENTRY RexxRegisterFunctionDll(PCSZ FuncName, PCSZ ModuleName,
                                        PCSZ EntryPoint);
APIRET APIENTRY RexxRegisterFunctionExe(PCSZ FuncName, PFN EntryPoint);
APIRET APIENTRY RexxDeregisterFunction(PCSZ FuncName);
APIRET APIENTRY RexxQueryFunction(PCSZ FuncName);
APIRET APIENTRY RexxCallFunction(PCSZ FuncName, ULONG ArgCount,
                                 PRXSTRING ArgList, PUSHORT ReturnCode,
                                 PRXSTRING Result, PCSZ QueueName);

/* ---- System exits -------------------------------------------------- */

#define RXEXIT_DROPPABLE 0x00
#define RXEXIT_NONDROP   0x01
#define RXEXIT_HANDLED   0
#define RXEXIT_NOT_HANDLED 1
#define RXEXIT_RAISE_ERROR (-1)
#define RXEXIT_ISREG     0x01
#define RXEXIT_ERROR     0x01
#define RXEXIT_FAILURE   0x02
#define RXEXIT_BADENTRY  1001
#define RXEXIT_NOEMEM    1002
#define RXEXIT_BADTYPE   1003
#define RXEXIT_NOTINIT   1004
#define RXEXIT_OK        0
#define RXEXIT_DUP       10
#define RXEXIT_MAXREG    20
#define RXEXIT_NOTREG    30
#define RXEXIT_NOCANDROP 40
#define RXEXIT_LOADERR   50
#define RXEXIT_NOPROC    127

/* The exit codes and their subfunctions */
#define RXENDLST 0
#define RXFNC    2
#define   RXFNCCAL 1
#define RXCMD    3
#define   RXCMDHST 1
#define RXMSQ    4
#define   RXMSQPLL 1
#define   RXMSQPSH 2
#define   RXMSQSIZ 3
#define   RXMSQNAM 20
#define RXSIO    5
#define   RXSIOSAY 1
#define   RXSIOTRC 2
#define   RXSIOTRD 3
#define   RXSIODTR 4
#define   RXSIOTLL 5
#define RXHLT    7
#define   RXHLTCLR 1
#define   RXHLTTST 2
#define RXTRC    8
#define   RXTRCTST 1
#define RXINI    9
#define   RXINIEXT 1
#define RXTER    10
#define   RXTEREXT 1
#define RXNOOFEXITS 11

typedef PUCHAR PEXIT;

typedef LONG APIENTRY RexxExitHandler(LONG, LONG, PEXIT);
typedef RexxExitHandler *PFNREXXEXIT;

APIRET APIENTRY RexxRegisterExitDll(PCSZ EnvName, PCSZ ModuleName,
                                    PCSZ EntryPoint, PUCHAR UserArea,
                                    ULONG DropAuth);
APIRET APIENTRY RexxRegisterExitExe(PCSZ EnvName, PFN EntryPoint,
                                    PUCHAR UserArea);
APIRET APIENTRY RexxDeregisterExit(PCSZ EnvName, PCSZ ModuleName);
APIRET APIENTRY RexxQueryExit(PCSZ EnvName, PCSZ ModuleName, PUSHORT Flag,
                              PUCHAR UserArea);
APIRET APIENTRY RexxCallExit(PCSZ EnvName, PCSZ ModuleName, LONG ExitCode,
                             LONG SubFunction, PEXIT Parameters);

/* ---- Halt and trace ------------------------------------------------ */

#define RXARI_OK                 0
#define RXARI_NOT_FOUND          1
#define RXARI_PROCESSING_ERROR   2

APIRET APIENTRY RexxSetHalt(PID Pid, TID Tid);
APIRET APIENTRY RexxSetTrace(PID Pid, TID Tid);
APIRET APIENTRY RexxResetTrace(PID Pid, TID Tid);

/* ---- The macro space ----------------------------------------------- */

#define RXMACRO_SEARCH_BEFORE 1
#define RXMACRO_SEARCH_AFTER  2

#define RXMACRO_OK          0
#define RXMACRO_NO_STORAGE  1
#define RXMACRO_NOT_FOUND   2
#define RXMACRO_EXTENSION_REQUIRED 3
#define RXMACRO_ALREADY_EXISTS 4
#define RXMACRO_FILE_ERROR  5
#define RXMACRO_SIGNATURE_ERROR 6
#define RXMACRO_SOURCE_NOT_FOUND 7
#define RXMACRO_INVALID_POSITION 8
#define RXMACRO_NOT_INIT    9

APIRET APIENTRY RexxAddMacro(PCSZ FuncName, PCSZ SourceFile, ULONG Position);
APIRET APIENTRY RexxDropMacro(PCSZ FuncName);
APIRET APIENTRY RexxSaveMacroSpace(ULONG FuncCount, PSZ *FuncNames,
                                   PCSZ MacroLibFile);
APIRET APIENTRY RexxLoadMacroSpace(ULONG FuncCount, PSZ *FuncNames,
                                   PCSZ MacroLibFile);
APIRET APIENTRY RexxQueryMacro(PCSZ FuncName, PUSHORT Position);
APIRET APIENTRY RexxReorderMacro(PCSZ FuncName, ULONG Position);
APIRET APIENTRY RexxClearMacroSpace(VOID);
APIRET APIENTRY RexxExecuteMacroFunction(PCSZ FuncName, PRXSTRING Macro);

/* ---- Queues -------------------------------------------------------- */

#define RXQUEUE_FIFO   0
#define RXQUEUE_LIFO   1
#define RXQUEUE_NOWAIT 0
#define RXQUEUE_WAIT   1

#define RXQUEUE_OK          0
#define RXQUEUE_NOTINIT     1000
#define RXQUEUE_STORAGE     1
#define RXQUEUE_SIZE        2
#define RXQUEUE_DUP         3
#define RXQUEUE_NOEMEM      4
#define RXQUEUE_BADQNAME    5
#define RXQUEUE_PRIORITY    6
#define RXQUEUE_BADWAITFLAG 7
#define RXQUEUE_EMPTY       8
#define RXQUEUE_NOTREG      9
#define RXQUEUE_ACCESS      10
#define RXQUEUE_MAXREG      11
#define RXQUEUE_MEMFAIL     12

APIRET APIENTRY RexxCreateQueue(PSZ Buffer, ULONG BuffLen, PCSZ RequestedName,
                                PULONG DupFlag);
APIRET APIENTRY RexxDeleteQueue(PCSZ QueueName);
APIRET APIENTRY RexxQueryQueue(PCSZ QueueName, PULONG Count);
APIRET APIENTRY RexxAddQueue(PCSZ QueueName, PRXSTRING EntryData,
                             ULONG AddFlag);
APIRET APIENTRY RexxPullQueue(PCSZ QueueName, PRXSTRING DataBuf,
                              PDATETIME TimeStamp, ULONG WaitFlag);

/* ---- The parameter blocks of the system exits ---------------------- */

typedef struct _RXFNC_FLAGS {
    unsigned rxfferr  : 1;
    unsigned rxffnfnd : 1;
    unsigned rxffsub  : 1;
} RXFNC_FLAGS;

typedef struct _RXFNCCAL_PARM {
    RXFNC_FLAGS rxfnc_flags;
    PUCHAR      rxfnc_name;
    USHORT      rxfnc_namel;
    PUCHAR      rxfnc_que;
    USHORT      rxfnc_quel;
    USHORT      rxfnc_argc;
    PRXSTRING   rxfnc_argv;
    RXSTRING    rxfnc_retc;
} RXFNCCAL_PARM;

typedef struct _RXCMD_FLAGS {
    unsigned rxfcfail : 1;
    unsigned rxfcerr  : 1;
} RXCMD_FLAGS;

typedef struct _RXCMDHST_PARM {
    RXCMD_FLAGS rxcmd_flags;
    PUCHAR      rxcmd_address;
    USHORT      rxcmd_addressl;
    PUCHAR      rxcmd_dll;
    USHORT      rxcmd_dll_len;
    RXSTRING    rxcmd_command;
    RXSTRING    rxcmd_retc;
} RXCMDHST_PARM;

typedef struct _RXMSQPLL_PARM {
    RXSTRING rxmsq_retc;
} RXMSQPLL_PARM;

typedef struct _RXMSQ_FLAGS {
    unsigned rxfmlifo : 1;
} RXMSQ_FLAGS;

typedef struct _RXMSQPSH_PARM {
    RXMSQ_FLAGS rxmsq_flags;
    RXSTRING    rxmsq_value;
} RXMSQPSH_PARM;

typedef struct _RXMSQSIZ_PARM {
    ULONG rxmsq_size;
} RXMSQSIZ_PARM;

typedef struct _RXMSQNAM_PARM {
    RXSTRING rxmsq_name;
} RXMSQNAM_PARM;

typedef struct _RXSIOSAY_PARM {
    RXSTRING rxsio_string;
} RXSIOSAY_PARM;

typedef struct _RXSIOTRC_PARM {
    RXSTRING rxsio_string;
} RXSIOTRC_PARM;

typedef struct _RXSIOTRD_PARM {
    RXSTRING rxsiotrd_retc;
} RXSIOTRD_PARM;

typedef struct _RXSIODTR_PARM {
    RXSTRING rxsiodtr_retc;
} RXSIODTR_PARM;

typedef struct _RXHLT_FLAGS {
    unsigned rxfhhalt : 1;
} RXHLT_FLAGS;

typedef struct _RXHLTTST_PARM {
    RXHLT_FLAGS rxhlt_flags;
} RXHLTTST_PARM;

typedef struct _RXTRC_FLAGS {
    unsigned rxftrace : 1;
} RXTRC_FLAGS;

typedef struct _RXTRCTST_PARM {
    RXTRC_FLAGS rxtrc_flags;
} RXTRCTST_PARM;

#ifdef __cplusplus
}
#endif

#endif /* __REXXSAA_H */
