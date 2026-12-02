/*
 * sys/uio.h - scatter and gather I/O (readv and writev) on sockets of
 * the OS/2 TCP/IP stack (TCPIP32.DLL), for clang-retro (i386-pc-os2).
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _SYS_UIO_H_
#define _SYS_UIO_H_

#include <sys/types.h>

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct iovec {
    caddr_t iov_base;
    int     iov_len;
};

#ifndef UIO_MAXIOV
#define UIO_MAXIOV 1024
#endif

int _System readv(int s, struct iovec *iov, int iovcnt);
int _System writev(int s, struct iovec *iov, int iovcnt);

#ifdef __cplusplus
}
#endif

#endif /* _SYS_UIO_H_ */
