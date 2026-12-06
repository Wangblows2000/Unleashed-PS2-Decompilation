#include "common.h"
struct O { char p; };
struct L;
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
class CSDLIB_RCPtr_CSDLIB_CScene { public: CSDLIB_RCPtr_CSDLIB_CScene(const CSDLIB_RCPtr_CSDLIB_CScene& o); virtual ~CSDLIB_RCPtr_CSDLIB_CScene() { CSDLIB_RCPtrAbs_Construct2(this, 0); } char pad[4]; };
typedef CSDLIB_RCPtr_CSDLIB_CScene (O::*PM)(void*);
struct T1 {};
extern "C" void func_0021D3C0();
extern "C" char D_007C5B58[];
extern "C" void* sq_getstring_Wrapper(T1 t, L* l, int i);
extern "C" void sq_getinstanceup(L* l, int i, void* out, void (*f)());
extern "C" int func_00119AD0(L* l);
extern "C" int func_00118F20(L* l);
extern "C" void sq_pushstring(L* l, const char* s, int n);
extern "C" int func_0011A5C0(L* l, int n);
extern "C" void sq_settop(L* l, int n);
extern "C" void func_00119B80(L* l, int n);
extern "C" int sq_call(L* l, int a, int b, int c);
extern "C" void CsdmRCPtr_Assign(void* d, CSDLIB_RCPtr_CSDLIB_CScene* s);
static inline void* get(L* l, int i) {
    void* a = 0;
    sq_getinstanceup(l, i, &a, func_0021D3C0);
    return a;
}
static inline int push(L* l) {
    int top = func_00119AD0(l);
    func_00118F20(l);
    sq_pushstring(l, D_007C5B58, -1);
    if (func_0011A5C0(l, -2) < 0) { sq_settop(l, top); return 0; }
    func_00119B80(l, -2);
    func_00118F20(l);
    if (sq_call(l, 1, 1, 1) < 0) { sq_settop(l, top); return 0; }
    func_00119B80(l, -2);
    return 1;
}
extern "C" int SqPlus_CallMethodReturningCAnim2dScene(O* o, PM* pm, L* l, int idx) {
    PM f = *pm;
    CSDLIB_RCPtr_CSDLIB_CScene r = (o->*f)(sq_getstring_Wrapper(T1(), l, idx));
    if (push(l)) {
        void* b = get(l, -1);
        if (b) CsdmRCPtr_Assign(b, &r);
    }
    return 1;
}
/* SqPlus_CallMethodReturningCAnim2dScene was func_00220260 (address 0x00220260); evidence: analysis/naming/names.csv */
