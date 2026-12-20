# Testing

`tests/` boots OS/2 Warp 3 from its two boot diskettes in QEMU and runs
programs from a diskette in drive B: (see `tests/README.md`). The 16-bit
examples pass in all four memory models, and the 32-bit ones pass too.
`tests/dosapi.c` exercises the 32-bit Dos calls (exception handlers,
semaphores, queues, named pipes, timers, NLS, file systems, messages and
extended attributes), `tests/restest.c` reads back the resources
`os2rc.py` bound into it with `DosGetResource` (16 and 32-bit), `tests/posix.c` tries
the directory calls of the C library, `tests/spawn.c` starts itself with
`spawn`, `exec`, `system` and `popen` and tries `pipe` (16 and 32-bit),
`tests/threads.c` the C11 threads, locks and per-thread `errno`,
`tests/cxx.cpp` C++ exceptions (in four threads at once too), RTTI,
iostreams and `std::thread`, `tests/cxx26.cpp` C++26 in 16-bit code
(ranges, `std::format`, coroutines, `std::expected`, `std::mdspan`),
and `tests/vio.c` the Vio, Kbd and
Mou calls from 32-bit code. `tests/testdll.c` is a 16-bit DLL that uses
the C library and `tests/dllapp.c` a program that calls it, and starts
itself again to check that the DLL's data is per process. All pass on
Warp 3, the DLL in all four memory models. Warp 3's boot
diskettes have no Presentation Manager, so PM programs are only built.

## Testing on OS/2 Warp 3 in QEMU

<!-- include tests/README.md -->
