#include "common.h"
extern "C" char D_007F0180[]; extern "C" char D_007EFED8[]; extern "C" char D_007EFED0[];
extern "C" char D_007EFEF0[]; extern "C" char D_007F07C8[]; extern "C" char D_007F0D30[];
extern "C" char D_007EFEE8[]; extern "C" char D_007F0E00[]; extern "C" char D_007F0DE0[];
extern "C" char D_007F0720[];
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_00872F48;
extern "C" char* D_00873264; extern "C" s8 D_00872C2C; extern "C" char D_00874A00[]; extern "C" char D_00890F70[];
extern "C" void func_002C2510(void*); extern "C" void func_002C2570(void*);
extern "C" void* __register_global_object(void*, void*, void*);
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_0010D340(void*);
extern "C" void func_00216F00(void*); extern "C" void func_00217140(void*); extern "C" void func_00217220(void*);
extern "C" void func_003ABF00(void*);
extern "C" void* func_001ED970(s32);
extern "C" void func_003B7E20(void*);
extern "C" s32 func_002173B0(void*, const char*);
extern "C" s32 func_00217440(void*, const char*, const char*);
extern "C" s32 func_00217530(void*, const char*, const char*);
extern "C" void func_002178B0(void*, const char*);
extern "C" void func_00218350(void*, const char*, s32);
extern "C" const char* func_00218F40(void*, const char*, const char*);
extern "C" void func_00218D20(void*, const char*, const char*, const char*);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
extern "C" void func_003B9EE0(void*); extern "C" void func_003AFD30(void*); extern "C" void func_003C9A10(void*);
extern "C" void func_003AFBD0(void*); extern "C" void func_0039EB20(void*);
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" void func_003AEA30(void*, f32);
extern "C" void func_0039F6C0(void*); extern "C" void CockpitHud_UpdateQteButton(void*);
extern "C" void func_003B65B0(void*); extern "C" void func_003B6A00(void*);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    char* unk8;
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
    const char* c_str() { return (unk0 & 1) ? unk8 : (char*)this + 1; }
};
static inline char* get() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) { func_002C2510(D_00874A00); __register_global_object(D_00874A00, (void*)func_002C2570, D_00890F70); D_00872C2C = 1; }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
struct S3B0F00 {
    char pad0[0x14];
    u16 lc;
    char pad16[0x86C - 0x16];
    void* p86C;
    void* p870;
    char pad874[0xAE8 - 0x874];
    s32 fAE8;
    char padAEC[0xBFC - 0xAEC];
    u8 bBFC;
};
static inline void step(S3B0F00* s, const char* n) {
    if (func_002173B0(s->p870, n)) {
        if (func_00217440(s->p870, n, D_007EFED8)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->p870, n, D_007EFED0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        } else if (func_00217440(s->p870, n, D_007EFED0)) {
            func_002178B0(s->p870, n);
        }
    }
}
static inline void fire(void* p, const char* n, const char* m) {
    CSDLIB_RCPtr_CSDLIB_CScene a(p, n, m);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
}
static inline void text(S3B0F00* s) {
    if (func_00217530(s->p86C, D_007F07C8, D_007F0D30)) {
        fire(s->p86C, D_007F07C8, D_007EFEE8);
        CO_000DCC90_000D2760 str(func_00218F40(s->p86C, D_007F07C8, D_007F0E00));
        func_00218D20(s->p86C, D_007F07C8, D_007F0DE0, str.c_str());
    }
}
static inline void chk(S3B0F00* s) {
    if (func_0010D340(D_0087F7B0)) step(s, D_007F0720);
}
extern "C" s32 func_003B0F00(S3B0F00* s, f32 f) {
    s8 flag = 1;
    switch (s->lc) {
    case 0:
        if (!func_0010D330(D_0087F7B0)) {
            func_00216F00(s->p86C);
            func_00217140(s->p86C);
            func_00217220(s->p86C);
        }
        func_003ABF00(s);
        s->bBFC = 2;
        func_003B7E20(func_001ED970(D_00872F48));
        while (1) {
            step(s, D_007F0180);
            func_003B9EE0(s);
            func_003AFD30(s);
            func_003C9A10(s);
            func_003AFBD0(s);
            func_0039EB20(s);
            if (func_002173B0(s->p870, D_007EFEF0) && func_00217440(s->p870, D_007EFEF0, D_007EFED8)) {
                func_00218350(s->p870, D_007EFEF0, 0);
                func_002178B0(s->p870, D_007EFEF0);
                s32 id = s->fAE8;
                if (id >= 0) {
                    char* g = get();
                    if (g && *(u8*)g && *(void**)(g + 4)) func_002C5000(*(void**)(g + 4), id, -1, -1);
                }
            }
            text(s);
            func_003AEA30(s, f);
            if (D_0087F7B0[0] == 0x2E) {
                func_0039F6C0(s);
            } else if (D_0087F7B0[0] == 0x58) {
                func_0039F6C0(s);
                CockpitHud_UpdateQteButton(s);
            }
            if (func_002173B0(s->p870, D_007F0720) && func_00217440(s->p870, D_007F0720, D_007EFED0)) {
                func_002178B0(s->p870, D_007F0720);
            }
            chk(s);
            func_003B65B0(s);
            func_003B6A00(s);
            flag = 0;
            s->lc = 0x1A92;
    case 0x1A92:
            if (flag == 0) return 1;
        }
    }
    flag = 0;
    s->lc = 0;
    return 3;
}
