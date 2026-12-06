// near miss: 9/43, Idx struct copy lands in s2 not coalesced into s1; frame size
#include "common.h"
struct FILEX { u8 pad[0xC]; void* err; };
extern "C" FILEX* D_0077F760[];
extern "C" char D_007B1F90[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560(void);
struct BS;
struct Idx { s32 v; };
extern "C" void func_00193BA0(BS* b);
extern "C" void func_00193B70(BS* b);
extern "C" void func_00192810(BS* b, s32 pos, s32 val);
struct BS {
    u64 w[2];
    BS() { func_00193BA0(this); }
};
inline BS make_bit(Idx idx) {
    BS t;
    func_00193B70(&t);
    if (!((u32)idx.v < 0x80)) {
        func_0067D008(D_0077F760[0]->err, D_007B1F90);
        func_0067B560();
    }
    func_00192810(&t, idx.v, 1);
    return t;
}
extern "C" BS* func_002A6600(BS* self, Idx i) {
    func_00193BA0(self);
    Idx j = i;
    *self = make_bit(j);
    return self;
}
