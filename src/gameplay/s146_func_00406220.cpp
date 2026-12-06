#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D6700(void*);
extern "C" void CTextureSwap_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_005096A0(void*, void*);
extern "C" void func_005095F0(void*, void*);
extern "C" void func_00504790(void*);
extern "C" void CTextureSwap_Destruct();
extern "C" char D_00877240[];
extern "C" char D_00891FD0[];
extern "C" void* D_00873C08;
extern "C" s8 D_00872C60;
extern "C" s32 D_00815CA0[4];
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class CD_00406220 {
public:
    char pad0[4];
    char* p4;
    void* p8;
    s32 nC;
    char pad10[0x10];
    s32 n20;
    char pad24[0xC];
    C_0084A2C0 m30;
    C_0084A2C0 m40;
    ~CD_00406220();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_00406220::~CD_00406220() {
    s32 s1 = D_00815CA0[0];
    if (n20 != *(volatile s32*)&D_00815CA0[0]) {
        if (!D_00873C08) {
            if (!D_00872C60) {
                CTextureSwap_Construct(D_00877240);
                func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_00891FD0);
                D_00872C60 = 1;
            }
            D_00873C08 = D_00877240;
        }
        char* r = (char*)func_005096A0(D_00873C08, &n20);
        s32 i = 0;
        goto test;
    body:
        func_00504790(*(char**)(r + 4) + i * 80);
        i++;
    test:
        if (i < nC) goto body;
        if (!D_00873C08) {
            if (!D_00872C60) {
                CTextureSwap_Construct(D_00877240);
                func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_00891FD0);
                D_00872C60 = 1;
            }
            D_00873C08 = D_00877240;
        }
        func_005095F0(D_00873C08, &n20);
        n20 = s1;
    }
    nC = 0;
    if (p8) { func_000D6700(p8); p8 = 0; }
    p4 = 0;
}
/* CVector_Destruct83 was func_00406220 (address 0x00406220); evidence: analysis/naming/names.csv */
