#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Node { Node* prev; Node* next; };
struct It { Node* p; It(Node* n) : p(n) {} It(const It& o) : p(o.p) {} };
struct List;
extern "C" void func_00109CA0(List*);
extern "C" It func_00109B10(List*, It, It);
struct List {
    s32 f0; Node node;
    List() { func_00109CA0(this); }
    ~List() { func_00109B10(this, It(node.next), It(&node)); }
};
struct O {
    char pad0[0x1A0]; f32 f1A0;
    char pad1A4[0x1AC - 0x1A4]; void* f1AC; f32 f1B0; void* f1B4; char pad1B8[4]; f32 f1BC; void* f1C0;
    char pad1C4[0x240 - 0x1C4]; C_0084A2C0 v240;
    char pad250[0x28C - 0x250]; s32 f28C;
    char pad290[0x2A4 - 0x290]; f32 f2A4;
};
extern "C" {
s32 func_001F8160(void*);
void func_001F8130(void*, s32);
void func_00488820(O*, s32);
void func_00488830(O*);
void* func_00109540(O*, s32);
void func_001FD0F0(void*, List*, s32);
}
static inline f32 mulf(f32 a, f32 b) { return a * b; }
extern "C" void func_00488370(O* self) {
    List l;
    C_0084A2C0 pos(self->v240);
    if (!func_001F8160(self->f1B4)) {
        f32 d = mulf(self->f1A0, self->f1B0);
        C_0084A2C0 t(pos.x, pos.y - d, pos.z);
        if (self->f1B0 > 0.0f && self->f2A4 <= t.y) {
            self->f28C = 3;
            func_00488820(self, 2);
            func_001F8130(self->f1B4, 1);
            return;
        }
    }
    if (!func_001F8160(self->f1C0)) {
        f32 d = mulf(self->f1A0, self->f1BC);
        C_0084A2C0 t(pos.x, pos.y - d, pos.z);
        if (self->f1BC > 0.0f && self->f2A4 <= t.y) {
            self->f28C = 3;
            func_00488820(self, 3);
            func_001F8130(self->f1C0, 1);
            return;
        }
    }
    s32 is4 = self->f28C == 4;
    if (is4) {
        if (!func_001F8160(self->f1AC)) func_001F8130(self->f1AC, 1);
        func_00488820(self, 5);
        return;
    }
    func_001FD0F0(func_00109540(self, 0), &l, 0);
    if (l.f0) func_00488830(self);
}
