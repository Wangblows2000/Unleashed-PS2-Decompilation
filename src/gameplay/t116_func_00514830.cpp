#include "common.h"
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void CTextureSwap_Construct(void*);
extern "C" void CTextureSwap_Destruct();
extern "C" s8 D_00872C60;
extern "C" char* D_00873C08;
extern "C" char D_00877240[];
extern "C" char D_0089C080[];
static inline char* inst() {
    if (D_00873C08 == 0) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, CTextureSwap_Destruct, D_0089C080);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
struct CO_000DCC90_000D2760 {
    u32 f; u32 n; char* p;
    CO_000DCC90_000D2760(const char*);
    CO_000DCC90_000D2760(const CO_000DCC90_000D2760&);
    ~CO_000DCC90_000D2760();
    const char* c() const { return (f & 1) ? p : (char*)this + 1; }
};
typedef CO_000DCC90_000D2760 Str;
extern "C" char D_00816A80[];
extern "C" char D_00816A90[];
extern "C" char D_00816AA0[];
extern "C" char D_00816AB0[];
extern "C" char D_00816AC0[];
extern "C" int D_00815CA0[];
extern "C" int D_00873C0C;
extern "C" int func_0051ED40(int);
extern "C" void* Heap_Alloc(int, int, int, int);
extern "C" void func_0051ED60(void*, int, void*);
extern "C" Str func_00231AE0(const Str&, const char*);
extern "C" int func_000FE040(void*, const char*);
extern "C" char* func_000FDB80(void*, int);
extern "C" void func_00504520(int, void*, int, int, int, int, int);
extern "C" int func_00509280(char*, void*, int);
extern "C" void func_000D6700(void*);
struct S51 { char pad[0x84]; char* x84; void* x88; };
extern "C" void func_00514830(S51* self, void* db) {
    Str names[4] = { D_00816A80, D_00816A90, D_00816AA0, D_00816AB0 };
    self->x88 = Heap_Alloc(func_0051ED40(4), 0, 0, 0);
    func_0051ED60(&self->x84, 4, self->x88);
    for (u32 i = 0; i < 4; i++) {
        Str full = func_00231AE0(names[i], D_00816AC0);
        int r = func_000FE040(db, full.c());
        if (r == -1) continue;
        int a = *(int*)(func_000FDB80(db, r) + 0x14);
        func_00504520(a, *(char**)(self->x84 + 4) + i * 80, 0, *(int*)(func_000FDB80(db, r) + 0x18), 1, 1, 0);
    }
    D_00873C0C = func_00509280(inst(), self->x84, 1);
    if (D_00873C0C != D_00815CA0[0]) {
        if (self->x88) {
            func_000D6700(self->x88);
            self->x88 = 0;
        }
        self->x84 = 0;
    }
}
