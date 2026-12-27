# Quick start

Compile a 32-bit program (LX) for OS/2 2.0 and later:

```sh
clang --target=i386-pc-os2 -Os hello.c -o hello.exe
```

Compile a 16-bit program (NE) for OS/2 1.x and later:

```sh
clang --target=i8086-pc-os2 -Os hello.c -o hello.exe
```

For Presentation Manager programs and DLLs, refer to the
[examples](index.md#examples).

To start a CMake project, use the
[CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=i386-pc-os2
cmake --build build
```

Refer to [Start a CMake project](cmake.md).
