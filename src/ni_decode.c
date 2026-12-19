#include "internal.h"

#pragma pack(push, 1)

// NOTE: The size doesn't count towards the content len
// but the rest of the struct does
typedef struct
{
    uint32_t size;
    uint32_t pad;
    uint32_t sub_version;
    char magic[4];
    uint32_t version;
    uint32_t flags;
    uint8_t guid[16];
} NiContainer;

typedef struct
{
    uint32_t size;
    uint32_t pad;
    char tag[4];
    uint32_t type_id;
} NiTag;

typedef struct
{
    NiTag tag;
    uint32_t version;
} NiTagExt;

#pragma pack(pop)

str print_guid(NiContainer header)
{
    return str_formatc("%%%%-%%-%%-%%-%%%%%%",
                       // should format hex
                       fmt_n(header.guid[0], pxH), fmt_n(header.guid[1], pxH),
                       fmt_n(header.guid[2], pxH), fmt_n(header.guid[3], pxH),
                       fmt_n(header.guid[4], pxH), fmt_n(header.guid[5], pxH),
                       fmt_n(header.guid[6], pxH), fmt_n(header.guid[7], pxH),
                       fmt_n(header.guid[8], pxH), fmt_n(header.guid[9], pxH),
                       fmt_n(header.guid[10], pxH), fmt_n(header.guid[11], pxH),
                       fmt_n(header.guid[12], pxH), fmt_n(header.guid[13], pxH),
                       fmt_n(header.guid[14], pxH),
                       fmt_n(header.guid[15], pxH));
}

str get_type_name(unsigned char typeId)
{
    switch (typeId)
    {
        // Data metadata?
        case 0x01: return STR_STATIC("Data / Leaf Payload");
        // e - engine - IntegerID + UTF-16LE string
        case 0x65: return STR_STATIC("Engine / Authoring App");
        // j - Version/Flags - container version and compatibilty flags
        case 0x6A: return STR_STATIC("Header / Compatibility Flags");
        // l - language -  Sound Info / strings / structured fields
        // -> Includes instrument name author vendor categories etc
        case 0x6C: return STR_STATIC("Library / NKS Sound Info");
        // s - serialized
        case 0x73: return STR_STATIC("Serialized State Blob");
        // t - target
        case 0x74: return STR_STATIC("Target / Engine Container");
        // u - unit - Recursive DSIN tree
        case 0x75: return STR_STATIC("Unit / Preset Container");
        // v - version
        case 0x76: return STR_STATIC("Version / Wrapper Envelope");
        // y -
        case 0x79: return STR_STATIC("Controller Assignments");

        default:
        {
            str_printc("[TypeId] Unknown: %", fmt_n(typeId, .mode = pxH));
            return STR_STATIC("Unknown type!");
        }
    }
}

void print_ni_base(str niPluginState)
{
    const char* stream = niPluginState.chars;
    const char* eos = niPluginState.chars + niPluginState.len;

    NiContainer header = {};
    memcpy(&header, stream, sizeof(NiContainer));
    stream += sizeof(NiContainer);

    str_printc("Start: % - %", fmt_p(niPluginState.chars), fmt_p(stream));

    str magic = fromc(header.magic, 4);
    str guid = print_guid(header);
    int indent = 4;

    str_printc("[ % | % ] Ver %.% :: % :: %", fmt_s(magic), fmt_n(header.size),
               fmt_n(header.version), fmt_n(header.sub_version),
               fmt_n(header.flags, pxB), fmt_s(guid));

    StrPoolOptions opt = {.pool_idx = POOL_DEFAULT};
    str tab = str_repeat(opt, str_static(" "), indent);

    int maxIter = 10;
    int i = 0;

    while (i++ < maxIter)
    {
        str_pool_reset(opt);

        NiTag tag = {};
        NiContainer c = {};
        memcpy(&tag, stream, sizeof(NiTag));
        memcpy(&c, stream, sizeof(NiContainer));

        if (strncmp(tag.tag, "DSIN", 4) == 0)
        {
            str_printc("%[ % | % ] %", fmt_s(tab), fmt_s(fromc(tag.tag, 4)),
                       fmt_n(tag.size), fmt_s(get_type_name(tag.type_id)));
            stream += sizeof(NiTag);

            if (tag.type_id == 1)
            {
                stream += 4 * 3;
            }
            else
            {
                stream += 4;
                indent += 4;
                tab = str_repeat(opt, str_static(" "), indent);
            }
        }
        else if (strncmp(c.magic, "hsin", 4) == 0)
        {
            str magic = fromc(c.magic, 4);
            str guid = print_guid(c);

            str_printc("%[ % | % ] Ver %.% :: % :: %", fmt_s(tab), fmt_s(magic),
                       fmt_n(c.size), fmt_n(c.version), fmt_n(c.sub_version),
                       fmt_n(c.flags, pxB), fmt_s(guid));
            stream += sizeof(NiContainer);

            indent += 4;
            tab = str_repeat(opt, str_static(" "), indent);
        }
        else
        {
            str_printc("Error neither hsin nor DSIN found");
            break;
        }
    }
}
