/* func_001F3100: see filter_pair.h. */
#include "filter_pair.h"
extern "C" u32 func_001F3100(u32 out, u32 self, u32, u32 body, u32, u32 o, u32 k) { static dc_ic_t ic; return filter_nested(&ic, out, self, body, o, k); }
