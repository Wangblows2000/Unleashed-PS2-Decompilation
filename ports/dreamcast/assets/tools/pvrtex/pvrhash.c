/* Host build of the runtime transfer-identity hash (src/pvr/pvr_hash.h) for assets/tools/pvrtex/pvrtex.py (ctypes).
 * The same header is compiled into the SH-4 backend, so build-time keys and runtime keys are computed by one source. */
#include "../../../src/pvr/pvr_hash.h"
uint64_t pvr_hash_buf(const void *p, uint32_t n) { return pvr_hash(p, n); }
