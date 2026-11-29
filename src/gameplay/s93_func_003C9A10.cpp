#include "common.h"
struct O { char pad[0xBFC]; u8 on; char pad2[0xD70-0xBFD]; u8 a[0x50]; u8 b[0x50]; u8 c[0x50]; u8 d[0x50]; u8 e[0x50];  };
extern "C" void* D_00872F48;
extern "C" s32 D_0087F7B0[16];
extern "C" s32 D_0087F7BC[16];
extern "C" void func_0067ECC8(void*, int, int);
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void func_003CADA0(void*, void*);
extern "C" void func_003C9CB0(void*);
extern "C" void func_003CBAB0(void*);
extern "C" void func_003CA220(void*);
extern "C" void func_003C9A10(O* p) {
  if (p->on) {
    func_0067ECC8(p->a, 0, 0x50);
    func_0067ECC8(p->b, 0, 0x50);
    func_0067ECC8(p->c, 0, 0x50);
    func_0067ECC8(p->d, 0, 0x50);
    func_0067ECC8(p->e, 0, 0x50);
    if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
      if (D_0087F7B0[0] != 0x58) func_003CADA0(p, (char*)p + 0xFF0);
      func_003C9CB0(p);
      if (D_0087F7B0[0] == 0x2E) {
        if (D_0087F7BC[0] == 0) func_003CBAB0(p);
      }
    } else {
      func_003CA220(p);
    }
  }
}
