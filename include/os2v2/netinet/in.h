/*
 * netinet/in.h - the Internet protocol family of the OS/2 TCP/IP stack
 * (TCPIP32.DLL), for clang-retro (i386-pc-os2): addresses, ports,
 * protocol numbers, IP options and the byte order calls.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NETINET_IN_H_
#define _NETINET_IN_H_

#include <sys/types.h>

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Protocols ----------------------------------------------------- */

#define IPPROTO_IP    0
#define IPPROTO_ICMP  1
#define IPPROTO_IGMP  2
#define IPPROTO_GGP   3
#define IPPROTO_TCP   6
#define IPPROTO_EGP   8
#define IPPROTO_PUP   12
#define IPPROTO_UDP   17
#define IPPROTO_IDP   22
#define IPPROTO_TP    29
#define IPPROTO_EON   80
#define IPPROTO_RAW   255
#define IPPROTO_MAX   256

#define IPPORT_RESERVED 1024
#define IPPORT_USERRESERVED 5000

/* ---- Addresses ----------------------------------------------------- */

#ifndef _IN_ADDR_T_DECLARED
#define _IN_ADDR_T_DECLARED
typedef unsigned long in_addr_t;
#endif
#ifndef _IN_PORT_T_DECLARED
#define _IN_PORT_T_DECLARED
typedef unsigned short in_port_t;
#endif

struct in_addr {
    unsigned long s_addr;
};

#define IN_CLASSA(i)        (((long)(i) & 0x80000000L) == 0)
#define IN_CLASSA_NET       0xff000000UL
#define IN_CLASSA_NSHIFT    24
#define IN_CLASSA_HOST      0x00ffffffUL
#define IN_CLASSA_MAX       128
#define IN_CLASSB(i)        (((long)(i) & 0xc0000000L) == 0x80000000L)
#define IN_CLASSB_NET       0xffff0000UL
#define IN_CLASSB_NSHIFT    16
#define IN_CLASSB_HOST      0x0000ffffUL
#define IN_CLASSB_MAX       65536
#define IN_CLASSC(i)        (((long)(i) & 0xe0000000L) == 0xc0000000L)
#define IN_CLASSC_NET       0xffffff00UL
#define IN_CLASSC_NSHIFT    8
#define IN_CLASSC_HOST      0x000000ffUL
#define IN_CLASSD(i)        (((long)(i) & 0xf0000000L) == 0xe0000000L)
#define IN_MULTICAST(i)     IN_CLASSD(i)

#define INADDR_ANY          0x00000000UL
#define INADDR_BROADCAST    0xffffffffUL
#define INADDR_NONE         0xffffffffUL
#define INADDR_LOOPBACK     0x7f000001UL
#define INADDR_UNSPEC_GROUP 0xe0000000UL
#define INADDR_ALLHOSTS_GROUP 0xe0000001UL
#define IN_LOOPBACKNET      127

#define INET_ADDRSTRLEN     16

struct sockaddr_in {
    unsigned char  sin_len;
    unsigned char  sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    char           sin_zero[8];
};

/* ---- IP options (setsockopt, level IPPROTO_IP) --------------------- */

#define IP_OPTIONS          1
#define IP_HDRINCL          2
#define IP_TOS              3
#define IP_TTL              4
#define IP_RECVOPTS         5
#define IP_RECVRETOPTS      6
#define IP_RECVDSTADDR      7
#define IP_RETOPTS          8
#define IP_MULTICAST_IF     9
#define IP_MULTICAST_TTL    10
#define IP_MULTICAST_LOOP   11
#define IP_ADD_MEMBERSHIP   12
#define IP_DROP_MEMBERSHIP  13

#define IP_DEFAULT_MULTICAST_TTL  1
#define IP_DEFAULT_MULTICAST_LOOP 1
#define IP_MAX_MEMBERSHIPS        20

struct ip_mreq {
    struct in_addr imr_multiaddr;
    struct in_addr imr_interface;
};

/* ---- Byte order ---------------------------------------------------- */

/* The stack exports these calls. The macros below do the same work
   without a call. */
#undef htonl
#undef htons
#undef ntohl
#undef ntohs
unsigned long  _System htonl(unsigned long x);
unsigned long  _System ntohl(unsigned long x);
unsigned short _System htons(unsigned short x);
unsigned short _System ntohs(unsigned short x);
unsigned long  _System lswap(unsigned long x);
unsigned short _System bswap(unsigned short x);

#define htonl(x) ((unsigned long)__builtin_bswap32(x))
#define ntohl(x) ((unsigned long)__builtin_bswap32(x))
#define htons(x) ((unsigned short)__builtin_bswap16(x))
#define ntohs(x) ((unsigned short)__builtin_bswap16(x))

#ifdef __cplusplus
}
#endif

#endif /* _NETINET_IN_H_ */
