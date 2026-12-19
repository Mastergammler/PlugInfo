#include "internal.h"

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
