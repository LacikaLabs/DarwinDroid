/*
 * Kernel Configuration for DarwinDroid Moto G60 (hanoip)
 * Darwin 27.2 / XNU 11215.x
 * Based on hakios-xnu-kernel configurations
 */

#ifndef _DARWINDROID_CONFIG_H_
#define _DARWINDROID_CONFIG_H_

/* --- Machine identification --- */
#define MACHINE_NAME        "hanoip"
#define MACHINE_MODEL       "MotoG60"
#define PRODUCT_NAME        "DarwinDroid"
#define DARWIN_VERSION      "27.2.0"
#define XNU_VERSION         "11215.1.10"

/* --- CPU architecture --- */
#define CPU_ARCH            ARM64
#define CPU_VARIANT         KRY0_570
#define CPU_CORES           8
#define CPU_CLUSTERS        2

/* --- Memory --- */
#define PHYS_MEMORY_BASE    0x80000000
#define PHYS_MEMORY_SIZE    0x100000000  /* 4GB */
#define KERNEL_LOAD_ADDR    0x80000000
#define DTB_LOAD_ADDR       0x81F00000
#define INITRAMFS_LOAD_ADDR 0x82000000

/* --- Kernel features --- */
#define CONFIG_SMP          1
#define CONFIG_PREEMPT      1
#define CONFIG_KASLR        1
#define CONFIG_KPTI         1
#define CONFIG_PANIC_REBOOT 1

/* --- IOKit drivers (from iokit/) --- */
#define CONFIG_IOKIT_WIFI       1   /* brcmfmac */
#define CONFIG_IOKIT_GPU        1   /* Adreno 619 */
#define CONFIG_IOKIT_TOUCH      1   /* Goodix */
#define CONFIG_IOKIT_DISPLAY    1   /* MIPI DSI */
#define CONFIG_IOKIT_AUDIO      1   /* WCD934x */
#define CONFIG_IOKIT_CHARGING   1   /* PMIC */
#define CONFIG_IOKIT_POWER      1   /* Battery */
#define CONFIG_IOKIT_METAL      1   /* Metal API */

/* --- Filesystem support --- */
#define CONFIG_APFS           1
#define CONFIG_HFS            1
#define CONFIG_FAT            1
#define CONFIG_NFS            0

/* --- Network --- */
#define CONFIG_INET           1
#define CONFIG_INET6          1
#define CONFIG_WIFI           1
#define CONFIG_BLUETOOTH      0   /* DISABLED by requirement */

/* --- Security --- */
#define CONFIG_AMFI           1
#define CONFIG_CODESIGN       1
#define CONFIG_SIP            0   /* Disabled for development */
#define CONFIG_AMFI_UNTRUSTED 1   /* Allow dev kexts */

/* --- Apple Services (DISABLED by requirement) --- */
#define CONFIG_APPLE_ID       0   /* DISABLED */
#define CONFIG_ICLOUD         0   /* DISABLED */
#define CONFIG_FACETIME       0   /* DISABLED */
#define CONFIG_IMESSAGE       0   /* DISABLED */
#define CONFIG_APP_STORE      1   /* ENABLED - signed apps only */
#define CONFIG_SIRI           0   /* DISABLED */

/* --- Development/debug --- */
#define CONFIG_DEBUG          1
#define CONFIG_KDB            1
#define CONFIG_DTRACE         1
#define CONFIG_KPROF          1

/* --- Boot arguments --- */
#define BOOT_ARGS_DEFAULT     "dart=0 amfi_get_out_of_my_way=1 " \
                              "apple_id=0 bluetooth=0 " \
                              "darwindroid=1 hanoip=1"

/* --- Device tree --- */
#define DTB_COMPATIBLE        "motorola,hanoip"
#define DTB_MODEL             "Motorola Moto G60"

/* --- Kext injection paths --- */
#define KEXT_PATH             "/System/Library/Extensions"
#define KEXT_OVERRIDE_PATH    "/Library/Extensions"
#define KEXT_DEV_PATH         "/Library/Developer/Kexts"

#endif /* _DARWINDROID_CONFIG_H_ */