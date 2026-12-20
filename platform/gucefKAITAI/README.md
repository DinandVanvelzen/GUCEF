# gucefKAITAI

An implementation of the Kaitai Struct schema format as a data store codec: schemas describe binary formats and the data is read into data nodes.

## Main classes

`CKaitaiDStoreCodec`, `CKaitaiDataDrivenDStoreCodec`; `CKaitaiSchemaRegistry`, `CKaitaiSchema` and its field classes; `CKaitaiReader`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS.
- Used by: GucefArchiver, PubSubStorageTool; also the test application(s) gucefKAITAI_TestApp.
