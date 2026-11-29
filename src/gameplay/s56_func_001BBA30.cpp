#include "common.h"
extern "C" void* func_00164070();
extern "C" void func_001F9760(void* d, void* s);
extern "C" void func_001E83B0(void* a, void* b);
extern "C" void func_001E8230(void* a, int b);
extern "C" void func_000DCC90(void* p, int s);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000D2760(void* p, int f);
extern "C" int func_00191D50(void* a, int b);
extern "C" void func_00191D70(void* a);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int D_00870FAC;
extern "C" int func_001BBA30(void* self, int* p) {
    void* o = func_00164070();
    char buf[16];
    if (p[4] == 3) {
        C_0084A2C0 v;

        func_001F9760(&v, p + 0xC);
        func_001E83B0(o, &v);
    } else {
        func_001E8230(o, p[0]);
    }

    func_000DCC90(buf, D_00870FAC);
    func_0016E760(o, buf);
    func_000D2760(buf, -1);
    if (func_00191D50(o, 12)) func_00191D70(o);
    return 1;
}
