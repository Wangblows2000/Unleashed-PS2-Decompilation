/* func_001F93C0 (d, a): vector object d = a / |a| (0x517F30 through a temporary object). Verification: tests/asm_c/test_other.sh. */
#include "vec3.h"
extern "C" u32 func_001F93C0(u32 d_, u32 a_) {   /* argmask: 2 0 0 - */
    const V3 r = v_unit(v_get(a_));
    v_obj(d_, r);
    return 0;
}
