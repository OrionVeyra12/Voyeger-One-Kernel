#ifndef _KSU_NO_KPROBE_414_H
#define _KSU_NO_KPROBE_414_H
#include <linux/types.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/ratelimit.h>
#include <linux/uaccess.h>
#ifndef MODULE_IMPORT_NS
#define MODULE_IMPORT_NS(ns)
#define register_trace_prio_sys_enter(probe, data, prio) register_trace_sys_enter(probe, data)
#endif
#ifndef static_assert
#define static_assert(expr, ...) extern int (*__ksu_sa(void))[sizeof(char[1 - 2 * !(expr)])]
#define register_trace_prio_sys_enter(probe, data, prio) register_trace_sys_enter(probe, data)
#endif
static inline long strncpy_from_user_nofault(char *dst, const void __user *unsafe_addr, long count)
{
	long ret;
	mm_segment_t old_fs = get_fs();
	set_fs(USER_DS);
	pagefault_disable();
	ret = strncpy_from_user(dst, (const char __user *)unsafe_addr, count);
	pagefault_enable();
	set_fs(old_fs);
	return ret;
}
struct pt_regs;
typedef long (*syscall_fn_t)(const struct pt_regs *);
static inline int __ksu_skip_register_kprobe(void *p) { (void)p; return -2; }
static inline void __ksu_skip_unregister_kprobe(void *p) { (void)p; }
#define register_kprobe(p) __ksu_skip_register_kprobe(p)
#define unregister_kprobe(p) __ksu_skip_unregister_kprobe(p)
#define register_kretprobe(p) __ksu_skip_register_kprobe(p)
#define unregister_kretprobe(p) __ksu_skip_unregister_kprobe(p)
#define register_trace_prio_sys_enter(probe, data, prio) register_trace_sys_enter(probe, data)
#ifndef __pte_to_phys
#define __pte_to_phys(pte) (((phys_addr_t)pte_pfn(pte)) << PAGE_SHIFT)
#endif
#ifndef copy_to_kernel_nofault
#define copy_to_kernel_nofault(dst, src, size) probe_kernel_write(dst, src, size)
#endif
#ifndef __flush_icache_range
#define __flush_icache_range(start, end) flush_icache_range(start, end)
#endif
#endif
