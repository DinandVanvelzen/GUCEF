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

#ifndef GUCEF_AUTH_CSEALEDFILEREADER_H
#define GUCEF_AUTH_CSEALEDFILEREADER_H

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
 *  Reads a sealed file (CSealedFileFormat) as a stream of its plaintext. Begin() reads and checks the header (magic,
 *  version, ranges, key check, header tag, and the context when the caller names the one it expects); the plaintext then
 *  comes one authenticated segment at a time, through UnsealTo() or the CIOAccess reading members, with at most one
 *  segment of ciphertext and one of plaintext held. The plaintext buffer and the derived key are wiped by End() and the
 *  destructor.
 *
 *  Every byte handed out comes from a segment whose tag was verified; a file is whole only when the last segment was read
 *  and verified (IsComplete()). A failure on the way (GetResult(): RESULT_SEGMENT_DAMAGED, RESULT_TRUNCATED,
 *  RESULT_IO_ERROR) ends the reading: what was handed out before it is an authentic prefix, and a caller that needs the
 *  whole file discards it. UnsealTo() does all of that and returns RESULT_OK only for a whole file. The input is read
 *  as fread() is: a short read with the input not at Eof() is a failure of the input, RESULT_IO_ERROR, which says
 *  nothing about the file (a caller does not treat it as damage).
 *
 *  As a CIOAccess: read only and sequential. Read() behaves as fread() (the number of elements read; fewer at the end or
 *  on a failure), Eof() is true once the whole file was delivered and never after a failure (as feof() after a read
 *  error: a consumer that reads until Eof() cannot take the authentic prefix before a failure for the whole file),
 *  IsValid() is false after a failure and GetResult() names it, Tell() is the plaintext position, Seek() and Setpos() succeed only for the current position (like fseek() on a
 *  pipe they fail otherwise), GetSize() is the plaintext size the length of the input implies (authenticated only when
 *  the file is complete), Write() writes nothing. Clone() gives GUCEF_NULL: the state of a reading cannot be shared.
 *  Not thread-safe: one thread at a time.
 */
class GUCEF_AUTH_EXPORT_CPP CSealedFileReader : public CORE::CIOAccess
{
    public:

    typedef CSealedFileFormat::EResult EResult;

    CSealedFileReader( void );

    virtual ~CSealedFileReader() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Starts reading the sealed file in 'input' from where it is; 'input' must stay valid until End(). With
     *  'expectedContext' given, a file with another context is RESULT_CONTEXT_MISMATCH (compared in constant time).
     *  RESULT_NOT_SEALED_FILE, RESULT_UNSUPPORTED_VERSION, RESULT_WRONG_KEY, RESULT_HEADER_DAMAGED, RESULT_TRUNCATED,
     *  RESULT_NO_AEAD, RESULT_IO_ERROR, RESULT_INVALID_ARGUMENT
     */
    EResult Begin( CORE::CIOAccess& input                                       ,
                   const UInt8* key                                             ,
                   const CORE::CDynamicBuffer* expectedContext = GUCEF_NULL     );

    /** As Begin() on a file of the file system, opened for reading by the reader */
    EResult BeginFile( const CORE::CString& path                                  ,
                       const UInt8* key                                           ,
                       const CORE::CDynamicBuffer* expectedContext = GUCEF_NULL   );

    /** Ends the reading: the file of BeginFile() is closed, the plaintext buffer and the key are wiped */
    void End( void );

    /** The context of the file, after a successful Begin() */
    const CORE::CDynamicBuffer& GetContext( void ) const;

    UInt32 GetSegmentSize( void ) const;

    /** Writes the rest of the plaintext to 'output'; RESULT_OK only when the whole file was read and verified */
    EResult UnsealTo( CORE::CIOAccess& output, UInt64* bytesWritten = GUCEF_NULL );

    /** Reads the rest and verifies it without keeping the plaintext; RESULT_OK for a whole, authentic file */
    EResult VerifyRest( void );

    /** RESULT_OK, or the first failure */
    EResult GetResult( void ) const;

    /** Whether the last segment was read and verified */
    bool IsComplete( void ) const;

    /** The plaintext handed out so far */
    UInt64 GetPlaintextPosition( void ) const;

    /** The SHA-256 of the whole plaintext, once IsComplete(); false before */
    bool GetPlaintextDigest( UInt8* digest ) const;

    /** The same as 64 lower case hex digits, empty before the file is complete */
    CORE::CString GetPlaintextDigestHex( void ) const;

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 Read( void *dest      ,
                         UInt32 esize    ,
                         UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 Write( const void* srcdata ,
                          UInt32 esize        ,
                          UInt32 elements     ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 Seek( Int64 offset ,
                        Int32 origin ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 Setpos( UInt64 position ) GUCEF_VIRTUAL_OVERRIDE;

    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** GUCEF_NULL: the state of a reading cannot be shared */
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSealedFileReader( const CSealedFileReader& src );                /**< not implemented */
    CSealedFileReader& operator=( const CSealedFileReader& src );     /**< not implemented */

    EResult Fail( EResult result );
    EResult LoadNextSegment( void );
    UInt32 ReadFully( void* target, UInt32 size, bool& ioError );
    void WipePlain( void );

    bool m_active;
    bool m_complete;
    EResult m_result;
    CORE::CIOAccess* m_input;
    CORE::CFileAccess* m_ownedFile;
    UInt64 m_inputStart;
    UInt32 m_headerSize;
    UInt32 m_segmentSize;
    UInt8 m_fileKey[ CSealedFileFormat::KeySize ];
    CORE::CICodecInstancePtr m_aead;    /**< the AEAD under the key of the file, one instance for the whole file */
    UInt8 m_noncePrefix[ CSealedFileFormat::NoncePrefixSize ];
    UInt8 m_headerDigest[ CORE::CSha256::DigestSize ];
    UInt8 m_plaintextDigest[ CORE::CSha256::DigestSize ];
    CORE::CDynamicBuffer m_context;
    CORE::CDynamicBuffer m_plain;
    CORE::CDynamicBuffer m_sealed;
    UInt32 m_plainOffset;
    bool m_haveLookahead;
    UInt8 m_lookahead;
    UInt64 m_segmentIndex;
    UInt64 m_position;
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

#endif /* GUCEF_AUTH_CSEALEDFILEREADER_H ? */
