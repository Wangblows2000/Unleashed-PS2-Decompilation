#include "common.h"
struct Obj { u8 pad[4]; u16 h; };
struct Str16 { char b[16]; };
extern "C" void func_001F7BD0(void* self, int a, int b);
extern "C" void func_0037E400(void* self, void* s);
extern "C" void func_00278AD0(void* self, void* p);
extern "C" void* func_001FE690(void* out);
extern "C" void* func_001FEA90(void* out, int a, int b, int c);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" void* func_001FE9D0(void* out, int a, int b);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" Obj* func_00552A30(void* g, int a, int b);
extern "C" void* hkpSphereShape_Construct(Obj* p, f32 f);
extern "C" void func_002F70D0(void* self, void* s, void* a, void* b);
extern "C" void func_002F72F0(void* self, int a, void* b);
extern "C" void func_002F7280(void* self, void* a, void* s);
extern void* D_00872F58;
extern "C" u8 D_007ECE38[];
extern "C" u8 D_007ECE78[];
extern "C" u8 D_007ECE18[];
extern "C" void EnmBraveHeart_vfunc02(char* self) {
    Str16 t70, t60, t50, t40;
    func_001F7BD0(self, 2, 0x10003E8);
    func_0037E400(self, D_007ECE38);
    func_00278AD0(self, self + 0x510);
    void* s1 = func_001FE690(&t70);
    void* s2 = func_001FEE70(s1, func_001FEA90(&t60, 0x10, 0x13, 0x23));
    s1 = func_001FE690(&t50);
    s1 = func_001FEF90(s2, s1, func_001FE9D0(&t40, 0x1B, 8));
    Obj* p = func_00552A30(D_00872F58, 0x20, 0x26);
    Obj* q = p;
    p->h = 0x20;
    if (p) q = (Obj*)hkpSphereShape_Construct(p, 0.5f);
    func_002F70D0(self + 0xCF0, D_007ECE78, q, s1);
    func_002F72F0(self + 0xCF0, 0, self);
    func_002F7280(self + 0xCF0, *(void**)(self + 0x594), D_007ECE18);
}
/* EnmBraveHeart_vfunc02 was func_0037D7D0 (address 0x0037D7D0); evidence: analysis/naming/names.csv */
