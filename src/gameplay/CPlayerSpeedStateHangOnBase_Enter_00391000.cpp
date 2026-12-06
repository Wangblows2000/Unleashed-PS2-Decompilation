#include "common.h"
class UnkVirt_00391000 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); };
extern "C" UnkVirt_00391000* func_00164070();
extern "C" void func_000DCC90(void* d, int s);
extern "C" void func_0016E590(void* a, void* b);
extern "C" void func_000D2760(void* a, int f);
extern "C" void TMainTask_Construct(void* a);
extern "C" void TMainTask_Destruct(); extern "C" char D_00890DC0[];
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" void* func_000E5540(void* a, int n);
extern "C" void func_000E4B00(void* a, void* b);
extern "C" void func_001856D0(void* a, int n);
extern "C" int D_00871B94;
extern "C" void* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" void CPlayerSpeedStateHangOnBase_Enter() {
    UnkVirt_00391000* a = func_00164070();
    a->v6();
    char tmp[16];
    func_000DCC90(tmp, D_00871B94);
    func_0016E590(a, tmp);
    func_000D2760(tmp, -1);
    void* s0 = *(void**)((char*)a + 0xD0);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00890DC0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E4B00(s0, func_000E5540(D_00872CD8, 9));
    func_001856D0(a, 0x35);
}
/* CPlayerSpeedStateHangOnBase_Enter was func_00391000 (address 0x00391000); evidence: analysis/naming/names.csv */
