#include "common.h"
class Vo { public: virtual void v0(); virtual int* v1(); };
struct Nd { char pad[0x18]; Vo* o; };
extern "C" void* func_00164070(void*);
extern "C" int func_0018B590(void*, void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_00176AD0(Nd**, void*, void*);
extern "C" int func_00681890(int, int);
extern "C" int func_00176A80(void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0018AB60(void*);
extern "C" int func_00185840(void*, void*);
extern "C" void func_00176D50(void*);
extern "C" char D_007AE978[];
extern "C" int D_007A6000[];
extern "C" int D_007AE870[];
extern "C" void func_001768F0(char* a) {
    char* self = a;
    u8 s2;
    void* s1 = func_00164070(self);
    if (func_0018B590(s1, self)) return;
    char str[12];
    s2 = 0;
    func_000DCC90(str, D_007AE978);
    Nd* it;
    func_00176AD0(&it, self + 0x38, str);
    if (it != (Nd*)(self + 0x3C)) {
        int* r = it->o ? it->o->v1() : D_007A6000;
        if (!func_00681890(*r, D_007AE870[0]))
            s2 = func_00176A80((char*)it + 0x18);
    }
    func_000D2760(str, -1);
    if (!s2) {
        func_0018AB60(s1);
        if (func_00185840(s1, self)) return;
    }
    func_00176D50(self);
}
