#include "common.h"
struct CD_000D2760 { char pad[0xC]; ~CD_000D2760(); };
struct W16 { char b[16]; };
struct F4 { f32 x, y, z, w; void init(f32 a) { x = a; y = 0; z = 0; w = 0; } };
class UnkVirt_004A8910 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual int v24(); };
class UnkA { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
class UnkB { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
extern void* D_00872F58;
extern f32 D_008708A0;
extern int D_00872FA0;
extern char D_00802498[];
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpCapsuleShape_Construct(char*, F4*, F4*, f32);
extern "C" void func_0023AD20(void*);
extern "C" CD_000D2760 func_000DCC90(void*);
extern "C" void* func_001FE690(W16*);
extern "C" void* Bitset128_ConstructWithBit(W16*, int);
extern "C" void* func_001FEE70(void*, void*);
extern "C" int func_0023AD70(void*, const CD_000D2760&, void*, void*, int);
extern "C" void AddShapeCollision(void*, void*);
extern "C" UnkA* func_00109540(void*, int);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_00108E40(void*, void*, f32, f32, f32);
extern "C" UnkB* func_001090D0(void*, int);
extern "C" void func_00215630(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" void GimSonicDGFeeler_CreateCollision(UnkVirt_004A8910* o) {
    char* self = (char*)o;
    F4 b1, a1, b2, a2;
    W16 b70, b60, b50, b40;
    char* p = func_00552A30(D_00872F58, 0x40, 0x26);
    *(u16*)(p + 4) = 0x40;
    if (p) {
        b1.init(-*(f32*)(self + 0x1A0));
        a1.init(*(f32*)(self + 0x1A0));
        p = hkpCapsuleShape_Construct(p, &a1, &b1, *(f32*)(self + 0x1A4));
    }
    *(char**)(self + 0x1A8) = p;
    char* q = func_00552A30(D_00872F58, 0x40, 0x26);
    *(u16*)(q + 4) = 0x40;
    if (q) {
        b2.init(-*(f32*)(self + 0x1A0));
        a2.init(*(f32*)(self + 0x1A0));
        q = hkpCapsuleShape_Construct(q, &a2, &b2, *(f32*)(self + 0x1A4) - 0.5f);
    }
    *(char**)(self + 0x1AC) = q;
    func_0023AD20(self);
    *(int*)(self + 0x1B0) = func_0023AD70(self, func_000DCC90(D_00802498), *(void**)(self + 0x1A8),
        func_001FEE70(func_001FE690(&b70), Bitset128_ConstructWithBit(&b60, 0x10)), o->v24());
    AddShapeCollision(self, *(void**)(self + 0x1A8));
    UnkA* s2 = func_00109540(self, 0);
    s2->v3(func_001FEE70(func_001FE690(&b50), Bitset128_ConstructWithBit(&b40, 0x10)));
    func_001FE260(func_00109540(self, 0), self + 0xC0);
    func_00108E40(self, *(void**)(self + 0x1AC), 1.0f, 0.5f, D_008708A0);
    func_00215630(func_001090D0(self, 0), 0);
    func_001090D0(self, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
/* GimSonicDGFeeler_CreateCollision was func_004A8910 (address 0x004A8910); evidence: analysis/naming/names.csv */
