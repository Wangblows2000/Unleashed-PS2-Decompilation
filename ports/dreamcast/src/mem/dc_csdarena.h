/* CSD UI data arena range (src/mem/dc_csdarena.c): never-paged blocks with TEMP's lifetime. src/mem/dc_csdmemo.c
 * memoises CSD tables and scene maps inside it as in the game heap block (arena block frees and TEMP layouts reach
 * dc_csdmemo_freed). */
#ifndef DC_CSDARENA_H
#define DC_CSDARENA_H
#define CA_VA    0x01F30000u      /* PS2_HEAP_END (src/platform/dc_psmem.c): ANON ends here */
#define CA_SIZE  0x00090000u      /* 9 frames (i23): all of night's TEMP CSD set (530 KiB), DR's first-loaded project
                                   * blocks (233 + 202 + 75 KiB, the most-read ones); the rest falls back to TEMP */
#endif
