#include "common.h"
struct V { char b[0x10]; };
struct O { char pad[0x264]; void* p; };
extern "C" char D_007F0F08[];
extern "C" f32 D_00871C7C, D_00871C80;
extern "C" void func_000DCC90(V* b, void* a);
extern "C" void func_000D2760(V* b, int n);
extern "C" void func_00348CD0(f32 f, void* p, V* a, V* b);
extern "C" void func_00348F60(f32 f, void* p, V* a, V* b);
extern "C" void func_003B0E40(O* o, void* a) {
    V v0, v1, v2, v3;
    func_000DCC90(&v0, a);
    func_000DCC90(&v1, D_007F0F08);
    func_00348CD0(-D_00871C7C, o->p, &v0, &v1);
    func_000D2760(&v1, -1);
    func_000D2760(&v0, -1);
    func_000DCC90(&v2, a);
    func_000DCC90(&v3, D_007F0F08);
    func_00348F60(D_00871C80, o->p, &v2, &v3);
    func_000D2760(&v3, -1);
    func_000D2760(&v2, -1);
}
