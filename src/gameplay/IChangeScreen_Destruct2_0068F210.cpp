#include "common.h"
extern "C" u8 D_00861CB0[];
extern "C" u8 D_00861C70[];
extern "C" void func_0068E280(void* p, int f);
extern "C" void func_000FD0C0(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
class UnkVirt_0068F210 { public: char pad[0x1C]; virtual ~UnkVirt_0068F210(); };
extern "C" void* IChangeScreen_Destruct2(char* t, short fl) {
    if (t) {
      *(void**)(t + 0x1C) = D_00861C70;
      if (t) {
        *(void**)(t + 0x1C) = D_00861CB0;
        UnkVirt_0068F210* a = *(UnkVirt_0068F210**)(t + 0x5C);
        if (a) {
            delete a;
            *(void**)(t + 0x5C) = 0;
        }
        void* b = *(void**)(t + 0x60);
        if (b) {
            func_0068E280(b, 1);
            *(void**)(t + 0x60) = 0;
        }
        func_000FD0C0(t + 0x64, -1);
        func_000FD0C0(t + 0x30, -1);
        TObject_Destruct(t, 0);
      }
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* IChangeScreen_Destruct2 was func_0068F210 (address 0x0068F210); evidence: analysis/naming/names.csv */
