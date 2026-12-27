# License

Copyright (C) clang-retro contributors.

The clang-retro OS/2 SDK is free software under the Apache License v2.0
with LLVM Exceptions (`Apache-2.0 WITH LLVM-exception`), the license of
the LLVM Project. The full text is in [LICENSE](../LICENSE). If you
compile a program with the SDK and parts of the SDK go into the program,
the LLVM exception lets you distribute the program without the notices
that sections 4(a), 4(b) and 4(d) of the license ask for.

The files in `libstdcxx/` go into GCC's libstdc++ and libgcc when
`build-libstdcxx.sh` builds them. Thus they keep the license of those
libraries, the GNU General Public License, version 3, with the GCC
Runtime Library Exception: `gcc-15.2.0.patch` changes GCC, and
`gthr-c11.h` follows the libgcc headers. The exception lets you
distribute programs that link libstdc++ under any license.

Each contributor keeps the copyright in their own work and contributes
it under the same license; refer to [CONTRIBUTING.md](../CONTRIBUTING.md).
