# Completeness

The SDK is **68%** complete. This page tells how we measure this number,
and gives the number for each area of the API.

## The reference

The reference is the set of entry points of the OS/2 system DLLs
(DOSCALLS, VIOCALLS, PMWIN, PMGPI, PMWP, MMIO, TCPIP32, OPENGL and the
others). The import lists `lib/os2-16.lnk` (OS/2 1.x) and
`lib/os2-32.lnk` (OS/2 2.x to 4.5) contain all of these entry points.
`tools/gen-imports.py` made the lists from the DLL export lists of Open
Watcom (names and ordinals only).

The SDK imports 100% of these entry points. Thus, a program can link to
each one of them. But a program can easily call an entry point only when a
header declares it.

## The method

1. Each `import` line of an import list is one entry point.
2. An entry point is "declared" when a header in `include/os21x` (16-bit)
   or `include/os2v2` (32-bit) declares a function with the same name.
   The headers in subdirectories, such as `GL/`, are included.
   A declaration is an `APIENTRY`, `GLAPIENTRY`, `EXPENTRY` or `_System`
   (the TCP/IP headers) function,
   or an inline function of `bsesub.h`.
3. The comparison ignores the case of letters, because the 16-bit names
   are upper case (`VIOWRTTTY`). The 32-bit list gives the 16-bit Vio, Kbd
   and Mou entry points as `VIO16WRTTTY`. The comparison removes the `16`.
4. Completeness is the number of declared entry points, divided by the
   number of entry points. The result is rounded down. The README number
   is for the two targets together.

The method counts only functions. It does not count structures,
constants, messages or resources. The tests check the structures that the
headers declare (refer to [Testing](testing.md)).

The reference contains all the exports of each DLL. Some exports are
internal to OS/2, and the Workplace Shell exports include many SOM
methods. Thus, 100% is a strict limit.

## Do the measurement again

```sh
python3 tools/completeness.py          # print the report
python3 tools/completeness.py --check  # compare the report with the docs
```

CI runs `--check`. When you add a declaration to a header, run the
script. Then copy the new table into this page, and the new number into
this page and into `README.md`.

## The result for each area

The script puts each DLL into one area. The `AREAS` list of
`tools/completeness.py` gives the DLLs of each area.

<!-- completeness:begin -->
| Area | Target | Entry points | Declared | Completeness |
| --- | --- | ---: | ---: | ---: |
| Control Program (Dos) | 16-bit (OS/2 1.x) | 258 | 177 | 68% |
| Video, keyboard, mouse (Vio, Kbd, Mou) | 16-bit (OS/2 1.x) | 130 | 100 | 76% |
| PM windows and shell (Win, Prf, Drg, Hlp) | 16-bit (OS/2 1.x) | 398 | 232 | 58% |
| PM graphics and printing (Gpi, Spl, Dev) | 16-bit (OS/2 1.x) | 271 | 219 | 80% |
| **All areas** | **16-bit (OS/2 1.x)** | **1057** | **728** | **68%** |
| Control Program (Dos) | 32-bit (OS/2 2.x to 4.5) | 231 | 200 | 86% |
| Video, keyboard, mouse (Vio, Kbd, Mou) | 32-bit (OS/2 2.x to 4.5) | 110 | 72 | 65% |
| PM windows and shell (Win, Prf, Drg, Hlp) | 32-bit (OS/2 2.x to 4.5) | 360 | 304 | 84% |
| PM graphics and printing (Gpi, Spl, Dev) | 32-bit (OS/2 2.x to 4.5) | 341 | 288 | 84% |
| Workplace Shell (Wp, Som) | 32-bit (OS/2 2.x to 4.5) | 328 | 28 | 8% |
| Multimedia (MMIO, MCI, DIVE) | 32-bit (OS/2 2.x to 4.5) | 192 | 53 | 27% |
| TCP/IP | 32-bit (OS/2 2.x to 4.5) | 183 | 135 | 73% |
| OpenGL | 32-bit (OS/2 2.x to 4.5) | 591 | 474 | 80% |
| Unicode and REXX | 32-bit (OS/2 2.x to 4.5) | 124 | 116 | 93% |
| **All areas** | **32-bit (OS/2 2.x to 4.5)** | **2460** | **1670** | **67%** |
| **All areas** | **Both** | **3517** | **2398** | **68%** |
<!-- completeness:end -->
