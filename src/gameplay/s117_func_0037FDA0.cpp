#include "common.h"
class UnkVirt_0037EF00 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
struct Str16 { char b[16]; };
extern "C" void* func_001FE730(void* out, int a);
extern "C" void* func_001FEB90(void* out, int a, int b, int c, int d);
extern "C" void* func_001FECE0(void* out, int a, int b, int c, int d, int e);
extern "C" void* func_001FE690(void* out);
extern "C" void* func_001FE9D0(void* out, int a, int b);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" void* D_00872FAC;
extern "C" s32 func_00278A50(void* self);
extern "C" void func_0037E400(void* self, void* s);
extern "C" u8 D_007ECE90[];
struct S117Z { char pad[0xA24]; s32 a24; char pad2[0x34 - 0x28]; s32 a34; char pad3[0xD88 - 0xA38]; UnkVirt_0037EF00* obj; };
inline void s117_blk(S117Z* self) {
    Str16 t90, t80, t70, t60, t50, t40;
    void* s2;
    int mode = self->a24;
    if (self->obj != 0) {
        if (mode == 0) {
            void* s1 = func_001FE730(&t90, 0x25);
            s2 = func_001FEF90(D_00872FAC, s1, func_001FEB90(&t80, 0x26, 0x23, 0x25, 0x1B));
        } else if (mode == 1) {
            void* s1 = func_001FE690(&t70);
            s2 = func_001FEF90(D_00872FAC, s1, func_001FECE0(&t60, 0x26, 0x23, 0x25, 0x1B, 0x1B));
        }
        void* s1 = func_001FE690(&t50);
        s2 = func_001FEF90(s2, s1, func_001FE9D0(&t40, 8, 0x1E));
        self->obj->v3(s2);
    }
}
inline void s117_set(S117Z* s, int v) { s->a24 = v; s->a34 = v; }
extern "C" s32 func_0037FDA0(S117Z* self) {
    if (func_00278A50(self) != 0) {
        s117_set(self, 1);
        s117_blk(self);
        func_0037E400(self, D_007ECE90);
        return 1;
    }
    return 0;
}
