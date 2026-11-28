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

#ifndef GUCEF_AUTH_CSEALEDFILEWRITER_H
#define GUCEF_AUTH_CSEALEDFILEWRITER_H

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

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_AUTH_CSEALEDFILEFORMAT_H
#include "gucefAUTH_CSealedFileFormat.h"
#define GUCEF_AUTH_CSEALEDFILEFORMAT_H
#endif /* GUCEF_AUTH_CSEALEDFILEFORMAT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {
    class CFileAccess;
}
namespace AUTH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes a sealed file (CSealedFileFormat) as a stream: Begin(), any number of Write() / WriteFrom(), then Finish(). At most
 *  one segment of plaintext and one of ciphertext are held, so a file of any size passes through in bounded memory. The
 *  SHA-256 of the plaintext is computed on the way (GetPlaintextDigest()), so a caller that names files by their content
 *  needs no second pass.
 *
 *  Output: any CIOAccess that can be written (Begin()), or a file of the file system written atomically (BeginFile()): the
 *  data goes to GetTemporaryPath( path ) ("<path>.tmp"), made for the user of the process only and written through the
 *  descriptor of that exclusive creation (CORE::OpenNewOwnerOnlyFile(), never opened again by its path), and Finish()
 *  syncs it to storage, moves it over the path in one step (CORE::MoveFileAtomically()) and syncs the directory
 *  (CORE::SyncDirectory()), so that the new file is in place durably when Finish() returns RESULT_OK. A crash or an
 *  Abort() before the move leaves the file at the path as it was; a temporary file a crash leaves behind is removed by
 *  the next BeginFile() of the same path, or by the caller's start-up sweep (IsTemporaryPath()). One writer per path at a
 *  time.
 *
 *  The caller's key (32 bytes) is copied into the writer only as the derived key of the file, which is wiped by Finish(),
 *  Abort() and the destructor, as is the plaintext buffer; the one AEAD instance of the file (CAuthCrypto::CreateAead())
 *  holds the derived key as well and is released then (the codec wipes its copy). The destructor aborts a file that was
 *  not finished.
 *  The first failure ends the file: every later call returns that result (GetResult()). A failed BeginFile() or Finish()
 *  leaves no temporary file. Not thread-safe: one thread at a time.
 */
class GUCEF_AUTH_EXPORT_CPP CSealedFileWriter
{
    public:

    typedef CSealedFileFormat::EResult EResult;

    /** The suffix of the temporary file of BeginFile(): ".tmp" */
    static const char* const TemporarySuffix;

    CSealedFileWriter( void );

    ~CSealedFileWriter();

    /**
     *  Starts a sealed file on 'output', which must stay valid until Finish() or Abort(); the header is written at once.
     *  'context' (0 to CSealedFileFormat::MaxContextSize bytes) is authenticated and kept in the clear in the header.
     *  RESULT_INVALID_ARGUMENT for a missing key, a context that is too large, a segment size out of range or a writer that
     *  is already writing; RESULT_NO_AEAD, RESULT_NO_RANDOM, RESULT_IO_ERROR
     */
    EResult Begin( CORE::CIOAccess& output                                        ,
                   const UInt8* key                                               ,
                   const void* context                                            ,
                   UInt32 contextSize                                             ,
                   UInt32 segmentSize = CSealedFileFormat::DefaultSegmentSize     );

    /** As Begin() into a file of the file system, replaced atomically by Finish() (see the class description) */
    EResult BeginFile( const CORE::CString& path                                    ,
                       const UInt8* key                                             ,
                       const void* context                                          ,
                       UInt32 contextSize                                           ,
                       UInt32 segmentSize = CSealedFileFormat::DefaultSegmentSize   );

    /** Adds plaintext; every full segment is sealed and written once it is known not to be the last one */
    EResult Write( const void* data, UInt32 size );

    /**
     *  Adds the plaintext of 'input' from where it is until it gives no more, read straight into the segment buffer.
     *  'maxBytes' stops it earlier (GUCEF_UINT64MAX: no limit); 'bytesRead' receives how many bytes were taken.
     *  The input is read as fread() is: a read that gives less than asked ends the input only when the input says Eof();
     *  otherwise it failed, and the file fails with RESULT_IO_ERROR (a read error is never taken for the end of the input)
     */
    EResult WriteFrom( CORE::CIOAccess& input, UInt64 maxBytes = GUCEF_UINT64MAX, UInt64* bytesRead = GUCEF_NULL );

    /**
     *  Names the SHA-256 the whole plaintext must have, for a caller that names files by their content: Finish() then
     *  compares (in constant time) before it completes, and a file whose plaintext differs fails with RESULT_DIGEST_MISMATCH,
     *  so that BeginFile() never moves it into place. Call after Begin() or BeginFile()
     */
    EResult ExpectPlaintextDigest( const UInt8* digest );

    /**
     *  Seals the last segment and completes the file: flushes the output, or for BeginFile() syncs the file, moves it into
     *  place and syncs the directory. RESULT_DIGEST_MISMATCH (see ExpectPlaintextDigest()) leaves no file of BeginFile().
     *  RESULT_IO_ERROR after the move (the directory could not be synced) leaves the new file at the path, but it may not
     *  survive a power loss: a caller that records the file elsewhere does not do so then
     */
    EResult Finish( void );

    /** Stops without a file: the temporary file of BeginFile() is removed; what went to a caller's output stays there, unusable */
    void Abort( void );

    /** Whether a file was begun and is neither finished nor failed */
    bool IsWriting( void ) const;

    /** RESULT_OK, or the first failure */
    EResult GetResult( void ) const;

    /** The plaintext taken so far */
    UInt64 GetPlaintextSize( void ) const;

    /** The bytes written to the output so far, the header included */
    UInt64 GetSealedSize( void ) const;

    /** The SHA-256 of the plaintext, after a successful Finish(); false before */
    bool GetPlaintextDigest( UInt8* digest ) const;

    /** The SHA-256 of the plaintext as 64 lower case hex digits after a successful Finish(), else empty */
    CORE::CString GetPlaintextDigestHex( void ) const;

    /** "<path>.tmp" */
    static CORE::CString GetTemporaryPath( const CORE::CString& path );

    /** Whether a path is a temporary file of a writer (ends with TemporarySuffix) */
    static bool IsTemporaryPath( const CORE::CString& path );

    private:

    enum EState
    {
        STATE_IDLE      ,
        STATE_WRITING   ,
        STATE_FINISHED  ,
        STATE_FAILED
    };

    CSealedFileWriter( const CSealedFileWriter& src );                /**< not implemented */
    CSealedFileWriter& operator=( const CSealedFileWriter& src );     /**< not implemented */

    EResult Fail( EResult result );
    EResult SealSegment( bool isFinal );
    void ReleaseOutput( bool removeTemporaryFile );
    void WipeSecrets( void );

    EState m_state;
    EResult m_result;
    CORE::CIOAccess* m_output;
    CORE::CFileAccess* m_ownedFile;
    CORE::CString m_path;
    CORE::CString m_temporaryPath;
    UInt32 m_segmentSize;
    UInt8 m_fileKey[ CSealedFileFormat::KeySize ];
    CORE::CICodecInstancePtr m_aead;    /**< the AEAD under the key of the file, one instance for the whole file */
    UInt8 m_noncePrefix[ CSealedFileFormat::NoncePrefixSize ];
    UInt8 m_headerDigest[ CORE::CSha256::DigestSize ];
    UInt8 m_plaintextDigest[ CORE::CSha256::DigestSize ];
    UInt8 m_expectedDigest[ CORE::CSha256::DigestSize ];
    bool m_haveExpectedDigest;
    CORE::CDynamicBuffer m_plain;
    CORE::CDynamicBuffer m_sealed;
    UInt32 m_plainFill;
    UInt64 m_segmentIndex;
    UInt64 m_plaintextSize;
    UInt64 m_sealedSize;
    CORE::CSha256 m_hash;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUTH_CSEALEDFILEWRITER_H ? */
