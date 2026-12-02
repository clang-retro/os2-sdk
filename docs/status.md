# Not yet

- Threads calling into a 16-bit DLL at once: the 16-bit C library is
  built for one thread.
- The rarer Vio, Kbd and Mou calls from 32-bit code: `bsesub.h` has 39
  common ones, and a call is added with a line in `tools/gen-bsesub.py`.
- Threads and C++ in 16-bit programs.
- The SOM classes of the Workplace Shell (`WPObject`, `WPFolder` and the
  others) and the SOM runtime. `pmwp.h` has only the `Win` calls of
  PMWP.DLL.
- Multimedia: the compound files (`mmioCF` calls), the MIDI calls
  (RTMIDI.DLL), the secondary windows (SW.DLL), the MCI connection calls
  and the MCI messages of each device type.
- The multimedia, DIVE, Unicode and TCP/IP headers were written from the
  published interface. They were compiled and linked, but no program has
  used them on OS/2 yet. Thus a constant or a structure can be incorrect.
- The 16-bit GPI segment, metafile and region calls.
