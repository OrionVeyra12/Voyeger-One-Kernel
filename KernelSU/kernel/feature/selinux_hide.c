#include <linux/errno.h>
#include <linux/types.h>
#include "selinux_hide.h"
#include "policy/feature.h"

static int ksu_selinux_hide_feature_get(u64 *value)
{
if (value)
*value = 0;
return 0;
}

static int ksu_selinux_hide_feature_set(u64 value)
{
return value ? -EOPNOTSUPP : 0;
}

const struct ksu_feature_handler selinux_hide_handler = {
.name = "selinux_hide",
.get_handler = ksu_selinux_hide_feature_get,
.set_handler = ksu_selinux_hide_feature_set,
};

void ksu_selinux_hide_init(void) {}
void ksu_selinux_hide_exit(void) {}
void ksu_selinux_hide_drop_backup_if_unused(void) {}
void ksu_selinux_hide_handle_second_stage(void) {}
void ksu_selinux_hide_handle_post_fs_data(void) {}
