# pubsub2storage

Service that moves messages between pubsub topics and storage in both directions, with a REST API.

## Main classes

`PubSub2Storage`, `CStorageChannel`, `CPubSubClientChannel`.

## Dependencies and users

- Built as: executable.
- Depends on: gucefPUBSUB, gucefWEB, gucefVFS, gucefCOM, gucefCOMCORE, gucefCORE, gucefMT.
- Used by: a program run on its own.
