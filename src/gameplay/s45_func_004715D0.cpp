#include "common.h"
extern "C" s32 D_008737E4;
extern "C" u8* func_00164070();
extern "C" void func_00475A00(void* p, int a);
extern "C" void func_004715D0(u8* p) {
    u8* s = func_00164070();
    s[0x56D] = p[0x84];
    s[0x56C] = 3;
    func_00475A00(s, 6);
    func_00475A00(s, 7);
    int a = *(int*)(p + 0x7C);
    if (a) {
        func_00475A00(s, a);
    }
    D_008737E4 = 0;
}
