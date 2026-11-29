#include "common.h"
struct Cam { char pad[0x120]; s32 x120; };
struct Mgr { char pad[0xD0]; u8 xD0; };
class UnkVirt_002430A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7(); };
struct Obj { char pad[0x21]; u8 f21; u8 f22; char pad2[0x28 - 0x23]; s32 x28; char pad3[0x6C - 0x2C]; char m6C[0x64]; char mD0[0x1C]; u32 fEC; char pad4[0x100 - 0xF0]; char m100[0x40]; };
extern "C" Mgr** D_00872D68;
extern "C" char D_008776C0[];
extern "C" char D_00881440[];
extern "C" char D_007C78A0[], D_007C78B0[];
extern "C" s32 D_00872D9C;
extern "C" void* D_00872D94;
extern "C" UnkVirt_002430A0* D_00872CAC;
extern "C" char D_0087F750[];
extern "C" int func_00243870(Obj* o);
extern "C" void func_000F6280(Cam* c);
extern "C" void func_000F6260(Cam* c);
extern "C" void func_000DF800(void* l, void* p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
extern "C" void func_001104D0(void* p);
extern "C" void func_005041A0();
extern "C" void func_0051CD20(void* p, int a);
extern "C" void* func_0051CD00(void* p);
extern "C" void func_0029E180(void* a, void* b);
extern "C" void func_005182E0(void* a, void* b);
extern "C" void func_00101E20(void* p);
extern "C" void func_00531720(int i, int n, f32 a, f32 b);
extern "C" void func_000DE2A0();
extern "C" void func_000DE2F0();
extern "C" void func_000DE340();
extern "C" void func_000DE390();
extern "C" void func_0051CD90(void* p);
static inline void Light(char* l, Obj* s) {
    if (l) {
        u32 f = s->fEC;
        s32 b = (f & 0x10) != 0;
        if (b) {
            func_000DF800(l, D_007C78A0, 0.3f, 0.3f, 0.3f, 1.0f, 1.0f, 1.0f, 1.0f);
            D_00872D9C = 0;
        } else {
            s32 b2 = (f & 0x20) != 0;
            if (b2) {
                func_000DF800(l, D_007C78B0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                D_00872D9C = 0;
            } else if (D_00872D94) {
                func_001104D0(D_00872D94);
            }
        }
    }
}
extern "C" void func_002430A0(Obj* s) {
    if ((s->f21 & 8) && D_00872D68 && !(*D_00872D68)->xD0) return;
    if (s->f21 & 6) return;
    if ((s->f22 & 2) && func_00243870(s)) return;
    void* d = s->mD0;
    if (!d) return;
    Mgr* m = *D_00872D68;
    Cam* c = m ? *(Cam**)m : 0;
    s32 on = c->x120 != 0;
    func_000F6280(c);
    char* r = D_00881440;
    Light(D_008776C0, s);
    func_005041A0();
    func_0051CD20(r, 0);
    func_0029E180(func_0051CD00(r), s->m6C);
    if (s->f21 & 1) func_005182E0(D_0087F750, s->m100);
    else func_005182E0(D_0087F750, D_00872CAC->v7());
    func_00101E20(s->mD0);
    s32 b3 = (s->fEC & 0x20) != 0;
    if (b3) {
        for (int i = 0; i < 2; i++) func_00531720(i, 2, 0.0f, 0.0f);
    }
    if (s->fEC & 1) {
        switch (s->x28) {
        case 2: func_000DE2A0(); break;
        case 3: func_000DE2F0(); break;
        case 4: func_000DE340(); break;
        case 5: func_000DE340(); break;
        case 6: func_000DE390(); break;
        default: func_000DE340(); break;
        }
    }
    func_0051CD90(r);
    if (on) func_000F6260(c);
    else func_000F6280(c);
}
