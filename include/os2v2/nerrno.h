/*
 * nerrno.h - the error codes of the OS/2 TCP/IP stack, for clang-retro
 * (i386-pc-os2). sock_errno returns these codes. The SOCE codes have
 * the same values as the Winsock codes.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NERRNO_H_
#define _NERRNO_H_

#define SOCBASEERR         10000
#define SOCEPERM           (SOCBASEERR + 1)
#define SOCESRCH           (SOCBASEERR + 3)
#define SOCEINTR           (SOCBASEERR + 4)
#define SOCENXIO           (SOCBASEERR + 6)
#define SOCEBADF           (SOCBASEERR + 9)
#define SOCEACCES          (SOCBASEERR + 13)
#define SOCEFAULT          (SOCBASEERR + 14)
#define SOCEINVAL          (SOCBASEERR + 22)
#define SOCEMFILE          (SOCBASEERR + 24)
#define SOCEPIPE           (SOCBASEERR + 32)
#define SOCEWOULDBLOCK     (SOCBASEERR + 35)
#define SOCEINPROGRESS     (SOCBASEERR + 36)
#define SOCEALREADY        (SOCBASEERR + 37)
#define SOCENOTSOCK        (SOCBASEERR + 38)
#define SOCEDESTADDRREQ    (SOCBASEERR + 39)
#define SOCEMSGSIZE        (SOCBASEERR + 40)
#define SOCEPROTOTYPE      (SOCBASEERR + 41)
#define SOCENOPROTOOPT     (SOCBASEERR + 42)
#define SOCEPROTONOSUPPORT (SOCBASEERR + 43)
#define SOCESOCKTNOSUPPORT (SOCBASEERR + 44)
#define SOCEOPNOTSUPP      (SOCBASEERR + 45)
#define SOCEPFNOSUPPORT    (SOCBASEERR + 46)
#define SOCEAFNOSUPPORT    (SOCBASEERR + 47)
#define SOCEADDRINUSE      (SOCBASEERR + 48)
#define SOCEADDRNOTAVAIL   (SOCBASEERR + 49)
#define SOCENETDOWN        (SOCBASEERR + 50)
#define SOCENETUNREACH     (SOCBASEERR + 51)
#define SOCENETRESET       (SOCBASEERR + 52)
#define SOCECONNABORTED    (SOCBASEERR + 53)
#define SOCECONNRESET      (SOCBASEERR + 54)
#define SOCENOBUFS         (SOCBASEERR + 55)
#define SOCEISCONN         (SOCBASEERR + 56)
#define SOCENOTCONN        (SOCBASEERR + 57)
#define SOCESHUTDOWN       (SOCBASEERR + 58)
#define SOCETOOMANYREFS    (SOCBASEERR + 59)
#define SOCETIMEDOUT       (SOCBASEERR + 60)
#define SOCECONNREFUSED    (SOCBASEERR + 61)
#define SOCELOOP           (SOCBASEERR + 62)
#define SOCENAMETOOLONG    (SOCBASEERR + 63)
#define SOCEHOSTDOWN       (SOCBASEERR + 64)
#define SOCEHOSTUNREACH    (SOCBASEERR + 65)
#define SOCENOTEMPTY       (SOCBASEERR + 66)
#define SOCEOS2ERR         (SOCBASEERR + 100)

#endif /* _NERRNO_H_ */
