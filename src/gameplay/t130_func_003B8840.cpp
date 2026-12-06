#include "common.h"
extern "C" u8 D_007F18F0[];
extern "C" u8 D_007F1970[];
extern "C" u8 D_0087F7B0[];
extern "C" u8 D_00874A00[];
extern "C" u8 D_00890FD0[];
extern "C" void* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void* D_00873270;
extern "C" void* D_00872CE8;
extern "C" s32 D_00872F48;
extern "C" void func_000DCC90(void* s, const void* lit);
extern "C" void func_000D2760(void* s, s32 f);
extern "C" void func_00312420(void* s, s8 c);
extern "C" s32 func_0010D340(void* p);
extern "C" void func_00442CF0(char* self);
extern "C" void func_001ED7D0(s32 a, s32 b, s32 c);
extern "C" void PauseMenu_PlayCloseAnims(char* self);
extern "C" void func_00445B30(char* self);
extern "C" void* func_001ED9C0(s32 a);
extern "C" void func_00462940(void* p);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" void func_002C07B0(void* p);
extern "C" void func_002C5420(void* p, s32 a);
extern "C" void func_002C4C20(void* p);
extern "C" void* func_0042D1F0();
extern "C" void func_0042D330(void* p);
extern "C" void func_000EFA20(void* p, s32 a);
extern "C" void func_00218350(void* p, const char* s, void* q);
extern "C" void* func_00364F90();
extern "C" void func_003695B0(void* p);
struct Str3B8840 {
    u32 w0;
    u32 w4;
    char* p;
    Str3B8840(const void* lit) { func_000DCC90(this, lit); }
    ~Str3B8840() { func_000D2760(this, -1); }
    const char* c_str() { return (w0 & 1) ? p : (const char*)this + 1; }
};
struct Inst3B8840 { char pad[8]; void* f8; };
static inline Inst3B8840* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00890FD0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Inst3B8840*)D_00873264;
}
extern "C" void PauseMenu_ConfirmSelection(char* self) {
    Str3B8840 s(D_007F18F0);
    func_00312420(&s, (s8)(*(s32*)(self + 0xD1C) + 0x31));
    switch (*(s32*)(self + 0xD1C)) {
    case 0:
        if (func_0010D340(D_0087F7B0)) func_00442CF0(self);
        func_001ED7D0(D_00872F48, 0, 0);
        PauseMenu_PlayCloseAnims(self);
        func_00445B30(self);
        func_00462940(func_001ED9C0(D_00872F48));
        break;
    case 1:
        if (inst()->f8) func_002C07B0(inst()->f8);
        func_002C5420(D_00873270, 0);
        func_002C4C20(D_00873270);
        func_0042D330(func_0042D1F0());
        func_000EFA20(D_00872CE8, 3);
        func_00218350(*(void**)(self + 0x874), s.c_str(), D_007F1970);
        break;
    case 2:
        if (inst()->f8) func_002C07B0(inst()->f8);
        func_002C5420(D_00873270, 0);
        func_002C4C20(D_00873270);
        func_0042D330(func_0042D1F0());
        func_000EFA20(D_00872CE8, 1);
        func_00218350(*(void**)(self + 0x874), s.c_str(), D_007F1970);
        func_003695B0(func_00364F90());
        break;
    }
}
/* PauseMenu_ConfirmSelection was func_003B8840 (address 0x003B8840); evidence: analysis/naming/names.csv */
