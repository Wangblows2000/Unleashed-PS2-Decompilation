#include "common.h"
extern "C" char D_007F1068[], D_007F0E50[], D_007F0E40[], D_007F0E90[], D_007F0EA0[];
extern "C" u8 D_0087348C;
struct O { char pad[0xC]; void* p; char pad2[0x264 - 0x10]; void* q; char pad3[0x2C0 - 0x268]; char m[1]; };
extern "C" void LoadNcpFilesFromArchive(void* p);
extern "C" void* func_00222FE0(void* p, void* s);
extern "C" void func_00216E00(void* m, void* v);
extern "C" void func_00216F00(void* m);
extern "C" void func_00217140(void* m);
extern "C" void func_00217220(void* m);
extern "C" void func_002172B0(void* m);
extern "C" void func_00218350(void* m, void* s, int z);
extern "C" void func_003432D0(void* q);
extern "C" void func_003B3050(O* o) {
    LoadNcpFilesFromArchive(o->p);
    func_00216E00(o->m, func_00222FE0(o->p, D_007F1068));
    func_00216F00(o->m);
    func_00217140(o->m);
    func_00217220(o->m);
    if (D_0087348C) func_002172B0(o->m);
    func_00217220(o->m);
    func_00218350(o->m, D_007F0E50, 0);
    func_00218350(o->m, D_007F0E40, 0);
    func_00218350(o->m, D_007F0E90, 0);
    func_00218350(o->m, D_007F0EA0, 0);
    if (o->q) func_003432D0(o->q);
}
