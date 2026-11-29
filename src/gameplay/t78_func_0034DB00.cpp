#include "common.h"
class UnkVirt_0034DB00 { public: virtual void v0(); virtual char** v1(); };
struct N_0034DB00 { char pad[0x18]; UnkVirt_0034DB00* o; };
struct It_0034DB00 { N_0034DB00* p; It_0034DB00(const It_0034DB00& o) : p(o.p) {} };
extern "C" void* func_00164070();
extern "C" void func_000DCC90(void* s, const char* t);
extern "C" void func_000D2760(void* s, int a);
extern "C" It_0034DB00 func_00176AD0(void* m, void* key);
extern "C" int func_00681890(const char* a, const char* b);
extern "C" u8 func_00176A80(void* p);
extern "C" void func_0016E2C0(void* p, int a);
extern "C" void func_00176D50(void* self);
extern char D_007D58E8[];
extern char* D_007A6000[];
extern char* D_007AE870[];
extern "C" void func_0034DB00(char* self) {
    void* p = func_00164070();
    u8 r = 0;
    char s[0xC];
    func_000DCC90(s, D_007D58E8);
    It_0034DB00 it = func_00176AD0(self + 0x38, s);
    if (it.p != (N_0034DB00*)(self + 0x3C)) {
        UnkVirt_0034DB00* o = it.p->o;
        char** q = o ? o->v1() : D_007A6000;
        if (func_00681890(*q, D_007AE870[0]) == 0) {
            r = func_00176A80((char*)it.p + 0x18);
        }
    }
    func_000D2760(s, -1);
    if (r) func_0016E2C0(p, 0xA1);
    else func_0016E2C0(p, 0x9E);
    func_00176D50(self);
}
