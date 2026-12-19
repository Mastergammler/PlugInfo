#include "internal.h"

StringMemory* StrMem;
Program Prog;

void init_program(uint64_t memory, uint64_t displayMem, uint64_t tmpMem)
{
    MglibcAllocCtx = &Prog.mem_ctx;
    Prog.mem_ctx = ctx_init_default(&Prog.mem);

    // timer_start(&Prog.timer);
    arena_init(&Prog.mem, memory);

    str_pool_prepare(Prog.mem_ctx, &Prog.strings, POOL_count);
    define_pool(POOL_DEFAULT, 256, .is_default = true);
    //  this limits the length of any print operation to 256,
    //  but this should be plenty for the current use case
    define_pool(POOL_PRINT, 10 * 4096, .is_print = true);
    define_pool(POOL_DISPLAY, displayMem);
    str_pool_finalize(Prog.mem_ctx);

    Prog.tmp_mem.capacity = tmpMem;
    Prog.tmp_mem.memory = arena_use(&Prog.mem, tmpMem);

    // rest of the memory get's the program
    Prog.dyn_mem.capacity = Prog.mem.capacity - Prog.mem.cursor;
    Prog.dyn_mem.memory = arena_use(&Prog.mem, Prog.dyn_mem.capacity);

    // NOTE: We're setting the default mem context to the lib memory,
    // because we want to test the lib
    // We need to change this after the lib method calls finished!
    Prog.mem_ctx = ctx_init_default(&Prog.dyn_mem);
}
