/*
 * unidef.h - the Unicode and locale API of LIBUNI.DLL for 32-bit OS/2
 * (Warp 4 and later), for clang-retro (i386-pc-os2): locale objects,
 * UniChar strings, character classes, case transforms and the ULS_
 * error codes. The conversion API (UCONV.DLL) is in uconv.h.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __UNIDEF_H
#define __UNIDEF_H

#include <stddef.h>
#include <os2def.h>

#ifdef __cplusplus
extern "C" {
#endif

struct tm;

/* A UCS-2 character. */
typedef unsigned short UniChar;

typedef void        *LocaleObject;
typedef void        *AttrObject;
typedef void        *XformObject;
typedef unsigned int LocaleToken;
typedef int          LocaleItem;

/* ---- Error codes (ULS_) -------------------------------------------- */

#define ULS_SUCCESS         0
#define ULS_API_ERROR_BASE  0x00020400
#define ULS_OTHER            (ULS_API_ERROR_BASE + 1)
#define ULS_ILLEGALSEQUENCE  (ULS_API_ERROR_BASE + 2)
#define ULS_MAXFILESPERPROC  (ULS_API_ERROR_BASE + 3)
#define ULS_MAXFILES         (ULS_API_ERROR_BASE + 4)
#define ULS_NOOP             (ULS_API_ERROR_BASE + 5)
#define ULS_TOOMANYKBD       (ULS_API_ERROR_BASE + 6)
#define ULS_KBDNOTFOUND      (ULS_API_ERROR_BASE + 7)
#define ULS_BADHANDLE        (ULS_API_ERROR_BASE + 8)
#define ULS_NODEAD           (ULS_API_ERROR_BASE + 9)
#define ULS_NOSCAN           (ULS_API_ERROR_BASE + 10)
#define ULS_INVALIDSCAN      (ULS_API_ERROR_BASE + 11)
#define ULS_NOTIMPLEMENTED   (ULS_API_ERROR_BASE + 12)
#define ULS_NOMEMORY         (ULS_API_ERROR_BASE + 13)
#define ULS_INVALID          (ULS_API_ERROR_BASE + 14)
#define ULS_BADOBJECT        (ULS_API_ERROR_BASE + 15)
#define ULS_NOTOKEN          (ULS_API_ERROR_BASE + 16)
#define ULS_NOMATCH          (ULS_API_ERROR_BASE + 17)
#define ULS_BUFFERFULL       (ULS_API_ERROR_BASE + 18)
#define ULS_RANGE            (ULS_API_ERROR_BASE + 19)
#define ULS_UNSUPPORTED      (ULS_API_ERROR_BASE + 20)
#define ULS_BADATTR          (ULS_API_ERROR_BASE + 21)
#define ULS_VERSION          (ULS_API_ERROR_BASE + 22)

/* ---- Locale objects ------------------------------------------------ */

/* How a locale is given to UniCreateLocaleObject and the others */
#define UNI_TOKEN_POINTER      1
#define UNI_MBS_STRING_POINTER 2
#define UNI_UCS_STRING_POINTER 3

/* The UniLconv structure of UniQueryLocaleInfo */
struct UniLconv {
    UniChar *decimal_point;
    UniChar *thousands_sep;
    short   *grouping;
    UniChar *int_curr_symbol;
    UniChar *currency_symbol;
    UniChar *mon_decimal_point;
    UniChar *mon_thousands_sep;
    short   *mon_grouping;
    UniChar *positive_sign;
    UniChar *negative_sign;
    short    int_frac_digits;
    short    frac_digits;
    short    p_cs_precedes;
    short    p_sep_by_space;
    short    n_cs_precedes;
    short    n_sep_by_space;
    short    p_sign_posn;
    short    n_sign_posn;
    short    os2_mondecpt;
    UniChar *debit_sign;
    UniChar *credit_sign;
    UniChar *left_parenthesis;
    UniChar *right_parenthesis;
};
typedef struct UniLconv UNILCONV;

/* The locale items of UniQueryLocaleItem */
#define LOCI_sDateTime         1
#define LOCI_sShortDate        2
#define LOCI_sTimeFormat       3
#define LOCI_s1159             4
#define LOCI_s2359             5
#define LOCI_sAbbrevDayName7   6
#define LOCI_sAbbrevDayName1   7
#define LOCI_sAbbrevDayName2   8
#define LOCI_sAbbrevDayName3   9
#define LOCI_sAbbrevDayName4   10
#define LOCI_sAbbrevDayName5   11
#define LOCI_sAbbrevDayName6   12
#define LOCI_sDayName7         13
#define LOCI_sDayName1         14
#define LOCI_sDayName2         15
#define LOCI_sDayName3         16
#define LOCI_sDayName4         17
#define LOCI_sDayName5         18
#define LOCI_sDayName6         19
#define LOCI_sAbbrevMonthName1 20
#define LOCI_sAbbrevMonthName2 21
#define LOCI_sAbbrevMonthName3 22
#define LOCI_sAbbrevMonthName4 23
#define LOCI_sAbbrevMonthName5 24
#define LOCI_sAbbrevMonthName6 25
#define LOCI_sAbbrevMonthName7 26
#define LOCI_sAbbrevMonthName8 27
#define LOCI_sAbbrevMonthName9 28
#define LOCI_sAbbrevMonthName10 29
#define LOCI_sAbbrevMonthName11 30
#define LOCI_sAbbrevMonthName12 31
#define LOCI_sMonthName1       32
#define LOCI_sMonthName2       33
#define LOCI_sMonthName3       34
#define LOCI_sMonthName4       35
#define LOCI_sMonthName5       36
#define LOCI_sMonthName6       37
#define LOCI_sMonthName7       38
#define LOCI_sMonthName8       39
#define LOCI_sMonthName9       40
#define LOCI_sMonthName10      41
#define LOCI_sMonthName11      42
#define LOCI_sMonthName12      43
#define LOCI_sDecimal          44
#define LOCI_sThousand         45
#define LOCI_sYesString        46
#define LOCI_sNoString         47
#define LOCI_sCurrency         48
#define LOCI_sCodeSet          49
#define LOCI_xLocaleToken      50
#define LOCI_xWinLocale        51
#define LOCI_iLocaleResnum     52
#define LOCI_sNativeDigits     53

int APIENTRY UniCreateLocaleObject(int locale_spec_type,
                                   const void *locale_spec,
                                   LocaleObject *locale_object_ptr);
int APIENTRY UniQueryLocaleObject(const LocaleObject locale_object,
                                  int category, int locale_spec_type,
                                  void **locale_spec_ptr);
int APIENTRY UniFreeLocaleObject(LocaleObject locale_object);
int APIENTRY UniFreeMem(void *memory_ptr);
int APIENTRY UniLocaleStrToToken(int locale_string_type,
                                 const void *locale_string,
                                 LocaleToken *locale_token_ptr);
int APIENTRY UniLocaleTokenToStr(const LocaleToken locale_token,
                                 int locale_string_type,
                                 void **locale_string_ptr);
int APIENTRY UniQueryLocaleInfo(const LocaleObject locale_object,
                                struct UniLconv **UniLconv_addr_ptr);
int APIENTRY UniFreeLocaleInfo(struct UniLconv *UniLconv_addr);
int APIENTRY UniQueryLocaleItem(const LocaleObject locale_object,
                                LocaleItem item,
                                UniChar **info_item_addr_ptr);
int APIENTRY UniMapCtryToLocale(unsigned long ulCountryCode,
                                UniChar *ucsLocaleName, size_t n);

/* OS/2 Warp 4.5 and later: user locales, and the locale lists */
int APIENTRY UniQueryLocaleValue(const LocaleObject locale_object,
                                 LocaleItem item, int *info_item);
int APIENTRY UniQueryLocaleList(int flag, UniChar *uniBuffer,
                                int uniBufsz);
int APIENTRY UniQueryLanguageName(UniChar *lang, UniChar *isolang,
                                  UniChar **infoitem);
int APIENTRY UniQueryCountryName(UniChar *country, UniChar *isolang,
                                 UniChar **infoitem);
int APIENTRY UniMakeUserLocale(UniChar *name, UniChar *basename);
int APIENTRY UniSetUserLocaleItem(UniChar *locale, int item, int type,
                                  void *value);
int APIENTRY UniDeleteUserLocale(UniChar *locale);
int APIENTRY UniCompleteUserLocale(void);

/* UniQueryLocaleList: which locales */
#define UNI_SYSTEM_LOCALES 1
#define UNI_USER_LOCALES   2

/* ---- Locale-sensitive conversions ---------------------------------- */

size_t   APIENTRY UniStrftime(const LocaleObject locale_object,
                              UniChar *ucs, size_t maxsize,
                              const UniChar *format,
                              const struct tm *time_ptr);
UniChar *APIENTRY UniStrptime(const LocaleObject locale_object,
                              const UniChar *buf, const UniChar *fmt,
                              struct tm *time_ptr);
int      APIENTRY UniStrfmon(const LocaleObject locale_object,
                             UniChar *ucs, size_t maxsize,
                             const UniChar *format, ...);
int      APIENTRY UniStrcoll(const LocaleObject locale_object,
                             const UniChar *ucs1, const UniChar *ucs2);
size_t   APIENTRY UniStrxfrm(const LocaleObject locale_object,
                             UniChar *ucs1, const UniChar *ucs2, size_t n);
int      APIENTRY UniStrcmpi(const LocaleObject locale_object,
                             const UniChar *ucs1, const UniChar *ucs2);
int      APIENTRY UniStrncmpi(const LocaleObject locale_object,
                              const UniChar *ucs1, const UniChar *ucs2,
                              const size_t n);
int      APIENTRY UniStrtod(const LocaleObject locale_object,
                            const UniChar *ucs, UniChar **end_ptr,
                            double *result_ptr);
int      APIENTRY UniStrtol(const LocaleObject locale_object,
                            const UniChar *ucs, UniChar **end_ptr, int base,
                            long *result_ptr);
int      APIENTRY UniStrtoul(const LocaleObject locale_object,
                             const UniChar *ucs, UniChar **end_ptr, int base,
                             unsigned long *result_ptr);

/* ---- UniChar strings ----------------------------------------------- */

UniChar *APIENTRY UniStrcat(UniChar *ucs1, const UniChar *ucs2);
UniChar *APIENTRY UniStrchr(const UniChar *ucs, UniChar uc);
int      APIENTRY UniStrcmp(const UniChar *ucs1, const UniChar *ucs2);
UniChar *APIENTRY UniStrcpy(UniChar *ucs1, const UniChar *ucs2);
size_t   APIENTRY UniStrcspn(const UniChar *ucs1, const UniChar *ucs2);
size_t   APIENTRY UniStrlen(const UniChar *ucs1);
UniChar *APIENTRY UniStrncat(UniChar *ucs1, const UniChar *ucs2, size_t n);
int      APIENTRY UniStrncmp(const UniChar *ucs1, const UniChar *ucs2,
                             size_t n);
UniChar *APIENTRY UniStrncpy(UniChar *ucs1, const UniChar *ucs2, size_t n);
UniChar *APIENTRY UniStrpbrk(const UniChar *ucs1, const UniChar *ucs2);
UniChar *APIENTRY UniStrrchr(const UniChar *ucs, UniChar uc);
size_t   APIENTRY UniStrspn(const UniChar *ucs1, const UniChar *ucs2);
UniChar *APIENTRY UniStrstr(const UniChar *ucs1, const UniChar *ucs2);
UniChar *APIENTRY UniStrtok(UniChar *ucs1, const UniChar *ucs2);
UniChar *APIENTRY UniStrupr(UniChar *ustr);
UniChar *APIENTRY UniStrlwr(UniChar *ustr);
UniChar  APIENTRY UniToupper(UniChar uc);
UniChar  APIENTRY UniTolower(UniChar uc);

/* ---- Character classes --------------------------------------------- */

int APIENTRY UniQueryAlnum(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryAlpha(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryBlank(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryCntrl(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryDigit(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryGraph(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryLower(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryPrint(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryPunct(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQuerySpace(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryUpper(const LocaleObject locale_object, UniChar uc);
int APIENTRY UniQueryXdigit(const LocaleObject locale_object, UniChar uc);

/* Attribute objects: a class given by its name, such as "alpha" */
int APIENTRY UniCreateAttrObject(const LocaleObject locale_object,
                                 const UniChar *attr_name,
                                 AttrObject *attr_object_ptr);
int APIENTRY UniQueryCharAttr(AttrObject attr_object, UniChar uc);
int APIENTRY UniScanForAttr(AttrObject attr_object, const UniChar *ucs,
                            size_t num_elems, ULONG inverse_op,
                            size_t *offset_ptr);
int APIENTRY UniFreeAttrObject(AttrObject attr_object);

/* The character type bits of UniQueryChar and UniQueryAttr */
#define CT_UPPER  0x0001
#define CT_LOWER  0x0002
#define CT_DIGIT  0x0004
#define CT_SPACE  0x0008
#define CT_PUNCT  0x0010
#define CT_CNTRL  0x0020
#define CT_BLANK  0x0040
#define CT_XDIGIT 0x0080
#define CT_ALPHA  0x0100
#define CT_ALNUM  0x0200
#define CT_GRAPH  0x0400
#define CT_PRINT  0x0800
#define CT_NUMBER 0x1000
#define CT_SYMBOL 0x2000
#define CT_ASCII  0x8000

/* The type of a character, from UniQueryCharType */
typedef struct _UNICTYPE {
    USHORT itype;
    CHAR   bidi;
    CHAR   charset;
    USHORT extend;
    USHORT codepage;
} UNICTYPE;

ULONG     APIENTRY UniQueryAttr(UniChar *name);
ULONG     APIENTRY UniQueryChar(UniChar uc, ULONG attr);
UNICTYPE *APIENTRY UniQueryCharType(UniChar uchr);
ULONG     APIENTRY UniQueryCharTypeTable(ULONG *count, UNICTYPE **unictype);
int       APIENTRY UniQueryNumericValue(UniChar uc);
ULONG     APIENTRY UniQueryStringType(UniChar *ustr, int size,
                                      USHORT *outstr, int kind);

/* ---- Transforms ---------------------------------------------------- */

int     APIENTRY UniCreateTransformObject(const LocaleObject locale_object,
                                          const UniChar *xtype,
                                          XformObject *xform_object_ptr);
int     APIENTRY UniTransformStr(XformObject xform_object,
                                 const UniChar *InpBuf, int *InpSize,
                                 UniChar *OutBuf, int *OutSize);
int     APIENTRY UniFreeTransformObject(XformObject xform_object);
UniChar APIENTRY UniTransLower(const LocaleObject locale_object, UniChar uc);
UniChar APIENTRY UniTransUpper(const LocaleObject locale_object, UniChar uc);

#ifdef __cplusplus
}
#endif

#endif /* __UNIDEF_H */
