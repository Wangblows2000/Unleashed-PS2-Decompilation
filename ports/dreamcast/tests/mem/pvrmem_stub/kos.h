/* host stub for tests/mem/pvrmem_host.c: what src/mem/dc_pvrmem.c uses from KOS */
#include <stddef.h>
#include <stdint.h>
typedef void *pvr_ptr_t;
static inline int irq_disable(void) { return 0; }
static inline void irq_restore(int o) { (void)o; }
