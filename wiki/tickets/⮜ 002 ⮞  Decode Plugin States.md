#ticket/done

## Todo
- [x] Parsing state section
- [x] Write plugin states to file
    - [x] Write each one to file
    - [x] Trim while writing (trimming Whitespace etc)
- [x] Write a simple [[base64]] decoder
    - [x] For intergrating with my memory model
- [x] Decode Reaper header
    - [x] Read out reaper header (for getting len)
    - [x] Deterimen [[base64]] section
- [x] Decode [[base64]]
    - [x] Print out base64 decoded section
    - [x] Decode base64 plugin states right away
- [x] Getting to plugin payload
    - [x] Handling VST2
    - [x] Handling VST3

## Doc

- Dunno yet, if I can decode the VST internal as one or three blocks
    -> It's three blocks each decoded as base64
    -> And this is what I might need to handle

=> [[Reaper VST state header]]
