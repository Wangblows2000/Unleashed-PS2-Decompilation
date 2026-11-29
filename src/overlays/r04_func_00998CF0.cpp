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
    void set(const s32& n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), D_0099AC60);
            func_0067B560();
        }
        func_0098B630(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_0098D1D0 makeBits1(Idx a) {
    s32 arr[1];
    arr[0] = a.v;
    CC_0098D1D0 t;
    func_0098D1A0(&t);
    for (u32 i = 0; i < 1; i++) t.set(arr[i]);
    return t;
}
struct UnkBits_00998CF0 : public CC_0098D1D0 {
    UnkBits_00998CF0(Idx a);
};
UnkBits_00998CF0::UnkBits_00998CF0(Idx a) {
    *(CC_0098D1D0*)this = makeBits1(a);
}
