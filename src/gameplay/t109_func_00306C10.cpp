#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct V30 { char pad[0x20]; CVector v; char pad2[0x20]; };
struct Z {};
extern "C" int func_00119AD0(void* L);
extern "C" int func_0030A6E0(int* out, void* L, int i);
extern "C" int func_0030A700(f32* out, void* L, int i);
extern "C" int sq_getinstanceup_Wrapper14(void* L, int i);
extern "C" void* sq_getinstanceup_Wrapper13(void* L, int i);
extern "C" int func_000F6A30(void* m, int id, f32 f, void* v, int z);
extern "C" void func_00116CB0(void* L, int v);
extern "C" V30 func_00304CA0(void* p);
struct O06 { void** m; };
static inline bool getp(void* L, int i, void** out, Z) {
    if (sq_getinstanceup_Wrapper14(L, i)) {
        *out = sq_getinstanceup_Wrapper13(L, i);
        return true;
    }
    return false;
}
static inline int call0(O06* o, int id, f32 f) {
    if (*o->m) return func_000F6A30(*o->m, id, f, 0, 0);
    return 0;
}
static inline int callv(O06* o, int id, f32 f, void* p) {
    if (*o->m == 0) return 0;
    V30 t = func_00304CA0(p);
    return func_000F6A30(*o->m, id, f, &t, 0);
}
extern "C" int func_00306C10(O06* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        int id;
        if (func_0030A6E0(&id, L, 2)) {
            func_00116CB0(L, call0(self, id, 0.0f));
            return 1;
        }
    } else if (n == 3) {
        int id;
        f32 f;
        if (func_0030A6E0(&id, L, 2) && func_0030A700(&f, L, 3)) {
            func_00116CB0(L, call0(self, id, f));
            return 1;
        }
    } else if (n == 4) {
        int id;
        f32 f;
        void* p;
        if (func_0030A6E0(&id, L, 2) && func_0030A700(&f, L, 3) && getp(L, 4, &p, Z())) {
            func_00116CB0(L, callv(self, id, f, p));
            return 1;
        }
    }
    return -1;
}
