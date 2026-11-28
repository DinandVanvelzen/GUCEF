/*
 *  gucefAUTH: GUCEF module providing player and service authentication through external identity providers
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_AUTH_CAUTHCRYPTO_H
#define GUCEF_AUTH_CAUTHCRYPTO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_AUTH_MACROS_H
#include "gucefAUTH_macros.h"
#define GUCEF_AUTH_MACROS_H
#endif /* GUCEF_AUTH_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The few cryptographic operations the module needs, on top of the codec registry of gucefCORE: hashing, hex, random
 *  bytes, AEAD with the "xchacha20-poly1305" codec and the verification of "ed25519" signatures. The AEAD and the
 *  signature codec come from codecspluginMONOCYPHER (or another provider of the same types); without them the
 *  operations that need them report false.
 */
class GUCEF_AUTH_EXPORT_CPP CAuthCrypto
{
    public:

    static const UInt32 KeySize = 32;               /**< AEAD key, Ed25519 public key */
    static const UInt32 NonceSize = 24;             /**< XChaCha20-Poly1305 */
    static const UInt32 TagSize = 16;
    static const UInt32 DigestSize = 32;            /**< SHA-256 */
    static const UInt32 SignatureSize = 64;         /**< Ed25519 */

    static const CORE::CString AeadCipher;          /**< "xchacha20-poly1305" */
    static const CORE::CString SignatureType;       /**< "ed25519" */
    static const CORE::CString PassphraseKdf;       /**< "argon2id", the KeyDerivationCodec of DeriveKeyFromPassphrase() */

    /** Random bytes from the operating system; false when it has none */
    static bool RandomBytes( void* buffer, UInt32 size );

    static void Sha256( const void* data, UInt32 size, UInt8* digest );

    /** SHA-256 as 64 lower case hex digits */
    static CORE::CString Sha256Hex( const void* data, UInt32 size );

    static CORE::CString ToHex( const void* data, UInt32 size );

    /** Decodes hex of upper or lower case digits, an even number of them; false for anything else */
    static bool FromHex( const CORE::CString& hex, CORE::CDynamicBuffer& output );

    /** Decodes exactly expectedSize bytes of hex */
    static bool FromHexFixed( const CORE::CString& hex, UInt8* output, UInt32 expectedSize );

    /** Compares in time that does not depend on where the data differs */
    static bool ConstantTimeEquals( const void* a, const void* b, UInt32 size );

    /** Overwrites memory in a way the compiler does not remove */
    static void Wipe( void* memory, UInt32 size );

    static bool IsAeadAvailable( void );

    /**
     *  Prepares the AEAD for one key: the instance seals and opens any number of messages under it with AeadSeal() and
     *  AeadOpen() below, without a lookup or an allocation per call once the output buffer has room. The key is handed to
     *  the codec as a linked (not copied) parameter; the codec instance keeps its own copy, which the "xchacha20-poly1305"
     *  instance of codecspluginMONOCYPHER wipes when it is destroyed (releasing the last reference of 'instance').
     *  One instance is used by one thread at a time. False without the codec or for a refused key, 'instance' is NULL then.
     */
    static bool CreateAead( const UInt8* key                       ,
                            CORE::CICodecInstancePtr& instance     );

    /**
     *  Puts the parameter "key" of KeySize bytes into 'params' as a link to 'key' (no copy is made): the parameters of
     *  CreateAead(). 'key' must outlive the use of 'params'
     */
    static void LinkKeyParameter( const UInt8* key, CORE::CValueList& params );

    /** AeadSeal() with an instance of CreateAead() */
    static bool AeadSeal( CORE::CICodecInstance& aead          ,
                          const UInt8* nonce                   ,
                          const void* aad                      ,
                          UInt32 aadSize                       ,
                          const void* plaintext                ,
                          UInt32 plaintextSize                 ,
                          CORE::CDynamicBuffer& output         );

    /** AeadOpen() with an instance of CreateAead() */
    static bool AeadOpen( CORE::CICodecInstance& aead          ,
                          const UInt8* nonce                   ,
                          const void* aad                      ,
                          UInt32 aadSize                       ,
                          const void* sealed                   ,
                          UInt32 sealedSize                    ,
                          CORE::CDynamicBuffer& output         );

    /**
     *  Encrypts and authenticates: appends the ciphertext followed by the tag to output. Makes an instance of the codec for
     *  this one message (CreateAead()): a caller that seals or opens many messages under one key makes its own instance
     */
    static bool AeadSeal( const UInt8* key                  ,
                          const UInt8* nonce                ,
                          const void* aad                   ,
                          UInt32 aadSize                    ,
                          const void* plaintext             ,
                          UInt32 plaintextSize              ,
                          CORE::CDynamicBuffer& output      );

    /** Checks the tag and appends the plaintext to output; false when the data is not authentic, nothing is appended then */
    static bool AeadOpen( const UInt8* key                  ,
                          const UInt8* nonce                ,
                          const void* aad                   ,
                          UInt32 aadSize                    ,
                          const void* sealed                ,
                          UInt32 sealedSize                 ,
                          CORE::CDynamicBuffer& output      );

    /** The size of what WrapKey() gives for a key of KeySize bytes: nonce, sealed key and tag */
    static const UInt32 WrappedKeySize = NonceSize + KeySize + TagSize;

    /**
     *  Wraps a key under a key encryption key: a fresh random nonce followed by the key sealed with AeadSeal() under that nonce,
     *  bound to 'aad' (the name of what the key is for, so that a wrap cannot be moved to another item). 'wrapped' receives
     *  nonce, ciphertext and tag: NonceSize + keySize + TagSize bytes. False without random bytes or the AEAD, 'wrapped' is
     *  empty then. Wrapping the same key twice gives different bytes.
     */
    static bool WrapKey( const UInt8* keyEncryptionKey    ,
                         const void* aad                  ,
                         UInt32 aadSize                   ,
                         const UInt8* key                 ,
                         UInt32 keySize                   ,
                         CORE::CDynamicBuffer& wrapped    );

    /**
     *  Opens what WrapKey() made into 'key' (keySize bytes). False when the wrap is not authentic under the key encryption key
     *  and 'aad', or does not hold a key of keySize bytes; 'key' is wiped then. Every copy of the key made on the way is wiped.
     */
    static bool UnwrapKey( const UInt8* keyEncryptionKey   ,
                           const void* aad                 ,
                           UInt32 aadSize                  ,
                           const void* wrapped             ,
                           UInt32 wrappedSize              ,
                           UInt8* key                      ,
                           UInt32 keySize                  );

    /** Whether the "argon2id" key derivation codec is there (codecspluginMONOCYPHER) */
    static bool IsPassphraseKdfAvailable( void );

    /**
     *  Derives outputSize bytes from a passphrase with Argon2id (RFC 9106) through the "argon2id" KeyDerivationCodec: the salt
     *  (at least 8 bytes), the memory in KiB (at least 8 per lane), the passes and the lanes (computed on one thread). The
     *  passphrase and every copy of it and of the result that passes through here are wiped. False when the codec is not there
     *  or refuses the parameters; the output is wiped then.
     */
    static bool DeriveKeyFromPassphrase( const void* passphrase   ,
                                         UInt32 passphraseSize    ,
                                         const UInt8* salt        ,
                                         UInt32 saltSize          ,
                                         UInt32 memoryInKiB       ,
                                         UInt32 passes            ,
                                         UInt32 lanes             ,
                                         UInt8* output            ,
                                         UInt32 outputSize        );

    static bool IsSignatureAvailable( void );

    /** Whether the RSA PKCS#1 v1.5 signature codecs are there (gucefCORE has them in software) */
    static bool IsRsaAvailable( void );

    /**
     *  Verifies an RSASSA-PKCS1-v1_5 signature as JWS uses it with the "rsa-pkcs1-sha256", "-sha384" or "-sha512" codec of
     *  the registry, picked by the JWS algorithm name RS256, RS384 or RS512. The public key is the big endian modulus and
     *  exponent. False for any other algorithm name, a key the codec refuses and a signature that does not match.
     */
    static bool VerifyRsaPkcs1( const CORE::CString& jwsAlgorithm  ,
                                const void* modulus                ,
                                UInt32 modulusSize                 ,
                                const void* exponent               ,
                                UInt32 exponentSize                ,
                                const void* message                ,
                                UInt32 messageSize                 ,
                                const void* signature              ,
                                UInt32 signatureSize               );

    /** Verifies an Ed25519 signature given as hex, with the public key as hex */
    static bool VerifySignature( const CORE::CString& publicKeyHex ,
                                 const void* message               ,
                                 UInt32 messageSize                ,
                                 const CORE::CString& signatureHex );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUTH_CAUTHCRYPTO_H ? */
