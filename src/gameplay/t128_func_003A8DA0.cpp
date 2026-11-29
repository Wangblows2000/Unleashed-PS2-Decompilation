#include "common.h"
struct Fl { u8 a : 1; u8 b : 1; u8 c : 1; u8 d : 1; u8 e : 1; u8 f : 1; u8 g : 1; u8 h : 1; };
struct Sng { char pad[0x28]; int mode; bool is6() { return mode == 6; } };
extern const u8 D_00871C30 __attribute__((section(".sdata")));
extern Sng* D_00872C08;
extern s8 D_00872C04;
extern Sng D_00874500;
extern char D_00890FB0[];
extern "C" void func_00343A90(int, int);
extern "C" void func_003400B0(int);
extern "C" void func_002184A0(void*, f32, f32, f32);
extern "C" f32 func_0067B168();
extern "C" void func_003DECF0(char*);
extern "C" void func_003DEE20(char*);
extern "C" void func_000D0230(Sng*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(Sng*, void (*)(), char*);
extern "C" void func_0046BBA0(char*);
extern "C" void func_0046C7E0(char*);
extern "C" void func_0050A760(char*, f32);
extern "C" void func_004BE5F0(char*, f32);
static inline Sng* get() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return D_00872C08;
}
static inline void upd(void* p) {
    func_002184A0(p, 0.0f, 1.0f, 1.0f);
    func_002184A0(p, 1.0f, 3.4028235e38f, func_0067B168());
}
extern "C" void func_003A8DA0(char* s) {
    if (D_00871C30 && *(int*)(s + 0x2E0)) {
        func_00343A90(*(int*)(s + 0x2E0), 1);
        func_003400B0(*(int*)(s + 0x2E0));
        func_00343A90(*(int*)(s + 0x2E0), 0);
    }
    if (!((Fl*)(s + 0x8D8))->g) {
        upd(s + 0x4FC);
        if (((Fl*)(s + 0x8D8))->c) func_003DECF0(s);
        if (((Fl*)(s + 0x8D8))->e) func_003DEE20(s);
        s32 b = get()->is6();
        if (b) upd(s + 0x474);
        upd(s + 0x4B8);
    }
    if (!((Fl*)(s + 0x2D))->d) upd(s + 0x24C);
    upd(s + 0x3EC);
    upd(s + 0x430);
    func_0046BBA0(s);
    func_0046C7E0(s);
    func_0050A760(s, func_0067B168());
    func_004BE5F0(s, func_0067B168());
    upd(s + 0x2C0);
}
