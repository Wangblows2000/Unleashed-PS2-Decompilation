#include "common.h"
struct H { u64 a, b; };
struct F { char pad[0xC]; void* pC; };
extern "C" F* D_0077F760[];
extern "C" char D_007C3220[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
extern "C" void* D_008731A0;
extern "C" H* func_002A6A60(void* m, s32 id);
extern "C" void func_002003A0(H* x, u32 n);
extern "C" void func_002A6730(u32 n, s32 id) {
    H t = *func_002A6A60(D_008731A0, id);
    if (n >= 0x80) {
        func_0067D008(D_0077F760[0]->pC, D_007C3220);
        func_0067B560();
    }
    func_002003A0(&t, n);
}
