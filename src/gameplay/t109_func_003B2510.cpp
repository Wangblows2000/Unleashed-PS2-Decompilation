#include "common.h"
extern "C" char D_007EFF30[], D_007EFED0[], D_007F1038[], D_007F1048[];
extern "C" char D_0087F7B0[];
extern "C" const u8 D_00873488 __attribute__((section(".sdata")));
extern "C" void* D_00872F48;
struct Str { u32 f; u32 g; char* p; };
extern "C" void func_000DCC90(Str* s, char* t);
extern "C" void func_00312420(Str* s, char c);
extern "C" void func_000D2760(Str* s, int f);
extern "C" int func_0010D330(void* g);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_00217990(void* m, char* a, char* b);
extern "C" void func_002178B0(void* m, char* a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_001ED970(void* p);
extern "C" void func_003ACA00(void* s);
extern "C" void func_003B7E20(void* p);
extern "C" void ComboCounterUi_UpdateBattleChain(void* p);
extern "C" void func_003B2140(void* s);
extern "C" void func_003B9EE0(void* s);
extern "C" void func_003AFD30(void* s);
extern "C" void func_003AFBD0(void* s);
extern "C" void func_00442D80(void* s);
extern "C" void func_0039EB20(void* s);
extern "C" void func_003AEA30(void* s, f32 dt);
extern "C" void func_003B1A00(void* s);
extern "C" void func_003C9A10(void* s);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S25 { char pad[0x14]; u16 lc; char pad2[0x7C4 - 0x16]; char m7C4[0x86C - 0x7C4]; void* m86C; char pad3[0xBFC - 0x870]; u8 mBFC; };
static inline char* cs(Str* s) { return (s->f & 1) ? s->p : (char*)s + 1; }
extern "C" int func_003B2510(S25* s, f32 dt) {
    char flag = 1;
    switch (s->lc) {
    case 0:
        if (!func_0010D330(D_0087F7B0)) {
            func_00216F00(s->m86C);
            func_00217140(s->m86C);
            func_00217220(s->m86C);
        }
        func_00217990(s->m86C, D_007F1038, D_007F1048);
        s->mBFC = 2;
        if (D_00873488) {
            for (u32 i = 0; i < 8; i++) {
                Str t;
                func_000DCC90(&t, D_007EFF30);
                func_00312420(&t, (char)(i + '1'));
                {
                    CSDLIB_RCPtr_CSDLIB_CScene x(s->m7C4, cs(&t), D_007EFED0);
                    CSDLIB_RCPtrAbs_Construct2(&x, 0);
                }
                func_002178B0(s->m7C4, cs(&t));
                func_000D2760(&t, -1);
            }
        }
        func_003ACA00(s);
        func_003B7E20(func_001ED970(D_00872F48));
        for (;;) {
            ComboCounterUi_UpdateBattleChain(func_001ED970(D_00872F48));
            func_003B2140(s);
            func_003B9EE0(s);
            func_003AFD30(s);
            func_003AFBD0(s);
            func_00442D80(s);
            func_0039EB20(s);
            func_003AEA30(s, dt);
            func_003B1A00(s);
            func_003C9A10(s);
            do {
                flag = 0;
                s->lc = 0x1C4A;
    case 0x1C4A:
                if (flag == 0) return 1;
            } while (0);
        }
    }
    flag = 0;
    s->lc = 0;
    return 3;
}
