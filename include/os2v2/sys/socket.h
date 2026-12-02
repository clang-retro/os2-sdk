/*
 * sys/socket.h - the BSD sockets of the OS/2 TCP/IP stack (TCPIP32.DLL,
 * TCP/IP 4.1 and later, in OS/2 Warp 4 and later), for clang-retro
 * (i386-pc-os2).
 *
 * The structures have the 4.4BSD layout (sa_len, then sa_family), as
 * TCPIP32.DLL expects. A socket is not a C library file descriptor:
 * close it with soclose, and get the error of a call with sock_errno.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _SYS_SOCKET_H_
#define _SYS_SOCKET_H_

#include <sys/types.h>
#include <sys/uio.h>

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Types --------------------------------------------------------- */

#ifndef _SOCKLEN_T_DECLARED
#define _SOCKLEN_T_DECLARED
typedef int socklen_t;
#endif

#ifndef _SA_FAMILY_T_DECLARED
#define _SA_FAMILY_T_DECLARED
typedef unsigned char sa_family_t;
#endif

struct sockaddr {
    unsigned char sa_len;
    sa_family_t   sa_family;
    char          sa_data[14];
};

/* The header of a protocol family address, for getsockname and others */
struct sockproto {
    unsigned short sp_family;
    unsigned short sp_protocol;
};

struct linger {
    int l_onoff;
    int l_linger;
};

struct msghdr {
    caddr_t       msg_name;
    int           msg_namelen;
    struct iovec *msg_iov;
    int           msg_iovlen;
    caddr_t       msg_control;
    int           msg_controllen;
    int           msg_flags;
};

struct cmsghdr {
    unsigned int cmsg_len;
    int          cmsg_level;
    int          cmsg_type;
};

/* ---- Constants ----------------------------------------------------- */

#define SOCK_STREAM    1
#define SOCK_DGRAM     2
#define SOCK_RAW       3
#define SOCK_RDM       4
#define SOCK_SEQPACKET 5

#define SOL_SOCKET     0xffff

#define SO_DEBUG       0x0001
#define SO_ACCEPTCONN  0x0002
#define SO_REUSEADDR   0x0004
#define SO_KEEPALIVE   0x0008
#define SO_DONTROUTE   0x0010
#define SO_BROADCAST   0x0020
#define SO_USELOOPBACK 0x0040
#define SO_LINGER      0x0080
#define SO_OOBINLINE   0x0100
#define SO_REUSEPORT   0x0200
#define SO_SNDBUF      0x1001
#define SO_RCVBUF      0x1002
#define SO_SNDLOWAT    0x1003
#define SO_RCVLOWAT    0x1004
#define SO_SNDTIMEO    0x1005
#define SO_RCVTIMEO    0x1006
#define SO_ERROR       0x1007
#define SO_TYPE        0x1008

#define AF_UNSPEC      0
#define AF_UNIX        1
#define AF_LOCAL       AF_UNIX
#define AF_OS2         AF_UNIX
#define AF_INET        2
#define AF_IMPLINK     3
#define AF_PUP         4
#define AF_CHAOS       5
#define AF_NS          6
#define AF_ISO         7
#define AF_OSI         AF_ISO
#define AF_ECMA        8
#define AF_DATAKIT     9
#define AF_CCITT       10
#define AF_SNA         11
#define AF_DECnet      12
#define AF_DLI         13
#define AF_LAT         14
#define AF_HYLINK      15
#define AF_APPLETALK   16
#define AF_NB          17
#define AF_NETBIOS     AF_NB
#define AF_LINK        18
#define AF_MAX         19

#define PF_UNSPEC      AF_UNSPEC
#define PF_UNIX        AF_UNIX
#define PF_LOCAL       AF_LOCAL
#define PF_OS2         AF_OS2
#define PF_INET        AF_INET
#define PF_NB          AF_NB
#define PF_NETBIOS     AF_NETBIOS
#define PF_MAX         AF_MAX

#define SOMAXCONN      1024

#define MSG_OOB        0x01
#define MSG_PEEK       0x02
#define MSG_DONTROUTE  0x04
#define MSG_EOR        0x08
#define MSG_TRUNC      0x10
#define MSG_CTRUNC     0x20
#define MSG_WAITALL    0x40
#define MSG_DONTWAIT   0x80

/* shutdown: how */
#define SHUT_RD        0
#define SHUT_WR        1
#define SHUT_RDWR      2

/* The ioctl requests of sockets (ioctl and os2_ioctl) */
#ifndef FIONBIO
#define FIONREAD   0x4004667fUL
#define FIONBIO    0x8004667eUL
#define FIOASYNC   0x8004667dUL
#define SIOCATMARK 0x40047307UL
#endif

/* ---- The BSD calls ------------------------------------------------- */

int _System accept(int s, struct sockaddr *name, int *namelen);
int _System bind(int s, struct sockaddr *name, int namelen);
int _System connect(int s, struct sockaddr *name, int namelen);
int _System getpeername(int s, struct sockaddr *name, int *namelen);
int _System getsockname(int s, struct sockaddr *name, int *namelen);
int _System getsockopt(int s, int level, int optname, char *optval,
                       int *optlen);
int _System setsockopt(int s, int level, int optname, char *optval,
                       int optlen);
int _System listen(int s, int backlog);
int _System recv(int s, char *buf, int len, int flags);
int _System recvfrom(int s, char *buf, int len, int flags,
                     struct sockaddr *name, int *namelen);
int _System recvmsg(int s, struct msghdr *msg, int flags);
int _System send(int s, char *msg, int len, int flags);
int _System sendto(int s, char *msg, int len, int flags,
                   struct sockaddr *to, int tolen);
int _System sendmsg(int s, struct msghdr *msg, int flags);
int _System shutdown(int s, int how);
int _System socket(int domain, int type, int protocol);
int _System socketpair(int domain, int type, int protocol, int sv[2]);

/* ---- The OS/2 calls ------------------------------------------------ */

/* Close a socket. */
int  _System soclose(int s);
/* Stop the blocked calls of a socket, or stop and close it. */
int  _System so_cancel(int s);
int  _System soabort(int s);
/* The error of the last socket call of the thread (SOCE..., nerrno.h). */
int  _System sock_errno(void);
void _System psock_errno(const char *s);
char *_System sock_strerror(int errnum);
/* Needed by the TCP/IP 2.0 and 3.0 stacks only. */
int  _System sock_init(void);
int  _System getinetversion(char *versionbuf);
long _System gethostid(void);
/* A socket that a process gets from another process must be on the
   list of the process before it is used. */
int  _System addsockettolist(int s);
int  _System removesocketfromlist(int s);

/* OS/2 select: an array of sockets (reads, then writes, then
   exceptions), and a time-out in milliseconds (-1: no time-out). */
int  _System os2_select(int *s, int noreads, int nowrites, int noexcepts,
                        long timeout);
int  _System os2_ioctl(int s, unsigned long cmd, char *data, int lendata);

/* Accept a connection and receive its first data, in one call. */
int  _System accept_and_recv(long s, long *acc_sock,
                             struct sockaddr *remote_addr,
                             long *remote_addrlen,
                             struct sockaddr *local_addr,
                             long *local_addrlen, caddr_t buf,
                             size_t datalen);

/* The SOCKS versions of the calls, through the SOCKS server that the
   TCP/IP configuration gives. */
int _System raccept(int s, struct sockaddr *name, int *namelen);
int _System rbind(int s, struct sockaddr *name, int namelen);
int _System rconnect(int s, struct sockaddr *name, int namelen);
int _System rgetsockname(int s, struct sockaddr *name, int *namelen);
int _System rlisten(int s, int backlog);

int _System sysctl(int *name, unsigned int namelen, void *oldp,
                   size_t *oldlenp, void *newp, size_t newlen);

#ifdef __cplusplus
}
#endif

#endif /* _SYS_SOCKET_H_ */
