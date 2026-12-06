#include "common.h"
extern "C" char D_008502C0[];
extern "C" char D_00850310[];
extern "C" void* D_0087307C;
extern "C" void func_004CA960(void*);
extern "C" void func_00215B80(int);
extern "C" void func_000E1FE0(int);
extern "C" void func_00215B10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void CMessageActor_Destruct(void*, int);
extern "C" void MObjectSq_DeletingDestruct(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" char* MTitle_Destruct(char* p, short f) {
  if (p) {
    *(void**)p = D_008502C0;
    *(void**)(p + 0x34) = D_00850310;
    func_004CA960(p);
    func_00215B80(1);
    func_000E1FE0(0);
    if (D_0087307C == p) D_0087307C = 0;
    func_00215B10(*(void**)(p + 0x50), 1);
    func_000FD0C0(p + 0x54, -1);
    CMessageActor_Destruct(p + 0xC, 0);
    MObjectSq_DeletingDestruct(p, 0);
    if (f > 0) func_000D6BF0(p);
  }
  return p;
}
/* MTitle_Destruct was func_00215A50 (address 0x00215A50); evidence: analysis/naming/names.csv */
