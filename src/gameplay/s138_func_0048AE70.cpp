#include "common.h"
struct W19B { u32 d[4]; };
struct Obj { u8 b0; char p[3]; void* p4; u32 pad[6]; };
struct V3 { f32 x, y, z; };
struct M { u32 w[16]; };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern Obj D_00874A00;
extern W19B D_00898160;
extern Obj* D_00873264;
extern s8 D_00872C2C;
extern "C" void func_002C2510(Obj*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(Obj* m, void (*d)(), W19B* b);
extern "C" void func_002C5000(void* a, s32 b, s32 c, s32 d);
extern "C" void func_001FA500(void* r, void* a, void* b);
extern "C" C_0084A2C0 func_001F9D00(void* m);
extern "C" void func_002C6030(int a, int b, V3* pos, int c, f32 f);
extern "C" void func_0048AE70(char* self) {
    V3 pos;
    s32 s0;
    if (*(int*)(self + 0x478) >= 0) {
        M m;
        func_001FA500(&m, self + 0x360, self + 0x3A0);
        if (*(int*)(self + 0x424) == 1) {
            { C_0084A2C0 v = func_001F9D00(&m); pos.x = v.x; pos.y = v.y; pos.z = v.z; }
            func_002C6030(*(int*)(self + 0x464), 0, &pos, *(int*)(self + 0x478), 120.0f);
        } else {
            s0 = *(int*)(self + 0x478);
            if (!D_00873264) {
                if (!D_00872C2C) {
                    func_002C2510(&D_00874A00);
                    func_00539F80(&D_00874A00, func_002C2570, &D_00898160);
                    D_00872C2C = 1;
                }
                D_00873264 = &D_00874A00;
            }
            Obj* o = D_00873264;
            if (o) {
                if (o->b0) {
                    if (o->p4) func_002C5000(o->p4, s0, -1, -1);
                }
            }
            *(int*)(self + 0x478) = -1;
        }
    }
}
