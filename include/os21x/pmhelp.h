/*
 * pmhelp.h - the help manager of the 16-bit Presentation Manager (OS/2
 * 1.2 and later), for clang-retro (i8086-pc-os2): help instances, help
 * tables and the HM_ messages.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __PMHELP_H
#define __PMHELP_H

#include <os2def.h>
#include <pmwin.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A help table gives, for each window of the program, its help subtable:
   a list of USHORTs (the ID of a control, then its help panel). */
typedef USHORT HELPSUBTABLE, FAR *PHELPSUBTABLE;

/* One window of a help table (8 bytes). */
typedef struct _HELPTABLE {
    USHORT        idAppWindow;
    PHELPSUBTABLE phstHelpSubTable;
    USHORT        idExtPanel;
} HELPTABLE, FAR *PHELPTABLE;

/* The parameters of WinCreateHelpInstance (32 bytes). */
typedef struct _HELPINIT {
    USHORT     cb;
    ULONG      ulReturnCode;
    PSZ        pszTutorialName;
    PHELPTABLE phtHelpTable;
    HMODULE    hmodHelpTableModule;
    HMODULE    hmodAccelActionBarModule;
    USHORT     idAccelTable;
    USHORT     idActionBar;
    PSZ        pszHelpWindowTitle;
    USHORT     usShowPanelId;
    PSZ        pszHelpLibraryName;
} HELPINIT, FAR *PHELPINIT;

#define CMIC_HIDE_PANEL_ID   0x0000
#define CMIC_SHOW_PANEL_ID   0x0001
#define CMIC_TOGGLE_PANEL_ID 0x0002

HWND APIENTRY WinCreateHelpInstance(HAB hab, PHELPINIT phinitHMInitStructure);
BOOL APIENTRY WinDestroyHelpInstance(HWND hwndHelpInstance);
HWND APIENTRY WinQueryHelpInstance(HWND hwndApp);
BOOL APIENTRY WinAssociateHelpInstance(HWND hwndHelpInstance, HWND hwndApp);
BOOL APIENTRY WinLoadHelpTable(HWND hwndHelpInstance, USHORT idHelpTable,
                               HMODULE Module);
BOOL APIENTRY WinCreateHelpTable(HWND hwndHelpInstance, PHELPTABLE phtHelpTable);

/* HM_DISPLAY_HELP: how mp2 gives the panel */
#define HM_RESOURCEID 0
#define HM_PANELNAME  1

/* Messages to and from the help instance */
#define HM_MSG_BASE               0x0220
#define HM_DISMISS_WINDOW         0x0221
#define HM_DISPLAY_HELP           0x0222
#define HM_EXT_HELP               0x0223
#define HM_SET_ACTIVE_WINDOW      0x0224
#define HM_LOAD_HELP_TABLE        0x0225
#define HM_CREATE_HELP_TABLE      0x0226
#define HM_SET_HELP_WINDOW_TITLE  0x0227
#define HM_SET_SHOW_PANEL_ID      0x0228
#define HM_REPLACE_HELP_FOR_HELP  0x0229
#define HM_HELP_INDEX             0x022a
#define HM_HELP_CONTENTS          0x022b
#define HM_KEYS_HELP              0x022c
#define HM_SET_HELP_LIBRARY_NAME  0x022d
#define HM_ERROR                  0x022e
#define HM_HELPSUBITEM_NOT_FOUND  0x022f
#define HM_QUERY_KEYS_HELP        0x0230
#define HM_TUTORIAL               0x0231
#define HM_EXT_HELP_UNDEFINED     0x0232
#define HM_ACTIONBAR_COMMAND      0x0233
#define HM_INFORM                 0x0234

#ifdef __cplusplus
}
#endif

#endif /* __PMHELP_H */
