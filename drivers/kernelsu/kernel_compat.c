#include <linux/version.h>
#include <linux/fs.h>
#include <linux/mount.h>
#include <linux/uaccess.h>
#include <linux/sched.h>
#include <linux/errno.h>
#include <linux/namei.h>
#include <linux/dcache.h>

#include "kernel_compat.h"

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0)
extern long do_mount(const char *dev_name, const char __user *dir_name,
                     const char *type_page, unsigned long flags, void *data_page);

/* 4.19 already defines path_umount() in fs/namespace.c; only path_mount() is missing. */
int path_mount(const char *dev_name, struct path *path, const char *type_page,
               unsigned long flags, void *data_page)
{
    char buf[384] = { 0 };
    char *realpath = d_path(path, buf, sizeof(buf) - 1);
    mm_segment_t old_fs;
    long ret;

    if (!realpath || realpath == buf)
        return -ENOENT;

    old_fs = get_fs();
    set_fs(KERNEL_DS);
    ret = do_mount(dev_name, (const char __user *)realpath, type_page, flags, data_page);
    set_fs(old_fs);
    return (int)ret;
}
#endif
