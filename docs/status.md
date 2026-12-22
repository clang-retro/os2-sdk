# Not yet

- Threads calling into a 16-bit DLL at once, and threads in a 16-bit DLL:
  the threads of 16-bit programs are cooperative threads of the program
  itself.
- The rarer Vio, Kbd and Mou calls from 32-bit code: `bsesub.h` has 96
  calls, and a call is added with a line in `tools/gen-bsesub.py`. The
  calls that use 16:16 pointers in their data (`VioGetFont`,
  `VioSetFont`, `VioGetPhysBuf`) are not there. `VioGetBuf` gives a 16:16
  pointer: convert it before you use it.
- `std::format` and `std::print` of a floating-point value in the 16-bit
  small and compact models: the floating-point formatters do not fit in
  one 64 KiB code segment with the rest. Use the medium or large model.
- The SOM classes of the Workplace Shell: `wpclass.h` declares the class
  objects of PMWP.DLL (`WPObjectNewClass`, `WPObjectClassData` and the
  others), but not the method names and bindings. `som.h` has the core
  calls of the SOM runtime, but not the method bindings of `SOMObject`,
  `SOMClass` and `SOMClassMgr`. The SOM imports (`lib/som.lnk`) are not
  tested on OS/2 yet.
- Multimedia: the compound files (`mmioCF` calls), the MIDI calls
  (RTMIDI.DLL), the secondary windows (SW.DLL), the MCI connection calls
  and the MCI messages of each device type.
- The multimedia, DIVE, Unicode and TCP/IP headers were written from the
  published interface. They were compiled and linked, but no program has
  used them on OS/2 yet. Thus a constant or a structure can be incorrect.
- The 16-bit GPI calls that were added last (segments, transforms,
  regions, metafiles and fonts) use the prototypes of OS/2 2.x, with the
  1.x structures. No PM program has used them on OS/2 1.x yet.
