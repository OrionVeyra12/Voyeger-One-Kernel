#include <linux/uaccess.h>
#ifndef copy_to_kernel_nofault
#define copy_to_kernel_nofault probe_kernel_write
#define copy_from_kernel_nofault probe_kernel_read
#endif
