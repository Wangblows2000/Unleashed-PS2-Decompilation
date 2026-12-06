#include "common.h"
class UnkVirt_004D8730 { public: virtual void v0(); virtual void v1(); virtual void v2(void* owner); };
struct T62Owner { char pad[0x5E8]; UnkVirt_004D8730 m; };
struct T62FnVt { void (*mgr)(void* in, void* out, int op); };
struct T62Fn {
    T62FnVt* vt;
    char functor[0x1C];
    T62Fn() {}
    ~T62Fn() {
        if (vt) {
            if (vt->mgr) vt->mgr(functor, functor, 1);
            vt = 0;
        }
    }
};
class CO_000DCC90_000D2760 { public: CO_000DCC90_000D2760(s32 v); ~CO_000DCC90_000D2760(); char pad[0x10]; };
extern "C" s32 D_00804F98[];
extern "C" T62Fn EnmDarkGaiaEye_CStateStandby_MakeSharedPtr_MakeFunction0();
extern "C" void func_00161CB0(UnkVirt_004D8730* m, CO_000DCC90_000D2760* a, T62Fn* f);
extern "C" void func_00163B50(UnkVirt_004D8730* m);
extern "C" void EnmDarkGaiaEye_StartStandbyState(T62Owner* s) {
    s->m.v2(s);
    {
        CO_000DCC90_000D2760 a(D_00804F98[0]);
        T62Fn f = EnmDarkGaiaEye_CStateStandby_MakeSharedPtr_MakeFunction0();
        func_00161CB0(&s->m, &a, &f);
    }
    func_00163B50(&s->m);
}
/* EnmDarkGaiaEye_StartStandbyState was func_004D8730 (address 0x004D8730); evidence: analysis/naming/names.csv */
