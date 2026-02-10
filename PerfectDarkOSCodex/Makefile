CC=i386-elf-gcc
LD=i386-elf-ld
OBJCOPY=i386-elf-objcopy
NASM=nasm

CFLAGS=-std=gnu99 -ffreestanding -O2 -Wall -Wextra \
       -fno-pic -fno-pie -fno-stack-protector -fno-builtin -m32
LDFLAGS=-T kernel/linker.ld -nostdlib

BUILD=build

all: $(BUILD)/perfectdarkos.img

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.bin: bootloader/boot.asm | $(BUILD)
	$(NASM) -f bin $< -o $@

$(BUILD)/entry.o: kernel/entry.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/kernel.o: kernel/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(BUILD)/entry.o $(BUILD)/kernel.o
	$(LD) $(LDFLAGS) $^ -o $@

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/perfectdarkos.img: $(BUILD)/boot.bin $(BUILD)/kernel.bin
	dd if=/dev/zero of=$@ bs=1M count=10
	dd if=$(BUILD)/boot.bin of=$@ conv=notrunc
	dd if=$(BUILD)/kernel.bin of=$@ bs=512 seek=1 conv=notrunc

clean:
	rm -rf $(BUILD)

.PHONY: all clean
