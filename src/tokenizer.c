#include "internal.h"

static char SYMBOL_TABLE[] = {
    [TOK_GT] = '>',  [TOK_LT] = '<',    [TOK_QUOTE] = '"',
    [TOK_NL] = '\n', [TOK_SPACE] = ' ', [TOK_TAB] = '\t'};

static TokenType TOKEN_TABLE[255] = {
    ['\n'] = TOK_NL,   ['>'] = TOK_GT,    ['<'] = TOK_LT,
    [' '] = TOK_SPACE, ['"'] = TOK_QUOTE, ['\t'] = TOK_TAB};

Tokenizer tok_init(str content)
{
    return (Tokenizer){.text = content};
}

TokenType peek_pos(Tokenizer* tok, int pos)
{
    int tokenPos = tok->pos + pos;
    if (tokenPos >= tok->text.len) return TOK_EOF;

    unsigned char cur = tok->text.chars[tokenPos];

    // WARN: the char has to be unsigned for this to not fail
    TokenType type = TOKEN_TABLE[cur];

    ASSERT(type >= 0 && type < TOK_count,
           "Type %i should be in range for char %c", type, cur);

    return type;
}

int tok_consume(Tokenizer* tok, int len)
{
    int lenClamped = len;
    if (tok->pos + len >= tok->text.len)
    {
        int overshoot = (tok->pos + len) - tok->text.len;
        lenClamped = len - overshoot;
    }

    tok->pos += lenClamped;
    return lenClamped;
}

Token tok_next(Tokenizer* tok)
{
    if (tok->pos >= tok->text.len) return (Token){.type = TOK_EOF};

    TokenType tt = peek_pos(tok, 0);
    // TODO: switch for inside " "

    // eat whitespace etc
    /*while ((tt = peek_next(tok)) == TOK_TAB || tt == TOK_SPACE)
    {
        tok_consume(tok, 1);
    }*/

    if (tt > TOK_NONE)
    {
        Token t = {
            .type = tt,
            {.len = 1, .chars = &tok->text.chars[tok->pos], .is_slice = true}};
        tok_consume(tok, 1);

        return t;
    }

    Token token = {.type = TOK_TEXT,
                   .text = {.len = 0,
                            .chars = &tok->text.chars[tok->pos],
                            .is_slice = true}};

    while (peek_pos(tok, 0) == TOK_NONE)
    {
        token.text.len++;
        tok_consume(tok, 1);
    }

    return token;
}
