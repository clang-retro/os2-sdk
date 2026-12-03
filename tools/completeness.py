#!/usr/bin/env python3
"""Measure how much of the OS/2 API the SDK headers declare.

    completeness.py            print the report (Markdown)
    completeness.py --check    fail if docs/completeness.md or README.md
                               does not agree with the report

The reference is the list of entry points of the OS/2 system DLLs, which
is lib/os2-16.lnk (OS/2 1.x) and lib/os2-32.lnk (OS/2 2.x to 4.5). The
SDK imports every one of them. An entry point is "done" when a header of
include/os21x (16-bit) or include/os2v2 (32-bit), or a subdirectory such
as GL/, declares a function of that name. The completeness is the number
of done entry points, divided by
the number of entry points, for the two targets together.

Copyright (C) clang-retro contributors.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

BEGIN = "<!-- completeness:begin -->"
END = "<!-- completeness:end -->"

# The functional areas, and the system DLLs of each area. A DLL that is
# not here is in "Other".
AREAS = [
    ("Control Program (Dos)",
     {"DOSCALLS", "QUECALLS", "NLS", "MSG", "SESMGR", "NAMPIPES",
      "MONCALLS", "OS2SM"}),
    ("Video, keyboard, mouse (Vio, Kbd, Mou)",
     {"VIOCALLS", "KBDCALLS", "MOUCALLS", "ANSICALL"}),
    ("PM windows and shell (Win, Prf, Drg, Hlp)",
     {"PMWIN", "PMSHAPI", "PMCTLS", "PMDRAG", "HELPMGR", "PMVIOP"}),
    ("PM graphics and printing (Gpi, Spl, Dev)",
     {"PMGPI", "PMSPL"}),
    ("Workplace Shell (Wp, Som)", {"PMWP"}),
    ("Multimedia (MMIO, MCI, DIVE)",
     {"MMIO", "MDM", "MCIAPI", "RTMIDI", "DIVE", "SW"}),
    ("TCP/IP", {"TCPIP32", "FTPAPI"}),
    ("OpenGL", {"OPENGL", "GLUT", "LIBAUX", "LIBTK"}),
    ("Unicode and REXX", {"LIBUNI", "UCONV", "REXXAPI", "REXX"}),
]
OTHER = "Other"

# A declaration: "TYPE APIENTRY Name(" (the type can be a pointer, and
# GLAPIENTRY, SOMLINK and _System, which the TCP/IP headers use, are the
# same as APIENTRY) or, in the bsesub.h of the 32-bit headers, "static
# __inline__ TYPE Name(". The SOM class data of wpclass.h is
# "} SOMDLINK Name;". Typedefs are skipped.
DECL = re.compile(
    r"^(?!\s*(?:typedef|#|/\*|\*))[^\n]*?\b(?:GLAPIENTRY|APIENTRY|EXPENTRY|_System|SOMLINK)\s+"
    r"(\w+)\s*\("
    r"|^static\s+__inline__\s+[\w\s\*]+?\b(\w+)\s*\("
    r"|^\}\s*SOMDLINK\s+(\w+)\s*;", re.M)


def key(name):
    """Return the name that compares an import with a declaration.

    The 16-bit names are upper case (VIOWRTTTY), and the 32-bit list has
    the 16-bit Vio, Kbd and Mou entry points as VIO16WRTTTY. Both become
    VIOWRTTTY. PMWP exports most SOM class data twice, with and without a
    leading underscore (_WPObjectClassData), at the same ordinal: the
    underscore is removed.
    """
    name = name.upper().lstrip("_")
    m = re.match(r"^(VIO|KBD|MOU)16(\w+)$", name)
    return m.group(1) + m.group(2) if m else name


def imports(lnk):
    """Return the entry points of an import list as (key, DLL) pairs."""
    out = []
    with open(os.path.join(ROOT, "lib", lnk)) as f:
        for line in f:
            m = re.match(r"import\s+(\S+)\s+(\w+)\.", line)
            if m:
                out.append((key(m.group(1)), m.group(2).upper()))
    return out


def declared(incdir):
    """Return the keys of the functions that the headers declare.

    The search includes the subdirectories, such as GL/.
    """
    found = set()
    top = os.path.join(ROOT, "include", incdir)
    for d, _, names in sorted(os.walk(top)):
        for name in sorted(names):
            if name.endswith(".h"):
                with open(os.path.join(d, name)) as f:
                    for m in DECL.finditer(f.read()):
                        found.add(key(m.group(1) or m.group(2) or m.group(3)))
    return found


def area_of(dll):
    """Return the name of the area that a system DLL is in."""
    for name, dlls in AREAS:
        if dll in dlls:
            return name
    return OTHER


def measure():
    """Return the counts as {target: {area: [entry points, done]}}."""
    result = {}
    for target, lnk, incdir in (("16-bit (OS/2 1.x)", "os2-16.lnk", "os21x"),
                                ("32-bit (OS/2 2.x to 4.5)", "os2-32.lnk", "os2v2")):
        have = declared(incdir)
        areas = {}
        for k, dll in imports(lnk):
            row = areas.setdefault(area_of(dll), [0, 0])
            row[0] += 1
            row[1] += k in have
        result[target] = areas
    return result


def pct(done, total):
    """Return a percentage, rounded down, as an integer."""
    return 100 * done // total if total else 0


def report():
    """Return (overall percentage, Markdown table) for the current tree."""
    result = measure()
    order = [a for a, _ in AREAS] + [OTHER]
    lines = ["| Area | Target | Entry points | Declared | Completeness |",
             "| --- | --- | ---: | ---: | ---: |"]
    total = done = 0
    for target, areas in result.items():
        ttotal = tdone = 0
        for area in order:
            if area not in areas:
                continue
            n, d = areas[area]
            ttotal += n
            tdone += d
            lines.append("| %s | %s | %d | %d | %d%% |"
                         % (area, target, n, d, pct(d, n)))
        lines.append("| **All areas** | **%s** | **%d** | **%d** | **%d%%** |"
                     % (target, ttotal, tdone, pct(tdone, ttotal)))
        total += ttotal
        done += tdone
    overall = pct(done, total)
    lines.append("| **All areas** | **Both** | **%d** | **%d** | **%d%%** |"
                 % (total, done, overall))
    return overall, "\n".join(lines)


def check(overall, table):
    """Return the list of the files that do not agree with the report."""
    bad = []
    with open(os.path.join(ROOT, "docs", "completeness.md")) as f:
        text = f.read()
    block = text.partition(BEGIN)[2].partition(END)[0].strip()
    if block != table:
        bad.append("docs/completeness.md")
    with open(os.path.join(ROOT, "README.md")) as f:
        if "Completeness: %d%%" % overall not in f.read():
            bad.append("README.md")
    return bad


def main():
    """Print the report, or with --check, compare it with the docs."""
    overall, table = report()
    if "--check" in sys.argv[1:]:
        bad = check(overall, table)
        for name in bad:
            print("%s does not agree with tools/completeness.py "
                  "(Completeness: %d%%)" % (name, overall))
        sys.exit(1 if bad else 0)
    print("Completeness: %d%%\n" % overall)
    print(table)


if __name__ == "__main__":
    main()
