/* func_001F3350: see filter_pair.h. */
#include "filter_pair.h"
extern "C" u32 func_001F3350(u32 out, u32 self, u32 in, u32, u32 o, u32 k) { static dc_ic_t ic; return filter_input(&ic, out, self - 0x10, in, o, k); }
