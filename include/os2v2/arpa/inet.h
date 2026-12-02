/*
 * arpa/inet.h - the Internet address calls of the OS/2 TCP/IP stack
 * (TCPIP32.DLL), for clang-retro (i386-pc-os2): change addresses from
 * text to binary, and back. This header replaces the one of the C
 * library, and also gives its byte order macros (netinet/in.h).
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _ARPA_INET_H_
#define _ARPA_INET_H_
#define __ARPA_INET_H__

#include <sys/types.h>
#include <netinet/in.h>

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

unsigned long  _System inet_addr(const char *cp);
int            _System inet_aton(const char *cp, struct in_addr *addr);
unsigned long  _System inet_lnaof(struct in_addr in);
unsigned long  _System inet_netof(struct in_addr in);
struct in_addr _System inet_makeaddr(unsigned long net, unsigned long lna);
unsigned long  _System inet_network(const char *cp);
char          *_System inet_ntoa(struct in_addr in);
char          *_System inet_neta(unsigned long src, char *dst, size_t size);
char          *_System inet_net_ntop(int af, const void *src, int bits,
                                     char *dst, size_t size);
int            _System inet_net_pton(int af, const char *src, void *dst,
                                     size_t size);
int            _System inet_pton(int af, const char *src, void *dst);
const char    *_System inet_ntop(int af, const void *src, char *dst,
                                 size_t size);
unsigned int   _System inet_nsap_addr(const char *ascii,
                                      unsigned char *binary, int maxlen);
char          *_System inet_nsap_ntoa(int binlen,
                                      const unsigned char *binary,
                                      char *ascii);

#ifdef __cplusplus
}
#endif

#endif /* _ARPA_INET_H_ */
