/*
 * netdb.h - the host, network, protocol and service databases of the
 * OS/2 TCP/IP stack (TCPIP32.DLL), for clang-retro (i386-pc-os2). The
 * host calls use the name server or the HOSTS file of the system.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _NETDB_H_
#define _NETDB_H_

#include <sys/types.h>

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct hostent {
    char  *h_name;
    char **h_aliases;
    int    h_addrtype;
    int    h_length;
    char **h_addr_list;
#define h_addr h_addr_list[0]
};

struct netent {
    char         *n_name;
    char        **n_aliases;
    int           n_addrtype;
    unsigned long n_net;
};

struct servent {
    char  *s_name;
    char **s_aliases;
    int    s_port;
    char  *s_proto;
};

struct protoent {
    char  *p_name;
    char **p_aliases;
    int    p_proto;
};

/* The errors of the host calls (herror, hstrerror) */
#define NETDB_INTERNAL  (-1)
#define NETDB_SUCCESS   0
#define HOST_NOT_FOUND  1
#define TRY_AGAIN       2
#define NO_RECOVERY     3
#define NO_DATA         4
#define NO_ADDRESS      NO_DATA

struct hostent  *_System gethostbyname(const char *name);
struct hostent  *_System gethostbyname2(const char *name, int af);
struct hostent  *_System gethostbyaddr(const char *addr, int len, int type);
struct hostent  *_System gethostent(void);
void             _System sethostent(int stayopen);
void             _System endhostent(void);
/* The SOCKS version of gethostbyname */
struct hostent  *_System rgethostbyname(const char *name);

struct netent   *_System getnetbyname(const char *name);
struct netent   *_System getnetbyaddr(unsigned long net, int type);
struct netent   *_System getnetent(void);
void             _System setnetent(int stayopen);
void             _System endnetent(void);

struct protoent *_System getprotobyname(const char *name);
struct protoent *_System getprotobynumber(int proto);
struct protoent *_System getprotoent(void);
void             _System setprotoent(int stayopen);
void             _System endprotoent(void);

struct servent  *_System getservbyname(const char *name, const char *proto);
struct servent  *_System getservbyport(int port, const char *proto);
struct servent  *_System getservent(void);
void             _System setservent(int stayopen);
void             _System endservent(void);

void             _System herror(const char *s);
const char      *_System hstrerror(int err);

/* The name of this host. */
int _System gethostname(char *name, size_t namelen);

/* Run a command on a remote host. */
int _System rexec(char **ahost, int rport, char *name, char *pass,
                  char *cmd, int *fd2p);

#ifdef __cplusplus
}
#endif

#endif /* _NETDB_H_ */
