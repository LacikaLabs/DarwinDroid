# DarwinDroid Bootloader Makefile
# Moto G60 (hanoip) - Darwin 27.2

.PHONY: all temp_boot real_bootloader clean

all: temp_boot real_bootloader

# Temporary boot - current development mechanism
temp_boot: bootloader/temp_boot.c
	@echo "Building temporary boot mechanism..."
	@mkdir -p build
	$(CC) -o build/temp_boot.elf bootloader/temp_boot.c \
		-I../iokit \
		-DTEMP_BOOT \
		-Wall -Wextra
	@echo "Creating temp_boot.img..."
	@dd if=/dev/zero of=build/temp_boot.img bs=1M count=64 2>/dev/null
	@echo "temp_boot.img ready for fastboot flash boot"

# Real bootloader - UEFI + OpenCore (WIP)
real_bootloader: bootloader/real_bootloader.c
	@echo "Building real bootloader (UEFI + OpenCore)..."
	@mkdir -p build
	@echo "This requires:"
	@echo "  - EDK2 toolchain"
	@echo "  - OpenCore source"
	@echo "  - Custom ACPI for hanoip"
	@echo "Building placeholder..."
	$(CC) -o build/real_bootloader.elf bootloader/real_bootloader.c \
		-I../iokit \
		-DREAL_BOOTLOADER \
		-Wall -Wextra

clean:
	@echo "Cleaning bootloader builds..."
	rm -rf build

# Fastboot flash helpers
flash_temp:
	@echo "Flashing temporary boot..."
	fastboot flash boot build/temp_boot.img

flash_real:
	@echo "Flashing real bootloader..."
	fastboot flash bootloader build/real_bootloader.img