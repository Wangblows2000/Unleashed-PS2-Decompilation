#include "common.h"
struct It { f32 b; int a; };
extern "C" f32 D_008737CC;
extern "C" char* func_00164070();
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" void func_0018FDB0(void* p, f32 f);
extern "C" int func_00191D50(void* p, int a);
extern "C" void func_00191D90(void* p);
extern "C" void func_00185C20(void* p);
extern "C" void func_0046F9C0() {
    char* s = func_00164070();
    It o;
    f32 f;
    if (func_00167510(*(int*)(s + 0x114), &o.a, &o.b, 0x70)) {
        f = o.b * func_00167660(o.a);
    } else {
        f = D_008737CC;
    }
    func_0018FDB0(s, f);
    if (func_00191D50(s, 2)) {
        func_00191D90(s);
    }
    func_00185C20(s);
}
