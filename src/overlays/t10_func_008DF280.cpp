/* t10: ENM_NIGH 0x008DF280, 340 bytes. Once (when +0x994 is unset): allocate a capsule shape (+0x998), a rigid-body description and body (+0x994), a collision wrapper object (+0x990), set its filter, attach it to the owner and register it with the world; roles TENTATIVE. */
#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct Lo { char a0[4]; void* p; char a1[8]; char f[16]; char g[16]; char a2[0x80]; char c; char a3[0xF]; };
class O { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct CC_001FE730 { u8 b[0x10]; CC_001FE730(s32 a); };
struct CC_001FE6E0 { u8 b[0x10]; CC_001FE6E0(); };
extern "C" s32 func_001FEE70(const CC_001FE730& a, const CC_001FE6E0& b);
extern void* D_00872F58;
extern void* D_00872F48;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCylinderShape_Construct(H* p, V4* a, V4* b, f32 r, f32 m);
extern "C" void func_005D16F0(void*);
extern "C" void* hkpRigidBody_Construct(H* o, void* s);
extern "C" void* func_000D6BD0(int);
extern "C" void* CRigidBody_Construct2(void*, void*, void*);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_001ECFB0(void*, void*);
extern "C" void func_008DF280(char* t) {
    if (*(void**)(t + 0x994) == 0) {
        Lo lo;
        func_005D16F0(&lo);
        H* p = func_00552A30(D_00872F58, 0x60, 0x26);
        p->sz = 0x60;
        if (p) {
            V4 b(0.0f, 1.0f, 0.0f, 0.0f);
            V4 a(0.0f, 0.0f, 0.0f, 0.0f);
            p = (H*)hkpCylinderShape_Construct(p, &a, &b, 0.3f, 0.05f);
        }
        *(void**)(t + 0x998) = p;
        lo.c = 6;
        lo.p = *(void**)(t + 0x998);
        H* p2 = func_00552A30(D_00872F58, 0x200, 0x2C);
        p2->sz = 0x200;
        if (p2) p2 = (H*)hkpRigidBody_Construct(p2, &lo);
        *(void**)(t + 0x994) = p2;
        char* o = (char*)func_000D6BD0(0xD0);
        if (o) {
            char* m = t;
            if (t) m = t + 0x20;
            o = (char*)CRigidBody_Construct2(o, m, *(void**)(t + 0x994));
        }
        *(void**)(t + 0x990) = o;
        s32 f = func_001FEE70(CC_001FE730(0x2A), CC_001FE6E0());
        (*(O**)(t + 0x990))->v3(f);
        func_002152F0(*(void**)(t + 0x990), t + 0x4D0);
        func_001ECFB0(D_00872F48, *(void**)(t + 0x990));
    }
}
