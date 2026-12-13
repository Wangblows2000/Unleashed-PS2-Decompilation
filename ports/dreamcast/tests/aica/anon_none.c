/* tests/aica ELFs link no ANON pool (src/mem/dc_vmem.c): carving is refused, so sndf.c / aica_ast.c use the heap,
 * their documented fallback when the pool has no room. */
#include <stdint.h>
void *dc_vm_anon_carve(uint32_t bytes) { (void)bytes; return 0; }
int dc_vm_anon_uncarve(void *p) { (void)p; return 0; }
