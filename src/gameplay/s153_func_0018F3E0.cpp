#include "common.h"
struct V { char pad[0xC]; void* vt; };
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9760(V* r, void* s);
extern char D_007C2DD0[];
extern "C" void func_0018F3E0(V* r, u8* o) {
  if (o[0x538]) { r->vt = D_0084A2C0; func_001F9760(r, o + 0x540); }
  else { r->vt = D_0084A2C0; func_001F9760(r, D_007C2DD0); }
}
