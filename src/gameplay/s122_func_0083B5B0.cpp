#include "common.h"
extern "C" s32 D_00873084;
extern "C" s32 D_00880CE0[];
extern "C" char D_00880CE4[];
extern "C" char D_00880D00[];
extern "C" char D_00880CC0[];
extern "C" char D_00880CD0[];
extern "C" char D_00880CF0[];
extern "C" u8 D_00850460[];
extern "C" u8 D_00850440[];
extern "C" u8 D_00850420[];
extern "C" char D_007C5C18[];
extern "C" void CSDLIB_CMemoryAlloc_Destruct2();
extern "C" void CProjReadFile_Destruct();
extern "C" void CTexListTextureArchive_Construct2();
extern "C" void func_000DCC90(void*, void*);
extern "C" void CTexListTextureArchive_Construct(void*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083B5B0() {
    D_00873084 = (s32)D_00850460;
    func_00539F80(&D_00873084, CSDLIB_CMemoryAlloc_Destruct2, D_00880CC0);
    D_00880CE0[0] = (s32)D_00850440;
    func_000DCC90(D_00880CE4, D_007C5C18);
    D_00880CE0[0] = (s32)D_00850420;
    func_00539F80(D_00880CE0, CProjReadFile_Destruct, D_00880CD0);
    CTexListTextureArchive_Construct(D_00880D00);
    func_00539F80(D_00880D00, CTexListTextureArchive_Construct2, D_00880CF0);
}
