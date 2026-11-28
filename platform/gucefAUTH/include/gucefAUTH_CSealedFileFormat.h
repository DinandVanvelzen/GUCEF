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

#ifndef GUCEF_AUTH_CSEALEDFILEFORMAT_H
#define GUCEF_AUTH_CSEALEDFILEFORMAT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  The format of a sealed file: data at rest under a key of the caller, encrypted and authenticated in segments with
 *  XChaCha20-Poly1305 (CAuthCrypto, the "xchacha20-poly1305" codec), so that a file of any size is written and read with
 *  one segment in memory. CSealedFileWriter writes it, CSealedFileReader reads it; this class holds what both share: the
 *  constants, the header and the derivation of the nonces, the associated data and the keys.
 *
 *  Layout (integers little endian):
 *
 *      header  magic "GUCEFSEF" (8), format version (2), flags (2, zero), segment size (4), file nonce prefix (16, random),
 *              key check (16), context size (2), context (0 to MaxContextSize bytes, in the clear), header tag (16)
 *      segment the plaintext of the segment sealed: ciphertext of the same size followed by its tag (16); every segment
 *              but the last holds exactly 'segment size' bytes of plaintext, the last one 0 to 'segment size' bytes
 *
 *  Keys: HKDF-SHA256 of the caller's 32 byte key, with the file nonce prefix as salt and the info "gucefAUTH sealed file v1",
 *  gives 64 bytes: the first 32 are the key of the file (the header tag and every segment), the next 16 the key check. The
 *  key check tells a wrong key from damage before anything is opened, and commits the file to its key.
 *
 *  Nonces: the 16 bytes of the file nonce prefix followed by the segment index as 8 bytes big endian; the header tag uses
 *  the index 0xFFFFFFFFFFFFFFFF, which no segment has. Associated data of a segment: the SHA-256 of the header bytes before
 *  the header tag (so the context, the segment size and the nonce prefix are bound to every segment), the segment index
 *  (8 bytes big endian) and a final flag (1 byte: 1 for the last segment, 0 otherwise). The header tag seals no plaintext
 *  and has the header bytes before it as associated data.
 *
 *  What that detects: a change of any byte (header, context or segment), a wrong key, segments in another order, a
 *  segment of another file (another nonce prefix and header digest), a file cut short (at a segment boundary the segment
 *  before becomes the last one and its final flag does not match; elsewhere its tag fails) and bytes appended (the last
 *  segment is no longer the last). A file of zero bytes has one last segment that is a tag only.
 *
 *  The context is associated data of the caller: what the file is (a format name, the digest of its content, an id),
 *  authenticated but not secret. The reader gives it back, and can be asked to compare it with what the caller expects.
 */
class GUCEF_AUTH_EXPORT_CPP CSealedFileFormat
{
    public:

    /** The outcome of an operation on a sealed file */
    enum EResult
    {
        RESULT_OK                   ,   /**< done */
        RESULT_INVALID_ARGUMENT     ,   /**< no key, a context that is too large, a segment size out of range, or a call in the wrong state */
        RESULT_NO_AEAD              ,   /**< the "xchacha20-poly1305" codec is not loaded (codecspluginMONOCYPHER) */
        RESULT_NO_RANDOM            ,   /**< the operating system gave no random bytes */
        RESULT_IO_ERROR             ,   /**< a read, write, sync, move or delete of the medium failed */
        RESULT_NOT_SEALED_FILE      ,   /**< the magic does not match: not a sealed file */
        RESULT_UNSUPPORTED_VERSION  ,   /**< a sealed file of a format version this code does not read */
        RESULT_WRONG_KEY            ,   /**< the key check does not match: another key, or the nonce prefix or key check was changed */
        RESULT_HEADER_DAMAGED       ,   /**< the header tag fails, or a field of the header is out of range */
        RESULT_SEGMENT_DAMAGED      ,   /**< a segment does not authenticate: changed, moved, of another file, or no longer the last one */
        RESULT_TRUNCATED            ,   /**< the data ends inside the header or before a whole segment tag */
        RESULT_CONTEXT_MISMATCH     ,   /**< the context of the file is not the one the caller expects */
        RESULT_DIGEST_MISMATCH          /**< the plaintext written does not have the SHA-256 the caller expects (CSealedFileWriter::ExpectPlaintextDigest()) */
    };

    static const UInt8 Magic[ 8 ];                      /**< "GUCEFSEF" */
    static const UInt16 FormatVersion = 1;
    static const UInt32 KeySize = 32;                   /**< the caller's key */
    static const UInt32 NoncePrefixSize = 16;
    static const UInt32 KeyCheckSize = 16;
    static const UInt32 TagSize = 16;
    static const UInt32 FixedHeaderSize = 50;           /**< the header before the context */
    static const UInt32 MaxContextSize = 4096;
    static const UInt32 DefaultSegmentSize = 1048576;   /**< 1 MiB */
    static const UInt32 MinSegmentSize = 16;            /**< small segments are for tests of the segment logic */
    static const UInt32 MaxSegmentSize = 16777216;      /**< 16 MiB: a header asking for more is damaged */
    static const UInt32 SegmentAadSize = 41;            /**< header digest (32), index (8), final flag (1) */

    /** A stable name of a result for logs: "OK", "SEGMENT_DAMAGED", ... */
    static const char* ResultToString( EResult result );

    /** The size of the whole header with a context of 'contextSize' bytes: FixedHeaderSize + contextSize + TagSize */
    static UInt32 GetHeaderSize( UInt32 contextSize );

    /**
     *  The size of a sealed file that holds 'plaintextSize' bytes in segments of 'segmentSize' bytes; GUCEF_UINT64MAX when
     *  that size does not fit in 64 bits (it saturates, it never wraps), 0 for a segment size of 0
     */
    static UInt64 GetSealedSize( UInt64 plaintextSize, UInt32 segmentSize, UInt32 contextSize );

    /**
     *  Derives the key of the file and the key check from the caller's key and the nonce prefix (see the class description).
     *  False when HKDF refuses; both outputs are wiped then
     */
    static bool DeriveFileKeys( const UInt8* key, const UInt8* noncePrefix, UInt8* fileKey, UInt8* keyCheck );

    /** The 24 byte nonce of a segment, or of the header tag for the index 0xFFFFFFFFFFFFFFFF */
    static void MakeNonce( const UInt8* noncePrefix, UInt64 index, UInt8* nonce );

    /** The associated data of a segment, SegmentAadSize bytes */
    static void MakeSegmentAad( const UInt8* headerDigest, UInt64 index, bool isFinal, UInt8* aad );

    /** The header bytes before the header tag */
    static void BuildHeader( UInt32 segmentSize             ,
                             const UInt8* noncePrefix       ,
                             const UInt8* keyCheck          ,
                             const void* context            ,
                             UInt32 contextSize             ,
                             CORE::CDynamicBuffer& header   );

    /**
     *  Reads the fixed part of a header (FixedHeaderSize bytes): magic, version, flags and the ranges of the segment size and
     *  the context size. RESULT_NOT_SEALED_FILE, RESULT_UNSUPPORTED_VERSION or RESULT_HEADER_DAMAGED when it is not usable
     */
    static EResult ParseFixedHeader( const UInt8* fixedHeader  ,
                                     UInt32& segmentSize        ,
                                     UInt8* noncePrefix         ,
                                     UInt8* keyCheck            ,
                                     UInt32& contextSize        );

    private:

    CSealedFileFormat( void );      /**< not implemented: static members only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUTH_CSEALEDFILEFORMAT_H ? */
