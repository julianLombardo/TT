#!/bin/sh
set -e
qemu-system-i386 \
  -drive format=raw,file=build/perfectdarkos.img \
  -m 64M \
  -name PerfectDarkOS \
  -boot c \
  -serial stdio
