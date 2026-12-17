#ifndef PLUGINFO_INTERNAL
#define PLUGINFO_INTERNAL

#include "types.h"

#include <alloc/module.h>
#include <measure/module.h>
#include <string/macros.h>
#include <string/module.h>

#define not(expr) !(expr)

typedef enum
{
    POOL_DEFAULT,
    POOL_PRINT,
    POOL_DISPLAY,
    POOL_count
} StrPools;

typedef struct
{
    // Timer timer;
    Arena mem;
    Arena dyn_mem;
    Arena lib_mem;
    AllocContext mem_ctx;
    StringMemory strings;

} Program;

extern Program Prog;

void init_program(uint64_t memory, uint64_t libMemory);

FsRes file_open(str path);
str file_read_all(str path);
void file_close(FsRes res);

#endif
