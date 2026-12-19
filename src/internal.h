#ifndef PLUGINFO_INTERNAL
#define PLUGINFO_INTERNAL

#include "types.h"

#include <alloc/module.h>
#include <measure/module.h>
#include <string/macros.h>
#include <string/module.h>

#include "mglibc_file.h"
#include "mglibc_todo.h"

#define KB(byte) 1024 * byte
#define PAGES(pageCount) pageCount * 4096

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
    Arena tmp_mem;
    AllocContext mem_ctx;
    StringMemory strings;

} Program;

extern Program Prog;

void init_program(uint64_t memory, uint64_t displayMem, uint64_t tmpMem);

VstResult parse_vsts(str content);

Tokenizer tok_init(str content);
Token tok_next(Tokenizer* tok);

void debug_print_vst(VstData vst);
void debug_print_header(Part part);

Matcher matcher_init(str matchText);
void matcher_reset(Matcher* matcher);
bool matcher_check(Matcher* matcher, char c);

str base64_decode(str input, Arena* alloc);

#endif
void print_ni_base(str niPluginState);
