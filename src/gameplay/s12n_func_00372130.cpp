/*
 * func_00372130 -- SLUS_218.46, 0x00372130, 1164 bytes. Names are placeholders.
 * Maps a name to a flag value: compares name with 35 strings (0x007EB7B8, 0x007EBE18..0x007EBF98) using
 * func_00100740 (0 = equal) and stores the matching value to *out, or 0 when nothing matches.
 * TENTATIVE: meaning of the flags.
 */
#include "common.h"
extern "C" char D_007EB7B8[];
extern "C" char D_007EBE18[];
extern "C" char D_007EBE80[];
extern "C" char D_007EBE88[];
extern "C" char D_007EBE90[];
extern "C" char D_007EBE98[];
extern "C" char D_007EBEA0[];
extern "C" char D_007EBEA8[];
extern "C" char D_007EBEB0[];
extern "C" char D_007EBEB8[];
extern "C" char D_007EBEC0[];
extern "C" char D_007EBEC8[];
extern "C" char D_007EBED0[];
extern "C" char D_007EBED8[];
extern "C" char D_007EBEE0[];
extern "C" char D_007EBEE8[];
extern "C" char D_007EBEF0[];
extern "C" char D_007EBEF8[];
extern "C" char D_007EBF00[];
extern "C" char D_007EBF10[];
extern "C" char D_007EBF20[];
extern "C" char D_007EBF30[];
extern "C" char D_007EBF38[];
extern "C" char D_007EBF40[];
extern "C" char D_007EBF48[];
extern "C" char D_007EBF50[];
extern "C" char D_007EBF58[];
extern "C" char D_007EBF60[];
extern "C" char D_007EBF68[];
extern "C" char D_007EBF70[];
extern "C" char D_007EBF78[];
extern "C" char D_007EBF80[];
extern "C" char D_007EBF88[];
extern "C" char D_007EBF90[];
extern "C" char D_007EBF98[];
extern "C" s32 func_00100740(const char* a, const char* b);

extern "C" void func_00372130(void* self, const char* name, u32* out) {
    if (func_00100740(name, D_007EBE80) == 0) {
        *out = 1;
    } else if (func_00100740(name, D_007EBE88) == 0) {
        *out = 2;
    } else if (func_00100740(name, D_007EBE18) == 0) {
        *out = 4;
    } else if (func_00100740(name, D_007EBE90) == 0) {
        *out = 8;
    } else if (func_00100740(name, D_007EBE98) == 0) {
        *out = 0x10;
    } else if (func_00100740(name, D_007EBEA0) == 0) {
        *out = 0x20;
    } else if (func_00100740(name, D_007EBEA8) == 0) {
        *out = 0x40;
    } else if (func_00100740(name, D_007EBEB0) == 0) {
        *out = 0x80;
    } else if (func_00100740(name, D_007EB7B8) == 0) {
        *out = 0x100;
    } else if (func_00100740(name, D_007EBEB8) == 0) {
        *out = 0x200;
    } else if (func_00100740(name, D_007EBEC0) == 0) {
        *out = 0x40000;
    } else if (func_00100740(name, D_007EBEC8) == 0) {
        *out = 0x400;
    } else if (func_00100740(name, D_007EBED0) == 0) {
        *out = 0x800;
    } else if (func_00100740(name, D_007EBED8) == 0) {
        *out = 0x1000;
    } else if (func_00100740(name, D_007EBEE0) == 0) {
        *out = 0x2000;
    } else if (func_00100740(name, D_007EBEE8) == 0) {
        *out = 0x4000;
    } else if (func_00100740(name, D_007EBEF0) == 0) {
        *out = 0x8000;
    } else if (func_00100740(name, D_007EBEF8) == 0) {
        *out = 0x10000;
    } else if (func_00100740(name, D_007EBF00) == 0) {
        *out = 0x80000000;
    } else if (func_00100740(name, D_007EBF10) == 0) {
        *out = 0x20000000;
    } else if (func_00100740(name, D_007EBF20) == 0) {
        *out = 0x20000;
    } else if (func_00100740(name, D_007EBF30) == 0) {
        *out = 0x1000;
    } else if (func_00100740(name, D_007EBF38) == 0) {
        *out = 0x4000;
    } else if (func_00100740(name, D_007EBF40) == 0) {
        *out = 0x2000;
    } else if (func_00100740(name, D_007EBF48) == 0) {
        *out = 0x8000;
    } else if (func_00100740(name, D_007EBF50) == 0) {
        *out = 0x20;
    } else if (func_00100740(name, D_007EBF58) == 0) {
        *out = 0x40;
    } else if (func_00100740(name, D_007EBF60) == 0) {
        *out = 0x80;
    } else if (func_00100740(name, D_007EBF68) == 0) {
        *out = 0x10;
    } else if (func_00100740(name, D_007EBF70) == 0) {
        *out = 8;
    } else if (func_00100740(name, D_007EBF78) == 0) {
        *out = 0x2000000;
    } else if (func_00100740(name, D_007EBF80) == 0) {
        *out = 4;
    } else if (func_00100740(name, D_007EBF88) == 0) {
        *out = 8;
    } else if (func_00100740(name, D_007EBF90) == 0) {
        *out = 4;
    } else if (func_00100740(name, D_007EBF98) == 0) {
        *out = 0x90C;
    } else {
        *out = 0;
    }
}
