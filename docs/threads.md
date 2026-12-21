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
- Threads are cooperative: `std::thread`, `std::mutex`,
  `std::condition_variable`, `std::async`, `thread_local` and
  `steady_clock` work. A thread runs until it waits: on a lock, a
  condition variable, `join`, `yield` or a sleep. Then the next thread
  runs. A thread that does not wait stops all other threads. C programs
  use the same threads through `<pthread.h>`.
- In the compact and large models, each thread stack is a segment of its
  own (16 KiB by default). In the small and medium models, the stacks
  come from the heap in DGROUP (8 KiB by default).
- Threads in a DLL are not supported: a DLL runs on the stack of the
  program that calls it.
- Function-local statics and atomics work: the 16-bit atomic helpers use
  `DosEnterCritSec`, because `CLI` is a protection fault in ring 3.
- `<filesystem>`, file streams and `sync_with_stdio` work on the C
  library's text mode. A stream that gives back characters it read ahead
  counts a CR for each LF. Thus a text file with LF line ends only must be
  opened in binary mode for that.
- The small and compact models have one 64 KiB code segment. There a
  floating-point argument of `std::format` is a `handle`, as an argument
  of a user type is, so that a program links the floating-point
  formatters (about 45 KiB) only if it formats a floating-point value.
  `std::format` of integers, strings, characters, `bool`, pointers and
  ranges fits. A floating-point value does not: use the medium or large
  model, or `snprintf`. `basic_format_arg::visit` gives a `handle` for a
  floating-point argument in these models.

## libstdc++

GCC's libstdc++ (15.2.0, compiled by clang) is the other C++ library.
`build-libstdcxx.sh` adds it, and `-stdlib=libstdc++` selects it.
[docs/libstdcxx.md](libstdcxx.md) tells how it is built and what it
has.
