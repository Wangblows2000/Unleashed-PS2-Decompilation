#include "common.h"
struct O { char pad[0xC]; void* m; };
extern "C" void* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" u8 D_00874500[];
extern "C" int func_003207A0(void*);
extern "C" void func_000D0230(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D02D0();
extern "C" u8 D_00891160[];
extern "C" void func_000D0320(void*, int, int);
extern "C" int func_003C6F90(void*);
extern "C" int MAttract_vfunc01(O* p) {
  if (func_003207A0(p)) {
    if (!D_00872C08) {
      if (!D_00872C04) {
        func_000D0230(D_00874500);
        func_00539F80(D_00874500, (void*)func_000D02D0, D_00891160);
        D_00872C04 = 1;
      }
      D_00872C08 = D_00874500;
    }
    void* inst = D_00872C08;
    func_000D0320(inst, 0x1F, func_003207A0(p));
    return 2;
  }
  return func_003C6F90(p->m);
}
/* MAttract_vfunc01 was func_003C7C80 (address 0x003C7C80); evidence: analysis/naming/names.csv */
