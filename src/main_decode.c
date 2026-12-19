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

const str TEST = STR_STATIC(
    "VGhpcyBpcyBqdXN0IGEgdGVzdCBtZXNzYWdlCi0gSGVsbG8gd29ybGQKewogICAgImhlbGxvIj"
    "ogNSwKICAgICJ3b3JsZCI6ICJJJ20gYWN0dWFsbHkgYSBzdHJpbmciCn0=");

#pragma pack(push, 1)

typedef struct
{
    uint32_t vst_id;
    uint32_t magic;

} ReaperHeaderStart;

// MIDDLE
// uint32_t num_inputs
// uint64_t input_masks[num_inputs]
// uint32_t num_outputs
// uint64_t output_masks[num_outputs]

typedef struct
{
    uint32_t data_size;
    uint32_t flags_1;
    uint32_t flags_2;
} ReaperHeaderEnd;

#pragma pack(pop)

typedef struct
{
    uint32_t component_state_size;
    uint32_t version;
} Vst3PayloadWrapper;

typedef struct
{
    ReaperHeaderStart start_section;

    uint32_t num_inputs;
    // truncated to 8
    uint64_t input_masks[8];
    uint32_t num_outputs;
    // truncated to 8
    uint64_t output_masks[8];

    ReaperHeaderEnd end_section;

    /* vst3 only */
    Vst3PayloadWrapper vst3_wrapper;

    uint32_t reaper_header_size;
    uint32_t vst3_header_size;
    bool is_vst2;
    bool is_vst3;

    str plugin_state;

    /* vst3 only */
    str controller_state;

    // TODO: parse data if needed
    str reaper_footer;

} ReaperHeaderData;

// compare last 4 bytes -> flags & 0xFFFF =
#define VST2_FLAG 0x0000
#define VST3_FLAG 0xFFFF

ReaperHeaderData parse_reaper_header(str vstState)
{
    ReaperHeaderData header = {};

    if (DEBUG) str_printc("Parsing vststate of len %", fmt_n(vstState.len));

    const char* stream = vstState.chars;
    memcpy(&header.start_section, stream, sizeof(header.start_section));
    stream += sizeof(header.start_section);

    str_printc("StartSection: % - %", fmt_n(header.start_section.vst_id),
               fmt_n(header.start_section.magic));

    // str_printc("%", fmt_s(str_sub(vstState, 0, 16)));

    memcpy(&header.num_inputs, stream, sizeof(header.num_inputs));

    ASSERT(header.num_inputs <= 128, "Loading inputs invalid!");
    stream += sizeof(header.num_inputs);
    // TODO: just skip masks for now we don't need them
    stream += sizeof(header.input_masks[0]) * header.num_inputs;

    memcpy(&header.num_outputs, stream, sizeof(header.num_outputs));
    ASSERT(header.num_outputs <= 128, "Loading inputs invalid!");

    stream += sizeof(header.num_outputs);
    // TODO: just skip masks for now we don't need them
    stream += sizeof(header.output_masks[0]) * header.num_outputs;

    memcpy(&header.end_section, stream, sizeof(header.end_section));
    stream += sizeof(header.end_section);

    // convenience infos
    header.reaper_header_size = stream - vstState.chars;
    header.is_vst2 = (header.end_section.flags_2 & 0xFFFF) == VST2_FLAG;
    header.is_vst3 = (header.end_section.flags_2 & 0xFFFF) == VST3_FLAG;

    if (header.is_vst2)
    {
        header.plugin_state =
            (str){.chars = stream, .len = header.end_section.data_size};

        // N/A in vst2
        header.vst3_header_size = 0;
        header.controller_state = (str){};
    }
    else if (header.is_vst3)
    {
        memcpy(&header.vst3_wrapper, stream, sizeof(header.vst3_wrapper));
        stream += sizeof(header.vst3_wrapper);
        header.vst3_header_size = sizeof(header.vst3_header_size);

        header.plugin_state = (str){
            .chars = stream, .len = header.vst3_wrapper.component_state_size};
        stream += header.vst3_wrapper.component_state_size;

        uint64_t len = header.end_section.data_size - header.vst3_header_size -
                       header.plugin_state.len;
        header.controller_state = (str){.chars = stream, .len = len};
    }
    else
    {
        str_printc("[WARN] Did find neither vst2 nor vst3 flag. NO HANDLING "
                   "IMPLEMENTED");
    }

    return header;
}

int main(int argc, char** argv)
{
    init_program(PAGES(2 * 1024), PAGES(3 * 512), PAGES(0));
    ProgramArgs args = read_args(argc, argv);

    if (not(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    StrPoolOptions readOpt = {.pool_idx = POOL_DISPLAY};

    Timer timer = {};
    timer_start(&timer);

    str content = file_read_all(args.source_file, readOpt);

    float readingFile = timer_elapsed_ms(&timer);

    ReaperHeaderData header = parse_reaper_header(content);
    str_printc("Header Data: % :: % :: vst3=% :: % in % out :: DataSize %  ",
               fmt_n(header.start_section.vst_id),
               fmt_n(header.start_section.magic), fmt_b(header.is_vst3),
               fmt_n(header.num_inputs), fmt_n(header.num_outputs),
               fmt_n(header.end_section.data_size));
    str_printc("Vst3 wrapper size % :: Vst3 Processor state size % :: "
               "Controller state %",
               fmt_n(header.vst3_header_size), fmt_n(header.plugin_state.len),
               fmt_n(header.controller_state.len));

    // str_print(str_sub(header.plugin_state, 0, 128));
    str_printc("------------------");

    print_ni_base(header.plugin_state);

    float readingHeader = timer_elapsed_ms(&timer);
    float progTime = timer_ms_since_start(&timer);

    str_printc("| Prog: % ms | LoadFile: % ms | Decoding plugin state: % ms | "
               "File: % KB",
               fmt_f(progTime, 3), fmt_f(readingFile, 3),
               fmt_f(readingHeader, 3), fmt_n(content.len / 1024));
    return 0;
}
