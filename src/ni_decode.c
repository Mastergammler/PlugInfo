#include "internal.h"

#pragma pack(push, 1)

typedef struct
{
    uint32_t version;
    /* size includes this header! */
    uint32_t data_size;
    /* reserved? */
    uint32_t type_id;
    /* sub version */
    uint32_t sub_version;
    char magic[4];
    uint32_t header_flags;
    uint8_t guid[16];

    /* reserved or padding?? ? */
    uint32_t unkn_3;
} NiRootHeader;

typedef struct
{
    uint64_t chunk_size;
    char tag[4];
    uint32_t type_id;
    uint32_t version;
} NiTag;

#pragma pack(pop)

str print_guid(NiRootHeader header)
{
    return str_formatc("%%%%-%%-%%-%%-%%%%%%",
                       // should format hex
                       fmt_n(header.guid[0], pxD), fmt_n(header.guid[1], pxD),
                       fmt_n(header.guid[2], pxD), fmt_n(header.guid[3], pxD),
                       fmt_n(header.guid[4], pxD), fmt_n(header.guid[5], pxD),
                       fmt_n(header.guid[6], pxD), fmt_n(header.guid[7], pxD),
                       fmt_n(header.guid[8], pxD), fmt_n(header.guid[9], pxD),
                       fmt_n(header.guid[10], pxD), fmt_n(header.guid[11], pxD),
                       fmt_n(header.guid[12], pxD), fmt_n(header.guid[13], pxD),
                       fmt_n(header.guid[14], pxD),
                       fmt_n(header.guid[15], pxD));
}

void print_ni_base(str niPluginState)
{
    const char* stream = niPluginState.chars;

    NiRootHeader header = {};
    memcpy(&header, stream, sizeof(NiRootHeader));
    stream += sizeof(NiRootHeader);

    NiTag firstTag = {};
    memcpy(&firstTag, stream, sizeof(NiTag));
    stream += sizeof(NiTag);

    str magic = fromc(header.magic, 4);
    str guid = print_guid(header);

    str_printc("Len % :: Version % :: % :: %", fmt_n(header.data_size),
               fmt_n(header.version), fmt_s(magic), fmt_s(guid));

    str_printc("TypeId? % ::  SubVersion % :: Flags %", fmt_n(header.type_id),
               fmt_n(header.sub_version), fmt_n(header.header_flags, pxB));

    str_printc("[%] :: v% ::  % B :: TypeId %", fmt_s(fromc(firstTag.tag, 4)),
               fmt_n(firstTag.version), fmt_n(firstTag.chunk_size),
               fmt_n(firstTag.type_id));
}
