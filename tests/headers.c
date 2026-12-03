/*
 * headers.c - compile every OS/2 header, and check the sizes of
 * structures the system fills in. Built by tools/check-syntax.sh with any
 * clang, and by the OS/2 targets themselves.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#include <os2.h>

#define SIZE(t, n) _Static_assert(sizeof(t) == (n), "sizeof(" #t ")")
#ifdef __32BIT__
#include <bsedev.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glext.h>
#include <GL/pgl.h>
#include <GL/glut.h>
#include <os2me.h>
#include <dive.h>
#include <rexxsaa.h>
#include <uconv.h>
#include <nerrno.h>
#include <ftpapi.h>
#include <wpclass.h>
/* The TCP/IP headers need the C library's sys/types.h, which a host
   clang (check-syntax.sh) does not have. */
#if __has_include(<sys/types.h>)
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <resolv.h>
SIZE(struct sockaddr, 16);
SIZE(struct sockaddr_in, 16);
SIZE(struct hostent, 20);
SIZE(struct msghdr, 28);
#endif

SIZE(CONTEXTRECORD, 176);
SIZE(DRAGINFO, 20);
SIZE(DRAGITEM, 36);
SIZE(DRAGIMAGE, 24);
SIZE(DRAGTRANSFER, 28);
SIZE(RENDERFILE, 16);
SIZE(DDESTRUCT, 12);
SIZE(DDEINIT, 16);
SIZE(CONVCONTEXT, 24);
SIZE(BITMAPINFOHEADER, 12);
SIZE(POLYGON, 8);
SIZE(THRESHOLD, 10);
SIZE(Environment, 16);
SIZE(EXCEPTIONREPORTRECORD, 36);
SIZE(EXCEPTIONREGISTRATIONRECORD, 8);
SIZE(STARTDATA, 60);
SIZE(PIPESEMSTATE, 6);
SIZE(FILESTATUS3, 24);
SIZE(FILESTATUS4, 28);
SIZE(FILEFINDBUF3, 288);
SIZE(FILEFINDBUF4, 292);
SIZE(FILESTATUS3L, 32);
SIZE(FSALLOCATE, 20);
SIZE(COUNTRYINFO, 44);
SIZE(BIOSPARAMETERBLOCK, 36);
SIZE(DCBINFO, 12);
SIZE(QMSG, 32);
SIZE(SWP, 36);
SIZE(MENUITEM, 16);
SIZE(ACCEL, 6);
SIZE(DLGTITEM, 30);
SIZE(FRAMECDATA, 10);
SIZE(FATTRS, 56);
SIZE(FONTMETRICS, 228); /* with the Warp fields: atoms and PANOSE */
SIZE(BITMAPINFOHEADER2, 64);
SIZE(SWCNTRL, 96);
SIZE(ERRINFO, 20);
SIZE(MQINFO, 20);
SIZE(POINTERINFO, 28);
SIZE(CURSORINFO, 40);
SIZE(TRACKINFO, 76);
SIZE(PRFPROFILE, 16);
SIZE(PROGDETAILS, 72);
SIZE(HELPTABLE, 8);
SIZE(PRFPROFILE, 16);
SIZE(HELPINIT, 44);
SIZE(MATRIXLF, 36);
SIZE(RGNRECT, 16);
SIZE(KERNINGPAIRS, 8);
SIZE(HCINFO, 68);
SIZE(VISUALCONFIG, 84);
SIZE(VIOMODEINFO, 14); /* the 16-bit structures of bsesub.h */
SIZE(KBDKEYINFO, 10);
SIZE(MOUEVENTINFO, 10);
SIZE(VIOCONFIGINFO, 32);
SIZE(KBDTRANS, 18);
SIZE(PTRSHAPE, 10);
SIZE(ICONINFO, 28);         /* pmwp.h */
SIZE(OBJCLASS, 12);
SIZE(MMIOINFO, 80);         /* mmioos2.h */
SIZE(MMCKINFO, 20);
SIZE(MMFORMATINFO, 40);
SIZE(MCI_OPEN_PARMS, 20);   /* mcios2.h */
SIZE(DIVE_CAPS, 56);        /* dive.h */
SIZE(SETUP_BLITTER, 68);
SIZE(RXSTRING, 8);          /* rexxsaa.h */
SIZE(SHVBLOCK, 32);
SIZE(struct UniLconv, 76);  /* unidef.h */
SIZE(uconv_attribute_t, 60); /* uconv.h */
#elif defined(_M_I86)
/* The 16-bit Presentation Manager (only with clang-retro's i8086 target:
 * check-syntax.sh's i386 stand-in aligns LONG to 4 bytes). */
SIZE(QMSG, 26);
SIZE(SWP, 18);
SIZE(CLASSINFO, 10);
SIZE(CREATESTRUCT, 42);
SIZE(MENUITEM, 16);
SIZE(ACCEL, 6);
SIZE(DLGTITEM, 30);
SIZE(FRAMECDATA, 10);
SIZE(FATTRS, 56);
SIZE(FONTMETRICS, 208);
SIZE(BITMAPINFOHEADER, 12);
SIZE(SWCNTRL, 80);
SIZE(ERRINFO, 12);
/* The 16-bit structures of bsedos.h and bsesub.h */
SIZE(COUNTRYINFO, 38);
SIZE(STARTDATA, 50);
SIZE(PIPESEMSTATE, 6);
SIZE(QUEUERESULT, 4);
SIZE(KBDTRANS, 18);
SIZE(VIOCONFIGINFO, 32);
SIZE(MATRIXLF, 36);
SIZE(HCINFO, 68);
SIZE(RGNRECT, 8);
SIZE(KERNINGPAIRS, 6);
SIZE(CURSORINFO, 30);
SIZE(TRACKINFO, 62);
SIZE(MQINFO, 12);
SIZE(DDESTRUCT, 12);
SIZE(DDEINIT, 10);
SIZE(HELPINIT, 32);
SIZE(HELPTABLE, 8);
SIZE(PRFPROFILE, 16);
#endif

int main(void) { return 0; }
