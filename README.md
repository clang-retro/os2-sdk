# OS/2 SDK for clang-retro

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: OS/2](https://clang-retro.github.io/assets/brand/badges/os2.svg)](https://clang-retro.github.io/os2-sdk/)

The OS/2 SDK lets you make C programs and DLLs for OS/2 with the clang,
picolibc and JWlink of clang-retro:

| Target | Triple | Output | Operates on |
| --- | --- | --- | --- |
| 16-bit OS/2 1.x | `i8086-pc-os2` | NE program or DLL | OS/2 1.x, and 2.x to 4.x and ArcaOS |
| 32-bit OS/2 | `i386-pc-os2` | LX program or DLL | OS/2 2.0 to 4.x, eComStation, ArcaOS |

Completeness: 79% ([how we measure](docs/completeness.md))

## Quick start

```sh
clang --target=i386-pc-os2 -Os hello.c -o hello.exe    # 32-bit
clang --target=i8086-pc-os2 -Os hello.c -o hello.exe   # 16-bit
```

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=i386-pc-os2
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

- [What is in the SDK](docs/contents.md)
- [How programs are built](docs/building.md)
- [Threads and C++](docs/threads.md)
- [Testing](docs/testing.md)
- [Completeness](docs/completeness.md)
- [Not yet done](docs/status.md)
- [Documentation site](https://clang-retro.github.io/os2-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
Refer to [LICENSE](LICENSE) and [docs/license.md](docs/license.md).
