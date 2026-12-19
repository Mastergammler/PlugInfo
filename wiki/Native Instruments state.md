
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
```
ALl tags have: DSIN + TypeId => But some also have Version + Size
-> Maybe DSIN doesn't ..
DSIN|vers // TAG then follows data without size
DSIN|unit|size //
```


*Thoughts*
- hsin definetly has a size + version in front of it
- DSIN might also have a size in front of it, but not quite sure
    -> It could also be a secondary size for hsin, but WHY?
    => I suppose it makes more sense, that it would belong to DSIN

`DSIN[01]` - Alawys seems to have length 24?!
```
18 00 00 00  00 00 00 00  - len + 4
44 53 49 4E  01 00 00 00 - 8 
01 00 00 00 01 00 00 00 01 00 00 00 - 12
```
-> The question is, are these zero bytes at the start part of it?
-> And if so, why? Or is it a u64 for the size before, but then the len wouldn't
   match anymore, so it seems unlikely
   

**Decoding tag names**
`hsin` - Native Instruments Sound Header
`dsin` - Native Instruments Sound Data
`4kin` - Native Instruments Kontkat 4 (+)

`dsin|s` - Has 1 extra byte, after its inner `dsin|1` block presumably for 
           communicating compressed vs uncompressed data
           -> And then the serialization data starts

[[Piano example sound]]

## Parser overview

Usually you would read `4x4 Bytes`
-> Because its either
```c
u32 size;
u32 pad;
char magic[4]
u32 type;
```

or 

```c
u32 size;
u32 pad;
u32 ver;
char magic[4];
```

=> Depending if another *hsin* or *dsin* container starts

> I'm currently not sure, if there is any indication, if a new container starts
> But it should work something like this

<< Special cases >>
*DSINs* always has one extra byte as first data byte










