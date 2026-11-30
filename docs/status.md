# Not yet

- Threads calling into a 16-bit DLL at once: the 16-bit C library is
  built for one thread.
- The rarer Vio, Kbd and Mou calls from 32-bit code: `bsesub.h` has 39
  common ones, and a call is added with a line in `tools/gen-bsesub.py`.
- Threads and C++ in 16-bit programs.
