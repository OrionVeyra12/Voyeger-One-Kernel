#include <linux/uaccess.h>
#ifndef copy_to_kernel_nofault
#define copy_to_kernel_nofault probe_kernel_write
#define copy_from_kernel_nofault probe_kernel_read
#endif

#include <linux/kernel.h>
#include <linux/types.h>
#include <asm/cacheflush.h>
#include <asm/insn.h>
#include "hook/patch_memory.h"

int ksu_patch_text(void *dst, void *src, size_t len, int flags)
{
size_t i = 0;
int ret = 0;
(void)flags;

while (i + 4 <= len) {
u32 insn;
memcpy(&insn, (const u8 *)src + i, 4);
ret = aarch64_insn_patch_text_nosync((u8 *)dst + i, insn);
if (ret)
break;
i += 4;
}
if (i < len)
ret = probe_kernel_write((u8 *)dst + i, (const u8 *)src + i, len - i);

flush_icache_range((unsigned long)dst, (unsigned long)dst + len);
return ret;
}
