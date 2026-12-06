#include "common.h"
struct Mgr { u8 on; char pad[3]; void* h; };
extern "C" char D_007EAC50[];
extern "C" Mgr* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00886B40[];
extern "C" int func_00119AD0(void* L);
extern "C" int func_0030A710(int* out, void* L, int i);
extern "C" int func_0030A6E0(int* out, void* L, int i);
extern "C" int sq_throwerror(void* L, char* s);
extern "C" void* GetSoundIdByCueName(void* self, int id);
extern "C" void func_002C5C30(void* p, int a, int b, int c);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, int f);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_002C4FC0(void* h, void* p, int a, int b, int c, int d);
static inline Mgr* inst() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00886B40);
            D_00872C2C = 1;
        }
        D_00873264 = (Mgr*)D_00874A00;
    }
    return D_00873264;
}
static inline void play(void* p) {
    if (p) {
        Mgr* m = inst();
        if (m && m->on && m->h) {
            func_002C4FC0(m->h, p, 100, 0, 1, 0);
        }
    }
}
extern "C" int CSoundSq_SqSeCall(void* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        int id;
        if (!func_0030A710(&id, L, 2)) return sq_throwerror(L, D_007EAC50);
        void* p = GetSoundIdByCueName(self, id);
        if (p) func_002C5C30(p, 0, 0, 0);
    } else if (n == 3) {
        int id;
        int b;
        if (!func_0030A710(&id, L, 2)) return sq_throwerror(L, D_007EAC50);
        if (!func_0030A6E0(&b, L, 3)) return sq_throwerror(L, D_007EAC50);
        int bv = b;
        void* p = GetSoundIdByCueName(self, id);
        if (p) {
            if (bv == 0) {
                func_002C5C30(p, 0, 0, 0);
            } else {
                play(p);
            }
        }
    } else {
        return sq_throwerror(L, D_007EAC50);
    }
    return 0;
}
/* CSoundSq_SqSeCall was func_0035FD10 (address 0x0035FD10); evidence: analysis/naming/names.csv */
