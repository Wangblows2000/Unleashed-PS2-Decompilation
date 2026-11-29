#include "common.h"
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_007B1F90[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
extern "C" void func_00193BA0(void*);
extern "C" void func_00192810(void*, u32, s32);
struct B_001FEB90 {
    u64 w[2];
    void set(u32 n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->err, D_007B1F90);
            func_0067B560();
        }
        func_00192810(this, n, 1);
    }
};
extern "C" B_001FEB90* func_001FEB90(B_001FEB90* b, u32 a0, u32 a1, u32 a2, u32 a3) {
    func_00193BA0(b);
    b->set(a0);
    b->set(a1);
    b->set(a2);
    b->set(a3);
    return b;
}
