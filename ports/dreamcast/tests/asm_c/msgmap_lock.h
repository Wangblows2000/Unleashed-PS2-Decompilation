/* test_msgmap: the interrupt mask of dc_msgmap.c; h_irq = an interrupt just before it */
extern void h_irq(void);
#define MM_LOCK()   h_irq()
#define MM_UNLOCK() ((void)0)
