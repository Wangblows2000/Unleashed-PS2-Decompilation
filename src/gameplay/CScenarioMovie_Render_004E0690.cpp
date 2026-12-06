#include "common.h"
struct T {};
struct P8 { s32 a, b; };
class CO_001F46C0_001F4700 { public: s32 h; P8 v; CO_001F46C0_001F4700(); ~CO_001F46C0_001F4700(); };
class CO_001F5340_001F4700 { public: s32 h; P8 v; CO_001F5340_001F4700(const CO_001F46C0_001F4700& s, char* n); ~CO_001F5340_001F4700(); };
extern "C" void* D_00872F70;
extern "C" char D_00813E10[];
extern "C" void* func_001F5C00();
extern "C" void SquirrelObject_OperatorAssign(void* d, const void* s);
extern "C" void sq_pushobject(void* o, P8 p);
extern "C" s32 sq_call(void* o, s32 a, s32 b, s32 c);
extern "C" s32 func_001F46B0(T t, void* o, s32 i);
inline void assign(CO_001F46C0_001F4700* d, const CO_001F5340_001F4700& s) { SquirrelObject_OperatorAssign(d, &s); }
struct S {
    void* L;
    CO_001F46C0_001F4700 a;
    CO_001F46C0_001F4700 b;
    S(char* n) {
        L = D_00872F70;
        SquirrelObject_OperatorAssign(&a, func_001F5C00());
        assign(&b, CO_001F5340_001F4700(a, n));
    }
    void call() {
        sq_pushobject(L, b.v);
        sq_pushobject(L, a.v);
        sq_call(L, 1, 1, 1);
        func_001F46B0(T(), L, -1);
    }
};
extern "C" void CScenarioMovie_Render(char* self) {
    if (*(s32*)(self + 0x64) == 0) return;
    S s(D_00813E10);
    s.call();
}
/* CScenarioMovie_Render was func_004E0690 (address 0x004E0690); evidence: analysis/naming/names.csv */
