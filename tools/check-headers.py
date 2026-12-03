#!/usr/bin/env python3
"""Check that every function the OS/2 headers declare has an import.

    check-headers.py

Each APIENTRY (and EXPENTRY) function of include/os2v2 must be imported
by lib/os2-32.lnk or (the SOM runtime) lib/som.lnk, and each one of include/os21x by lib/os2-16.lnk (whose
names are upper case, as the __pascal convention makes them). A function
without an import would compile and then fail to link.

Copyright (C) clang-retro contributors.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# A function declaration: "TYPE APIENTRY Name(" (or _System, which the
# TCP/IP headers use, or SOMLINK). The type can be a pointer. Typedefs of
# function types, preprocessor lines and comments are skipped. The SOM
# class data of wpclass.h ("} SOMDLINK Name;") is also checked.
DECL = re.compile(r"^(?!\s*(?:typedef|#|/\*|\*))[^\n]*?\b(?:APIENTRY|EXPENTRY|_System|SOMLINK)"
                  r"\s+(\w+)\s*\(|^\}\s*SOMDLINK\s+(\w+)\s*;", re.M)


def imports(lnk):
    names = set()
    with open(os.path.join(ROOT, "lib", lnk)) as f:
        for line in f:
            m = re.match(r"import\s+(\S+)\s+\S+", line)
            if m:
                names.add(m.group(1))
    return names


def declared(incdir):
    """Return {function: header} for the headers of include/INCDIR.

    The subdirectories (sys/, netinet/ and the others) are included, but
    not GL/: its extension prototypes are for softgl, not for OPENGL.DLL.
    """
    found = {}
    top = os.path.join(ROOT, "include", incdir)
    for d, dirs, names in os.walk(top):
        dirs[:] = sorted(x for x in dirs if x != "GL")
        for name in sorted(names):
            if not name.endswith(".h"):
                continue
            path = os.path.join(d, name)
            with open(path) as f:
                text = f.read()
            for m in DECL.finditer(text):
                found.setdefault(m.group(1) or m.group(2), os.path.relpath(path, top))
    return found


def main():
    bad = 0
    for incdir, lnks, upper in (("os2v2", ("os2-32.lnk", "som.lnk"), False),
                                ("os21x", ("os2-16.lnk",), True)):
        have = set().union(*(imports(lnk) for lnk in lnks))
        lnk = " or lib/".join(lnks)
        decls = declared(incdir)
        missing = [(fn, hdr) for fn, hdr in sorted(decls.items())
                   if (fn.upper() if upper else fn) not in have]
        for fn, hdr in missing:
            print("%s/%s: %s has no import in lib/%s" % (incdir, hdr, fn, lnk))
        print("%s: %d functions, %d without an import"
              % (incdir, len(decls), len(missing)))
        bad += len(missing)
    sys.exit(1 if bad else 0)

if __name__ == "__main__":
    main()
