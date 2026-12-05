/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_DRN_CDRNRESOURCEINFO_H
#include "gucefDRN_CDRNResourceInfo.h"
#define GUCEF_DRN_CDRNRESOURCEINFO_H
#endif /* GUCEF_DRN_CDRNRESOURCEINFO_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleaseBlobIO.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CReleaseBlobIO::LeafSize = DRN::DRN_RESOURCE_CHUNK_SIZE;
const char* CReleaseBlobIO::CancelledError = "cancelled";
const CORE::CString CReleaseBlobIO::CompressionCodecFamily = "CompressionCodec";
const CORE::CString CReleaseBlobIO::ZlibCodecName = "zlib";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The compressed bytes given to the decoder at once: zlib expands by at most about 1000 times, this bounds the output */
const UInt32 DecodeInputStepBytes = 16 * 1024;

/*-------------------------------------------------------------------------*/

/** Hashes content that arrives in pieces of any size as the leaves of the DRN hash tree */
struct SLeafHasher
{
    DRN::CDRNResourceHasher hasher;
    CORE::CDynamicBuffer pending;
    UInt64 leafCount;
    CORE::CDynamicBuffer* output;

    explicit SLeafHasher( CORE::CDynamicBuffer* leafOutput )
        : hasher()
        , pending( CReleaseBlobIO::LeafSize, true )
        , leafCount( 0 )
        , output( leafOutput )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != output )
            output->SetDataSize( 0 );
    }

    void EmitLeaf( const void* data, UInt32 size )
    {GUCEF_TRACE;

        UInt8 leaf[ CReleaseBlobIO::HashSize ];
        hasher.HashLeaf( data, size, leaf );
        if ( GUCEF_NULL != output )
            output->Append( leaf, CReleaseBlobIO::HashSize, true );
        ++leafCount;
    }

    void Update( const UInt8* data, UInt32 size )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == output )
            return;
        while ( size > 0 )
        {
            const UInt32 room = CReleaseBlobIO::LeafSize - pending.GetDataSize();
            const UInt32 take = size < room ? size : room;
            pending.Append( data, take, true );
            data += take;
            size -= take;
            if ( pending.GetDataSize() == CReleaseBlobIO::LeafSize )
            {
                EmitLeaf( pending.GetConstBufferPtr(), pending.GetDataSize() );
                pending.SetDataSize( 0 );
            }
        }
    }

    void Final( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != output && pending.GetDataSize() > 0 )
        {
            EmitLeaf( pending.GetConstBufferPtr(), pending.GetDataSize() );
            pending.SetDataSize( 0 );
        }
    }
};

/*-------------------------------------------------------------------------*/

bool
IsCancelled( CReleasePublishProgress* progress )
{GUCEF_TRACE;

    return GUCEF_NULL != progress && progress->IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

/** Reads until the buffer is full or the content ends: a short read before the end does not split a leaf */
UInt32
ReadFully( CORE::CIOAccess& access, UInt8* buffer, UInt32 size )
{GUCEF_TRACE;

    UInt32 total = 0;
    while ( total < size )
    {
        UInt32 read = access.Read( buffer + total, 1, size - total );
        if ( 0 == read )
            break;
        total += read;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

/** Writes all of the bytes or fails */
bool
WriteFully( CORE::CIOAccess& access, const void* data, UInt32 size )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    UInt32 total = 0;
    while ( total < size )
    {
        UInt32 written = access.Write( bytes + total, 1, size - total );
        if ( 0 == written )
            return false;
        total += written;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
OpenForReading( VFS::CVFS& vfs, const CORE::CString& path, VFS::TBasicVfsResourcePtr& file, CORE::IOAccessPtr& access, CORE::CString& error )
{GUCEF_TRACE;

    file = vfs.GetFile( path, "rb", false );
    if ( !file.IsNULL() )
        access = file->GetAccess();
    if ( file.IsNULL() || access.IsNULL() || !access->IsValid() )
    {
        error = "cannot open \"" + path + "\" for reading";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
OpenForWriting( VFS::CVFS& vfs, const CORE::CString& path, VFS::TBasicVfsResourcePtr& file, CORE::IOAccessPtr& access, CORE::CString& error )
{GUCEF_TRACE;

    file = vfs.GetFile( path, "wb", true );
    if ( !file.IsNULL() )
        access = file->GetAccess();
    if ( file.IsNULL() || access.IsNULL() || !access->IsValid() )
    {
        error = "cannot open \"" + path + "\" for writing";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Closes a written file, so it can be renamed on every platform; false when the last bytes did not reach it */
bool
CloseWritten( VFS::TBasicVfsResourcePtr& file, CORE::IOAccessPtr& access )
{GUCEF_TRACE;

    bool ok = true;
    if ( !access.IsNULL() )
    {
        access->Flush();
        ok = access->IsValid();
        access->Close();
    }
    access.Unlink();
    file.Unlink();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
GetZlibInstance( bool encode, CORE::CICodecInstancePtr& instance, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CReleaseBlobIO::CompressionCodecFamily, CReleaseBlobIO::ZlibCodecName );
    const UInt32 needed = encode ? GUCEF_CODEC_CAPABILITY_ENCODE : GUCEF_CODEC_CAPABILITY_DECODE;
    if ( codec.IsNULL() || needed != ( codec->GetCapabilities() & needed ) )
    {
        error = "there is no zlib codec (codecspluginZLIB)";
        return false;
    }
    CORE::CValueList params;
    if ( !codec->CreateInstance( params, instance ) || instance.IsNULL() )
    {
        error = "the zlib codec gives no codec instance";
        return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt64
CReleaseBlobIO::GetLeafCount( UInt64 size )
{GUCEF_TRACE;

    return DRN::CDRNResourceInfo::ChunkCountFor( size );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::IsZlibAvailable( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CompressionCodecFamily, ZlibCodecName );
    const UInt32 needed = GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_INSTANCES;
    return !codec.IsNULL() && needed == ( codec->GetCapabilities() & needed );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::HashFile( VFS::CVFS& vfs                         ,
                          const CORE::CString& path              ,
                          UInt64 expectedSize                    ,
                          UInt32 chunkBytes                      ,
                          UInt8* sha256                          ,
                          UInt8* leafHashes                      ,
                          CReleasePublishProgress* progress      ,
                          CORE::CString& error                   )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr file;
    CORE::IOAccessPtr access;
    if ( !OpenForReading( vfs, path, file, access, error ) )
        return false;

    CORE::CDynamicBuffer buffer( chunkBytes, true );
    if ( GUCEF_NULL != progress )
        progress->NoteChunkBuffer( buffer.GetBufferSize() );
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    DRN::CDRNResourceHasher contentHasher;
    DRN::CDRNResourceHasher leafHasher;
    contentHasher.Begin();
    UInt64 total = 0;
    UInt64 leafIndex = 0;
    for ( ;; )
    {
        if ( IsCancelled( progress ) )
        {
            error = CancelledError;
            return false;
        }
        const UInt32 read = ReadFully( *access, chunk, chunkBytes );
        if ( 0 == read )
            break;
        total += read;
        if ( total > expectedSize )
        {
            error = "\"" + path + "\" grew while it was read: it has more than " + CORE::ToString( expectedSize ) + " bytes";
            return false;
        }
        contentHasher.Update( chunk, read );
        if ( GUCEF_NULL != leafHashes )
        {
            for ( UInt32 offset=0; offset<read; offset+=LeafSize, ++leafIndex )
            {
                const UInt32 leafBytes = ( read - offset ) < LeafSize ? ( read - offset ) : LeafSize;
                leafHasher.HashLeaf( chunk + offset, leafBytes, leafHashes + leafIndex * HashSize );
            }
        }
        if ( GUCEF_NULL != progress )
            progress->AddBytesHashed( read );
        if ( read < chunkBytes )
            break;
    }
    if ( total != expectedSize )
    {
        error = "\"" + path + "\" has " + CORE::ToString( total ) + " bytes, " + CORE::ToString( expectedSize ) + " were expected: it changed while it was read";
        return false;
    }
    contentHasher.Final( sha256 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::HashLeafRange( VFS::CVFS& vfs                    ,
                               const CORE::CString& path         ,
                               UInt64 expectedSize               ,
                               UInt64 firstLeaf                  ,
                               UInt64 leafCount                  ,
                               UInt32 chunkBytes                 ,
                               UInt8* leafHashes                 ,
                               CReleasePublishProgress* progress ,
                               CORE::CString& error              )
{GUCEF_TRACE;

    const UInt64 totalLeaves = GetLeafCount( expectedSize );
    if ( firstLeaf > totalLeaves || leafCount > totalLeaves - firstLeaf )
    {
        error = "the leaves asked for are outside \"" + path + "\"";
        return false;
    }

    VFS::TBasicVfsResourcePtr file;
    CORE::IOAccessPtr access;
    if ( !OpenForReading( vfs, path, file, access, error ) )
        return false;

    const UInt64 start = firstLeaf * LeafSize;
    const UInt64 endLeafOffset = ( firstLeaf + leafCount ) * LeafSize;
    const UInt64 end = endLeafOffset < expectedSize ? endLeafOffset : expectedSize;
    if ( 0 != access->Setpos( start ) )
    {
        error = "cannot go to byte " + CORE::ToString( start ) + " of \"" + path + "\"";
        return false;
    }

    CORE::CDynamicBuffer buffer( chunkBytes, true );
    if ( GUCEF_NULL != progress )
        progress->NoteChunkBuffer( buffer.GetBufferSize() );
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    DRN::CDRNResourceHasher leafHasher;
    UInt64 position = start;
    UInt64 leafIndex = 0;
    while ( position < end )
    {
        if ( IsCancelled( progress ) )
        {
            error = CancelledError;
            return false;
        }
        const UInt64 left = end - position;
        const UInt32 want = left < chunkBytes ? (UInt32) left : chunkBytes;
        const UInt32 read = ReadFully( *access, chunk, want );
        if ( read != want )
        {
            error = "\"" + path + "\" ended at byte " + CORE::ToString( position + read ) + ", " + CORE::ToString( expectedSize ) + " were expected: it changed while it was read";
            return false;
        }
        for ( UInt32 offset=0; offset<read; offset+=LeafSize, ++leafIndex )
        {
            const UInt32 leafBytes = ( read - offset ) < LeafSize ? ( read - offset ) : LeafSize;
            leafHasher.HashLeaf( chunk + offset, leafBytes, leafHashes + leafIndex * HashSize );
        }
        position += read;
        if ( GUCEF_NULL != progress )
            progress->AddBytesHashed( read );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::CopyContent( VFS::CVFS& vfs                      ,
                             const CORE::CString& sourcePath     ,
                             const CORE::CString& targetPath     ,
                             UInt64 expectedSize                 ,
                             UInt32 chunkBytes                   ,
                             UInt8* sha256                       ,
                             CReleasePublishProgress* progress   ,
                             CORE::CString& error                )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr source;
    CORE::IOAccessPtr sourceAccess;
    if ( !OpenForReading( vfs, sourcePath, source, sourceAccess, error ) )
        return false;
    VFS::TBasicVfsResourcePtr target;
    CORE::IOAccessPtr targetAccess;
    if ( !OpenForWriting( vfs, targetPath, target, targetAccess, error ) )
        return false;

    CORE::CDynamicBuffer buffer( chunkBytes, true );
    if ( GUCEF_NULL != progress )
        progress->NoteChunkBuffer( buffer.GetBufferSize() );
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    DRN::CDRNResourceHasher contentHasher;
    contentHasher.Begin();
    UInt64 total = 0;
    for ( ;; )
    {
        if ( IsCancelled( progress ) )
        {
            CloseWritten( target, targetAccess );
            error = CancelledError;
            return false;
        }
        const UInt32 read = ReadFully( *sourceAccess, chunk, chunkBytes );
        if ( 0 == read )
            break;
        total += read;
        if ( total > expectedSize )
        {
            CloseWritten( target, targetAccess );
            error = "\"" + sourcePath + "\" grew while it was copied";
            return false;
        }
        contentHasher.Update( chunk, read );
        if ( !WriteFully( *targetAccess, chunk, read ) )
        {
            CloseWritten( target, targetAccess );
            error = "cannot write \"" + targetPath + "\"";
            return false;
        }
        if ( GUCEF_NULL != progress )
            progress->AddBytesHashed( read );
        if ( read < chunkBytes )
            break;
    }
    if ( !CloseWritten( target, targetAccess ) )
    {
        error = "cannot complete \"" + targetPath + "\"";
        return false;
    }
    if ( total != expectedSize )
    {
        error = "\"" + sourcePath + "\" has " + CORE::ToString( total ) + " bytes, " + CORE::ToString( expectedSize ) + " were expected: it changed while it was copied";
        return false;
    }
    contentHasher.Final( sha256 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::ZlibEncodeFile( VFS::CVFS& vfs                    ,
                                const CORE::CString& sourcePath   ,
                                const CORE::CString& targetPath   ,
                                UInt64 expectedSize               ,
                                UInt32 chunkBytes                 ,
                                UInt8* sha256                     ,
                                UInt64& storedSize                ,
                                CReleasePublishProgress* progress ,
                                CORE::CString& error              )
{GUCEF_TRACE;

    storedSize = 0;
    CORE::CICodecInstancePtr encoder;
    if ( !GetZlibInstance( true, encoder, error ) )
        return false;

    VFS::TBasicVfsResourcePtr source;
    CORE::IOAccessPtr sourceAccess;
    if ( !OpenForReading( vfs, sourcePath, source, sourceAccess, error ) )
        return false;
    VFS::TBasicVfsResourcePtr target;
    CORE::IOAccessPtr targetAccess;
    if ( !OpenForWriting( vfs, targetPath, target, targetAccess, error ) )
        return false;

    CORE::CDynamicBuffer buffer( chunkBytes, true );
    CORE::CDynamicBuffer encoded( true );       // grows to the output of a chunk: about the chunk at most, less when it compresses
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    DRN::CDRNResourceHasher contentHasher;
    contentHasher.Begin();
    UInt64 total = 0;
    bool first = true;
    bool ended = false;
    while ( !ended )
    {
        if ( IsCancelled( progress ) )
        {
            CloseWritten( target, targetAccess );
            error = CancelledError;
            return false;
        }
        const UInt32 read = ReadFully( *sourceAccess, chunk, chunkBytes );
        total += read;
        if ( total > expectedSize )
        {
            CloseWritten( target, targetAccess );
            error = "\"" + sourcePath + "\" grew while it was encoded";
            return false;
        }
        ended = read < chunkBytes;
        contentHasher.Update( chunk, read );

        UInt32 flags = GUCEF_CODEC_PROCESS_ENCODE | ( first ? GUCEF_CODEC_PROCESS_BEGIN : GUCEF_CODEC_PROCESS_UPDATE );
        if ( ended )
            flags |= GUCEF_CODEC_PROCESS_FINAL;
        first = false;
        encoded.SetDataSize( 0 );
        if ( !encoder->Process( flags, chunk, read, GUCEF_NULL, encoded ) )
        {
            CloseWritten( target, targetAccess );
            error = "zlib failed to encode \"" + sourcePath + "\": " + encoder->GetLastErrorMessage();
            return false;
        }
        if ( GUCEF_NULL != progress )
        {
            progress->NoteChunkBuffer( buffer.GetBufferSize() + encoded.GetBufferSize() );
            progress->AddBytesHashed( read );
        }
        if ( encoded.GetDataSize() > 0 && !WriteFully( *targetAccess, encoded.GetConstBufferPtr(), encoded.GetDataSize() ) )
        {
            CloseWritten( target, targetAccess );
            error = "cannot write \"" + targetPath + "\"";
            return false;
        }
        storedSize += encoded.GetDataSize();
    }
    if ( !CloseWritten( target, targetAccess ) )
    {
        error = "cannot complete \"" + targetPath + "\"";
        return false;
    }
    if ( total != expectedSize )
    {
        error = "\"" + sourcePath + "\" has " + CORE::ToString( total ) + " bytes, " + CORE::ToString( expectedSize ) + " were expected: it changed while it was encoded";
        return false;
    }
    contentHasher.Final( sha256 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::HashBlob( VFS::CVFS& vfs                         ,
                          const CORE::CString& blobPath          ,
                          const CORE::CString& encoding          ,
                          UInt32 chunkBytes                      ,
                          UInt8* sha256                          ,
                          UInt64& contentSize                    ,
                          CORE::CDynamicBuffer* leafHashes       ,
                          CReleasePublishProgress* progress      ,
                          CORE::CString& error                   )
{GUCEF_TRACE;

    contentSize = 0;
    const bool zlib = encoding == ZlibCodecName;
    if ( !zlib && encoding != "identity" )
    {
        error = "the encoding \"" + encoding + "\" is not known";
        return false;
    }
    CORE::CICodecInstancePtr decoder;
    if ( zlib && !GetZlibInstance( false, decoder, error ) )
        return false;

    VFS::TBasicVfsResourcePtr file;
    CORE::IOAccessPtr access;
    if ( !OpenForReading( vfs, blobPath, file, access, error ) )
        return false;

    CORE::CDynamicBuffer buffer( chunkBytes, true );
    CORE::CDynamicBuffer decoded;
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );

    DRN::CDRNResourceHasher contentHasher;
    contentHasher.Begin();
    SLeafHasher leaves( leafHashes );
    bool first = true;
    bool ended = false;
    while ( !ended )
    {
        if ( IsCancelled( progress ) )
        {
            error = CancelledError;
            return false;
        }
        const UInt32 want = zlib ? ( DecodeInputStepBytes < chunkBytes ? DecodeInputStepBytes : chunkBytes ) : chunkBytes;
        const UInt32 read = ReadFully( *access, chunk, want );
        ended = read < want;
        const UInt8* content = chunk;
        UInt32 contentBytes = read;
        if ( zlib )
        {
            UInt32 flags = GUCEF_CODEC_PROCESS_DECODE | ( first ? GUCEF_CODEC_PROCESS_BEGIN : GUCEF_CODEC_PROCESS_UPDATE );
            if ( ended )
                flags |= GUCEF_CODEC_PROCESS_FINAL;
            decoded.SetDataSize( 0 );
            if ( !decoder->Process( flags, chunk, read, GUCEF_NULL, decoded ) )
            {
                error = "\"" + blobPath + "\" is not valid zlib data: " + decoder->GetLastErrorMessage();
                return false;
            }
            content = static_cast< const UInt8* >( decoded.GetConstBufferPtr() );
            contentBytes = decoded.GetDataSize();
        }
        first = false;
        if ( contentBytes > 0 )
        {
            contentHasher.Update( content, contentBytes );
            leaves.Update( content, contentBytes );
            contentSize += contentBytes;
        }
        if ( GUCEF_NULL != progress )
        {
            progress->NoteChunkBuffer( buffer.GetBufferSize() + decoded.GetBufferSize() );
            progress->AddBytesHashed( contentBytes );
        }
    }
    leaves.Final();
    contentHasher.Final( sha256 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::ZlibDecodeFile( VFS::CVFS& vfs                    ,
                                const CORE::CString& blobPath     ,
                                const CORE::CString& targetPath   ,
                                UInt32 chunkBytes                 ,
                                CORE::CString& error              )
{GUCEF_TRACE;

    CORE::CICodecInstancePtr decoder;
    if ( !GetZlibInstance( false, decoder, error ) )
        return false;
    VFS::TBasicVfsResourcePtr source;
    CORE::IOAccessPtr sourceAccess;
    if ( !OpenForReading( vfs, blobPath, source, sourceAccess, error ) )
        return false;
    VFS::TBasicVfsResourcePtr target;
    CORE::IOAccessPtr targetAccess;
    if ( !OpenForWriting( vfs, targetPath, target, targetAccess, error ) )
        return false;

    const UInt32 step = DecodeInputStepBytes < chunkBytes ? DecodeInputStepBytes : chunkBytes;
    CORE::CDynamicBuffer buffer( step, true );
    CORE::CDynamicBuffer decoded;
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );
    bool first = true;
    bool ended = false;
    while ( !ended )
    {
        const UInt32 read = ReadFully( *sourceAccess, chunk, step );
        ended = read < step;
        UInt32 flags = GUCEF_CODEC_PROCESS_DECODE | ( first ? GUCEF_CODEC_PROCESS_BEGIN : GUCEF_CODEC_PROCESS_UPDATE );
        if ( ended )
            flags |= GUCEF_CODEC_PROCESS_FINAL;
        first = false;
        decoded.SetDataSize( 0 );
        if ( !decoder->Process( flags, chunk, read, GUCEF_NULL, decoded ) )
        {
            CloseWritten( target, targetAccess );
            error = "\"" + blobPath + "\" is not valid zlib data: " + decoder->GetLastErrorMessage();
            return false;
        }
        if ( decoded.GetDataSize() > 0 && !WriteFully( *targetAccess, decoded.GetConstBufferPtr(), decoded.GetDataSize() ) )
        {
            CloseWritten( target, targetAccess );
            error = "cannot write \"" + targetPath + "\"";
            return false;
        }
    }
    if ( !CloseWritten( target, targetAccess ) )
    {
        error = "cannot complete \"" + targetPath + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseBlobIO::ComputeMerkleRoot( UInt64 size, const UInt8* leafHashes, CORE::CString& merkleRootHex )
{GUCEF_TRACE;

    merkleRootHex.Clear();
    DRN::CDRNResourceHashTree tree;
    if ( !tree.Reset( size ) )
        return false;
    const UInt64 leafCount = tree.GetLeafCount();
    for ( UInt64 i=0; i<leafCount; ++i )
    {
        if ( !tree.SetLeafHash( i, leafHashes + i * HashSize ) )
            return false;
    }
    DRN::CDRNResourceHasher hasher;
    UInt8 root[ HashSize ];
    if ( !tree.Finish( hasher ) || !tree.GetRoot( root ) )
        return false;
    merkleRootHex = CORE::ConvertBytesToLowerHexString( root, HashSize );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
