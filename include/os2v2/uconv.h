/*
 * uconv.h - the code page conversion API of UCONV.DLL for 32-bit OS/2
 * (Warp 4 and later), for clang-retro (i386-pc-os2): conversion objects
 * that change text in a code page to UCS-2, and back.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __UCONV_H
#define __UCONV_H

#include <unidef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void *UconvObject;

/* The byte order of UCS-2 text */
typedef struct _conv_endian_t {
    USHORT source;
    USHORT target;
} conv_endian_t;

#define ENDIAN_SYSTEM 0x0000
#define ENDIAN_BIG    0xfeff
#define ENDIAN_LITTLE 0xfffe

/* A range of user-defined characters */
typedef struct _udcrange_t {
    USHORT first;
    USHORT last;
} udcrange_t;

/* The attributes of a conversion object */
typedef struct _uconv_attribute_t {
    ULONG         version;
    char          mb_min_len;
    char          mb_max_len;
    char          usc_min_len;
    char          usc_max_len;
    USHORT        esid;
    char          options;
    char          state;
    conv_endian_t endian;
    ULONG         displaymask;
    ULONG         converttype;
    USHORT        subchar_len;
    USHORT        subuni_len;
    char          subchar[16];
    UniChar       subuni[8];
} uconv_attribute_t;

/* displaymask: which control codes are data */
#define DSPMASK_DATA    0xffffffffUL
#define DSPMASK_DISPLAY 0x00000000UL
#define DSPMASK_TAB     0x00000200UL
#define DSPMASK_LF      0x00000400UL
#define DSPMASK_CR      0x00002000UL
#define DSPMASK_CRLF    0x00002400UL

/* converttype */
#define CVTTYPE_CTRL7F  0x00000001UL
#define CVTTYPE_CDRA    0x00000002UL
#define CVTTYPE_PATH    0x00000004UL

/* options: what to do with characters that cannot be converted */
#define UCONV_OPTION_SUBSTITUTE_FROM_UNICODE 1
#define UCONV_OPTION_SUBSTITUTE_TO_UNICODE   2
#define UCONV_OPTION_SUBSTITUTE_BOTH         3

int APIENTRY UniCreateUconvObject(UniChar *code_set, UconvObject *uobj);
int APIENTRY UniQueryUconvObject(UconvObject uobj, uconv_attribute_t *attr,
                                 size_t size, char first[256],
                                 char other[256], udcrange_t udcrange[32]);
int APIENTRY UniSetUconvObject(UconvObject uobj, uconv_attribute_t *attr);
int APIENTRY UniUconvToUcs(UconvObject uobj, void **inbuf, size_t *inbytes,
                           UniChar **outbuf, size_t *outchars,
                           size_t *subst);
int APIENTRY UniUconvFromUcs(UconvObject uobj, UniChar **inbuf,
                             size_t *inchars, void **outbuf,
                             size_t *outbytes, size_t *subst);
int APIENTRY UniFreeUconvObject(UconvObject uobj);
int APIENTRY UniMapCpToUcsCp(ULONG ulCodePage, UniChar *ucsCodePage,
                             size_t n);
int APIENTRY UniStrFromUcs(UconvObject co, char *target, UniChar *source,
                           int len);
int APIENTRY UniStrToUcs(UconvObject co, UniChar *target, char *source,
                         int len);

#ifdef __cplusplus
}
#endif

#endif /* __UCONV_H */
