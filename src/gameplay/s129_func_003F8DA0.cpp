#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D6700(void*);
extern "C" void CTextureSwap_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_005095F0(void*, void*);
extern "C" void func_00504790(void*);
extern "C" void CTextureSwap_Destruct();
extern "C" char D_00877240[];
extern "C" char D_008915E8[];
extern "C" void* D_00873C08;
extern "C" s8 D_00872C60;
struct CD_003F8CC0 { char pad[0x40]; ~CD_003F8CC0(); };
struct CD_000DB3D0 { char pad[0x10]; ~CD_000DB3D0(); };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class CD_003F8DA0 {
public:
    char pad0[0x14];
    s32 n14;
    char pad18[0x28 - 0x18];
    char* p28;
    void* p2C;
    char pad30[0x40 - 0x30];
    CD_003F8CC0 a40[0x40];
    C_0084A2C0 m1040;
    C_0084A2C0 m1050;
    C_0084A2C0 m1060;
    CD_000DB3D0 a1070[2];
    ~CD_003F8DA0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_003F8DA0::~CD_003F8DA0() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_008915E8);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    func_005095F0(D_00873C08, pad30 + 0);
    s32 i = 0;
    goto test;
body:
    func_00504790(*(char**)(p28 + 4) + i * 80);
    i++;
test:
    if (i < n14) goto body;
    if (p2C) { func_000D6700(p2C); p2C = 0; }
    p28 = 0;
}
/* CVector_Destruct82 was func_003F8DA0 (address 0x003F8DA0); evidence: analysis/naming/names.csv */
