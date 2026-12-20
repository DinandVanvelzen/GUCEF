# gucefPUBSUB

Publish and subscribe messaging with a uniform client, topic and message interface; the backends are plugins (`plugins/PUBSUB`). Includes bookmarks, journals, message serialization and routing of flows between sides.

## Main classes

`CPubSubClient`, `CPubSubClientTopic`, `CIPubSubMsg`, `CPubSubClientFeatures`; `CPubSubFlowRouter`; `CPubSubMsgBinarySerializer`; `CIPubSubBookmarkPersistence`; `CIPubSubJournal`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefVFS, gucefWEB.
- Used by: ProcessMetrics, PubSubStorageTool, pubsub2pubsub, pubsub2storage, pubsubpluginAWSSNS, pubsubpluginAWSSQS, pubsubpluginFIX, pubsubpluginKAFKA and 6 more; also the test application(s) gucefPUBSUB_TestApp.
