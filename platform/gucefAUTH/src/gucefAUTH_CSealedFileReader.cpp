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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_AUTH_CAUTHCRYPTO_H
#include "gucefAUTH_CAuthCrypto.h"
#define GUCEF_AUTH_CAUTHCRYPTO_H
#endif /* GUCEF_AUTH_CAUTHCRYPTO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefAUTH_CSealedFileReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The nonce index of the header tag: no segment has it */
static const UInt64 HeaderTagIndex = GUCEF_UINT64MAX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSealedFileReader::CSealedFileReader( void )
    : CORE::CIOAccess()
    , m_active( false )
    , m_complete( false )
    , m_result( CSealedFileFormat::RESULT_OK )
    , m_input( GUCEF_NULL )
    , m_ownedFile( GUCEF_NULL )
    , m_inputStart( 0 )
    , m_headerSize( 0 )
    , m_segmentSize( 0 )
    , m_aead()
    , m_context()
    , m_plain()
    , m_sealed()
    , m_plainOffset( 0 )
    , m_haveLookahead( false )
    , m_lookahead( 0 )
    , m_segmentIndex( 0 )
    , m_position( 0 )
    , m_hash()
{GUCEF_TRACE;

    memset( m_fileKey, 0, sizeof( m_fileKey ) );
    memset( m_noncePrefix, 0, sizeof( m_noncePrefix ) );
    memset( m_headerDigest, 0, sizeof( m_headerDigest ) );
    memset( m_plaintextDigest, 0, sizeof( m_plaintextDigest ) );
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::~CSealedFileReader()
{GUCEF_TRACE;

    End();
}

/*-------------------------------------------------------------------------*/

void
CSealedFileReader::WipePlain( void )
{GUCEF_TRACE;

    if ( m_plain.GetBufferSize() > 0 )
        CAuthCrypto::Wipe( m_plain.GetBufferPtr(), m_plain.GetBufferSize() );
    m_plain.SetDataSize( 0 );
    m_plainOffset = 0;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileReader::End( void )
{GUCEF_TRACE;

    WipePlain();
    CAuthCrypto::Wipe( m_fileKey, sizeof( m_fileKey ) );
    // the codec instance holds the derived key as well: the last reference goes, and the codec wipes its copy
    m_aead.Unlink();
    m_sealed.SetDataSize( 0 );
    if ( GUCEF_NULL != m_ownedFile )
    {
        m_ownedFile->Close();
        GUCEF_DELETE m_ownedFile;
        m_ownedFile = GUCEF_NULL;
    }
    m_input = GUCEF_NULL;
    m_active = false;
    m_haveLookahead = false;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::Fail( EResult result )
{GUCEF_TRACE;

    m_result = result;
    m_complete = false;
    End();
    return result;
}

/*-------------------------------------------------------------------------*/

UInt32
CSealedFileReader::ReadFully( void* target, UInt32 size, bool& ioError )
{GUCEF_TRACE;

    ioError = false;
    UInt32 done = 0;
    while ( done < size )
    {
        const UInt32 count = m_input->Read( static_cast< UInt8* >( target ) + done, 1, size - done );
        if ( 0 == count )
        {
            // as with fread(): nothing more is the end of the input or a failure of it, and only Eof() tells the end.
            // A failure is no damage of the file: it is RESULT_IO_ERROR, never RESULT_TRUNCATED or RESULT_SEGMENT_DAMAGED
            ioError = !m_input->Eof();
            break;
        }
        done += count;
    }
    return done;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::Begin( CORE::CIOAccess& input                   ,
                          const UInt8* key                         ,
                          const CORE::CDynamicBuffer* expectedContext )
{GUCEF_TRACE;

    End();
    m_result = CSealedFileFormat::RESULT_OK;
    m_complete = false;
    m_position = 0;
    m_segmentIndex = 0;
    m_context.SetDataSize( 0 );
    memset( m_plaintextDigest, 0, sizeof( m_plaintextDigest ) );
    if ( GUCEF_NULL == key )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    if ( !CAuthCrypto::IsAeadAvailable() )
        return Fail( CSealedFileFormat::RESULT_NO_AEAD );
    if ( !input.IsValid() || !input.IsReadable() )
        return Fail( CSealedFileFormat::RESULT_IO_ERROR );
    m_input = &input;
    m_inputStart = input.Tell();

    UInt8 fixed[ CSealedFileFormat::FixedHeaderSize ];
    bool ioError = false;
    const UInt32 got = ReadFully( fixed, sizeof( fixed ), ioError );
    if ( ioError )
        return Fail( CSealedFileFormat::RESULT_IO_ERROR );
    if ( got < sizeof( CSealedFileFormat::Magic ) || 0 != memcmp( fixed, CSealedFileFormat::Magic, sizeof( CSealedFileFormat::Magic ) ) )
        return Fail( CSealedFileFormat::RESULT_NOT_SEALED_FILE );
    if ( got < sizeof( fixed ) )
        return Fail( CSealedFileFormat::RESULT_TRUNCATED );
    UInt8 keyCheck[ CSealedFileFormat::KeyCheckSize ];
    UInt32 contextSize = 0;
    EResult result = CSealedFileFormat::ParseFixedHeader( fixed, m_segmentSize, m_noncePrefix, keyCheck, contextSize );
    if ( CSealedFileFormat::RESULT_OK != result )
        return Fail( result );

    CORE::CDynamicBuffer header;
    header.SetBufferSize( CSealedFileFormat::FixedHeaderSize + contextSize );
    header.Append( fixed, sizeof( fixed ) );
    m_context.SetBufferSize( contextSize );
    m_context.SetDataSize( contextSize );
    UInt8 tag[ CSealedFileFormat::TagSize ];
    if ( contextSize > 0 && contextSize != ReadFully( m_context.GetBufferPtr(), contextSize, ioError ) )
        return Fail( ioError ? CSealedFileFormat::RESULT_IO_ERROR : CSealedFileFormat::RESULT_TRUNCATED );
    if ( sizeof( tag ) != ReadFully( tag, sizeof( tag ), ioError ) )
        return Fail( ioError ? CSealedFileFormat::RESULT_IO_ERROR : CSealedFileFormat::RESULT_TRUNCATED );
    if ( contextSize > 0 )
        header.Append( m_context.GetConstBufferPtr(), contextSize );

    UInt8 derivedCheck[ CSealedFileFormat::KeyCheckSize ];
    if ( !CSealedFileFormat::DeriveFileKeys( key, m_noncePrefix, m_fileKey, derivedCheck ) )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    const bool keyMatches = CAuthCrypto::ConstantTimeEquals( derivedCheck, keyCheck, sizeof( keyCheck ) );
    CAuthCrypto::Wipe( derivedCheck, sizeof( derivedCheck ) );
    if ( !keyMatches )
        return Fail( CSealedFileFormat::RESULT_WRONG_KEY );
    // one instance of the AEAD for the header tag and every segment of the file
    if ( !CAuthCrypto::CreateAead( m_fileKey, m_aead ) )
        return Fail( CSealedFileFormat::RESULT_NO_AEAD );

    UInt8 nonce[ CAuthCrypto::NonceSize ];
    CSealedFileFormat::MakeNonce( m_noncePrefix, HeaderTagIndex, nonce );
    CORE::CDynamicBuffer nothing;
    if ( !CAuthCrypto::AeadOpen( *m_aead, nonce, header.GetConstBufferPtr(), header.GetDataSize(), tag, sizeof( tag ), nothing ) || 0 != nothing.GetDataSize() )
        return Fail( CSealedFileFormat::RESULT_HEADER_DAMAGED );
    CORE::CSha256::Hash( header.GetConstBufferPtr(), header.GetDataSize(), m_headerDigest );

    if ( GUCEF_NULL != expectedContext )
    {
        const bool sameSize = expectedContext->GetDataSize() == contextSize;
        if ( !sameSize || ( contextSize > 0 && !CAuthCrypto::ConstantTimeEquals( expectedContext->GetConstBufferPtr(), m_context.GetConstBufferPtr(), contextSize ) ) )
            return Fail( CSealedFileFormat::RESULT_CONTEXT_MISMATCH );
    }

    m_headerSize = CSealedFileFormat::GetHeaderSize( contextSize );
    // sized once: the plaintext never moves to new memory, so wiping the buffer wipes every copy
    m_plain.SetDataSize( 0 );
    m_plain.SetBufferSize( m_segmentSize );
    m_sealed.SetDataSize( 0 );
    m_sealed.SetBufferSize( m_segmentSize + CSealedFileFormat::TagSize );
    m_hash.Reset();
    m_active = true;
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::BeginFile( const CORE::CString& path                   ,
                              const UInt8* key                            ,
                              const CORE::CDynamicBuffer* expectedContext )
{GUCEF_TRACE;

    End();
    CORE::CFileAccess* file = GUCEF_NEW CORE::CFileAccess();
    if ( path.IsNULLOrEmpty() || !file->Open( path, "rb" ) )
    {
        GUCEF_DELETE file;
        m_result = CSealedFileFormat::RESULT_IO_ERROR;
        m_complete = false;
        return m_result;
    }
    EResult result = Begin( *file, key, expectedContext );
    if ( CSealedFileFormat::RESULT_OK != result )
    {
        file->Close();
        GUCEF_DELETE file;
        return result;
    }
    m_ownedFile = file;
    return result;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::LoadNextSegment( void )
{GUCEF_TRACE;

    if ( !m_active )
        return m_result;
    if ( m_complete )
        return CSealedFileFormat::RESULT_OK;
    if ( HeaderTagIndex == m_segmentIndex )
        return Fail( CSealedFileFormat::RESULT_SEGMENT_DAMAGED );

    const UInt32 chunk = m_segmentSize + CSealedFileFormat::TagSize;
    UInt8* sealed = static_cast< UInt8* >( m_sealed.GetBufferPtr() );
    UInt32 filled = 0;
    if ( m_haveLookahead )
    {
        sealed[ 0 ] = m_lookahead;
        filled = 1;
        m_haveLookahead = false;
    }
    bool ioError = false;
    filled += ReadFully( sealed + filled, chunk - filled, ioError );
    if ( ioError )
        return Fail( CSealedFileFormat::RESULT_IO_ERROR );

    // a whole segment is the last one when nothing follows it: one byte ahead tells
    bool isFinal = true;
    if ( filled == chunk )
    {
        UInt8 next = 0;
        if ( 1 == m_input->Read( &next, 1, 1 ) )
        {
            m_lookahead = next;
            m_haveLookahead = true;
            isFinal = false;
        }
        else
        if ( !m_input->Eof() )
        {
            return Fail( CSealedFileFormat::RESULT_IO_ERROR );
        }
    }
    if ( filled < CSealedFileFormat::TagSize )
        return Fail( CSealedFileFormat::RESULT_TRUNCATED );

    UInt8 nonce[ CAuthCrypto::NonceSize ];
    UInt8 aad[ CSealedFileFormat::SegmentAadSize ];
    CSealedFileFormat::MakeNonce( m_noncePrefix, m_segmentIndex, nonce );
    CSealedFileFormat::MakeSegmentAad( m_headerDigest, m_segmentIndex, isFinal, aad );
    m_plain.SetDataSize( 0 );
    m_plainOffset = 0;
    if ( !CAuthCrypto::AeadOpen( *m_aead, nonce, aad, sizeof( aad ), sealed, filled, m_plain ) )
        return Fail( CSealedFileFormat::RESULT_SEGMENT_DAMAGED );
    m_hash.Update( m_plain.GetConstBufferPtr(), m_plain.GetDataSize() );
    ++m_segmentIndex;
    if ( isFinal )
    {
        m_complete = true;
        m_hash.Final( m_plaintextDigest );
    }
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::UnsealTo( CORE::CIOAccess& output, UInt64* bytesWritten )
{GUCEF_TRACE;

    if ( GUCEF_NULL != bytesWritten )
        *bytesWritten = 0;
    if ( !m_active )
        return CSealedFileFormat::RESULT_OK == m_result ? CSealedFileFormat::RESULT_INVALID_ARGUMENT : m_result;
    UInt64 written = 0;
    while ( true )
    {
        const UInt32 available = m_plain.GetDataSize() - m_plainOffset;
        if ( available > 0 )
        {
            if ( available != output.Write( static_cast< const UInt8* >( m_plain.GetConstBufferPtr() ) + m_plainOffset, 1, available ) )
                return Fail( CSealedFileFormat::RESULT_IO_ERROR );
            m_plainOffset += available;
            m_position += available;
            written += available;
            if ( GUCEF_NULL != bytesWritten )
                *bytesWritten = written;
        }
        if ( m_complete )
            break;
        EResult result = LoadNextSegment();
        if ( CSealedFileFormat::RESULT_OK != result )
            return result;
    }
    WipePlain();
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::VerifyRest( void )
{GUCEF_TRACE;

    if ( !m_active )
        return CSealedFileFormat::RESULT_OK == m_result ? CSealedFileFormat::RESULT_INVALID_ARGUMENT : m_result;
    while ( true )
    {
        const UInt32 available = m_plain.GetDataSize() - m_plainOffset;
        m_plainOffset += available;
        m_position += available;
        if ( m_complete )
            break;
        EResult result = LoadNextSegment();
        if ( CSealedFileFormat::RESULT_OK != result )
            return result;
    }
    WipePlain();
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CSealedFileReader::GetContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

UInt32
CSealedFileReader::GetSegmentSize( void ) const
{GUCEF_TRACE;

    return m_segmentSize;
}

/*-------------------------------------------------------------------------*/

CSealedFileReader::EResult
CSealedFileReader::GetResult( void ) const
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::IsComplete( void ) const
{GUCEF_TRACE;

    return m_complete && CSealedFileFormat::RESULT_OK == m_result;
}

/*-------------------------------------------------------------------------*/

UInt64
CSealedFileReader::GetPlaintextPosition( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::GetPlaintextDigest( UInt8* digest ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == digest || !IsComplete() )
        return false;
    memcpy( digest, m_plaintextDigest, sizeof( m_plaintextDigest ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSealedFileReader::GetPlaintextDigestHex( void ) const
{GUCEF_TRACE;

    if ( !IsComplete() )
        return CORE::CString::Empty;
    return CORE::ConvertBytesToLowerHexString( m_plaintextDigest, sizeof( m_plaintextDigest ) );
}

/*-------------------------------------------------------------------------*/

void
CSealedFileReader::Open( void )
{GUCEF_TRACE;

    // Begin() and BeginFile() open the reading
}

/*-------------------------------------------------------------------------*/

void
CSealedFileReader::Close( void )
{GUCEF_TRACE;

    End();
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::Opened( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

UInt32
CSealedFileReader::Read( void *dest      ,
                         UInt32 esize    ,
                         UInt32 elements )
{GUCEF_TRACE;

    if ( GUCEF_NULL == dest || 0 == esize || 0 == elements || !m_active )
        return 0;
    const UInt64 wanted64 = (UInt64) esize * elements;
    if ( wanted64 > 0xFFFFFFFF )
        return 0;
    const UInt32 wanted = (UInt32) wanted64;
    UInt8* target = static_cast< UInt8* >( dest );
    UInt32 done = 0;
    while ( done < wanted )
    {
        UInt32 available = m_plain.GetDataSize() - m_plainOffset;
        if ( 0 == available )
        {
            if ( m_complete )
                break;
            if ( CSealedFileFormat::RESULT_OK != LoadNextSegment() )
                break;
            continue;
        }
        const UInt32 count = wanted - done < available ? wanted - done : available;
        memcpy( target + done, static_cast< const UInt8* >( m_plain.GetConstBufferPtr() ) + m_plainOffset, count );
        m_plainOffset += count;
        m_position += count;
        done += count;
    }
    return done / esize;
}

/*-------------------------------------------------------------------------*/

UInt32
CSealedFileReader::Write( const void* /* srcdata */ ,
                          UInt32 /* esize */        ,
                          UInt32 /* elements */     )
{GUCEF_TRACE;

    // read only
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CSealedFileReader::Tell( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

Int32
CSealedFileReader::Seek( Int64 offset ,
                         Int32 origin )
{GUCEF_TRACE;

    if ( ( SEEK_CUR == origin && 0 == offset ) || ( SEEK_SET == origin && offset >= 0 && (UInt64) offset == m_position ) )
        return 0;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CSealedFileReader::Setpos( UInt64 position )
{GUCEF_TRACE;

    return position == m_position ? 0 : 1;
}

/*-------------------------------------------------------------------------*/

char
CSealedFileReader::GetChar( void )
{GUCEF_TRACE;

    char c = 0;
    if ( 1 != Read( &c, 1, 1 ) )
        return 0;
    return c;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::Eof( void ) const
{GUCEF_TRACE;

    // a reading that failed has not reached the end: as feof() after a read error, so that a consumer that reads until
    // Eof() never takes the authentic prefix before a failure for the whole file (IsValid() and GetResult() tell the failure)
    if ( CSealedFileFormat::RESULT_OK != m_result )
        return false;
    if ( !m_active )
        return true;
    return m_complete && m_plainOffset >= m_plain.GetDataSize();
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::IsReadable( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileReader::IsValid( void )
{GUCEF_TRACE;

    return m_active && CSealedFileFormat::RESULT_OK == m_result;
}

/*-------------------------------------------------------------------------*/

UInt64
CSealedFileReader::GetSize( void ) const
{GUCEF_TRACE;

    if ( m_complete )
        return m_position + ( m_plain.GetDataSize() - m_plainOffset );
    if ( !m_active || GUCEF_NULL == m_input )
        return 0;
    const UInt64 inputSize = m_input->GetSize();
    const UInt64 dataStart = m_inputStart + m_headerSize;
    if ( inputSize <= dataStart )
        return 0;
    const UInt64 data = inputSize - dataStart;
    const UInt64 chunk = (UInt64) m_segmentSize + CSealedFileFormat::TagSize;
    UInt64 segments = data / chunk;
    if ( 0 != ( data % chunk ) )
        ++segments;
    const UInt64 tags = segments * CSealedFileFormat::TagSize;
    return data > tags ? data - tags : 0;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileReader::Flush( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CSealedFileReader::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
