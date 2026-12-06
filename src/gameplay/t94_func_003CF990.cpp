#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct V43 { f32 x, y, z; int w; V43(const CVector& c) : x(c.x), y(c.y), z(c.z), w(0) {} };
class UnkVirt_003CF990 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
struct R3C { char pad[0x14]; int f14; int f18; };
struct CC_001FE690 { char pad[0x10]; CC_001FE690(); };
struct CC_001FE960 { char pad[0x10]; CC_001FE960(int); };
struct CC_hkpBoxShape { char pad[0x30]; CC_hkpBoxShape(const V43&, f32); };
extern "C" void* func_00552A30(void*, unsigned int, int);
inline void* operator new(unsigned int n, void* h, int tag) {
    void* p = func_00552A30(h, n, tag);
    *(u16*)((char*)p + 4) = n;
    return p;
}
extern "C" int D_007F2FB0[];
extern "C" void* D_00872F58;
extern "C" f32 D_008711E0;
extern "C" int D_00872FA0;
extern "C" void* func_001F7D20(int);
extern "C" CVector func_003CF420();
extern "C" R3C* func_000FDA10(void*, int);
extern "C" void func_00108D70(void*, int, int);
extern "C" UnkVirt_003CF990* func_001090D0(void*, int);
extern "C" UnkVirt_003CF990* func_00109540(void*, int);
extern "C" void AddShapeCollision(void*, CC_hkpBoxShape*);
extern "C" int func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" void func_003CFB80(void*, void*);
extern "C" void GimSonicST2Floor_CreateBoxShape(char* s) {
    void* r = func_001F7D20(D_007F2FB0[0]);
    CVector v = func_003CF420();
    *(CC_hkpBoxShape**)(s + 0x1E0) = new (D_00872F58, 0x26) CC_hkpBoxShape(V43(v), D_008711E0);
    int b = func_000FDA10(func_000FDA10(r, 3), 0)->f18;
    func_00108D70(s, func_000FDA10(func_000FDA10(r, 3), 0)->f14, b);
    func_001090D0(s, 0)->v3(D_00872FA0);
    AddShapeCollision(s, *(CC_hkpBoxShape**)(s + 0x1E0));
    func_00109540(s, 0)->v3(func_001FEE70(CC_001FE690(), CC_001FE960(0x10)));
    func_003CFB80(s, s + 0xC0);
}
/* GimSonicST2Floor_CreateBoxShape was func_003CF990 (address 0x003CF990); evidence: analysis/naming/names.csv */
