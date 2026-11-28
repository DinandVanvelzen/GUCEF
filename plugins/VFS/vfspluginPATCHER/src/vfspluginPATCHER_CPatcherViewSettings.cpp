/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFS_CVFSFETCHSCHEDULER_H
#include "gucefVFS_CVfsFetchScheduler.h"
#define GUCEF_VFS_CVFSFETCHSCHEDULER_H
#endif /* GUCEF_VFS_CVFSFETCHSCHEDULER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "vfspluginPATCHER_CPatcherViewSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CPatcherViewSettings::KeyPointerUri = "pointerUri";
const char* CPatcherViewSettings::KeyManifestUri = "manifestUri";
const char* CPatcherViewSettings::KeySignatureUri = "signatureUri";
const char* CPatcherViewSettings::KeyProduct = "product";
const char* CPatcherViewSettings::KeyChannel = "channel";
const char* CPatcherViewSettings::KeyTrustedKeys = "trustedKeys";
const char* CPatcherViewSettings::KeyTrustedKeysFile = "trustedKeysFile";
const char* CPatcherViewSettings::KeyBlobBase = "blobBase";
const char* CPatcherViewSettings::KeyMinimumSequence = "minimumSequence";
const char* CPatcherViewSettings::KeyMaxDocumentBytes = "maxDocumentBytes";
const char* CPatcherViewSettings::KeyDocumentCodec = "documentCodec";
const char* CPatcherViewSettings::KeyMaxFiles = "maxFiles";
const char* CPatcherViewSettings::KeyVerifyBlobs = "verifyBlobs";
const char* CPatcherViewSettings::KeyVerifyInMemoryMaxBytes = "verifyInMemoryMaxBytes";
const char* CPatcherViewSettings::KeyMaxDecodedBlobBytes = "maxDecodedBlobBytes";
const char* CPatcherViewSettings::KeyBlobMemoryMaxBytes = "blobMemoryMaxBytes";
const char* CPatcherViewSettings::KeyListReleaseFiles = "listReleaseFiles";
const char* CPatcherViewSettings::KeyMetadataTtlMs = "metadataTtlMs";
const char* CPatcherViewSettings::KeyMaxCachedEntries = "maxCachedEntries";
const char* CPatcherViewSettings::KeyBlockCacheFolder = "blockCacheFolder";
const char* CPatcherViewSettings::KeyBlockCacheMaxBytes = "blockCacheMaxBytes";
const char* CPatcherViewSettings::KeyBlockCacheBlockBytes = "blockCacheBlockBytes";
const char* CPatcherViewSettings::KeyCacheIdentity = "cacheIdentity";
const char* CPatcherViewSettings::KeyReadAheadAfterBlocks = "readAheadAfterBlocks";
const char* CPatcherViewSettings::KeyReadAheadBlocks = "readAheadBlocks";
const char* CPatcherViewSettings::KeyMaxBlocksPerFetch = "maxBlocksPerFetch";
const char* CPatcherViewSettings::KeyMaxBackgroundFetches = "maxBackgroundFetches";
const char* CPatcherViewSettings::KeyMaxQueuedFetches = "maxQueuedFetches";
const char* CPatcherViewSettings::KeyFetchThreadPool = "fetchThreadPool";
const char* CPatcherViewSettings::KeyRefetchPinned = "refetchPinned";
const char* CPatcherViewSettings::KeyOfflineListings = "offlineListings";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
ReadString( const CORE::CValueList& values, const char* key, CORE::CString& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsString( target, true ).Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

void
ReadUInt32( const CORE::CValueList& values, const char* key, UInt32& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsUInt32( target, true );
}

/*-------------------------------------------------------------------------*/

void
ReadUInt64( const CORE::CValueList& values, const char* key, UInt64& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsUInt64( target, true );
}

/*-------------------------------------------------------------------------*/

void
ReadBool( const CORE::CValueList& values, const char* key, bool& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsBool( target, true );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewSettings::CPatcherViewSettings( void )
    : pointerUri()
    , manifestUri()
    , signatureUri()
    , product()
    , channel()
    , trustedKeys()
    , trustedKeysFile()
    , blobBase()
    , minimumSequence( 0 )
    , maxDocumentBytes( ::GUCEF::PATCHER::CSignedDocument::DefaultMaxDocumentSize )
    , documentCodec( "json" )
    , maxFiles( ::GUCEF::PATCHER::CReleaseDocumentRules::MaxFiles )
    , verifyBlobs( true )
    , verifyInMemoryMaxBytes( 64 * 1024 * 1024 )
    , maxDecodedBlobBytes( 512 * 1024 * 1024 )
    , blobMemoryMaxBytes( 128 * 1024 * 1024 )
    , listReleaseFiles( false )
    , metadataTtlMs( 600000 )
    , maxCachedEntries( 16384 )
    , blockCacheFolder()
    , blockCacheMaxBytes( 0 )
    , blockCacheBlockBytes( 0 )
    , cacheIdentity()
    , readAheadAfterBlocks( 2 )
    , readAheadBlocks( 8 )
    , maxBlocksPerFetch( 16 )
    , maxBackgroundFetches( 8 )
    , maxQueuedFetches( 256 )
    , fetchThreadPool( VFS::CVfsFetchScheduler::DefaultThreadPoolName )
    , refetchPinned( true )
    , offlineListings( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewSettings::CPatcherViewSettings( const CPatcherViewSettings& src )
    : pointerUri( src.pointerUri )
    , manifestUri( src.manifestUri )
    , signatureUri( src.signatureUri )
    , product( src.product )
    , channel( src.channel )
    , trustedKeys( src.trustedKeys )
    , trustedKeysFile( src.trustedKeysFile )
    , blobBase( src.blobBase )
    , minimumSequence( src.minimumSequence )
    , maxDocumentBytes( src.maxDocumentBytes )
    , documentCodec( src.documentCodec )
    , maxFiles( src.maxFiles )
    , verifyBlobs( src.verifyBlobs )
    , verifyInMemoryMaxBytes( src.verifyInMemoryMaxBytes )
    , maxDecodedBlobBytes( src.maxDecodedBlobBytes )
    , blobMemoryMaxBytes( src.blobMemoryMaxBytes )
    , listReleaseFiles( src.listReleaseFiles )
    , metadataTtlMs( src.metadataTtlMs )
    , maxCachedEntries( src.maxCachedEntries )
    , blockCacheFolder( src.blockCacheFolder )
    , blockCacheMaxBytes( src.blockCacheMaxBytes )
    , blockCacheBlockBytes( src.blockCacheBlockBytes )
    , cacheIdentity( src.cacheIdentity )
    , readAheadAfterBlocks( src.readAheadAfterBlocks )
    , readAheadBlocks( src.readAheadBlocks )
    , maxBlocksPerFetch( src.maxBlocksPerFetch )
    , maxBackgroundFetches( src.maxBackgroundFetches )
    , maxQueuedFetches( src.maxQueuedFetches )
    , fetchThreadPool( src.fetchThreadPool )
    , refetchPinned( src.refetchPinned )
    , offlineListings( src.offlineListings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewSettings&
CPatcherViewSettings::operator=( const CPatcherViewSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        pointerUri = src.pointerUri;
        manifestUri = src.manifestUri;
        signatureUri = src.signatureUri;
        product = src.product;
        channel = src.channel;
        trustedKeys = src.trustedKeys;
        trustedKeysFile = src.trustedKeysFile;
        blobBase = src.blobBase;
        minimumSequence = src.minimumSequence;
        maxDocumentBytes = src.maxDocumentBytes;
        documentCodec = src.documentCodec;
        maxFiles = src.maxFiles;
        verifyBlobs = src.verifyBlobs;
        verifyInMemoryMaxBytes = src.verifyInMemoryMaxBytes;
        maxDecodedBlobBytes = src.maxDecodedBlobBytes;
        blobMemoryMaxBytes = src.blobMemoryMaxBytes;
        listReleaseFiles = src.listReleaseFiles;
        metadataTtlMs = src.metadataTtlMs;
        maxCachedEntries = src.maxCachedEntries;
        blockCacheFolder = src.blockCacheFolder;
        blockCacheMaxBytes = src.blockCacheMaxBytes;
        blockCacheBlockBytes = src.blockCacheBlockBytes;
        cacheIdentity = src.cacheIdentity;
        readAheadAfterBlocks = src.readAheadAfterBlocks;
        readAheadBlocks = src.readAheadBlocks;
        maxBlocksPerFetch = src.maxBlocksPerFetch;
        maxBackgroundFetches = src.maxBackgroundFetches;
        maxQueuedFetches = src.maxQueuedFetches;
        fetchThreadPool = src.fetchThreadPool;
        refetchPinned = src.refetchPinned;
        offlineListings = src.offlineListings;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewSettings::LoadFromValueList( const CORE::CValueList& values )
{GUCEF_TRACE;

    ReadString( values, KeyPointerUri, pointerUri );
    ReadString( values, KeyManifestUri, manifestUri );
    ReadString( values, KeySignatureUri, signatureUri );
    ReadString( values, KeyProduct, product );
    ReadString( values, KeyChannel, channel );
    ReadString( values, KeyTrustedKeys, trustedKeys );
    ReadString( values, KeyTrustedKeysFile, trustedKeysFile );
    ReadString( values, KeyBlobBase, blobBase );
    ReadUInt64( values, KeyMinimumSequence, minimumSequence );
    ReadUInt32( values, KeyMaxDocumentBytes, maxDocumentBytes );
    ReadString( values, KeyDocumentCodec, documentCodec );
    ReadUInt32( values, KeyMaxFiles, maxFiles );
    ReadBool( values, KeyVerifyBlobs, verifyBlobs );
    ReadUInt32( values, KeyVerifyInMemoryMaxBytes, verifyInMemoryMaxBytes );
    ReadUInt32( values, KeyMaxDecodedBlobBytes, maxDecodedBlobBytes );
    ReadUInt64( values, KeyBlobMemoryMaxBytes, blobMemoryMaxBytes );
    ReadBool( values, KeyListReleaseFiles, listReleaseFiles );
    ReadUInt32( values, KeyMetadataTtlMs, metadataTtlMs );
    ReadUInt32( values, KeyMaxCachedEntries, maxCachedEntries );
    ReadString( values, KeyBlockCacheFolder, blockCacheFolder );
    ReadUInt64( values, KeyBlockCacheMaxBytes, blockCacheMaxBytes );
    ReadUInt32( values, KeyBlockCacheBlockBytes, blockCacheBlockBytes );
    ReadString( values, KeyCacheIdentity, cacheIdentity );
    ReadUInt32( values, KeyReadAheadAfterBlocks, readAheadAfterBlocks );
    ReadUInt32( values, KeyReadAheadBlocks, readAheadBlocks );
    ReadUInt32( values, KeyMaxBlocksPerFetch, maxBlocksPerFetch );
    ReadUInt32( values, KeyMaxBackgroundFetches, maxBackgroundFetches );
    ReadUInt32( values, KeyMaxQueuedFetches, maxQueuedFetches );
    ReadString( values, KeyFetchThreadPool, fetchThreadPool );
    ReadBool( values, KeyRefetchPinned, refetchPinned );
    ReadBool( values, KeyOfflineListings, offlineListings );
    Normalize();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewSettings::LoadFromArchiveSettings( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    return LoadFromValueList( settings.GetArchiveSpecificSettings() );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewSettings::SaveToValueList( CORE::CValueList& values ) const
{GUCEF_TRACE;

    values.Set( KeyPointerUri, pointerUri );
    values.Set( KeyManifestUri, manifestUri );
    values.Set( KeySignatureUri, signatureUri );
    values.Set( KeyProduct, product );
    values.Set( KeyChannel, channel );
    values.Set( KeyTrustedKeys, trustedKeys );
    values.Set( KeyTrustedKeysFile, trustedKeysFile );
    values.Set( KeyBlobBase, blobBase );
    values.Set( KeyMinimumSequence, minimumSequence );
    values.Set( KeyMaxDocumentBytes, maxDocumentBytes );
    values.Set( KeyDocumentCodec, documentCodec );
    values.Set( KeyMaxFiles, maxFiles );
    values.Set( KeyVerifyBlobs, verifyBlobs );
    values.Set( KeyVerifyInMemoryMaxBytes, verifyInMemoryMaxBytes );
    values.Set( KeyMaxDecodedBlobBytes, maxDecodedBlobBytes );
    values.Set( KeyBlobMemoryMaxBytes, blobMemoryMaxBytes );
    values.Set( KeyListReleaseFiles, listReleaseFiles );
    values.Set( KeyMetadataTtlMs, metadataTtlMs );
    values.Set( KeyMaxCachedEntries, maxCachedEntries );
    values.Set( KeyBlockCacheFolder, blockCacheFolder );
    values.Set( KeyBlockCacheMaxBytes, blockCacheMaxBytes );
    values.Set( KeyBlockCacheBlockBytes, blockCacheBlockBytes );
    values.Set( KeyCacheIdentity, cacheIdentity );
    values.Set( KeyReadAheadAfterBlocks, readAheadAfterBlocks );
    values.Set( KeyReadAheadBlocks, readAheadBlocks );
    values.Set( KeyMaxBlocksPerFetch, maxBlocksPerFetch );
    values.Set( KeyMaxBackgroundFetches, maxBackgroundFetches );
    values.Set( KeyMaxQueuedFetches, maxQueuedFetches );
    values.Set( KeyFetchThreadPool, fetchThreadPool );
    values.Set( KeyRefetchPinned, refetchPinned );
    values.Set( KeyOfflineListings, offlineListings );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewSettings::SaveToArchiveSettings( VFS::CArchiveSettings& settings ) const
{GUCEF_TRACE;

    SaveToValueList( settings.GetArchiveSpecificSettings() );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewSettings::Normalize( void )
{GUCEF_TRACE;

    if ( maxBackgroundFetches < 1 )
        maxBackgroundFetches = 1;
    if ( maxDecodedBlobBytes > MaxBlobBytesInMemory )
        maxDecodedBlobBytes = MaxBlobBytesInMemory;
    if ( verifyInMemoryMaxBytes > maxDecodedBlobBytes )
        verifyInMemoryMaxBytes = maxDecodedBlobBytes;
    if ( 0 == maxFiles || maxFiles > ::GUCEF::PATCHER::CReleaseDocumentRules::MaxFiles )
        maxFiles = ::GUCEF::PATCHER::CReleaseDocumentRules::MaxFiles;
    if ( 0 == maxDocumentBytes )
        maxDocumentBytes = ::GUCEF::PATCHER::CSignedDocument::DefaultMaxDocumentSize;
    if ( documentCodec.IsNULLOrEmpty() )
        documentCodec = "json";
    if ( fetchThreadPool.IsNULLOrEmpty() )
        fetchThreadPool = VFS::CVfsFetchScheduler::DefaultThreadPoolName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
