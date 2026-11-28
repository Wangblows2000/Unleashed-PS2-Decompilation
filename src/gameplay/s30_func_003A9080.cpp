#include "common.h"
extern "C" char D_007EFEB0[], D_007EFEC0[];
extern "C" char* D_00872F48;
struct V2 { f32 x, y; };
struct S { char pad[0x50]; char* p; };
extern "C" void func_003B4780(char* p, V2* out, char* q);
extern "C" int func_001ED7D0(void* a, int b, int c);
extern "C" void func_00219030(int h, void* s, f32 a, f32 b);
extern "C" void func_003A9080(S* s) {
    char* p = s->p;
    V2 v;
    func_003B4780(p, &v, p + 0xA60);
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        func_00219030(*(int*)(p + 0x878), D_007EFEB0, v.x, v.y);
    } else {
        func_00219030(*(int*)(p + 0x878), D_007EFEC0, v.x, v.y);
    }
}
