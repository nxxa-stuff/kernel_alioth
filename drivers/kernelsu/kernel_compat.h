#ifndef __KSU_H_KERNEL_COMPAT
#define __KSU_H_KERNEL_COMPAT

#include <linux/types.h>
#include <linux/version.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>

/*
 * 4.19 compatibility shims for the re-noroi KernelSU tree.
 * ponytail: only what 4.19.420 lacks; drop when kernel >= 5.10.
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 7, 0) && !defined(TWA_RESUME)
#define TWA_RESUME 1
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 7, 0) && !defined(TWA_NONE)
#define TWA_NONE 0
#endif

/* 4.19 has no path_mount()/path_umount(); old kernel_compat.c provided weak
 * versions using d_path + set_fs(KERNEL_DS) + do_mount()/ksys_umount(). */

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0)
static inline void ksu_mount_path(char *buf, struct path *path, char **out)
{
    char *p = d_path(path, buf, PATH_MAX - 1);
    *out = (p && p != buf) ? p : NULL;
}
#endif

#endif /* __KSU_H_KERNEL_COMPAT */
