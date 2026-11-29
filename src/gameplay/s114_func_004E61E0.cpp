#include "common.h"
struct V { f32 x, y, z; };
struct G { char pad[0x50]; int n; char pad2[0x184]; V arr[16]; };
extern G* D_008739A0;
extern "C" int func_0010D330(void*);
extern "C" V func_001F97A0(void*);
extern u8 D_0087F7B0[];
extern "C" void func_004E61E0(void* self) {
    if (D_008739A0) {
        if (func_0010D330(D_0087F7B0)) {
            D_008739A0->arr[D_008739A0->n] = func_001F97A0(self);
            D_008739A0->n++;
            int* p = &D_008739A0->n;
            if (*p >= 16) *p = 15;
        }
    }
}
