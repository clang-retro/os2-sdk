# Threads and C++

## 32-bit programs

32-bit programs have threads: `<threads.h>` (C11 `thrd_create`, mutexes,
condition variables, `tss`) runs on `DosCreateThread` and OS/2's mutex and
event semaphores, the C library locks itself, and `__thread` variables,
`errno` among them, are per thread through clang's emulated TLS. The OS/2
Dos calls for threads and semaphores are in `os2.h` too.

C++ programs (`clang++ --target=i386-pc-os2`) link libc++ once
`build-libcxx.sh` has run:

```sh
BIN=/path/to/clang-retro/bin LLVM_SRC=/path/to/llvm \
  sh build-libcxx.sh /path/to/clang-retro/i386-os2
```

Exceptions unwind through setjmp/longjmp-style function contexts (an LX
program keeps no tables for a table-driven unwinder), one chain per
thread. `std::thread`, `std::mutex`, `std::condition_variable`,
`thread_local` and `steady_clock` work. The terminate message does not
demangle names, which keeps programs smaller.

## C++ in 16-bit programs

`build-sysroot.sh 16` builds libc++ and libc++abi for each memory model,
with the libc++ script of dos-sdk:

```sh
clang++ --target=i8086-pc-os2 -mcmodel=large -std=c++2c -Os prog.cpp -o prog.exe
```

- The library has the C++26 features of libc++: ranges and views,
  `std::format`, `<coroutine>`, `std::expected`, `std::mdspan`,
  `std::flat_map` and saturation arithmetic. The language is C++26
  (`-std=c++2c`).
- Exceptions and RTTI are off by default. `-fexceptions` links the
  libraries in `lib/os2/<model>/eh`, with the setjmp-based unwinder.
- A DLL in the small or medium model links the libraries in
  `lib/os2/<model>/dll`.
- There are no threads: the 16-bit C library is built for one thread.
- `std::format` needs about 95 KiB of code. Thus it does not fit in the
  small and compact models, which have one 64 KiB code segment. Use the
  medium or large model for it.

## libstdc++

GCC's libstdc++ (15.2.0, compiled by clang) is the other C++ library.
`build-libstdcxx.sh` adds it, and `-stdlib=libstdc++` selects it.
[docs/libstdcxx.md](libstdcxx.md) tells how it is built and what it
has.
