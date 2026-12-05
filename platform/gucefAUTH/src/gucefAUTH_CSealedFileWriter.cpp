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

#include <string.h>

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_AUTH_CAUTHCRYPTO_H
#include "gucefAUTH_CAuthCrypto.h"
#define GUCEF_AUTH_CAUTHCRYPTO_H
#endif /* GUCEF_AUTH_CAUTHCRYPTO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefAUTH_CSealedFileWriter.h"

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

const char* const CSealedFileWriter::TemporarySuffix = ".tmp";

/** The nonce index of the header tag: no segment has it */
static const UInt64 HeaderTagIndex = GUCEF_UINT64MAX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSealedFileWriter::CSealedFileWriter( void )
    : m_state( STATE_IDLE )
    , m_result( CSealedFileFormat::RESULT_OK )
    , m_output( GUCEF_NULL )
    , m_ownedFile( GUCEF_NULL )
    , m_path()
    , m_temporaryPath()
    , m_segmentSize( 0 )
    , m_aead()
    , m_haveExpectedDigest( false )
    , m_plain()
    , m_sealed()
    , m_plainFill( 0 )
    , m_segmentIndex( 0 )
    , m_plaintextSize( 0 )
    , m_sealedSize( 0 )
    , m_hash()
{GUCEF_TRACE;

    memset( m_fileKey, 0, sizeof( m_fileKey ) );
    memset( m_noncePrefix, 0, sizeof( m_noncePrefix ) );
    memset( m_headerDigest, 0, sizeof( m_headerDigest ) );
    memset( m_plaintextDigest, 0, sizeof( m_plaintextDigest ) );
    memset( m_expectedDigest, 0, sizeof( m_expectedDigest ) );
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::~CSealedFileWriter()
{GUCEF_TRACE;

    if ( STATE_WRITING == m_state )
        Abort();
    ReleaseOutput( true );
    WipeSecrets();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSealedFileWriter::GetTemporaryPath( const CORE::CString& path )
{GUCEF_TRACE;

    return path + TemporarySuffix;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileWriter::IsTemporaryPath( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 suffixLength = (UInt32) strlen( TemporarySuffix );
    const UInt32 length = path.Length();
    return length > suffixLength && path.SubstrFromRange( length - suffixLength, length ) == TemporarySuffix;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileWriter::WipeSecrets( void )
{GUCEF_TRACE;

    CAuthCrypto::Wipe( m_fileKey, sizeof( m_fileKey ) );
    // the codec instance holds the derived key as well: the last reference goes, and the codec wipes its copy
    m_aead.Unlink();
    if ( m_plain.GetBufferSize() > 0 )
        CAuthCrypto::Wipe( m_plain.GetBufferPtr(), m_plain.GetBufferSize() );
    m_plain.SetDataSize( 0 );
    m_plainFill = 0;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileWriter::ReleaseOutput( bool removeTemporaryFile )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_ownedFile )
    {
        m_ownedFile->Close();
        GUCEF_DELETE m_ownedFile;
        m_ownedFile = GUCEF_NULL;
        if ( removeTemporaryFile && !m_temporaryPath.IsNULLOrEmpty() && CORE::FileExists( m_temporaryPath ) )
            CORE::DeleteFile( m_temporaryPath );
    }
    m_output = GUCEF_NULL;
    m_temporaryPath.Clear();
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::Fail( EResult result )
{GUCEF_TRACE;

    m_result = result;
    m_state = STATE_FAILED;
    ReleaseOutput( true );
    WipeSecrets();
    return result;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::Begin( CORE::CIOAccess& output    ,
                          const UInt8* key           ,
                          const void* context        ,
                          UInt32 contextSize         ,
                          UInt32 segmentSize         )
{GUCEF_TRACE;

    if ( STATE_WRITING == m_state )
        return CSealedFileFormat::RESULT_INVALID_ARGUMENT;
    m_state = STATE_IDLE;
    m_result = CSealedFileFormat::RESULT_OK;
    m_plaintextSize = 0;
    m_sealedSize = 0;
    m_segmentIndex = 0;
    m_plainFill = 0;
    memset( m_plaintextDigest, 0, sizeof( m_plaintextDigest ) );
    m_haveExpectedDigest = false;
    if ( GUCEF_NULL == key || ( GUCEF_NULL == context && contextSize > 0 ) || contextSize > CSealedFileFormat::MaxContextSize ||
         segmentSize < CSealedFileFormat::MinSegmentSize || segmentSize > CSealedFileFormat::MaxSegmentSize )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    if ( !CAuthCrypto::IsAeadAvailable() )
        return Fail( CSealedFileFormat::RESULT_NO_AEAD );
    if ( !output.IsValid() || !output.IsWriteable() )
        return Fail( CSealedFileFormat::RESULT_IO_ERROR );

    UInt8 keyCheck[ CSealedFileFormat::KeyCheckSize ];
    if ( !CAuthCrypto::RandomBytes( m_noncePrefix, sizeof( m_noncePrefix ) ) )
        return Fail( CSealedFileFormat::RESULT_NO_RANDOM );
    if ( !CSealedFileFormat::DeriveFileKeys( key, m_noncePrefix, m_fileKey, keyCheck ) )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    // one instance of the AEAD for the header tag and every segment of the file
    if ( !CAuthCrypto::CreateAead( m_fileKey, m_aead ) )
    {
        CAuthCrypto::Wipe( keyCheck, sizeof( keyCheck ) );
        return Fail( CSealedFileFormat::RESULT_NO_AEAD );
    }

    CORE::CDynamicBuffer header;
    CSealedFileFormat::BuildHeader( segmentSize, m_noncePrefix, keyCheck, context, contextSize, header );
    CAuthCrypto::Wipe( keyCheck, sizeof( keyCheck ) );
    CORE::CSha256::Hash( header.GetConstBufferPtr(), header.GetDataSize(), m_headerDigest );
    UInt8 nonce[ CAuthCrypto::NonceSize ];
    CSealedFileFormat::MakeNonce( m_noncePrefix, HeaderTagIndex, nonce );
    const UInt32 headerSize = header.GetDataSize();
    CORE::CDynamicBuffer tag;
    if ( !CAuthCrypto::AeadSeal( *m_aead, nonce, header.GetConstBufferPtr(), headerSize, GUCEF_NULL, 0, tag ) || CSealedFileFormat::TagSize != tag.GetDataSize() )
        return Fail( CSealedFileFormat::RESULT_NO_AEAD );
    header.Append( tag.GetConstBufferPtr(), tag.GetDataSize() );

    m_output = &output;
    if ( header.GetDataSize() != m_output->Write( header.GetConstBufferPtr(), 1, header.GetDataSize() ) )
        return Fail( CSealedFileFormat::RESULT_IO_ERROR );
    m_sealedSize = header.GetDataSize();
    m_segmentSize = segmentSize;
    // sized once: the plaintext never moves to new memory, so wiping the buffer wipes every copy
    m_plain.SetDataSize( 0 );
    m_plain.SetBufferSize( segmentSize );
    m_sealed.SetDataSize( 0 );
    m_sealed.SetBufferSize( segmentSize + CSealedFileFormat::TagSize );
    m_hash.Reset();
    m_state = STATE_WRITING;
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::BeginFile( const CORE::CString& path    ,
                              const UInt8* key             ,
                              const void* context          ,
                              UInt32 contextSize           ,
                              UInt32 segmentSize           )
{GUCEF_TRACE;

    if ( STATE_WRITING == m_state )
        return CSealedFileFormat::RESULT_INVALID_ARGUMENT;
    if ( path.IsNULLOrEmpty() )
    {
        m_result = CSealedFileFormat::RESULT_INVALID_ARGUMENT;
        m_state = STATE_FAILED;
        return m_result;
    }
    const CORE::CString temporaryPath = GetTemporaryPath( path );

    // a temporary file of this path is what a writer that crashed left: never a file of anyone else
    if ( CORE::FileExists( temporaryPath ) && !CORE::DeleteFile( temporaryPath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileWriter: the temporary file \"" << temporaryPath << "\" of an earlier write cannot be removed" );
        m_result = CSealedFileFormat::RESULT_IO_ERROR;
        m_state = STATE_FAILED;
        return m_result;
    }
    // written through the descriptor of the exclusive creation: the path is never opened again, so nothing put there
    // after the creation (a link to another file) is written to
    CORE::CString problem;
    const int fd = CORE::OpenNewOwnerOnlyFile( temporaryPath, problem );
    if ( fd < 0 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileWriter: the temporary file \"" << temporaryPath << "\" cannot be made: " << problem );
        m_result = CSealedFileFormat::RESULT_IO_ERROR;
        m_state = STATE_FAILED;
        return m_result;
    }
    CORE::CFileAccess* file = GUCEF_NEW CORE::CFileAccess();
    if ( !file->OpenFromFileDescriptor( fd, "wb", true ) )
    {
        GUCEF_DELETE file;
        CORE::DeleteFile( temporaryPath );
        m_result = CSealedFileFormat::RESULT_IO_ERROR;
        m_state = STATE_FAILED;
        return m_result;
    }
    m_ownedFile = file;
    m_temporaryPath = temporaryPath;
    m_path = path;
    EResult result = Begin( *file, key, context, contextSize, segmentSize );
    if ( CSealedFileFormat::RESULT_OK != result )
    {
        // Begin() failed before it took the output: the temporary file is removed here
        ReleaseOutput( true );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::SealSegment( bool isFinal )
{GUCEF_TRACE;

    if ( HeaderTagIndex == m_segmentIndex )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    UInt8 nonce[ CAuthCrypto::NonceSize ];
    UInt8 aad[ CSealedFileFormat::SegmentAadSize ];
    CSealedFileFormat::MakeNonce( m_noncePrefix, m_segmentIndex, nonce );
    CSealedFileFormat::MakeSegmentAad( m_headerDigest, m_segmentIndex, isFinal, aad );
    m_sealed.SetDataSize( 0 );
    if ( !CAuthCrypto::AeadSeal( *m_aead, nonce, aad, sizeof( aad ), m_plain.GetConstBufferPtr(), m_plainFill, m_sealed ) ||
         m_sealed.GetDataSize() != m_plainFill + CSealedFileFormat::TagSize )
        return Fail( CSealedFileFormat::RESULT_NO_AEAD );
    if ( m_sealed.GetDataSize() != m_output->Write( m_sealed.GetConstBufferPtr(), 1, m_sealed.GetDataSize() ) )
        return Fail( CSealedFileFormat::RESULT_IO_ERROR );
    m_hash.Update( m_plain.GetConstBufferPtr(), m_plainFill );
    m_sealedSize += m_sealed.GetDataSize();
    m_plainFill = 0;
    m_plain.SetDataSize( 0 );
    ++m_segmentIndex;
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::Write( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( STATE_WRITING != m_state )
        return STATE_FAILED == m_state ? m_result : CSealedFileFormat::RESULT_INVALID_ARGUMENT;
    if ( GUCEF_NULL == data && size > 0 )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    const UInt8* bytes = static_cast< const UInt8* >( data );
    while ( size > 0 )
    {
        // a full segment is sealed only now that more data follows: the last segment is sealed by Finish()
        if ( m_plainFill == m_segmentSize )
        {
            EResult result = SealSegment( false );
            if ( CSealedFileFormat::RESULT_OK != result )
                return result;
        }
        const UInt32 room = m_segmentSize - m_plainFill;
        const UInt32 count = size < room ? size : room;
        memcpy( static_cast< UInt8* >( m_plain.GetBufferPtr() ) + m_plainFill, bytes, count );
        m_plainFill += count;
        m_plain.SetDataSize( m_plainFill );
        m_plaintextSize += count;
        bytes += count;
        size -= count;
    }
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::WriteFrom( CORE::CIOAccess& input, UInt64 maxBytes, UInt64* bytesRead )
{GUCEF_TRACE;

    if ( GUCEF_NULL != bytesRead )
        *bytesRead = 0;
    if ( STATE_WRITING != m_state )
        return STATE_FAILED == m_state ? m_result : CSealedFileFormat::RESULT_INVALID_ARGUMENT;
    UInt64 taken = 0;
    while ( taken < maxBytes )
    {
        if ( m_plainFill == m_segmentSize )
        {
            // one byte ahead tells whether the full segment is the last one
            UInt8 next = 0;
            if ( 1 != input.Read( &next, 1, 1 ) )
            {
                if ( !input.Eof() )
                {
                    if ( GUCEF_NULL != bytesRead )
                        *bytesRead = taken;
                    return Fail( CSealedFileFormat::RESULT_IO_ERROR );
                }
                break;
            }
            EResult result = SealSegment( false );
            if ( CSealedFileFormat::RESULT_OK != result )
                return result;
            static_cast< UInt8* >( m_plain.GetBufferPtr() )[ 0 ] = next;
            m_plainFill = 1;
            m_plain.SetDataSize( 1 );
            m_plaintextSize += 1;
            ++taken;
            continue;
        }
        UInt64 wanted = m_segmentSize - m_plainFill;
        if ( wanted > maxBytes - taken )
            wanted = maxBytes - taken;
        const UInt32 count = input.Read( static_cast< UInt8* >( m_plain.GetBufferPtr() ) + m_plainFill, 1, (UInt32) wanted );
        m_plainFill += count;
        m_plain.SetDataSize( m_plainFill );
        m_plaintextSize += count;
        taken += count;
        if ( count < wanted )
        {
            // as with fread(): less than asked is the end of the input or a failure, and only Eof() tells the end
            if ( !input.Eof() )
            {
                if ( GUCEF_NULL != bytesRead )
                    *bytesRead = taken;
                return Fail( CSealedFileFormat::RESULT_IO_ERROR );
            }
            break;
        }
    }
    if ( GUCEF_NULL != bytesRead )
        *bytesRead = taken;
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::ExpectPlaintextDigest( const UInt8* digest )
{GUCEF_TRACE;

    if ( STATE_WRITING != m_state )
        return STATE_FAILED == m_state ? m_result : CSealedFileFormat::RESULT_INVALID_ARGUMENT;
    if ( GUCEF_NULL == digest )
        return Fail( CSealedFileFormat::RESULT_INVALID_ARGUMENT );
    memcpy( m_expectedDigest, digest, sizeof( m_expectedDigest ) );
    m_haveExpectedDigest = true;
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::Finish( void )
{GUCEF_TRACE;

    if ( STATE_WRITING != m_state )
        return STATE_FAILED == m_state ? m_result : CSealedFileFormat::RESULT_INVALID_ARGUMENT;
    EResult result = SealSegment( true );
    if ( CSealedFileFormat::RESULT_OK != result )
        return result;
    m_hash.Final( m_plaintextDigest );
    if ( m_haveExpectedDigest && !CAuthCrypto::ConstantTimeEquals( m_plaintextDigest, m_expectedDigest, sizeof( m_expectedDigest ) ) )
    {
        memset( m_plaintextDigest, 0, sizeof( m_plaintextDigest ) );
        return Fail( CSealedFileFormat::RESULT_DIGEST_MISMATCH );
    }
    m_output->Flush();
    if ( GUCEF_NULL != m_ownedFile )
    {
        if ( !m_ownedFile->Sync() )
            return Fail( CSealedFileFormat::RESULT_IO_ERROR );
        m_ownedFile->Close();
        if ( !CORE::MoveFileAtomically( m_temporaryPath, m_path, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileWriter: \"" << m_temporaryPath << "\" cannot be moved over \"" << m_path << "\"" );
            return Fail( CSealedFileFormat::RESULT_IO_ERROR );
        }
        // the rename is durable once the directory is: until then a power loss may bring back the old file or none
        if ( !CORE::SyncDirectory( CORE::StripFilename( m_path ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileWriter: the directory of \"" << m_path << "\" cannot be synced after the move" );
            return Fail( CSealedFileFormat::RESULT_IO_ERROR );
        }
        GUCEF_DELETE m_ownedFile;
        m_ownedFile = GUCEF_NULL;
    }
    m_output = GUCEF_NULL;
    m_temporaryPath.Clear();
    WipeSecrets();
    m_state = STATE_FINISHED;
    return CSealedFileFormat::RESULT_OK;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileWriter::Abort( void )
{GUCEF_TRACE;

    if ( STATE_WRITING == m_state )
    {
        m_result = CSealedFileFormat::RESULT_INVALID_ARGUMENT;
        m_state = STATE_FAILED;
    }
    ReleaseOutput( true );
    WipeSecrets();
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileWriter::IsWriting( void ) const
{GUCEF_TRACE;

    return STATE_WRITING == m_state;
}

/*-------------------------------------------------------------------------*/

CSealedFileWriter::EResult
CSealedFileWriter::GetResult( void ) const
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

UInt64
CSealedFileWriter::GetPlaintextSize( void ) const
{GUCEF_TRACE;

    return m_plaintextSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CSealedFileWriter::GetSealedSize( void ) const
{GUCEF_TRACE;

    return m_sealedSize;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileWriter::GetPlaintextDigest( UInt8* digest ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == digest || STATE_FINISHED != m_state )
        return false;
    memcpy( digest, m_plaintextDigest, sizeof( m_plaintextDigest ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSealedFileWriter::GetPlaintextDigestHex( void ) const
{GUCEF_TRACE;

    if ( STATE_FINISHED != m_state )
        return CORE::CString::Empty;
    return CORE::ConvertBytesToLowerHexString( m_plaintextDigest, sizeof( m_plaintextDigest ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
