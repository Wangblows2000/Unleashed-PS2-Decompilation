#include "common.h"
struct H { u64 a, b; };
extern "C" void* D_008731A0;
extern "C" H* func_002A6A60(void* m, s32 id);
extern "C" H* func_001FF5E0(const H& x, H* y);
extern "C" void func_001FF6B0(H* x);
static inline H val(H* p) { return *p; }
extern "C" void func_002A6590(s32 id, H p) {
    H c = *func_001FF5E0(val(func_002A6A60(D_008731A0, id)), &p);
    func_001FF6B0(&c);
}
