#include "common.h"
struct S8 { void* vt; int x; };
struct S4 { void* vt; };
struct D3 { void* vt; char s[0x10]; };
extern "C" s8 D_008739DC;
extern "C" S8 D_008739E0;
extern "C" s8 D_008739E8;
extern "C" S4 D_008739EC;
extern "C" s8 D_008739F0;
extern "C" s8 D_008739F4;
extern "C" D3 D_00898A40;
extern "C" char D_00898A60[];
extern "C" char D_00898A10[];
extern "C" char D_00898A20[];
extern "C" char D_00898A30[];
extern "C" char D_00898A50[];
extern "C" char D_007C5C18[];
extern "C" u8 D_0085D520[];
extern "C" u8 D_0085D580[];
extern "C" u8 D_00850440[];
extern "C" u8 D_0085D560[];
extern "C" void CSDLIB_CPlatform_Construct2();
extern "C" void CSDLIB_CMemoryAlloc_Destruct3();
extern "C" void CSDLIB_CReadFileDefaultPS2_Destruct();
extern "C" void CSDLIB_CTexListPS2_Construct2();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0027F560(void*);
extern "C" int func_0028DEE0();
extern "C" void func_0028DEC0(void*);
extern "C" void func_0028CDC0();
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_0028F210(void*);
extern "C" void CSDLIB_CTexListPS2_Construct(void*);
extern "C" void func_0027F7D0(void*);
extern "C" void func_0028F450(f32, f32);
extern "C" u32 D_0087310C, D_00873110, D_00873114, D_00873118, D_0087311C, D_00873120, D_00873124,
    D_00873128, D_0087312C, D_00873130, D_00873134, D_00873138, D_0087313C, D_00873140;
extern "C" void func_004F6A50(f32 a, f32 b) {
    if (!D_008739DC) {
        D_008739E0.vt = D_0085D520;
        D_008739E0.x = 0;
        func_00539F80(&D_008739E0, CSDLIB_CPlatform_Construct2, D_00898A10);
        D_008739DC = 1;
    }
    func_0027F560(&D_008739E0);
    if (!D_008739E8) {
        D_008739EC.vt = D_0085D580;
        func_00539F80(&D_008739EC, CSDLIB_CMemoryAlloc_Destruct3, D_00898A20);
        D_008739E8 = 1;
    }
    if (!func_0028DEE0()) func_0028DEC0(&D_008739EC);
    func_0028CDC0();
    if (!D_008739F0) {
        D_00898A40.vt = D_00850440;
        func_000DCC90(D_00898A40.s, D_007C5C18);
        D_00898A40.vt = D_0085D560;
        func_00539F80(&D_00898A40, CSDLIB_CReadFileDefaultPS2_Destruct, D_00898A30);
        D_008739F0 = 1;
    }
    func_0028F210(&D_00898A40);
    if (!D_008739F4) {
        CSDLIB_CTexListPS2_Construct(D_00898A60);
        func_00539F80(D_00898A60, CSDLIB_CTexListPS2_Construct2, D_00898A50);
        D_008739F4 = 1;
    }
    func_0027F7D0(D_00898A60);
    func_0028F450(a, b);
    D_0087310C = 0x4649534E;
    D_00873110 = 0x4C54534E;
    D_00873114 = 0x424F534E;
    D_00873118 = 0x4F4D534E;
    D_0087311C = 0x4D4D534E;
    D_00873120 = 0x434D534E;
    D_00873124 = 0x4C4D534E;
    D_00873128 = 0x414D534E;
    D_0087312C = 0x494C534E;
    D_00873130 = 0x4143534E;
    D_00873134 = 0x544D534E;
    D_00873138 = 0x4E4E534E;
    D_0087313C = 0x30464F4E;
    D_00873140 = 0x444E454E;
}
