#include "common.h"
struct CO_008D6760_008D7720 {
    u32 unk0, unk4, unk8;
    CO_008D6760_008D7720(const char* a);
    ~CO_008D6760_008D7720();
    char* data() { return (unk0 & 1) ? (char*)unk8 : (char*)this + 1; }
};
struct CO_000FE1A0_000FD0C0 {
    u8 b[0x14];
    s32 unk14;
    u8 c[0x18];
    CO_000FE1A0_000FD0C0(void* p);
    ~CO_000FE1A0_000FD0C0();
};
extern "C" void* D_00872A44;
extern "C" void* func_001F7C90(s32 a);
extern "C" s32 func_00943AB0(CO_008D6760_008D7720* s, void* a, s32 b);
extern "C" void* func_000FDA10(void* p, s32 i);
extern "C" s32 func_000FE040(void* p, const char* s);
extern "C" void func_002A3540(void* p, s32 a);
extern "C" void func_0093F540(char* self, s32 unused, const char* name) {
    void* r = func_001F7C90(1);
    s32 n = *(s32*)(self + 0x9FC);
    if (n < 0) return;
    CO_008D6760_008D7720 str(name);
    s32 pos = func_00943AB0(&str, D_00872A44, 0);
    if (pos >= 0) {
        for (u32 d = 10; d != 0; d /= 10) {
            s8 c = (n / d) % 10;
            char* q = str.data() + pos;
            pos++;
            *q += c;
        }
        s32 idx = func_000FE040(func_000FDA10(r, 4), str.data());
        if (idx >= 0) {
            CO_000FE1A0_000FD0C0 o(func_000FDA10(func_000FDA10(r, 4), idx));
            func_002A3540(self + 0xC98, o.unk14);
        }
    }
}
