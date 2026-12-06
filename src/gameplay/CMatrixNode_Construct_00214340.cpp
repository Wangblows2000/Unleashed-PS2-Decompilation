#include "common.h"
extern "C" void func_00109CA0(void*);
extern "C" void func_00214660(void*);
class CMatrixNode { public: CMatrixNode(); virtual void v0(); int a; long b; char c[0xC]; char d[0x10]; };
CMatrixNode::CMatrixNode() { a = 0; b = 0; func_00109CA0((char*)this + 0x10); func_00214660((char*)this + 0x1C); }
