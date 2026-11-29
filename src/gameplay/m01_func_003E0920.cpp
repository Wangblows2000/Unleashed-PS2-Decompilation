#include "common.h"
struct S3E0920 { char pad[0x924]; s32 n; u8 f; };
extern "C" void func_003E0920(S3E0920* p) { if (p->f) p->n++; else p->n--; }
