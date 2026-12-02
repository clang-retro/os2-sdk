/*
 * ftpapi.h - the FTP client calls of FTPAPI.DLL (OS/2 TCP/IP), for
 * clang-retro (i386-pc-os2). Each call connects to the host, logs on,
 * does one FTP operation, and keeps the connection for the next call.
 * ftplogoff closes all the connections. A call returns -1 on an error,
 * and ftp_errno then gives the FTP error code.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _FTPAPI_H_
#define _FTPAPI_H_

#ifndef _System
#define _System
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The transfer types */
#define T_ASCII  1
#define T_EBCDIC 2
#define T_BINARY 3

/* The error codes of ftp_errno */
#define FTPSERVICE    1
#define FTPHOST       2
#define FTPSOCKET     3
#define FTPCONNECT    4
#define FTPLOGIN      5
#define FTPABORT      6
#define FTPLOCALFILE  7
#define FTPDATACONN   8
#define FTPCOMMAND    9
#define FTPPROXYTHIRD 10
#define FTPNOPRIMARY  11
#define FTPNOXLATETBL 12

/* The return codes of ping and ftpping */
#define PINGREPLY  (-1)
#define PINGSOCKET (-3)
#define PINGPROTO  (-4)
#define PINGSEND   (-5)
#define PINGRECV   (-6)
#define PINGHOST   (-7)

int  _System ftpappend(char *host, char *userid, char *passwd, char *acct,
                       char *local, char *remote, int transfertype);
int  _System ftpcd(char *host, char *userid, char *passwd, char *acct,
                   char *dir);
int  _System ftpdelete(char *host, char *userid, char *passwd, char *acct,
                       char *name);
int  _System ftpdir(char *host, char *userid, char *passwd, char *acct,
                    char *local, char *pattern);
int  _System ftpget(char *host, char *userid, char *passwd, char *acct,
                    char *local, char *remote, char *mode,
                    int transfertype);
int  _System ftpls(char *host, char *userid, char *passwd, char *acct,
                   char *local, char *pattern);
int  _System ftpmkd(char *host, char *userid, char *passwd, char *acct,
                    char *dir);
int  _System ftpproxy(char *host1, char *userid1, char *passwd1,
                      char *acct1, char *host2, char *userid2,
                      char *passwd2, char *acct2, char *fn1, char *fn2,
                      int transfertype);
int  _System ftpput(char *host, char *userid, char *passwd, char *acct,
                    char *local, char *remote, int transfertype);
int  _System ftpputunique(char *host, char *userid, char *passwd,
                          char *acct, char *local, char *remote,
                          int transfertype);
int  _System ftppwd(char *host, char *userid, char *passwd, char *acct,
                    char *directory, int dirlen);
int  _System ftpquote(char *host, char *userid, char *passwd, char *acct,
                      char *quotestr);
int  _System ftprename(char *host, char *userid, char *passwd, char *acct,
                       char *namefrom, char *nameto);
int  _System ftprmd(char *host, char *userid, char *passwd, char *acct,
                    char *dir);
int  _System ftpsite(char *host, char *userid, char *passwd, char *acct,
                     char *sitestr);
int  _System ftpsys(char *host, char *userid, char *passwd, char *acct,
                    char *buf, int buflen);
void _System ftplogoff(void);
int  _System ftp_errno(void);
int  _System ftpver(char *buf, int buflen);
int  _System ftptrcon(char *filename, int mode);
int  _System ftptrcoff(void);

/* Send an ICMP echo request of len bytes to a host. */
int  _System ping(unsigned long addr, int len);
int  _System ftpping(char *host, int len, unsigned long *addr);

#ifdef __cplusplus
}
#endif

#endif /* _FTPAPI_H_ */
