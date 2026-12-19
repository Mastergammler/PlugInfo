

```
┌─────────────────────────────────────────────────────────┐
│ 1. REAPER Header (Variable length: 28 + (in + out) * 8) │
│    - uint32_t plugin_id                                 │
│    - uint32_t magic (0xfeed5eee)                        │
│    - uint32_t num_inputs                                │
│    - uint64_t input_masks[num_inputs]                   │
│    - uint32_t num_outputs                               │
│    - uint64_t output_masks[num_outputs]                 │
│    - uint32_t data_size                                 │
│    - uint32_t flags1                                    │
│    - uint32_t flags2 (low 16 bits: 0x0000=VST2, 0xFFFF=VST3)
├─────────────────────────────────────────────────────────┤
│ 2. Payload (data_size bytes)                            │
│    ├── If VST2:                                         │
│    │     - Raw plugin data (data_size bytes)            │
│    └── If VST3:                                         │
│          - uint32_t component_state_size                │
│          - uint32_t wrapper_version (1)                 │
│          - Processor state (component_state_size bytes) │
│          - Controller state (remaining payload bytes)   │
├─────────────────────────────────────────────────────────┤
│ 3. REAPER Footer (Remaining bytes until buf_len)        │
│    - Preset name & REAPER FX wrapper flags              │
└─────────────────────────────────────────────────────────┘
```

