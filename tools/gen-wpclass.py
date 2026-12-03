#!/usr/bin/env python3
"""Write include/os2v2/wpclass.h, the class objects of the Workplace Shell.

    python3 tools/gen-wpclass.py > include/os2v2/wpclass.h

PMWP.DLL exports three symbols for each SOM class X: the function
XNewClass, which makes the class object, and the data XClassData and
XCClassData. The list of classes comes from lib/os2-32.lnk. Some data
names have a leading underscore only (_WPMinWinViewerClassData): the
header declares that name, and a macro gives the name without it.

Copyright (C) clang-retro contributors.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

HEAD = '''/*
 * wpclass.h - the class objects of the Workplace Shell SOM classes in
 * PMWP.DLL (WPObject, WPFolder, WPDataFile and the others, and their
 * metaclasses M_WPObject and the others), for clang-retro (i386-pc-os2).
 * Written by tools/gen-wpclass.py.
 *
 * For each class X there is:
 *   XNewClass(major, minor)  makes the class object, and returns it;
 *   XClassData.classObject   the class object (the macro _X gives it);
 *   XCClassData              the parent method tables and the data token.
 * The method tokens follow classObject in XClassData, in the release
 * order of the class. This file does not give their names yet, and it
 * does not have the method calls.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __WPCLASS_H
#define __WPCLASS_H

#include <som.h>

#ifdef __cplusplus
extern "C" {
#endif

'''

TAIL = '''#ifdef __cplusplus
}
#endif

#endif /* __WPCLASS_H */
'''


def classes():
    """Return [(class, data prefix)] in the order of lib/os2-32.lnk.

    The data prefix is "" or "_", the spelling that PMWP exports.
    """
    with open(os.path.join(ROOT, "lib", "os2-32.lnk")) as f:
        names = re.findall(r"^import (\w+) PMWP\.", f.read(), re.M)
    have = set(names)
    out = []
    for n in names:
        m = re.match(r"^(\w+)NewClass$", n)
        if m:
            c = m.group(1)
            out.append((c, "" if c + "ClassData" in have else "_"))
    return out


def gen(c, u):
    """Return the declarations of class c, whose data names start with u."""
    s = []
    s.append("/* %s */" % c)
    s.append("SOMEXTERN struct %sClassDataStructure {" % c)
    s.append("    SOMClass *classObject;")
    s.append("} SOMDLINK %s%sClassData;" % (u, c))
    s.append("SOMEXTERN struct %sCClassDataStructure {" % c)
    s.append("    somMethodTabs parentMtab;")
    s.append("    somDToken     instanceDataToken;")
    s.append("} SOMDLINK %s%sCClassData;" % (u, c))
    if u:
        s.append("#define %sClassData  %s%sClassData" % (c, u, c))
        s.append("#define %sCClassData %s%sCClassData" % (c, u, c))
    s.append("SOMEXTERN SOMClass * SOMLINK %sNewClass(integer4 majorVersion,"
             % c)
    s.append("%sinteger4 minorVersion);" % (" " * (38 + len(c))))
    s.append("#define _%s %sClassData.classObject" % (c, c))
    return "\n".join(s) + "\n\n"


def main():
    """Write the header to standard output."""
    sys.stdout.write(HEAD)
    for c, u in classes():
        sys.stdout.write(gen(c, u))
    sys.stdout.write(TAIL)


if __name__ == "__main__":
    main()
