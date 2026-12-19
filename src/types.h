#ifndef PLUGINFO_TYPES
#define PLUGINFO_TYPES

#include <string/module.h>

typedef struct
{
    bool valid;
    str source_file;
} ProgramArgs;

typedef enum
{
    TOK_NONE,
    TOK_GT,
    TOK_LT,
    TOK_QUOTE,
    TOK_NL,
    TOK_SPACE,
    TOK_TAB,
    TOK_TEXT,
    TOK_EOF,
    TOK_count
} TokenType;

typedef struct
{
    str text;
    int pos;

} Tokenizer;

typedef struct
{
    TokenType type;
    str text;
} Token;

// NOTE: not a perfect solution, might miss subsequent matches
// <TRACK <TR<TRACK -> On fail, test first letter again
typedef struct
{
    str text;
    int match_pos;
} Matcher;

typedef struct
{
    int start_pos;
    int len;
    int line_ending_len;
} SectionLen;

typedef struct
{
    bool inside;
    bool header_started;
    bool header_found;

    Matcher matcher;
    Matcher term;
    SectionLen beginning;

    str header_text;
    str text;
} Part;

typedef struct
{
    int meta_count;

    str name;
    str dll;
    str routing_flags;
    str reaper_preset;
    str plugin_id;
    str tags;

} PluginMeta;

typedef struct
{
    /*
     * matched name of the parent track around it
     * <TRACK ...
     *  NAME <the name>
     */
    str track_name;

    /* header line: content after <VST ... NL */
    str vst_header;

    /* complete block <VST ... > (excluding the '>') */
    str vst_all;

    /* vst_all minus header - base64 encoded data */
    str base64_state;

    PluginMeta meta;

} VstData;

typedef struct
{
    Part track;
    Part track_name;
    Part vst;

} ContextPos;

typedef struct
{
    str content;
    VstData* vsts;
} VstResult;

#endif
