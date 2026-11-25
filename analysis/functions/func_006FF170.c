/* Ghidra decompiler output (NOT reconstructed or matching source).
 * program : SLUS_218.46
 * language: r5900:LE:32:default / default
 * entry   : 0x006ff170
 * size    : 32 bytes (0x20)
 * body    : 006ff170 - 006ff18f
 * name    : FUN_006ff170 (DEFAULT)
 */

bool FUN_006ff170(int param_1,int param_2)

{
  return (*(uint *)(param_2 * 0x28 + param_1 + 0x24) & 4) != 0;
}

