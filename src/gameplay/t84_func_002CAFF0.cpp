#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00885AC0[];
extern "C" u8 D_00852DE0[];
extern "C" void* D_00872F48;
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
class CC_002C72F0 {
public:
    u8 pad[0x138];
    CC_002C72F0(void* o, void* p);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S { u8 p0[0x1C]; void* vt; CC_002C72F0* f20; };
extern "C" void* func_000E5540(void* m, s32 n);
extern "C" void TObject_Construct(S* s, void* p);
extern "C" void func_001FF310();
extern "C" void func_002A67A0();
extern "C" void func_001ECE10(void* p, s32 n, const C_0084A2C0& v);
extern "C" void func_001EC990(void* p, f32 k);
static inline void* inst() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00885AC0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" S* WorldMap_Construct(S* s, void* p) {
    TObject_Construct(s, func_000E5540(inst(), 0xE));
    s->vt = D_00852DE0;
    s->f20 = new CC_002C72F0(s, p);
    func_001FF310();
    func_002A67A0();
    func_001ECE10(D_00872F48, 0x400, C_0084A2C0(0.0f, -9.8f, 0.0f));
    func_001EC990(D_00872F48, 1.0f);
    return s;
}
/* WorldMap_Construct was func_002CAFF0 (address 0x002CAFF0); evidence: analysis/naming/names.csv */
