// near miss: 37/76, bnel-vs-bnez+nop branch folding, bool andi, float compare tail
/*
 * func_001DBB10 -- SLUS_218.46, 0x001DBB10, 304 bytes. Names are placeholders.
 * Returns 0 unless func_00182E50(self). Builds a 16-byte local (func_000DCC90 with D_00871064, destroyed
 * with func_000D2760(.., -1)); if func_001DC4D0 and func_001E24D0 are both false and func_0016DF70(self, 8)
 * is true, and func_001DC4D0 is still false and the float at self+0xDFC is not below the value obtained from
 * func_00167510/func_00167660 (0.0f when func_00167510 fails), calls func_0016E760(self, &local) and
 * func_001DC420(self) and returns 1.
 * TENTATIVE: types and meaning of the fields.
 */
#include "common.h"

struct T16 { int w[3]; };

extern "C" int D_00871064;
extern "C" const f32 D_00872F28 __attribute__((section(".sdata")));
extern "C" int func_00182E50(void* s);
extern "C" void func_001E05F0(void* s);
extern "C" void func_000DCC90(void* t, int k);
extern "C" void func_000D2760(void* t, int f);
extern "C" int func_001DC4D0(void* s);
extern "C" int func_001E24D0(void* s);
extern "C" int func_0016DF70(void* s, int k);
extern "C" int func_00167510(int h, int* a, f32* b, int k);
extern "C" f32 func_00167660(int a);
extern "C" void func_0016E760(void* s, void* t);
extern "C" void func_001DC420(void* s);

static inline int ready2(void* s) {
    if (!func_001E24D0(s) && func_0016DF70(s, 8)) return true;
    return false;
}

static inline int inRange2(void* s, int* h, f32* v) {
    f32 lim;
    f32 val;
    lim = *(f32*)((char*)s + 0xDFC);
    if (func_00167510(*(int*)((char*)s + 0x114), h, v, 0x134)) {
        val = *v * func_00167660(*h);
    } else {
        val = D_00872F28;
    }
    if (!(lim < val)) return true;
    return false;
}

static inline int apply(void* s, bool c2, T16* t) {
    if (c2) {
        func_0016E760(s, t);
        func_001DC420(s);
        return true;
    }
    return false;
}

extern "C" int func_001DBB10(void* s) {
    int h;
    f32 v;
    T16 t;
    int c;
    int c2;
    int r;
    if (!func_00182E50(s)) return 0;
    func_001E05F0(s);
    func_000DCC90(&t, D_00871064);
    if (!func_001DC4D0(s)) {
        c = ready2(s);
    } else {
        c = false;
    }
    if (c) {
        if (!func_001DC4D0(s)) {
            c2 = inRange2(s, &h, &v);
        } else {
            c2 = false;
        }
        r = apply(s, c2, &t);
    } else {
        r = false;
    }
    func_000D2760(&t, -1);
    if (r) return 1;
    return 0;
}
