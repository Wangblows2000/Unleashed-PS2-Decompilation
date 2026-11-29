#include "common.h"
class UnkVirtB_00471030 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();  virtual s32 v28(); };
class UnkVirt_00471030 : public UnkVirtB_00471030 {
public:
    char p20[0x56A - 0x20]; u8 b56A; u8 b56B; u8 b56C; char p56D[0x5AC - 0x56D]; s32 n5AC;
    char p5B0[0x64D - 0x5B0]; u8 b64D; u8 b64E; char p64F[0x69C - 0x64F]; f32 f69C;
};
struct S { char pad[0x5C]; char o5C[0x74 - 0x5C]; u8 b74; };
extern "C" UnkVirt_00471030* func_00164070();
extern "C" void func_004708C0(UnkVirt_00471030* p, u8 k);
extern "C" void func_00474AA0(UnkVirt_00471030* p, s32 a, s32 b);
extern "C" void func_00474B70(UnkVirt_00471030* p, void* q);
extern "C" void func_00474BE0(UnkVirt_00471030* p, s32 a);
extern "C" void func_00474BC0(UnkVirt_00471030* p, f32 t);
extern "C" void func_00474A40(UnkVirt_00471030* p, s32 a);
extern "C" void func_00475AA0(UnkVirt_00471030* p, s32 a);
extern "C" void func_00471030(S* s) {
    bool go;
    UnkVirt_00471030* p = func_00164070();
    if (p->b56C != 3) {
        if (p->b64D) {
            func_004708C0(p, p->b56C + 1);
            return;
        }
        p->b56C = 3;
    }
    s32 n = p->n5AC;
    go = false;
    if (p->b56A == 3 || p->b64E != 0) {
        switch (n) {
        case 0:
            go = true;
            break;
        case 1:
            func_00474AA0(p, 2 - n, 0);
            func_00474B70(p, s->o5C);
            if (p->b56B != 2) p->b64D = 1;
            p->b56B = s->b74;
            func_00474BE0(p, 1);
            break;
        case 2:
            if (p->v28()) {
                func_004708C0(p, 0);
                p->b64D = 0;
            }
            break;
        }
    } else if (s->b74 != p->b56A) {
        if (n == 0) {
            go = true;
        } else {
            func_00474BC0(p, p->f69C);
            func_004708C0(p, p->b56A + 4);
            p->b64D = 0;
        }
    } else if (n == 0) {
        go = true;
    }
    if (go) {
        if (p->v28()) {
            func_00474A40(p, 1);
            func_00474B70(p, s->o5C);
            func_00475AA0(p, 0);
        }
    }
}
