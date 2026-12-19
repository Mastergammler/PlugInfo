#include <string/module.h>

// sizeof includes null terminator
#define LITLEN(strLit) ((sizeof strLit) - 1)
#define not(expr) !(expr)
#define flip(boolvar) boolvar = !boolvar
#define mark(boolvar)                                                          \
    if (!boolvar) boolvar = true
// TODO: better name
#define consume_val(boolvar)                                                   \
    boolvar ? 1 : 0;                                                           \
    boolvar = false;
#define reset(boolvar) boolvar ? !(boolvar = false) : false

#define STR_STATIC(literal)                                                    \
    (str)                                                                      \
    {                                                                          \
        .len = LITLEN(literal), .chars = literal, .is_static = true,           \
        .null_terminated = true                                                \
    }

// TODO: MGLIBC FN
static str unwrap_str(str org, char c)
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

static str fromc(const char* cStr, uint32_t len)
{
    return (str){.chars = cStr, .len = len};
}
