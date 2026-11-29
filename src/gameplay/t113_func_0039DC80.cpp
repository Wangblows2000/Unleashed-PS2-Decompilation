#include "common.h"
struct G { u8 pad[0x28]; f32 f28; };
extern G* D_00872F48;
extern char* D_00871BC4;
extern "C" char D_007EFB00[], D_007EFB78[], D_007EFB88[], D_007EFB20[], D_007EFB90[], D_007EFB40[], D_007EFBA0[];
extern "C" u8 D_0087F7B0[];
extern "C" u8 D_00890F10[];
extern "C" {
s32 func_0039E0F0(f32 a, f32 b);
s32 func_003A6A70(u8* self, f32 f);
s32 func_003A6B30(u8* self, f32 f);
s32 func_003A6B80(u8* self, f32 f);
void func_00681230(char* buf, const char* fmt, ...);
void func_00218D20(void* p, char* a, char* b, char* c);
void func_0039D8D0(u8* self);
s32 func_0010D300(void* p);
s32 func_0010D340(void* p);
}
#define F(o) (*(f32*)(self + (o)))
#define I(o) (*(s32*)(self + (o)))
extern "C" void func_0039DC80(u8* self) {
    f32 t = D_00872F48->f28;
    if (func_0039E0F0(t, 3600.0f)) t = 3599.999f;
    F(0xD04) = t;
    F(0xD10) = F(0xBB0);
    F(0xD18) = F(0xBB8);
    s32 a = func_003A6A70(self, F(0xBA8));
    s32 b = func_003A6B30(self, F(0xBA8));
    s32 c = func_003A6B80(self, F(0xBA8));
    char buf[0x20];
    func_00681230(buf, D_00871BC4, c, b, a);
    func_00218D20(self + 0x83C, D_007EFB00, D_007EFB78, buf);
    func_00681230(buf, D_007EFB88, (u32)F(0xBB4));
    func_00218D20(self + 0x83C, D_007EFB20, D_007EFB90, buf);
    func_00681230(buf, D_007EFB88, (u32)F(0xBBC));
    func_00218D20(self + 0x83C, D_007EFB40, D_007EFBA0, buf);
    func_0039D8D0(self);
    s32 v = I(0xC6C);
    if (func_0010D300(D_0087F7B0) || func_0010D340(D_0087F7B0)) {
        if (v) I(0xC74) = 1;
    } else {
        I(0xC74) = v;
    }
    s32 d = I(0xC6C) - (D_00890F10[0] & 3);
    if (d > 0) I(0xC70) = d;
}
