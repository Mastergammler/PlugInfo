#ticket/close

*Reading in the reaper file, getting the relevant XML-ish sections*
*Parsing them into a proper format (file positions?)*

## Todos
- [x] Get a good example
- [x] Reading Track + Name
- [x] Reading VST In it
- [x] Reading VST Metadata

## Description
- Start by reading out track infos
    -> And then getting the plugin data from it
    -> Probably makes sense to parse the reaper header as well? (Later?)
        // depending how easy it is to skip if i don't know the length etc
        // but maybe I don't need to do it yet
- Probably start with a [[on demand parser]], because it should be sufficent
    -> I don't think I need a tokenizer etc here
    
**Tokens etc**
- SPACE is a semantic token, a separator
    -> Everything that has spaces in it is "quoted"
