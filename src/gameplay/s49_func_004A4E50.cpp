#include "common.h"
extern "C" f32 D_008709A8;
extern "C" char* func_000E5A40();
extern "C" void func_000E1A70(char*, f32);
extern "C" char* func_004A4A10();
extern "C" void func_0023BC90(char*);
extern "C" void func_004A4E30(char*);
extern "C" char* func_000E5920();
extern "C" void func_000E5140(char*, f32);
extern "C" void func_004A4EC0(char*);
extern "C" void func_004A4E50(char* self) {
    func_000E1A70(func_000E5A40(), D_008709A8);
    func_0023BC90(func_004A4A10());
    func_004A4E30(self);
    func_000E5140(func_000E5920(), D_008709A8);
    func_004A4EC0(self);
}
