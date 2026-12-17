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
    init_program(64 * 4048, 6 * 4048);
    ProgramArgs args = read_args(argc, argv);

    if (not(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    str content = file_read_all(args.source_file);

    Timer timer = {};
    timer_start(&timer);

    float elapsed = timer_elapsed_ms(&timer);
    return 0;
}
