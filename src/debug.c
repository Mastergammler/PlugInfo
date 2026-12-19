#include "internal.h"

void debug_print_vst(VstData vst)
{
    if (DEBUG)
        str_printc("Vst '%'\n  % ...\n  ...%", fmt_s(vst.track_name),
                   fmt_s(str_sub(vst.bas64_state, 0, 64)),
                   fmt_s(str_sub(vst.bas64_state, vst.bas64_state.len - 64,
                                 vst.bas64_state.len)));
}

void debug_print_header(Part part)
{
    if (DEBUG) str_print(part.header_text);
}
