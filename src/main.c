#include "internal.h"

ProgramArgs read_args(int argc, char** argv)
{
    ProgramArgs args = {};
    if (argc >= 2)
    {
        args.source_file = str_static(argv[1]);
        args.valid = true;
    }

    return args;
}

int main(int argc, char** argv)
{
    init_program(PAGES(4096 * 10));
    ProgramArgs args = read_args(argc, argv);

    if (not(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    Timer timer = {};
    timer_start(&timer);
    str content = file_read_all(args.source_file);
    float readingFile = timer_elapsed_ms(&timer);

    print_tracks(content);
    float parsing = timer_elapsed_ms(&timer);

    str_printc("| Prog: % ms | LoadFile: % ms | Parsing: % ms | File: % KB",
               fmt_f(timer_ms_since_start(&timer), 3), fmt_f(readingFile, 3),
               fmt_f(parsing, 3), fmt_n(content.len / 1024));
    return 0;
}
