#include "common.h"
struct Loc { char pad[0x1C]; int n; char pad2[0x10]; };
struct Ent { char pad[0x14]; int a; int b; };
struct Tm { char b[0x10]; };
struct R40 { char b[0x40]; };
extern "C" void* D_00872CE8;
extern "C" int D_0087F7D8[];
extern "C" void* D_00872FA0;
extern "C" void* D_00872F48;
extern "C" char D_007A9A20[];
extern "C" char D_007A9A28[];
extern "C" char D_007A9A30[];
extern "C" char D_007A9A38[];
extern "C" char D_007A9A40[];
extern "C" void* func_000F0130(void*, int);
extern "C" void func_00111430(char*);
extern "C" void func_000FD090(Loc*);
extern "C" void func_000FD0C0(Loc*, int);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FE160(Loc*, void*);
extern "C" int func_00111EA0(void*, const char*);
extern "C" Tm* func_001FE730(Tm*, int);
extern "C" Tm* func_001FE7A0(Tm*, int, int);
extern "C" Tm* func_001FE6E0(Tm*);
extern "C" Tm* func_001FE690(Tm*);
extern "C" Tm* Bitset128_ConstructWithBit(Tm*, int);
extern "C" Tm* func_001FEA90(Tm*, int, int, int);
extern "C" int func_001FEF90(void*, Tm*, Tm*);
extern "C" int func_001FEE70(Tm*, Tm*);
extern "C" int func_001ECFA0(void*);
extern "C" void RigidBodyList_LoadPackfile(void*, int, int, int, int, void*, int, int);
extern "C" int func_000F01E0(void*, int);
extern "C" void func_005182E0(R40*, int);
extern "C" void func_00225D00(void*, R40*);
static inline bool is8(char* e) { return *(int*)(e + 0x118) == 8; }
extern "C" void func_00110FE0(char* s, int id) {
    void* o = func_000F0130(D_00872CE8, id);
    func_00111430(s);
    if (!o) return;
    Loc l;
    u8 kind[0x20];
    func_000FD090(&l);
    if (D_0087F7D8[0] != 0) func_000FE160(&l, func_000FDA10(o, 0));
    else func_000FE160(&l, func_000FDA10(o, 1));
    int found = 0;
    int i;
    for (i = 0; i < l.n; i++) {
        if (func_00111EA0(*(void**)((char*)func_000FDA10(&l, i) + 8), D_007A9A20)) { found = 1; kind[i] = 1; }
        else if (func_00111EA0(*(void**)((char*)func_000FDA10(&l, i) + 8), D_007A9A28)) kind[i] = 2;
        else if (func_00111EA0(*(void**)((char*)func_000FDA10(&l, i) + 8), D_007A9A30)) kind[i] = 0;
        else if (func_00111EA0(*(void**)((char*)func_000FDA10(&l, i) + 8), D_007A9A38)) kind[i] = 4;
        else if (func_00111EA0(*(void**)((char*)func_000FDA10(&l, i) + 8), D_007A9A40)) kind[i] = 5;
        else kind[i] = 0;
    }
    if (!found) {
        for (i = 0; i < l.n; i++) if (kind[i] == 0) kind[i] = 3;
    }
    int k = 0;
    goto test;
body:
    {
        char* e = s + k * 0x38;
        s32 m = *(int*)(e + 0x118) == 8;
        if (m) {
            R40 r;
            for (i = 0; i < l.n; i++) {
                int c;
                int last = 0;
                switch (kind[i]) {
                case 0: { Tm a, b; c = func_001FEF90(D_00872FA0, func_001FE730(&a, 0x35), func_001FE6E0(&b)); break; }
                case 1: { Tm a, b; c = func_001FEE70(func_001FE730(&a, 0xC), func_001FE6E0(&b)); break; }
                case 2: { Tm a, b; c = func_001FEE70(func_001FE730(&a, 1), func_001FE6E0(&b)); break; }
                case 3:
                default: { Tm a, b; c = func_001FEF90(D_00872FA0, func_001FE7A0(&a, 0xC, 0x35), func_001FE6E0(&b)); break; }
                case 4: { Tm a, b; c = func_001FEE70(func_001FE690(&a), Bitset128_ConstructWithBit(&b, 0x10)); break; }
                case 5: { Tm a, b; c = func_001FEE70(func_001FE730(&a, 0x1E), func_001FEA90(&b, 0x10, 0x23, 0x1B)); last = 1; break; }
                }
                char* base = s;
                if (s) base = s + 0x20;
                void* g = D_00872F48;
                int fb = ((Ent*)func_000FDA10(&l, i))->b;
                int fa = ((Ent*)func_000FDA10(&l, i))->a;
                RigidBodyList_LoadPackfile(e + 0xF0, fa, fb, id, func_001ECFA0(g), base, c, last);
            }
            func_005182E0(&r, func_000F01E0(D_00872CE8, id));
            func_00225D00(e + 0xF0, &r);
            goto done;
        }
    }
    k++;
test:
    if (k < 3) goto body;
done:
    func_000FD0C0(&l, -1);
}
