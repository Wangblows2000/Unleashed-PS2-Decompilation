#include "common.h"
extern "C" u8 D_00853F48[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_000D6BF0(void* p);
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A700(f32* out, void* L, s32 i);
extern "C" s32 sq_getinstanceup_Wrapper(void* L, s32 n);
extern "C" void* sq_getinstanceup_Wrapper2(void* L, s32 i);
extern "C" f32 func_001F96E0(void* a, void* b);
extern "C" void func_00116D90(void* L, f32 v);
extern "C" void SquirrelObject_Destruct(void* s, s32 f);
struct V31A { char pad[0xC]; void* vt; };
static inline void dd(V31A* t) {
    if (t) t->vt = D_0084A2C0;
    func_000D6BF0(t);
}
class CVecSq31A { public:
    void* vt;
    V31A* p;
    CVecSq31A(const CVecSq31A&);
    ~CVecSq31A() {
        vt = D_00853F48;
        if (p) dd(p);
    }
};
struct Sq31A { void* vt; V31A* p; };
extern "C" CVecSq31A func_00317550(void* self, f32 f);
extern "C" const char* func_0031ACE0(CVecSq31A* v);
extern "C" s32 func_0030F6A0(void* out, void* L, const char* name, void* arg);
extern "C" void* func_00223900(void* tmp, void* L);
extern "C" s32 sq_pushobject_Wrapper(void* vm, void* obj);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper(p, 2)) {
        v = sq_getinstanceup_Wrapper2(p, 2);
        return true;
    }
    return false;
}
inline s32 getf(f32* v, void* L, s32 i, Z) { return func_0030A700(v, L, i); }
extern "C" s32 CVector_Destruct59(Sq31A* self, void* L) {
    if (func_00119AD0(L) == 2) {
        f32 f;
        if (getf(&f, L, 2, Z())) {
            CVecSq31A t(func_00317550(self, f));
            char obj[12];
            char tmp[8];
            func_0030F6A0(obj, L, func_0031ACE0(&t), &t);
            s32 r = sq_pushobject_Wrapper(func_00223900(tmp, L), obj);
            SquirrelObject_Destruct(obj, -1);
            return r;
        }
        void* o;
        if (get(L, o, Z())) {
            func_00116D90(L, func_001F96E0(self->p, ((Sq31A*)o)->p));
            return 1;
        }
    }
    return -1;
}
/* CVector_Destruct59 was func_0031ABA0 (address 0x0031ABA0); evidence: analysis/naming/names.csv */
