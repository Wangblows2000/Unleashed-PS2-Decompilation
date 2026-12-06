#include "common.h"
extern "C" char D_007FAA38[];
extern "C" char D_007FA9D0[];
extern "C" char D_007FAB70[];
extern "C" char D_007FA958[];
extern "C" char D_007FA868[];
extern "C" char D_007FA980[];
extern "C" char D_007FAB60[];
extern "C" char D_007FA9C0[];
extern "C" char D_007FA9E0[];
extern "C" char D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
struct Arg { char pad[0x18]; s32 n18; };
struct Obj { char pad[0xC]; void* pC; char pad2[0x80C - 0x10]; char m80C[4]; };
extern "C" void LoadNcpFilesFromArchive(void* p, Arg* a);
extern "C" s32 func_0010D330(void* m);
extern "C" s32 func_0010D300(void* m);
extern "C" s32 func_0010D340(void* m);
extern "C" void* func_00222FE0(void* p, const char* s);
extern "C" void func_00216E00(void* p, void* a);
extern "C" s32 func_00216E60(void* p);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_00218350(void* p, const char* s, s32 n);
extern "C" void StageStartUi_LoadProject(Obj* self, Arg* a) {
    if (a->n18 < 0x20) return;
    LoadNcpFilesFromArchive(self->pC, a);
    if (func_0010D330(D_0087F7B0)) {
        func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FAA38));
    } else if (func_0010D300(D_0087F7B0)) {
        if (D_0087F7C4[0] == 0) func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FA9D0));
        else func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FAB70));
    } else if (func_0010D340(D_0087F7B0)) {
        if (D_0087F7C4[0] == 0) func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FA958));
        else func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FA868));
    } else {
        if (D_0087F7C4[0] == 0) func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FA980));
        else func_00216E00(self->m80C, func_00222FE0(self->pC, D_007FAB60));
    }
    if (func_00216E60(self->m80C)) {
        func_00216F00(self->m80C);
        func_00217140(self->m80C);
        func_00217220(self->m80C);
        if (func_0010D330(D_0087F7B0)) {
            func_00218350(self->m80C, D_007FAA38, 0);
        } else if (func_0010D300(D_0087F7B0)) {
            if (D_0087F7C4[0] == 0) func_00218350(self->m80C, D_007FA9D0, 0);
            else func_00218350(self->m80C, D_007FA9C0, 0);
        } else if (func_0010D340(D_0087F7B0)) {
            if (D_0087F7C4[0] == 0) func_00218350(self->m80C, D_007FA958, 0);
            else func_00218350(self->m80C, D_007FA868, 0);
        } else {
            if (D_0087F7C4[0] == 0) {
                func_00218350(self->m80C, D_007FA9E0, 0);
                func_00218350(self->m80C, D_007FA980, 0);
            }
        }
    }
}
/* StageStartUi_LoadProject was func_00444C80 (address 0x00444C80); evidence: analysis/naming/names.csv */
