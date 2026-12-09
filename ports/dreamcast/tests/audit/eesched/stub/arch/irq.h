#pragma once
typedef int irq_mask_t;
int irq_disable(void);
void irq_restore(int old);
void irq_enable(void);
int irq_inside_int(void);
