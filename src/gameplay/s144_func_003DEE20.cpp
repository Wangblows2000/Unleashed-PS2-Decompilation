#include "common.h"
extern "C" u8 D_007F48F0[];
extern "C" u8 D_007F48A0[];
extern "C" u8 D_007F4968[];
extern "C" u8 D_007F4970[];
extern "C" u8 D_007F4AF0[];
extern f32 D_00871F18;
extern f32 D_00871F1C;
extern "C" void func_00681230(void*, void*, void*, int);
extern "C" int func_00217440(void*, void*, void*);
extern "C" void func_00219E90(void*, void*, void*, void*);
extern "C" int func_003E43A0(void*, int);
extern "C" void CVectorSq_Destruct(void*, int);
extern "C" f32 func_00317400(void*);
extern "C" f32 func_00317410(void*);
extern "C" void func_00346050(void*, int, int, f32, f32);
struct Fl { u8 a : 1; u8 b : 1; u8 c : 1; u8 d : 1; u8 e : 1; u8 f : 3; };
struct T { char pad0[0x2DC]; void* p2DC; char pad1[0x4FC - 0x2E0]; char sub[4]; char pad2[0x8D8 - 0x500]; Fl fl; char pad3[0x90C - 0x8D9]; int a90C; };
extern "C" void func_003DEE20(T* t) {
    if (t->fl.e) {
        f32 k = 512.0f * D_00871F18;
        f32 k2 = D_00871F1C;
        char buf[0x20];
        char loc[8];
        int i = 0;
        do {
            func_00681230(buf, D_007F48F0, D_007F48A0, i + 1);
            if (func_00217440(t->sub, buf, D_007F4968) || func_00217440(t->sub, buf, D_007F4970)) {
                bool fl = false;
                if (func_00217440(t->sub, buf, D_007F4968)) fl = true;
                func_00219E90(loc, t->sub, buf, D_007F4AF0);
                int s3 = t->a90C;
                func_003E43A0(t, i);
                int s2;
                if (fl) {
                    int a = i - 1;
                    if (a < 0) { CVectorSq_Destruct(loc, -1); goto next; }
                    s2 = func_003E43A0(t, a);
                } else {
                    int a = i + 1;
                    if (a < 0) { CVectorSq_Destruct(loc, -1); goto next; }
                    s2 = func_003E43A0(t, a);
                }
                f32 f20 = func_00317400(loc) - k;
                f32 f13 = func_00317410(loc) - k2;
                func_00346050(t->p2DC, s3, s2, f20, f13);
                CVectorSq_Destruct(loc, -1);
            }
            next: ;
        } while ((unsigned)++i < 4);
    }
}
