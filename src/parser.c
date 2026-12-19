#include "internal.h"

// TODO: for more precision I could handle open and closed but it's not needed
// 99% of the time
// the only edge cases would be FXCHAINS printed onto a media item or smth

const str TRACK_MAGIC = STR_STATIC("<TRACK");
const str VST_MAGIC = STR_STATIC("<VST");
const str TRACK_NAME_ID = STR_STATIC("NAME");
const str SECTION_TERM = STR_STATIC(">");

void part_start(Part* part, int curPos)
{
    part->inside = true;
    part->header_started = true;
    part->beginning.start_pos = curPos - part->matcher.text.len;
}

void part_reset(Part* part)
{
    part->beginning = (SectionLen){};
    part->header_found = false;
    part->inside = false;
    part->header_started = false;
    part->header_text = (str){};
    part->text = (str){};
}

char peek(str content, int curPos)
{
    int peekPos = curPos + 1;
    if (peekPos >= content.len) return 0;

    return content.chars[peekPos];
}

void part_finalize_header(Part* part, int curPos, str content)
{
    part->header_found = true;
    part->header_started = false;

    int extraLen = part->beginning.len = (curPos - part->beginning.start_pos);
    // in case we stopped at a CR when we have CRLF
    part->beginning.line_ending_len = peek(content, curPos) == '\n' ? 2 : 1;

    // matching text + space
    // this removes the text of the matcher
    // STFO: Why +2 ?????? -> Because of the extra CR??
    // -> I still have no clue why the +2 works
    // -> It's not CR, becaues it moves the beginning!
    int startOffset = part->matcher.text.len + 2;

    part->header_text =
        (str){.chars = &content.chars[part->beginning.start_pos + startOffset],
              .len = part->beginning.len - startOffset,
              .is_slice = true};
}

void part_close_text(Part* part, int curPos, str content)
{
    int len = curPos - part->beginning.start_pos;
    part->text = (str){.chars = &content.chars[part->beginning.start_pos],
                       .len = len,
                       .is_slice = true};
}

void part_close_header(Part* part, int pos, str source)
{
    if (part->header_started && not(part->header_found))
    {
        part_finalize_header(part, pos, source);
        debug_print_header(*part);
    }
}

str parse_vst_state(Part vst)
{
    const char* newBeginning =
        vst.text.chars + vst.beginning.len + vst.beginning.line_ending_len;
    int newLen =
        vst.text.len - vst.beginning.len - vst.beginning.line_ending_len;
    return (str){.chars = newBeginning, .len = newLen, .is_slice = true};
}

PluginMeta parse_header(str org)
{
    PluginMeta meta = {6};

    str* first = &meta.name;
    int metaIdx = 0;

    char splitSep = ' ';
    char unifyChar = '"';

    int startIdx = 0;
    bool withinQuotes = false;
    bool currentlyQuoted = false;

    str trimmed = str_trim(org);
    for (int i = 0; i < trimmed.len; i++)
    {
        char c = trimmed.chars[i];
        if (c == unifyChar)
        {
            flip(withinQuotes);
            mark(currentlyQuoted);
        }
        if (withinQuotes) continue;

        if (c == splitSep)
        {
            int offset = consume_val(currentlyQuoted);
            first[metaIdx++] = str_sub(trimmed, startIdx + offset, i - offset);
            startIdx = i + 1;

            if (metaIdx >= meta.meta_count) break;
        }
    }

    return meta;
}

// NOTE: File may contains CR, so this has to be taken into account!
// - this show up especially when printing something and then something
// wired is happening (beacuse it overprints previous chars)
VstResult parse_vsts(str content)
{
    ContextPos ctx = {};
    VstResult res = {.content = content};
    ctx.track.matcher = matcher_init(TRACK_MAGIC);
    ctx.vst.matcher = matcher_init(VST_MAGIC);
    ctx.vst.term = matcher_init(SECTION_TERM);
    ctx.track_name.matcher = matcher_init(TRACK_NAME_ID);

    bool eol = false;

    for (int i = 0; i < content.len; i++)
    {
        char curC = content.chars[i];
        eol = curC == '\n' || curC == '\r';

        if (matcher_check(&ctx.track.matcher, curC))
        {
            part_reset(&ctx.track);
            part_reset(&ctx.track_name);
            part_reset(&ctx.vst);

            part_start(&ctx.track, i);
        }

        if (ctx.track.inside)
        {
            if (matcher_check(&ctx.track_name.matcher, curC))
            {
                part_start(&ctx.track_name, i);
            }
            if (matcher_check(&ctx.vst.matcher, curC))
            {
                part_reset(&ctx.vst);
                part_start(&ctx.vst, i);
            }
        }

        if (ctx.vst.inside)
        {
            // NOTE: the header section can have a > inside of it, which
            // would lead to early termination if we don't check it
            // But the encoded data section doesn't seem to have this symbol
            // anywhere, so once we're over it, it's fine
            if (ctx.vst.header_found && matcher_check(&ctx.vst.term, curC))
            {
                part_close_text(&ctx.vst, i, content);
                VstData curVst = {
                    .track_name = unwrap_str(ctx.track_name.header_text, '"'),
                    .vst_header = ctx.vst.header_text,
                    .vst_all = ctx.vst.text,
                    .base64_state = parse_vst_state(ctx.vst),
                    .meta = parse_header(ctx.vst.header_text)};
                arr_append(res.vsts, curVst);
                part_reset(&ctx.vst);

                debug_print_vst(curVst);
            }
        }

        if (eol)
        {
            part_close_header(&ctx.track, i, content);
            part_close_header(&ctx.track_name, i, content);
            part_close_header(&ctx.vst, i, content);
        }

        // reset states
        eol = false;
    }

    return res;
}
