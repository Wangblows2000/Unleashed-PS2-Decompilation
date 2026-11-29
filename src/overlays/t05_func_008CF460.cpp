#include "common.h"
struct CO_008D2510_008D3660 {
    union {
        u32 flag;
        struct {
            u8 lng : 1;
            u8 ssize : 7;
        } b;
    };
    u32 size;
    char* ptr;
    u32 pad;
    CO_008D2510_008D3660(const char* s);
    ~CO_008D2510_008D3660();
    char* Data() { return (flag & 1) ? ptr : (char*)this + 1; }
};
struct CO_000FE1A0_000FD0C0 {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x18];
    CO_000FE1A0_000FD0C0(void* n);
    ~CO_000FE1A0_000FD0C0();
};
struct O8CF460 {
    u8 pad0[0x9EC];
    s32 unk9EC;
    u8 pad9F0[0xAB0 - 0x9F0];
    u8 unkAB0[0x10];
};
extern const char* D_00872914;
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" s32 func_008D25A0(CO_008D2510_008D3660* s, const char* pat, s32 pos);
extern "C" void* func_000FDA10(void* n, s32 i);
extern "C" s32 func_000FE040(void* n, const char* name);
extern "C" void func_002A3540(void* p, s32 v);
extern "C" void func_008CF460(O8CF460* self, s32 n, const char* fmt) {
    void* node = func_001F7C90(1, n);
    s32 v = self->unk9EC;
    if (v < 0) {
        return;
    }
    CO_008D2510_008D3660 s(fmt);
    s32 idx = func_008D25A0(&s, D_00872914, 0);
    if (idx >= 0) {
        for (u32 d = 10; d != 0; d /= 10) {
            char c = (char)((v / d) % 10);
            char* p = s.Data();
            p[idx] += c;
            idx++;
        }
        s32 r = func_000FE040(func_000FDA10(node, 4), s.Data());
        if (r >= 0) {
            CO_000FE1A0_000FD0C0 t(func_000FDA10(func_000FDA10(node, 4), r));
            func_002A3540(self->unkAB0, t.unk14);
        }
    }
}
