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
    init_program(PAGES(4096 * 10), PAGES(20 * 1024), PAGES(10 * 1024));
    ProgramArgs args = read_args(argc, argv);

    if (not(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    StrPoolOptions readOpt = {.pool_idx = POOL_DISPLAY};
    StrPoolOptions fmtOpt = {.pool_idx = POOL_DEFAULT};

    Timer timer = {};
    timer_start(&timer);

    str content = file_read_all(args.source_file, readOpt);
    float readingFile = timer_elapsed_ms(&timer);

    VstResult res = parse_vsts(content);
    float parsing = timer_elapsed_ms(&timer);

    str basePath = STR_STATIC(".fileout");

    for (int i = 0; i < arr_len(res.vsts); i++)
    {
        VstData vst = res.vsts[i];

        str_pool_reset(fmtOpt);
        str path = str_formatc_opt(fmtOpt, "%/[%] % - %.psbin", fmt_s(basePath),
                                   fmt_n(i + 1), fmt_s(vst.track_name),
                                   fmt_s(vst.meta.dll));
        str decoded = base64_decode(vst.base64_state, &Prog.tmp_mem);
        FsErr err = file_write_opt(
            path, decoded,
            (FileWriteOpt){.trim_whitespace = false, .trim_nl = false});
        if (err) str_printc("Unable to write file: %", fmt_s(path));

        str_printc("% :: % { % }\n  % '%' % '%'", fmt_s(vst.track_name),
                   fmt_s(vst.meta.name), fmt_s(vst.meta.dll),
                   fmt_s(vst.meta.routing_flags), fmt_s(vst.meta.reaper_preset),
                   fmt_s(vst.meta.plugin_id), fmt_s(vst.meta.tags));
    }

    float printing = timer_elapsed_ms(&timer);
    float progTime = timer_ms_since_start(&timer);

    str_printc("| Prog: % ms | LoadFile: % ms | Parsing: % ms | Printing: % "
               "ms | File: % KB",
               fmt_f(progTime, 1), fmt_f(readingFile, 1), fmt_f(parsing, 1),
               fmt_f(printing, 3), fmt_n(content.len / 1024));
    return 0;
}
