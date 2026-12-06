#include "common.h"
struct S44A { char pad[0x18]; s32 n; };
extern "C" void LoadNcpFilesFromArchive(void*);
extern "C" void* func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, void*);
extern "C" s32 func_00216E60(void*);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_00218350(void*, void*, s32);
extern "C" u8 D_007FA980[];
extern "C" u8 D_007FA9E0[];
struct S44O { char pad[0xC]; void* p; char pad2[0x824 - 0x10]; char sub[1]; };
extern "C" void Hud_LoadSonicCountdownScenes(S44O* self, S44A* a) {
    if (a->n >= 0x20) {
        LoadNcpFilesFromArchive(self->p);
        func_00216E00(self->sub, func_00222FE0(self->p, D_007FA980));
        if (func_00216E60(self->sub) != 0) {
            func_00216F00(self->sub);
            func_00217140(self->sub);
            func_00217220(self->sub);
            func_00218350(self->sub, D_007FA9E0, 0);
            func_00218350(self->sub, D_007FA980, 0);
        }
    }
}
/* Hud_LoadSonicCountdownScenes was func_00444B30 (address 0x00444B30); evidence: analysis/naming/names.csv */
