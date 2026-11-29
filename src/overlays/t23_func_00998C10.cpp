#include "common.h"
extern "C" u8 D_0077F760[];
extern "C" char D_0099AC60[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
struct Idx { s32 v; };
struct CC_0098D1D0;
extern "C" void func_0098D1A0(CC_0098D1D0*);
extern "C" void func_0098B630(CC_0098D1D0*, unsigned long, s32);
struct CC_0098D1D0 {
    u64 w[2];
    CC_0098D1D0();
    void set(unsigned long n) {
        if (n >= 0x80) {
            func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), D_0099AC60);
            func_0067B560();
        }
        func_0098B630(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_0098D1D0 makeBits2(Idx a, Idx b) {
    s32 arr[2];
    arr[0] = a.v;
    arr[1] = b.v;
    CC_0098D1D0 t;
    func_0098D1A0(&t);
    for (u32 i = 0; i < 2; i++) t.set(arr[i]);
    return t;
}
struct UnkBits_00998C10 : public CC_0098D1D0 {
    UnkBits_00998C10(Idx a, Idx b);
};
UnkBits_00998C10::UnkBits_00998C10(Idx a, Idx b) {
    *(CC_0098D1D0*)this = makeBits2(a, b);
}
