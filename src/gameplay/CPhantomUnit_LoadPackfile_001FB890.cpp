#include "common.h"
class UnkVirt_001FB890 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a, s32 b, char* c, const char* d, s32 e); };
class UnkB_001FB890 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void* v5(void* k); };
struct H { char pad[4]; u16 h4; s16 h6; };
extern "C" {
void hkMemoryStreamReader_Construct(void* p, void* a, void* b, s32 n);
void hkBaseObject_Construct39(void* p, s32 f);
void hkBinaryPackfileReader_Construct(void* p);
void hkBinaryPackfileReader_Construct2(void* p, s32 f);
void hkBinaryPackfileReader_vfunc03(void* p, void* a);
H* func_0064FFA0(void* p);
s32 func_00657D30(void* p, void* d);
void hkErrStream_Construct2(void* p, char* buf, s32 n);
void func_00555C20(void* p, const char* s);
void hkBaseObject_Construct36(void* p, s32 f);
void* func_00553B80(const char* s);
char* func_00654FF0(void* a, void* b, s32 c);
void func_005D16F0(void* p);
void func_005D0B90(void* a, void* p);
void func_001FB590(void* s, s32 a, s32 b);
extern void* D_00872F60;
extern UnkVirt_001FB890* D_00872F5C;
extern char D_007C2E60[];
extern char D_007C2E90[];
extern char D_0082B1E0[];
extern char D_00828E40[];
extern u8 D_0084F1E0[];
void CPhantomUnit_LoadPackfile(char* self, void* p1, void* p2, s32 p3) {
    char s[0x10];
    char a[0x20];
    char b[0x90];
    char buf[0x200];
    char c[0xC0];
    hkMemoryStreamReader_Construct(a, p1, p2, 2);
    hkBinaryPackfileReader_Construct(b);
    hkBinaryPackfileReader_vfunc03(b, a);
    if (func_00657D30(b, D_00872F60)) {
        hkErrStream_Construct2(s, buf, 0x200);
        func_00555C20(s, D_007C2E60);
        D_00872F5C->v3(1, 0, buf, D_007C2E90, 0xF8);
        *(void**)s = D_0084F1E0;
        hkBaseObject_Construct36(s, 0);
    }
    H* h = func_0064FFA0(b);
    *(H**)(self + 0x30) = h;
    if (h->h4) h->h6++;
    void* x = ((UnkB_001FB890*)b)->v5(func_00553B80(D_0082B1E0));
    char* r = func_00654FF0(x, func_00553B80(D_00828E40), 0);
    char* q1 = *(char**)(r + 0xC);
    char* q2 = *(char**)q1;
    char* q3 = *(char**)(q2 + 8);
    void* y = *(void**)q3;
    func_005D16F0(c);
    func_005D0B90(y, c);
    func_001FB590(self, *(s32*)(c + 4), p3);
    hkBinaryPackfileReader_Construct2(b, -1);
    hkBaseObject_Construct39(a, -1);
}
}
/* CPhantomUnit_LoadPackfile was func_001FB890 (address 0x001FB890); evidence: analysis/naming/names.csv */
