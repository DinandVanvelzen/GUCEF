# codecspluginMONOCYPHER

gucefCORE codec plugin with Monocypher: authenticated encryption (ChaCha20-Poly1305 and XChaCha20-Poly1305), X25519 key agreement, Ed25519 signatures, hashing and Argon2 key derivation.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, monocypher.
- Loaded at run time through the plugin system by the application that wants it.
