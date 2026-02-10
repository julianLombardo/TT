# PerfectDarkOS (v1 bootstrap)

This is the first bootable scaffold for PerfectDarkOS targeting QEMU (BIOS), using:
- 16-bit ASM bootloader
- 32-bit protected-mode kernel in C
- VGA mode 13h framebuffer rendering

## Requirements
- `nasm`
- `i386-elf-gcc`, `i386-elf-ld`, `i386-elf-objcopy` (a cross-compiler)
- `qemu-system-i386`

## Build
```sh
make
```

## Run (QEMU)
```sh
./run_qemu.sh
```

## Notes
- The bootloader loads **64 sectors** of kernel from LBA 1. Keep the kernel small or increase `SECTORS_TO_LOAD` in `bootloader/boot.asm`.
- Graphics currently use VGA mode 13h (320x200x256). We can move to VBE LFB later for higher resolutions.
