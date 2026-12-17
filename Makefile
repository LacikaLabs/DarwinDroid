# DarwinDroid - iOS 27.2 Port for Motorola Moto G60 (hanoip)
# Based on HakiOS/XNU patterns
# https://github.com/LacikaLabs/DarwinDroid
# https://github.com/oosexgang/hakios-xnu-kernel

.PHONY: all iokit bootloader kernel dtb kexts clean help

# Default target
all: help

# Build everything
build-all: iokit bootloader kernel dtb kexts

# IOKit drivers
iokit:
	@echo "=== Building IOKit Drivers ==="
	$(MAKE) -C iokit all

# Bootloader (temp + real)
bootloader:
	@echo "=== Building Bootloader ==="
	$(MAKE) -C bootloader all

# Kernel configuration
kernel:
	@echo "=== Kernel Config Ready ==="
	@ls -la kernel/

# Device Tree Blob
dtb:
	@echo "=== Building DTB ==="
	@mkdir -p build
	dtc -O dtb -o build/hanoip.dtb dtb/hanoip.dts
	@echo "DTB: build/hanoip.dtb"

# Kexts
kexts:
	@echo "=== Kexts Ready ==="
	@ls -la kexts/

# Clean all builds
clean:
	@echo "=== Cleaning All ==="
	$(MAKE) -C iokit clean
	$(MAKE) -C bootloader clean
	rm -rf build

# Flash temporary boot (development)
flash-temp:
	@echo "Flashing temporary boot..."
	fastboot flash boot bootloader/build/temp_boot.img

# Flash DTB
flash-dtb:
	@echo "Flashing DTB..."
	fastboot flash dtb build/hanoip.dtb

# Full flash sequence for development
flash-dev: dtb
	@echo "=== Development Flash Sequence ==="
	$(MAKE) flash-dtb
	$(MAKE) flash-temp
	@echo "Done! Reboot device."

# Show help
help:
	@echo "DarwinDroid - iOS 27.2 Port for Moto G60 (hanoip)"
	@echo ""
	@echo "Targets:"
	@echo "  make build-all    - Build everything (iokit, bootloader, dtb, kexts)"
	@echo "  make iokit        - Build IOKit drivers"
	@echo "  make bootloader   - Build bootloader (temp + real)"
	@echo "  make kernel       - Show kernel config"
	@echo "  make dtb          - Build device tree blob"
	@echo "  make kexts        - List kexts"
	@echo "  make flash-dev    - Flash DTB + temp boot (dev)"
	@echo "  make clean        - Clean all builds"
	@echo ""
	@echo "Requirements:"
	@echo "  - Bootloader UNLOCKED (required)"
	@echo "  - OEM unlock enabled in developer options"
	@echo ""
	@echo "Status:"
	@echo "  - Temporary boot: WORKING"
	@echo "  - App Store: ENABLED (signed apps install)"
	@echo "  - Apple ID/Services: DISABLED"
	@echo "  - Bluetooth: DISABLED"
	@echo "  - Real bootloader: IN DEVELOPMENT"
	@echo ""
	@echo "References:"
	@echo "  - HakiOS: https://github.com/oosexgang/hakios-xnu-kernel"
	@echo "  - Project: https://github.com/LacikaLabs/DarwinDroid"

# Show project structure
tree:
	@find . -type f -name "*.c" -o -name "*.h" -o -name "*.dts" -o -name "*.plist" -o -name "Makefile" | head -50
	@echo "..."
	@echo "Total files: $$(find . -type f | wc -l)"