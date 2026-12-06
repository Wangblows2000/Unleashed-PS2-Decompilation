#include "common.h"
struct Pair { s32 a, b; };
extern "C" const char D_007D2880[];
extern "C" s32 func_00119AD0(void* self);
extern "C" s32 func_0030A720(u32* out, void* self, s32 n);
extern "C" s32 func_0030A710(u32* out, void* self, s32 n);
extern "C" s32 func_0030A730(void* o, void* self, s32 n);
extern "C" void func_00309FD0(void* t, u32 a, const char* b, void* c);
extern "C" void sq_pushobject(void* self, Pair p);
extern "C" void SquirrelObject_Construct(void* o);
extern "C" void SquirrelObject_Destruct(void* o, s32 n);
extern "C" s32 SquirrelPlus_Run2(void* self) {
    u32 a2;
    u32 a3;
    u32 b3;
    u32 a4;
    u32 b4;
    u32 t2[3];
    u32 t3[3];
    u32 o4[3];
    u32 t4[3];
    s32 k = func_00119AD0(self);
    if (k == 2) {
        if (func_0030A720(&a2, self, 2)) {
            func_00309FD0(t2, a2, D_007D2880, 0);
            sq_pushobject(self, *(Pair*)&t2[1]);
            SquirrelObject_Destruct(t2, -1);
            return 1;
        }
    } else if (k == 3) {
        if (func_0030A720(&a3, self, 2) && func_0030A710(&b3, self, 3)) {
            func_00309FD0(t3, a3, (const char*)b3, 0);
            sq_pushobject(self, *(Pair*)&t3[1]);
            SquirrelObject_Destruct(t3, -1);
            return 1;
        }
    } else if (k == 4) {
        SquirrelObject_Construct(o4);
        if (func_0030A720(&a4, self, 2) && func_0030A710(&b4, self, 3) && func_0030A730(o4, self, 4)) {
            func_00309FD0(t4, a4, (const char*)b4, o4);
            sq_pushobject(self, *(Pair*)&t4[1]);
            SquirrelObject_Destruct(t4, -1);
            SquirrelObject_Destruct(o4, -1);
            return 1;
        }
        SquirrelObject_Destruct(o4, -1);
    }
    return -1;
}
/* SquirrelPlus_Run2 was func_00309E30 (address 0x00309E30); evidence: analysis/naming/names.csv */
