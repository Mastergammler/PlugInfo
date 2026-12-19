#include "internal.h"

/**
 * ASCII - Base64 6-bit value mapping
 * -1 means invalid character
 *
 * Used for B64 Alphabet Character lookup
 */
static const int8_t B64_TABLE[128] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, 62, -1, -1, -1, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60,
    61, -1, -1, -1, -1, -1, -1, -1, 0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10,
    11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1,
    -1, -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42,
    43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1,
};

/**
 * Base64 decoding
 * How base64 works:
 * - groups 3 characters together into a chunk (of 24 bit)
 * - silecs the chunk into 4 groups of 6 bit
 * - looks up the Base64 alphabet value for each slice
 * - adds this value to the output stream as 8 bit character
 *
 * Decodes the input & automatically ignores whitespace (including LF)
 */
str base64_decode(str input)
{
    // calculate len, every 4 encoded bytes, we get 3 decoded bytes
    size_t decLen = (input.len / 4) * 3;

    // TODO: See if i can just reset this, or if that leads to trouble
    // -> Where should the new string live?
    arena_reset(&Prog.dyn_mem);
    uint8_t* decOut = arena_use(&Prog.dyn_mem, decLen);
    str decStr = {.chars = (char*)decOut};

    uint32_t chunkBuffer = 0;
    int bitsCollected = 0;
    size_t writeIdx = 0;

    for (size_t i = 0; i < input.len; i++)
    {
        unsigned char c = (unsigned char)input.chars[i];

        // Skip whitespace (spaces, \n, \r, \t)
        if (isspace(c)) continue;
        // Padding character - meaning we reached the end
        if (c == '=') break;

        // Abort when whe find invalid characters
        if (c >= 128 || B64_TABLE[c] == -1)
        {
            // CASE Invalid characters
            return decStr;
        }

        // accumulate 6 bit slices
        chunkBuffer = (chunkBuffer << 6) | B64_TABLE[c];
        bitsCollected += 6;

        // Extract complete bytes
        if (bitsCollected >= 8)
        {
            bitsCollected -= 8;
            decOut[writeIdx++] =
                (uint8_t)((chunkBuffer >> bitsCollected) & 0xFF);
        }
    }

    decStr.len = decLen;
    return decStr;
}
