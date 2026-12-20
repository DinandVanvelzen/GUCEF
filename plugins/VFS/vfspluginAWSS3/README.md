# vfspluginAWSS3

gucefVFS archive types for AWS S3 storage.

## Main classes

`CS3Archive`, `CS3BucketArchive`, `CAwsS3Global`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, aws-cpp-sdk-core, aws-cpp-sdk-s3, pluginglueAWSSDK.
- Loaded at run time through the plugin system by the application that wants it.
