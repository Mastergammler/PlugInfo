#include "internal.h"

#define STR_STATIC(literal)                                                    \
    {.len = LITLEN(literal),                                                   \
     .chars = literal,                                                         \
     .is_static = true,                                                        \
     .null_terminated = true}

// TODO: for more precision I could handle open and closed but it's not needed
// 99% of the time
// the only edge cases would be FXCHAINS printed onto a media item or smth

const str TRACK_MAGIC = STR_STATIC("<TRACK");
const str VST_MAGIC = STR_STATIC("<VST");
const str TRACK_NAME_ID = STR_STATIC("NAME");
// FIXME: not a good terminator ...
const str SECTION_TERM = STR_STATIC(">");

// NOTE: Empty name = "", Names with spaces are also within " "
// - from ' '....NL
// MAIN SEMANTIC TOKENS: <,>,' ',NL,"

Matcher matcher_init(str matchText)
{
    return (Matcher){.text = matchText};
}

void matcher_reset(Matcher* matcher)
{
    matcher->match_pos = 0;
}

bool matcher_check(Matcher* matcher, char c)
{
    ASSERT(matcher->match_pos < matcher->text.len,
           "Matcher pos out of bounds!");

    if (matcher->text.chars[matcher->match_pos] != c) matcher_reset(matcher);

    // NOTE: We might just have reset the matcher, because the previous match
    // char was not correct, but the first char might be a match again
    // that's why we're doing it this way
    if (matcher->text.chars[matcher->match_pos] == c) matcher->match_pos++;
    if (matcher->match_pos == matcher->text.len)
    {
        matcher_reset(matcher);
        return true;
    }

    return false;
}

void part_start(Part* part, int curPos)
{
    part->inside = true;
    part->header_started = true;
    part->beginning.start_pos = curPos - part->matcher.text.len;
}

void part_reset(Part* part)
{
    part->beginning = (Substr){};
    part->header_found = false;
    part->inside = false;
    part->header_started = false;
    part->header_text = (str){};
    part->text = (str){};
}

void part_finalize_header(Part* part, int curPos, str content)
{
    part->header_found = true;
    part->header_started = false;
    part->beginning.len = curPos - part->beginning.start_pos;

    // matching text + space
    // this removes the text of the matcher
    // STFO: Why +2 ?????? -> Because of the extra CR??
    int startOffset = part->matcher.text.len + 2;

    part->header_text =
        (str){.chars = &content.chars[part->beginning.start_pos + startOffset],
              .len = part->beginning.len - startOffset,
              .is_slice = true};
}

void part_finalize(Part* part, int curPos, str content)
{
    int len = curPos - part->beginning.start_pos;
    part->text = (str){.chars = &content.chars[part->beginning.start_pos],
                       .len = len,
                       .is_slice = true};
}

void part_print(Part* part, int pos, str source)
{
    if (part->header_started && not(part->header_found))
    {
        part_finalize_header(part, pos, source);
        // str_print(part->header_text);
    }
}

str unwrap_str(str org, char c)
{
    int firstIdx = 0;
    int lastIdxEx = org.len;

    bool first = true;

    for (int i = 0; i < org.len; i++)
    {
        if (org.chars[i] == c)
        {
            if (reset(first))
            {
                firstIdx = i + 1;
            }
            else
            {
                lastIdxEx = i;
            }
        }
    }

    return str_sub(org, firstIdx, lastIdxEx);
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

// FIXME: CR issue, making wired print stuff!!
void print_tracks(str content)
{
    ContextPos ctx = {};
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
                part_finalize(&ctx.vst, i, content);
                VstData curVst = {
                    .track_name = unwrap_str(ctx.track_name.header_text, '"'),
                    .vst_header = ctx.vst.header_text,
                    .vst_all = ctx.vst.text,
                    .meta = parse_header(ctx.vst.header_text)};
                arr_append(ctx.vsts, curVst);

                if (DEBUG)
                    str_printc(
                        "Vst '%' \n   % ...\n   ...%", fmt_s(curVst.track_name),
                        fmt_s(str_sub(ctx.vst.text, 0, 64)),
                        fmt_s(str_sub(ctx.vst.text, ctx.vst.text.len - 64,
                                      ctx.vst.text.len)));

                part_reset(&ctx.vst);
            }
        }

        if (eol)
        {
            part_print(&ctx.track, i, content);
            part_print(&ctx.track_name, i, content);
            part_print(&ctx.vst, i, content);
        }

        // reset states
        eol = false;
    }

    for (int i = 0; i < arr_len(ctx.vsts); i++)
    {
        VstData vst = ctx.vsts[i];

        str_printc("% :: % { % }\n  % '%' % '%'", fmt_s(vst.track_name),
                   fmt_s(vst.meta.name), fmt_s(vst.meta.dll),
                   fmt_s(vst.meta.routing_flags), fmt_s(vst.meta.reaper_preset),
                   fmt_s(vst.meta.plugin_id), fmt_s(vst.meta.tags));
    }
}
