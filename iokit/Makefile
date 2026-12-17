# iokit Makefile for DarwinDroid Moto G60 port
# Darwin 27.2 - HakiOS inspired XNU drivers

.PHONY: all clean

ALL:= \
	libkern \
	libsys \
	wifi \
	gpu \
	touchscreen \
	display \
	audio \
	charging \
	power \
	metal

all: $(ALL)

libkern:
	@echo "Building libkern support..."

libsys:
	@echo "Building libsys support..."

wifi:
	@echo "Building WiFi driver (brcmfmac variant for hanoip)..."

gpu:
	@echo "Building GPU driver..."

touchscreen:
	@echo "Building touchscreen driver..."

display:
	@echo "Building display driver..."

audio:
	@echo "Building audio driver..."

charging:
	@echo "Building charging driver..."

power:
	@echo "Building power driver..."

metal:
	@echo "Building Metal (GPU) driver..."

clean:
	@echo "Cleaning iokit builds..."
	rm -rf *.o *.ko