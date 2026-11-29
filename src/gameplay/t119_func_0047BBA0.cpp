#include "common.h"
struct F3 { f32 x, y, z; };
static inline void CF(F3* d, F3* s) { f32 x = *(volatile f32*)&s->x; f32 y = *(volatile f32*)&s->y; f32 z = *(volatile f32*)&s->z; d->x = x; d->y = y; d->z = z; }
struct B3 { u8 a, b, c; };
static inline void CB(B3* d, B3* s) { u8 a = *(volatile u8*)&s->a; u8 b = *(volatile u8*)&s->b; u8 c = *(volatile u8*)&s->c; d->a = a; d->b = b; d->c = c; }
struct Ob { char p0[0x434]; F3 m434; B3 m440; char p443[0x5AC - 0x443]; F3 m5AC; };
class CD_000DB3D0 { public: char b[16]; ~CD_000DB3D0(); };
extern "C" {
void func_003F5E20(void* d, void* s);
void func_0047C040(void* d, void* s);
void func_00223970(void* d, void* s);
void func_0029F7F0(void* d, void* s);
void func_0047BFE0(void* d, void* s);
void func_002C7F40(void* d, void* s);
void func_0029F720(void* d, void* s);
void func_00407FA0(void* d, void* s);
void func_00407F20(void* d, void* s);
CD_000DB3D0 func_000DB420(void* d, void* s);
void func_0047BFA0(void* d, void* s);
void func_0047BF00(void* d, void* s);
void func_0047BE00(void* d, void* s);
}
#define W(o) *(s32*)(d + o) = *(s32*)(s + o)
#define F(o) *(f32*)(d + o) = *(f32*)(s + o)
#define B(o) *(u8*)(d + o) = *(u8*)(s + o)
extern "C" void func_0047BBA0(char* d, char* s) {
    func_003F5E20(d, s);
    func_0047C040(d + 0x20, s + 0x20);
    func_00223970(d + 0x144, s + 0x144);
    func_0029F7F0(d + 0x154, s + 0x154);
    W(0x180); W(0x184); F(0x188); B(0x18C); F(0x190); W(0x194); W(0x198); W(0x19C); W(0x1A0); W(0x1A4); F(0x1A8); W(0x1AC);
    func_0047BFE0(d + 0x1B0, s + 0x1B0);
    func_002C7F40(d + 0x1D0, s + 0x1D0);
    func_0029F720(d + 0x1E8, s + 0x1E8);
    func_002C7F40(d + 0x1F4, s + 0x1F4);
    func_0029F720(d + 0x20C, s + 0x20C);
    func_00407FA0(d + 0x220, s + 0x220);
    func_00407F20(d + 0x400, s + 0x400);
    func_0029F720(d + 0x428, s + 0x428);
    CF((F3*)(d + 0x434), (F3*)(s + 0x434));
    CB((B3*)(d + 0x440), (B3*)(s + 0x440));
    func_0029F720(d + 0x444, s + 0x444);
    func_0029F720(d + 0x450, s + 0x450);
    func_0029F720(d + 0x45C, s + 0x45C);
    func_000DB420(d + 0x470, s + 0x470);
    func_000DB420(d + 0x480, s + 0x480);
    func_000DB420(d + 0x490, s + 0x490);
    func_0047BFA0(d + 0x4A0, s + 0x4A0);
    func_0047BF00(d + 0x4C0, s + 0x4C0);
    W(0x510);
    func_0047BE00(d + 0x514, s + 0x514);
    B(0x5A8);
    CF((F3*)(d + 0x5AC), (F3*)(s + 0x5AC));
    W(0x5B8); B(0x5BC); F(0x5C0); W(0x5C4);
    func_002C7F40(d + 0x5C8, s + 0x5C8);
    func_0029F720(d + 0x5E0, s + 0x5E0);
    func_002C7F40(d + 0x5EC, s + 0x5EC);
    B(0x604); W(0x608);
}
