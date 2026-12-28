#pragma once
/* Include after every other header. irq_disable() of KOS holds the compiler back only where it is inlined: in a file with many uses GCC keeps
 * it as a function of its own, finds that this function touches no static variable of the file (ipa-reference; its asm's "memory" does not count
 * there), and takes values read before the mask for values read after it. dc_ps2k_thread.c lost the second test of "test, mask, test again"
 * that way (c25, c26: the hang in 0x4E after a pause). The barrier stands in the calling function. */
#include <kos/irq.h>
#define irq_disable() __extension__({ const irq_mask_t irqb_ = irq_disable(); __asm__ volatile("" : : : "memory"); irqb_; })
