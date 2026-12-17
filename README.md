# DarwinDroid - iOS 27.2 Port for Motorola Moto G60 (hanoip)

Experimental Darwin/XNU porting project for Motorola Moto G60 (codename: hanoip).
Based on [HakiOS](https://github.com/oosexgang/hakios-xnu-kernel) patterns.

## Project Overview

| Component | Status |
|-----------|--------|
| **Target Device** | Motorola Moto G60 (hanoip) |
| **SoC** | Snapdragon 732G (SM7325) - Kryo 570 (4x A77 + 4x A55) |
| **GPU** | Adreno 619 |
| **Darwin Version** | 27.2 (XNU 11215.x) |
| **Bootloader** | Unlocked (REQUIRED) |
| **Boot Method** | Temporary boot (current) + Real UEFI bootloader (WIP) |

## Features

### ✅ Working (Temporary Boot)
- **XNU Kernel** boots via fastboot
- **IOKit Drivers** loaded:
  - WiFi (brcmfmac / BCM4375)
  - GPU (Adreno 619)
  - Touchscreen (Goodix GT9886)
  - Display (MIPI DSI panel)
  - Audio (WCD934x codec)
  - Charging (PMIC)
  - Power/Battery (Fuel gauge)
  - Metal (GPU acceleration)
- **App Store** - Signed app installations WORK
- **Darwin Userspace** - launchd, SpringBoard

### ❌ Disabled (By Design)
- **Apple ID** - Authentication services disabled
- **Apple Services** - iCloud, FaceTime, iMessage, Siri disabled
- **Bluetooth** - Hardware support disabled

### 🚧 In Development
- **Real Bootloader** - UEFI (EDK2) + OpenCore based
- **Permanent Installation** - Full dual-boot support

## Quick Start

### Requirements
1. **Moto G60 (hanoip)** with **UNLOCKED BOOTLOADER**
2. OEM unlock enabled in Developer Options
3. `fastboot` and `adb` on host machine
4. Linux/macOS build environment (or WSL2)

### Build
```bash
# Clone
git clone https://github.com/LacikaLabs/DarwinDroid.git
cd DarwinDroid

# Build everything
make build-all

# Or build individual components
make iokit       # Drivers
make bootloader  # Temp + real bootloader
make dtb         # Device tree
make kexts       # Kernel extensions
```

### Flash (Development)
```bash
# Flash DTB + temporary boot
make flash-dev

# Or manually:
fastboot flash dtb build/hanoip.dtb
fastboot flash boot bootloader/build/temp_boot.img
```

## Project Structure

```
DarwinDroid/
├── Makefile                 # Main build system
├── README.md                # This file
├── iokit/                   # IOKit drivers
│   ├── Makefile
│   ├── drivers/             # Hardware drivers
│   │   ├── wifi driver.c
│   │   ├── gpu driver.c
│   │   ├── touchscreen driver.c
│   │   ├── display driver.c
│   │   ├── audio driver.c
│   │   ├── charging driver.c
│   │   └── power driver.c
│   └── gpu/
│       └── metal driver.c   # Metal API driver
├── bootloader/              # Bootloader
│   ├── Makefile
│   ├── temp_boot.c          # Temporary boot (current)
│   └── real_bootloader.c    # Real UEFI+OpenCore (WIP)
├── kernel/
│   └── config.h             # Kernel configuration
├── dtb/
│   └── hanoip.dts           # Device tree source
└── kexts/                   # Kernel extensions
    ├── WiFi.kext/
    ├── GPU.kext/
    ├── Touchscreen.kext/
    ├── Display.kext/
    ├── Audio.kext/
    ├── Charging.kext/
    ├── Power.kext/
    └── Metal.kext/
```

## References

- **HakiOS (main reference)**: https://github.com/oosexgang/hakios-xnu-kernel
- **HakiOS UEFI**: https://github.com/oosexgang/hakios-uefi
- **HakiOS OpenCore**: https://github.com/oosexgang/xnu-opencore
- **Project Repository**: https://github.com/LacikaLabs/DarwinDroid

## Boot Arguments

Default boot args for development:
```
dart=0 amfi_get_out_of_my_way=1 apple_id=0 bluetooth=0 darwindroid=1 hanoip=1
```

| Argument | Purpose |
|----------|---------|
| `dart=0` | Disable IOMMU (for dev) |
| `amfi_get_out_of_my_way=1` | Allow unsigned kexts |
| `apple_id=0` | Disable Apple ID services |
| `bluetooth=0` | Disable Bluetooth |
| `darwindroid=1` | DarwinDroid identifier |
| `hanoip=1` | Device identifier |

## License

This project is for educational/research purposes.
Based on open-source XNU kernel (APSL 2.0) and HakiOS patterns.

## Disclaimer

- **EXPERIMENTAL** - Use at your own risk
- Requires **unlocked bootloader** (voids warranty)
- Apple services intentionally disabled
- Not affiliated with Apple, Motorola, or HakiOS

---

*Built with ❤️ for the iOS-on-Android community*