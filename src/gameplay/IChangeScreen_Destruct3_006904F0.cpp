#include "common.h"
extern "C" u8 D_00861CB0[];
extern "C" u8 D_00861C30[];
extern "C" void func_0068E280(void* p, int f);
extern "C" void func_000FD0C0(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
class UnkVirt_006904F0 { public: char pad[0x1C]; virtual ~UnkVirt_006904F0(); };
extern "C" void* IChangeScreen_Destruct3(char* t, short fl) {
    if (t) {
      *(void**)(t + 0x1C) = D_00861C30;
      if (t) {
        *(void**)(t + 0x1C) = D_00861CB0;
        UnkVirt_006904F0* a = *(UnkVirt_006904F0**)(t + 0x5C);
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
/* IChangeScreen_Destruct3 was func_006904F0 (address 0x006904F0); evidence: analysis/naming/names.csv */
