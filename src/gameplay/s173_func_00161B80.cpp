#include "common.h"
class UnkVirt_00161B80 { public: virtual void v0(); virtual int v1(void*, const char*); };
struct Node_00161B80 { char pad[0x10]; UnkVirt_00161B80* h; };
struct It_00161B80 { Node_00161B80* n; };
extern "C" int func_00539B80(const char*, int);
extern "C" It_00161B80 func_0010C6C0(void* map, const int& key);
extern "C" int func_00161B80(void* self, const char* name, char* map) {
    if (map == 0) return 0;
    Node_00161B80* n = func_0010C6C0(map, func_00539B80(name, 0xC)).n;
    if (n != (Node_00161B80*)(map + 4)) return n->h->v1(self, name);
    return 0;
}
