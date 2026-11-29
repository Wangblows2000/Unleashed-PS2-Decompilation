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
struct S117Y { char pad[0xD88]; UnkVirt_0037EF00* obj; };
extern "C" void func_0037EF00(S117Y* self, int mode) {
    Str16 t90, t80, t70, t60, t50, t40;
    void* s2;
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
