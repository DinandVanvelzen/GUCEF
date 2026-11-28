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

#include <algorithm>

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "gucefPATCHER_CRepositoryPruner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SManifestInfo
{
    CORE::CString path;
    CORE::CString name;
    UInt64 sequence;
    bool readable;
    CReleaseManifest manifest;

    SManifestInfo( void ) : path(), name(), sequence( 0 ), readable( false ), manifest() {}
};
typedef GUCEF::vector< SManifestInfo > TManifestInfoVector;

/** Newest first */
struct SBySequenceDescending
{
    const TManifestInfoVector* infos;

    bool operator()( size_t a, size_t b ) const
    {GUCEF_TRACE;

        return (*infos)[ a ].sequence > (*infos)[ b ].sequence;
    }
};

/*-------------------------------------------------------------------------*/

/** The sequence of a manifest name <sequence>-<sha256>.json */
bool
SequenceOfName( const CORE::CString& name, UInt64& sequence )
{GUCEF_TRACE;

    Int32 dash = name.HasChar( '-', true );
    return dash > 0 && CReleaseDocumentRules::ParseDecimalUInt64( name.SubstrToIndex( (UInt32) dash, true ), sequence );
}

/*-------------------------------------------------------------------------*/

/** Whether a file is old enough to go */
bool
IsOldEnough( const CReleaseRepository& repository, const CORE::CString& path, UInt64 minimumAgeInSeconds, UInt64 nowMs )
{GUCEF_TRACE;

    if ( 0 == minimumAgeInSeconds )
        return true;
    const UInt64 modifiedMs = repository.GetVfs().GetFileModificationTime( repository.GetVfsPath( path ) ).ToUnixEpochBasedTicksInMillisecs();
    return modifiedMs <= nowMs && ( nowMs - modifiedMs ) >= minimumAgeInSeconds * 1000;
}

/*-------------------------------------------------------------------------*/

void
Remove( const CReleaseRepository& repository, const CORE::CString& path, bool dryRun, CORE::CString::StringVector& removed, CRepositoryPruner::SReport& report )
{GUCEF_TRACE;

    UInt64 size = 0;
    if ( !repository.GetFileSize( path, size ) )
        return;
    if ( !dryRun && !repository.DeleteFile( path ) )
    {
        report.errors.push_back( "\"" + path + "\" cannot be removed" );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RepositoryPruner: \"" << path << "\" cannot be removed" );
        return;
    }
    removed.push_back( path );
    report.bytesFreed += size;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRepositoryPruner::SSettings::SSettings( void )
    : keepReleasesPerChannel( 3 )
    , dryRun( false )
    , minimumAgeInSeconds( 3600 )
    , documentCodec( "json" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRepositoryPruner::SReport::SReport( void )
    : removedManifests()
    , removedFiles()
    , keptManifests( 0 )
    , keptBlobs( 0 )
    , tooYoung( 0 )
    , bytesFreed( 0 )
    , errors()
    , warnings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRepositoryPruner::SReport::Clear( void )
{GUCEF_TRACE;

    *this = SReport();
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryPruner::SReport::IsOk( void ) const
{GUCEF_TRACE;

    return errors.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRepositoryPruner::Prune( VFS::CVFS& vfs                         ,
                          const CORE::CString& repositoryVfsPath ,
                          const SSettings& settings              ,
                          SReport& report                        )
{GUCEF_TRACE;

    report.Clear();
    if ( 0 == settings.keepReleasesPerChannel )
    {
        report.errors.push_back( "at least one release per channel is kept" );
        return false;
    }
    CReleaseRepository repository( vfs, repositoryVfsPath );
    if ( !settings.dryRun && !repository.IsWriteable() )
    {
        report.errors.push_back( "the repository \"" + repository.GetRepositoryVfsPath() + "\" is not on a writeable mount" );
        return false;
    }
    const UInt64 nowMs = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();

    CORE::CString::StringVector products;
    if ( !repository.ListProducts( products ) )
    {
        report.errors.push_back( "the repository cannot be listed" );
        return false;
    }

    // what stays: per product and channel the newest releases and what the pointers name
    bool referencesKnown = true;
    CORE::CString::StringSet referencedBlobs;
    CORE::CString::StringSet referencedDigests;
    for ( size_t p=0; p<products.size(); ++p )
    {
        const CORE::CString& product = products[ p ];
        CORE::CString::StringSet pointedAt;
        CORE::CString::StringVector channels;
        repository.ListChannels( product, channels );
        for ( size_t c=0; c<channels.size(); ++c )
        {
            CORE::CString pointerPath;
            CORE::CString error;
            CORE::CDynamicBuffer bytes;
            CChannelPointer pointer;
            CRepositoryLayout::GetPointerPath( product, channels[ c ], pointerPath );
            if ( repository.ReadDocument( pointerPath, bytes, error ) && CReleaseRepository::DocumentFromBytes( bytes, settings.documentCodec, pointer ) )
                pointedAt.insert( pointer.manifestName );
            else
            {
                // a pointer that cannot be read may name any manifest: nothing of this product goes
                report.warnings.push_back( "the pointer \"" + pointerPath + "\" cannot be read: the manifests of " + product + " are kept" );
                pointedAt.insert( "*" );
            }
        }

        CORE::CString::StringVector names;
        if ( !repository.ListManifestNames( product, names ) )
        {
            report.errors.push_back( "the manifests of " + product + " cannot be listed" );
            referencesKnown = false;
            continue;
        }
        TManifestInfoVector infos;
        typedef GUCEF::map< CORE::CString, GUCEF::vector< size_t > > TChannelIndexMap;
        TChannelIndexMap byChannel;
        for ( size_t n=0; n<names.size(); ++n )
        {
            SManifestInfo info;
            info.name = names[ n ];
            CRepositoryLayout::GetManifestPath( product, names[ n ], info.path );
            CORE::CDynamicBuffer bytes;
            CORE::CString error;
            info.readable = SequenceOfName( names[ n ], info.sequence ) &&
                            repository.ReadDocument( info.path, bytes, error ) &&
                            CReleaseRepository::DocumentFromBytes( bytes, settings.documentCodec, info.manifest );
            infos.push_back( info );
            if ( infos.back().readable )
                byChannel[ infos.back().manifest.channel ].push_back( infos.size() - 1 );
        }

        CORE::CString::StringSet keep;
        TChannelIndexMap::iterator channel = byChannel.begin();
        while ( channel != byChannel.end() )
        {
            GUCEF::vector< size_t >& indices = (*channel).second;
            SBySequenceDescending order;
            order.infos = &infos;
            std::sort( indices.begin(), indices.end(), order );
            for ( size_t i=0; i<indices.size() && i<settings.keepReleasesPerChannel; ++i )
                keep.insert( infos[ indices[ i ] ].name );
            ++channel;
        }

        const bool keepAll = pointedAt.find( "*" ) != pointedAt.end();
        for ( size_t i=0; i<infos.size(); ++i )
        {
            const SManifestInfo& info = infos[ i ];
            const bool kept = keepAll || !info.readable || keep.find( info.name ) != keep.end() || pointedAt.find( info.name ) != pointedAt.end();
            if ( !kept )
            {
                if ( !IsOldEnough( repository, info.path, settings.minimumAgeInSeconds, nowMs ) )
                {
                    ++report.tooYoung;
                }
                else
                {
                    Remove( repository, info.path, settings.dryRun, report.removedManifests, report );
                    Remove( repository, CRepositoryLayout::GetSignaturePath( info.path ), settings.dryRun, report.removedFiles, report );
                    continue;
                }
            }
            ++report.keptManifests;
            if ( !info.readable )
            {
                report.warnings.push_back( "the manifest \"" + info.path + "\" cannot be read: it is kept, and no blob is removed" );
                referencesKnown = false;
                continue;
            }
            {
                // the files of the release and the delta files of its packs: a delta is kept by the releases that carry its link
                TReleaseFileEntryVector files;
                info.manifest.CollectBlobEntries( files );
                for ( size_t f=0; f<files.size(); ++f )
                {
                    CORE::CString blobPath;
                    if ( CRepositoryLayout::GetBlobPath( files[ f ].blob, files[ f ].encoding, blobPath ) )
                        referencedBlobs.insert( blobPath );
                    referencedDigests.insert( files[ f ].blob );
                }
            }
        }
    }

    if ( !referencesKnown )
    {
        report.warnings.push_back( "not every kept manifest could be read: no blob is removed" );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RepositoryPruner: not every kept manifest could be read, no blob is removed" );
        return report.IsOk();
    }

    // what no kept manifest refers to
    CORE::CString::StringVector files;
    if ( !repository.ListBlobDirectoryFiles( files ) )
    {
        report.errors.push_back( "the blobs cannot be listed" );
        return false;
    }
    for ( size_t i=0; i<files.size(); ++i )
    {
        const CORE::CString& path = files[ i ];
        bool unreferenced = false;
        CORE::CString digest;
        CORE::CString encoding;
        if ( CReleaseRepository::IsTemporaryPath( path ) )
            unreferenced = true;
        else
        if ( CRepositoryLayout::ParseBlobPath( path, digest, encoding ) )
            unreferenced = referencedBlobs.find( path ) == referencedBlobs.end();
        else
        if ( path.EndsWith( ".tree" ) )
        {
            const CORE::CString withoutSuffix = path.CutChars( 5, false );
            unreferenced = CRepositoryLayout::ParseBlobPath( withoutSuffix, digest, encoding ) && referencedDigests.find( digest ) == referencedDigests.end();
        }
        else
        {
            report.warnings.push_back( "\"" + path + "\" is not a file of the repository layout: it is left alone" );
            continue;
        }

        if ( !unreferenced )
        {
            ++report.keptBlobs;
            continue;
        }
        if ( !IsOldEnough( repository, path, settings.minimumAgeInSeconds, nowMs ) )
        {
            ++report.tooYoung;
            continue;
        }
        Remove( repository, path, settings.dryRun, report.removedFiles, report );
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RepositoryPruner: " << repository.GetRepositoryVfsPath() << ( settings.dryRun ? " (dry run)" : "" ) << ": "
        << report.removedManifests.size() << " manifests and " << report.removedFiles.size() << " other files "
        << ( settings.dryRun ? "would be removed" : "removed" ) << ", " << report.bytesFreed << " bytes; "
        << report.keptManifests << " manifests and " << report.keptBlobs << " blob files kept" );
    return report.IsOk();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
