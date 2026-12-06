#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000FAF80(void*);
extern "C" void func_003FDCE0(void*);
extern "C" void func_003FDC20(void*);
extern "C" char D_00891ED0[];
struct Hn { char pad[4]; u16 fl; };
extern "C" s32 D_008735C0;
extern "C" Hn* D_008735BC;
extern "C" s32 D_008735C8;
extern "C" s8 D_008735C4;
class CD_001089E0 {
public:
    char pad[0x1C];
    virtual ~CD_001089E0();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26();
};
extern "C" u8 D_008579B0[];
struct CD_003D7EA0 { char pad[0x18]; ~CD_003D7EA0(); };
struct CD_000DA130 { char pad[0x18]; ~CD_000DA130(); };
struct CD_003D7AE0 { char pad[0x20]; ~CD_003D7AE0(); };
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class GimSonicSpring : public CD_001089E0 {
public:
    char pad2[0x170 - 0x20];
    u8 f170;
    char pad3[0x1C4 - 0x171];
    CD_003D7AE0 m1C4;
    CD_000DA130 m1E4;
    CD_003D7EA0 m1FC;
    char pad4[0x230 - 0x214];
    CVector m230;
    CVector m240;
    virtual ~GimSonicSpring();
    void operator delete(void* p) { func_000D6BF0(p); }
};
GimSonicSpring::~GimSonicSpring() {
    *(void**)((char*)this + 0x48) = D_008579B0;
    v26();
    func_003FDCE0(this);
    func_003FDC20(this);
    D_008735C0--;
    if (D_008735BC && D_008735C0 == 0) { D_008735BC->fl |= 1; D_008735BC = 0; }
    if (f170) {
        if (D_008735C8 > 0) { if (--D_008735C8 == 0) { func_000FAF80(D_00891ED0); D_008735C4 = 0; } f170 = 0; }
    }
}
