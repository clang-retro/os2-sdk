/*
 * resolv.h - the name server resolver of the OS/2 TCP/IP stack
 * (TCPIP32.DLL), for clang-retro (i386-pc-os2): make and send name
 * server queries, and compress and expand domain names. The calls have
 * the BIND names (res_query is __res_query in the DLL).
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RESOLV_H_
#define _RESOLV_H_

#include <sys/types.h>
#include <netinet/in.h>

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Name server messages ------------------------------------------ */

#define NAMESERVER_PORT 53
#define PACKETSZ        512
#define MAXDNAME        1025
#define MAXCDNAME       255
#define MAXLABEL        63
#define HFIXEDSZ        12
#define QFIXEDSZ        4
#define RRFIXEDSZ       10
#define INT32SZ         4
#define INT16SZ         2

/* Opcodes */
#define QUERY           0x0
#define IQUERY          0x1
#define STATUS          0x2

/* Classes */
#define C_IN            1
#define C_CHAOS         3
#define C_HS            4
#define C_ANY           255

/* Types */
#define T_A             1
#define T_NS            2
#define T_CNAME         5
#define T_SOA           6
#define T_PTR           12
#define T_HINFO         13
#define T_MINFO         14
#define T_MX            15
#define T_TXT           16
#define T_AAAA          28
#define T_ANY           255

/* ---- The resolver -------------------------------------------------- */

#define res_init        __res_init
#define res_query       __res_query
#define res_search      __res_search
#define res_querydomain __res_querydomain
#define res_mkquery     __res_mkquery
#define res_send        __res_send
#define res_close       __res_close
#define dn_comp         __dn_comp
#define dn_expand       __dn_expand
#define dn_skipname     __dn_skipname
#define putshort        __putshort
#define putlong         __putlong
#define hostalias       __hostalias
#define b64_ntop        __b64_ntop
#define b64_pton        __b64_pton
#define res_hnok        __res_hnok
#define res_ownok       __res_ownok
#define res_mailok      __res_mailok
#define res_dnok        __res_dnok
#define p_class         __p_class
#define p_type          __p_type
#define p_time          __p_time
#define dn_count_labels __dn_count_labels
#define loc_aton        __loc_aton
#define loc_ntoa        __loc_ntoa

int  _System __res_init(void);
int  _System __res_query(const char *dname, int cls, int type,
                         unsigned char *answer, int anslen);
int  _System __res_search(const char *dname, int cls, int type,
                          unsigned char *answer, int anslen);
int  _System __res_querydomain(const char *name, const char *domain,
                               int cls, int type, unsigned char *answer,
                               int anslen);
int  _System __res_mkquery(int op, const char *dname, int cls, int type,
                           const unsigned char *data, int datalen,
                           const unsigned char *newrr, unsigned char *buf,
                           int buflen);
int  _System __res_send(const unsigned char *msg, int msglen,
                        unsigned char *answer, int anslen);
void _System __res_close(void);

int  _System __dn_comp(const char *exp_dn, unsigned char *comp_dn,
                       int length, unsigned char **dnptrs,
                       unsigned char **lastdnptr);
int  _System __dn_expand(const unsigned char *msg,
                         const unsigned char *eomorig,
                         const unsigned char *comp_dn, char *exp_dn,
                         int length);
int  _System __dn_skipname(const unsigned char *comp_dn,
                           const unsigned char *eom);
int  _System __dn_count_labels(char *name);

unsigned short _System _getshort(const unsigned char *msgp);
unsigned long  _System _getlong(const unsigned char *msgp);
void           _System __putshort(unsigned short s, unsigned char *msgp);
void           _System __putlong(unsigned long l, unsigned char *msgp);

const char *_System __hostalias(const char *name);
int  _System __b64_ntop(unsigned char const *src, size_t srclength,
                        char *target, size_t targsize);
int  _System __b64_pton(char const *src, unsigned char *target,
                        size_t targsize);
int  _System __res_hnok(const char *dn);
int  _System __res_ownok(const char *dn);
int  _System __res_mailok(const char *dn);
int  _System __res_dnok(const char *dn);
const char *_System __p_class(int cls);
const char *_System __p_type(int type);
char       *_System __p_time(unsigned long value);
int         _System __loc_aton(const char *ascii, unsigned char *binary);
const char *_System __loc_ntoa(const unsigned char *binary, char *ascii);

#ifdef __cplusplus
}
#endif

#endif /* _RESOLV_H_ */
