#include "common.h"
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void MovieManager_Construct(void*);
extern "C" void MovieManager_Destruct();
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" s8 D_008730B4;
extern "C" char* D_008730B0;
extern "C" char D_00880E70[];
extern "C" char D_00881030[];
extern "C" s8 D_00872C54;
extern "C" char* D_00872C64;
extern "C" char D_008771D0[];
extern "C" char D_00881010[];
static inline char* instA() {
    if (D_008730B0 == 0) {
        if (!D_008730B4) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, MovieManager_Destruct, D_00881030);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
static inline char* instC() {
    if (D_00872C64 == 0) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_00881010);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
template <class T> inline const T& mx(const T& a, const T& b) { return (a < b) ? b : a; }
template <class T> inline const T& mn(const T& a, const T& b) { return (b < a) ? b : a; }
struct Str { u32 f; u32 n; char* p; const char* c() const { return (f & 1) ? p : (char*)this + 1; } };
class UnkVirt_0025D1E0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct S25 { char pad[0x30]; UnkVirt_0025D1E0 o30; char pad44[0x58 - 0x44]; void* x58; char pad5C[0x6C - 0x5C]; u32 x6C; Str* x70; int x74; int x78; };
extern "C" int func_0023BE20(char*, int);
extern "C" void func_00533280(u32);
extern "C" void func_005332D0(int, int, const char*, ...);
extern "C" void func_0025D4A0(S25*);
extern "C" void func_000D3120(char*, int);
extern "C" void func_00218440(void*, f32);
extern "C" void func_002184A0(void*, f32, f32, f32);
extern "C" f32 func_0067B168();
extern "C" void func_000DED30();
extern "C" char D_007CA1D8[];
extern "C" char D_007CA1E8[];
extern "C" char D_007CA1F0[];
extern "C" int D_0087135C;
extern "C" int D_00871360;
extern "C" f32 D_008709B0;
extern "C" void func_0025D1E0(S25* s) {
    if (!func_0023BE20(instA(), 0)) {
        func_00533280(0xFFFF00FF);
        func_005332D0(3, 4, D_007CA1D8);
        for (int i = 0; i < 10; i++) {
            u32 k = s->x78 + i;
            if (k >= s->x6C) break;
            func_005332D0(4, i + 6, D_007CA1E8, s->x70[k].c());
        }
        int v = s->x74 - s->x78;
        v = mn(mx(v, D_0087135C), D_00871360);
        func_005332D0(3, v + 6, D_007CA1F0);
    }
    func_0025D4A0(s);
    func_000D3120(instC(), 0xB);
    if (s->x58) func_00218440(s->x58, D_008709B0);
    if (s->x58) func_002184A0(s->x58, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
    s->o30.v1();
    func_000DED30();
}
