# pluginglueAWSSDK

Shared code of the plugins that use the AWS SDK: SDK start and shutdown, client configuration and credential providers.

## Main classes

`CAwsSdkGlobal`, `CClientConfiguration`, `CCredentialsProviderAdapter`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, aws-cpp-sdk-core.
- Used by: pubsubpluginAWSSNS, pubsubpluginAWSSQS, vfspluginAWSS3.
