#include "common.h"
struct S003A9B60 {
    char pad0[0xC];
    void* res;
    char pad10[0x86C - 0x10];
    void* cur;
    char pad870[0xA4C - 0x870];
    s32 mode;
    char padA50[0xA80 - 0xA50];
    char a80[0xB24 - 0xA80];
    char b24[4];
};
struct A003A9B60 { char pad[0x18]; s32 n; };
extern "C" s32 D_0087F7B0[];
extern "C" char D_007F0878[], D_007F0890[], D_007F08A8[], D_007F08C0[], D_007F08D0[], D_007F08E0[];
extern "C" char D_007F08F0[], D_007F0900[], D_007F0910[], D_007F0920[], D_007F0930[];
extern "C" char D_007F0638[], D_007F0658[];
extern "C" void LoadNcpFilesFromArchive(void*);
extern "C" s32 func_0010D300(void*);
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_0010D340(void*);
extern "C" void* func_00222FE0(void*, char*);
extern "C" void func_00216E00(void*, void*);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_002178B0(void*, char*);

extern "C" void func_003A9B60(S003A9B60* s, A003A9B60* a, s32 alt) {
    if (a->n >= 0x20) {
        LoadNcpFilesFromArchive(s->res);
        if (alt == 0) {
            if (s->mode == 0xB && D_0087F7B0[0] != 0x58 && D_0087F7B0[0] != 0x2E) {
                if (func_0010D300(D_0087F7B0)) {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F0878));
                } else if (func_0010D340(D_0087F7B0)) {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F0890));
                } else if (func_0010D330(D_0087F7B0)) {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F08A8));
                } else {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F08C0));
                }
            } else {
                if (func_0010D330(D_0087F7B0)) {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F08A8));
                } else if (func_0010D340(D_0087F7B0)) {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F08D0));
                } else {
                    func_00216E00(s->a80, func_00222FE0(s->res, D_007F08E0));
                }
            }
            func_00216F00(s->cur = s->a80);
            func_00217140(s->cur);
            func_00217220(s->cur);
            func_002178B0(s->cur, D_007F0638);
            func_002178B0(s->cur, D_007F0658);
        } else {
            if (s->mode == 0xB) {
                if (func_0010D300(D_0087F7B0)) {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F08F0));
                } else if (func_0010D340(D_0087F7B0)) {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F0900));
                } else if (func_0010D330(D_0087F7B0)) {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F0910));
                } else {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F0920));
                }
            } else {
                if (func_0010D330(D_0087F7B0)) {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F0910));
                } else if (func_0010D340(D_0087F7B0)) {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F0900));
                } else {
                    func_00216E00(s->b24, func_00222FE0(s->res, D_007F0930));
                }
            }
            s->cur = s->b24;
        }
    }
}
