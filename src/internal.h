#ifndef PLUGINFO_INTERNAL
#define PLUGINFO_INTERNAL

#include "types.h"

#include <alloc/module.h>
#include <measure/module.h>
#include <string/macros.h>
#include <string/module.h>

#define not(expr) !(expr)
#define flip(boolvar) boolvar = !boolvar
#define mark(boolvar)                                                          \
    if (!boolvar) boolvar = true
#define consume_val(boolvar)                                                   \
    boolvar ? 1 : 0;                                                           \
    boolvar = false;
#define reset(boolvar) boolvar ? !(boolvar = false) : false
#define KB(byte) 1024 * byte
#define PAGES(pageCount) pageCount * 4096
// sizeof includes null terminator
#define LITLEN(strLit) ((sizeof strLit) - 1)

#define DEBUG false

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
    AllocContext mem_ctx;
    StringMemory strings;

} Program;

extern Program Prog;

void init_program(uint64_t memory);

FsRes file_open(str path);
str file_read_all(str path);
void file_close(FsRes res);

void print_tracks(str content);

Tokenizer tok_init(str content);
Token tok_next(Tokenizer* tok);

#endif
