
$$ This is not correct yet, this is quite off a bit
$$ The header sizes etc are not quite how it works yet

```
┌─────────────────────────────────────────────────────────────────────────┐
│ 1. NI Root Header (32 bytes)                                            │
│    - uint32_t total_size      (Size of hsin payload: data_size - 8)     │
│    - uint32_t wrapper_version (Usually 1)                               │
│    - char     magic[4]        ("hsin" / little-endian "nish")           │
│    - uint32_t header_flags    (Usually 1)                               │
│    - uint8_t  guid[16]        (16-byte unique instance/sound GUID)      │
├─────────────────────────────────────────────────────────────────────────┤
│ 2. Sub-Chunk Stream (Sequential blocks until total_size is reached)     │
│    Each sub-chunk starts with a 12-byte header:                         │
│    - char     tag[4]          ("DSIN" or plugin-specific e.g. "4KIN")   │
│    - uint32_t chunk_size      (Byte length of this sub-chunk's body)    │
│    - uint32_t chunk_version   (Usually 1, 2, or 3)                      │
│    - uint8_t  body[chunk_size]                                          │
│                                                                         │
│    ├── "DSIN" (Data Sound Info — Universal NI Metadata Blocks)          │
│    │     ├── Wrapper DSIN: Contains nested "DSIN" sub-chunks            │
│    │     ├── String/Tag DSIN: UTF-16LE strings prefixed by uint32 len   │
│    │     │     (Plugin name, version, preset name, "\@color", etc.)     │
│    │     └── Settings DSIN: Engine flags, channel counts, XML/binary    │
│    │                                                                    │
│    └── "4KIN" (Kontakt 4+ Engine Data — Plugin-Specific)                │
│          ├── Nested "hsin" + "DSIN" sub-header                          │
│          └── Compressed/serialized Multi & Instrument (.nki) state      │
└─────────────────────────────────────────────────────────────────────────┘
```
