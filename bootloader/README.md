# DarwinDroid Bootloader - Moto G60 (hanoip)

## Overview
This bootloader enables booting Darwin/XNU (iOS 27.2) on Motorola Moto G60.

## Requirements
- **Bootloader unlocked** (required)
- Unlocked OEM in developer options

## Components

### 1. Temporary Boot (Current)
For development/testing - uses existing boot flow with Darwin kernel

### 2. Real Bootloader (In Development)
Custom UEFI/OpenCore-based bootloader for permanent installation

## Build
```bash
# Build temporary boot
make -C bootloader temp_boot

# Build real bootloader (WIP)
make -C bootloader real_bootloader
```

## Installation
```bash
# Flash temporary boot
fastboot flash boot bootloader/temp_boot.img

# Flash real bootloader (when ready)
fastboot flash bootloader bootloader/real_bootloader.img
```

## Status
- Temporary boot: **Working** (loads XNU kernel)
- Real bootloader: **In development** (UEFI + OpenCore port)