#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual void v0(); C_0084A2C0() {} };
struct W { char pad[0x10]; C_0084A2C0 a; };
extern "C" u8 D_0084A2C0[];
struct V { char b[0x40]; };
extern "C" f32 D_00870060;
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA0A0(void*);
extern "C" void func_00517E30(void*, void*);
extern "C" void func_00516E40(void*, void*);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001FA020(void*, f32);
extern "C" void* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_003CFF00(void*, void*, void*);
extern "C" void func_003CFE30(char* p) {
  V t40;
  func_001FA490(&t40, p + 0xC0);
  func_001FA0A0(p + 0xC0);
  W w;
  func_00517E30(&w.a, p + 0x178);
  func_001FA0B0(p + 0xC0, &w.a);
  ((void**)&w)[7] = D_0084A2C0;
  func_00516E40(&w, p + 0x184);
  func_001F9E80(p + 0xC0, &w);
  func_001FA020(p + 0xC0, D_00870060 * *(f32*)(p + 0x1E8));
  func_002152F0(func_001090D0(p, 0), p + 0xC0);
  func_001FE260(func_00109540(p, 0), p + 0xC0);
  func_003CFF00(p, &t40, p + 0xC0);
}
