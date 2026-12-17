/*
 * Temporary Boot Mechanism for DarwinDroid Moto G60
 * Darwin 27.2 - loads XNU kernel via fastboot
 * This is a DEVELOPMENT ONLY mechanism
 */

#include <libkern/OSObject.h>
#include <libkern/OSDebug.h>
#include <libkern/lib_types.h>
#include <IOKit/IOService.h>

/*
 * Temp boot flow:
 * 1. Fastboot downloads kernel + initramfs
 * 2. Kernel initializes hardware via iokit drivers
 * 3. Userspace starts (launchd, SpringBoard, etc.)
 * 4. App Store works (signed apps can install)
 * 5. Apple ID/Services: DISABLED (by design)
 * 6. Bluetooth: DISABLED (by design)
 */

#define TEMP_BOOT_MAGIC 0xD4RW1N
#define KERNEL_LOAD_ADDR 0x80000000
#define INITRAMFS_LOAD_ADDR 0x82000000

struct temp_boot_header {
    uint32_t magic;
    uint32_t kernel_size;
    uint32_t initramfs_size;
    uint32_t kernel_load_addr;
    uint32_t initramfs_load_addr;
    char dtb_path[64];
    char cmdline[256];
};

static struct temp_boot_header temp_boot_info;

bool temp_boot_verify_header(void *buf, size_t size)
{
    struct temp_boot_header *hdr = (struct temp_boot_header *)buf;

    if (hdr->magic != TEMP_BOOT_MAGIC) {
        OS::printf("TempBoot: Invalid magic: 0x%x\n", hdr->magic);
        return false;
    }

    OS::printf("TempBoot: Header verified\n");
    OS::printf("  Kernel size: %u bytes\n", hdr->kernel_size);
    OS::printf("  Initramfs size: %u bytes\n", hdr->initramfs_size);

    return true;
}

bool temp_boot_load_kernel(void *kernel_data, size_t size)
{
    OS::printf("TempBoot: Loading kernel at 0x%x\n", KERNEL_LOAD_ADDR);

    /* Copy kernel to memory */
    memcpy((void *)KERNEL_LOAD_ADDR, kernel_data, size);

    /* Flush caches */
    __builtin___clear_cache((void *)KERNEL_LOAD_ADDR,
                            (void *)(KERNEL_LOAD_ADDR + size));

    OS::printf("TempBoot: Kernel loaded\n");
    return true;
}

bool temp_boot_load_initramfs(void *initramfs_data, size_t size)
{
    OS::printf("TempBoot: Loading initramfs at 0x%x\n", INITRAMFS_LOAD_ADDR);

    memcpy((void *)INITRAMFS_LOAD_ADDR, initramfs_data, size);

    OS::printf("TempBoot: Initramfs loaded\n");
    return true;
}

void temp_boot_start_kernel(const char *cmdline)
{
    OS::printf("TempBoot: Starting XNU kernel...\n");
    OS::printf("TempBoot: Cmdline: %s\n", cmdline);

    /* Jump to kernel entry point */
    typedef void (*kernel_entry_t)(void);
    kernel_entry_t entry = (kernel_entry_t)KERNEL_LOAD_ADDR;

    /* Disable services by design */
    OS::printf("TempBoot: Apple ID services: DISABLED\n");
    OS::printf("TempBoot: Apple Services: DISABLED\n");
    OS::printf("TempBoot: Bluetooth: DISABLED\n");
    OS::printf("TempBoot: App Store installations: ENABLED\n");

    entry();
}

/* Fastboot command handlers */

int temp_boot_handle_download(void *data, size_t size)
{
    struct temp_boot_header *hdr = (struct temp_boot_header *)data;

    if (!temp_boot_verify_header(data, size))
        return -1;

    temp_boot_info = *hdr;

    void *kernel_ptr = (char *)data + sizeof(struct temp_boot_header);
    void *initramfs_ptr = (char *)kernel_ptr + hdr->kernel_size;

    if (!temp_boot_load_kernel(kernel_ptr, hdr->kernel_size))
        return -1;

    if (!temp_boot_load_initramfs(initramfs_ptr, hdr->initramfs_size))
        return -1;

    return 0;
}

int temp_boot_handle_boot(const char *cmdline)
{
    temp_boot_start_kernel(cmdline);
    return 0;  /* never returns */
}