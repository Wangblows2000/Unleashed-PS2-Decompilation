/* 0x000E4BD0: the inventory row says 8 bytes, but the function is 0x30 bytes (rotated loop up to jr ra at 0x000E4BF8). */
struct Node { char pad0[4]; unsigned short flags; char pad6[0xA]; Node* next; };
extern "C" int func_000E4BD0(Node* p)
{
    while (p) {
        if (p->flags & 1) return 0;
        p = p->next;
    }
    return 1;
}
