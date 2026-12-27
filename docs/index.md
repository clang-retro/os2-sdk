---
hide:
  - navigation
---

# OS/2 SDK

<!-- include README.md "" -->

## Targets

| Target | Triple | Output | Operates on |
| --- | --- | --- | --- |
| 16-bit OS/2 1.x | `i8086-pc-os2` | NE program or DLL | OS/2 1.x, and 2.x to 4.x and ArcaOS |
| 32-bit OS/2 | `i386-pc-os2` | LX program or DLL | OS/2 2.0 to 4.x, eComStation, ArcaOS |

## Examples

```sh
clang --target=i386-pc-os2 -Os hello.c -o hello.exe               # 32-bit
clang --target=i386-pc-os2 -mwindows -Os pmhello.c -o pmhello.exe # 32-bit PM
clang --target=i386-pc-os2 -shared -Os mylib.c -o MYLIB.DLL       # 32-bit DLL
clang --target=i8086-pc-os2 -Os hello.c -o hello.exe              # 16-bit, small model
clang --target=i8086-pc-os2 -mcmodel=large -Os app.c -o app.exe   # 16-bit, large model
clang --target=i8086-pc-os2 -shared -Os mylib.c -o MYLIB.DLL      # 16-bit DLL
python3 tools/os2-imports.py MYLIB.DLL > mylib.lnk                # its imports
clang --target=i8086-pc-os2 -Os app.c -Wl,@mylib.lnk -o app.exe   # a program that uses it
```

<div class="grid cards" markdown>

-   :material-folder-open: **What's here**

    ---

    [The headers, import lists and examples](contents.md) for 16-bit OS/2 1.x and 32-bit OS/2.

-   :material-cog: **How programs are built**

    ---

    [ELF to LX, OMF to NE](building.md): the startup code, the heap and the C library.

-   :material-test-tube: **Testing**

    ---

    [OS/2 Warp 3 in QEMU](testing.md), booted from its diskettes.

-   :material-download: **Get it**

    ---

    The sysroots ship in the [clang-retro toolchain package](https://clang-retro.github.io/toolchain/toolchain/).

</div>
