#include <linux/errno.h>
#include <linux/err.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/version.h>

#include "objsec.h"
#include "selinux/selinux.h"
#include "klog.h"

/*
 * 4.19 has no selinux_policy / selinux_blob_sizes BTF workaround:
 * inode security lives in i_security + selinux_blob_sizes.lbs_inode
 * and superblock security is still a direct s_security pointer.
 */
int __init ksu_selinux_inode_init(void)
{
    return 0;
}

struct inode_security_struct *ksu_selinux_inode(const struct inode *inode)
{
    return selinux_inode(inode);
}

struct superblock_security_struct *ksu_selinux_superblock(const struct super_block *sb)
{
    return sb->s_security;
}

int __init ksu_selinux_superblock_init(void)
{
    return 0;
}
