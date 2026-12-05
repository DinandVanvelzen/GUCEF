/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONVERSIONREQUEST_H
#include "gucefASSETSTORE_CAssetConversionRequest.h"
#define GUCEF_ASSETSTORE_CASSETCONVERSIONREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETCONVERSIONREQUEST_H ? */

#include "gucefASSETSTORE_CAssetRevisionMaterializer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Join( const CORE::CString& a, const CORE::CString& b )
{
    return CPackStorageLayout::Join( a, b );
}

CORE::CString
FolderOf( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash > 0 ? path.SubstrToIndex( (UInt32) slash, true ) : CORE::CString::Empty;
}

CORE::CString
NameOf( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash >= 0 ? path.CutChars( (UInt32) slash + 1, true ) : path;
}

/** Makes the folder and the folders on the way to it */
bool
EnsureFolder( const CORE::CString& folder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( folder.IsNULLOrEmpty() || vfs.DirExists( folder ) )
        return true;
    CORE::CString::StringVector missing;
    CORE::CString parent = folder;
    while ( !parent.IsNULLOrEmpty() && !vfs.DirExists( parent ) )
    {
        missing.push_back( parent );
        parent = FolderOf( parent );
    }
    for ( size_t m=missing.size(); m>0; --m )
        vfs.CreateDir( missing[ m-1 ] );
    return vfs.DirExists( folder );
}

/** Deletes the folder when nothing is left in it */
void
RemoveFolderWhenEmpty( const CORE::CString& folder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( folder.IsNULLOrEmpty() || !vfs.DirExists( folder ) )
        return;
    VFS::CVFS::TStringVector files, dirs;
    vfs.GetFileList( files, folder, false, false, CORE::CString::Empty, 1 );
    vfs.GetDirList( dirs, folder, false, false, CORE::CString::Empty, 1 );
    if ( files.empty() && dirs.empty() )
        vfs.DeleteDir( folder, false );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetRevisionMaterializer::CAssetRevisionMaterializer( const CPackStorageLayout& layout                  ,
                                                        const CORE::CString& locationRoot                 ,
                                                        const CAssetAdjustmentKindTable& kinds            ,
                                                        const CAssetTargetTable& targets                  )
    : m_layout( layout )
    , m_locationRoot( locationRoot )
    , m_kinds( kinds )
    , m_targets( targets )
    , m_writer( layout, locationRoot, kinds, targets )
    , m_store( layout, locationRoot )
    , m_all()
    , m_current()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionMaterializer::Load( const TRevisionMap& overrides, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    m_all.clear();
    m_current.clear();
    if ( !m_store.IsSupported() || !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( m_store.GetRoot() ) )
    {
        if ( overrides.empty() )
            return ASSETSTORE_STATUS_OK;
        problem = "the pack has no revision store";
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    CAssetRevisionStore::TSetVector sets;
    if ( ASSETSTORE_STATUS_OK != m_store.ListSets( sets ) || ASSETSTORE_STATUS_OK != m_store.ListRevisions( m_all ) )
    {
        problem = "documents of the revision store " + m_store.GetRoot() + " cannot be read";
        return ASSETSTORE_STATUS_IO_ERROR;
    }

    // the states as the catalogue derives them
    CAssetCatalogue::TRowVector assetRows;
    CAssetCatalogue::TRowVector packRows;
    const CORE::CString packId = sets.empty() ? CORE::CString::Empty : sets[ 0 ].packId;
    CAssetRevisionRecords::DeriveStates( packId, sets, m_all, 0, assetRows, packRows );
    for ( size_t r=0; r<m_all.size(); ++r )
    {
        const CAssetRevision& revision = m_all[ r ];
        if ( overrides.end() != overrides.find( revision.assetId ) )
            continue;
        if ( CAssetRevision::StateCurrent == revision.state || CAssetRevision::StateNeedsReview == revision.state )
            m_current.push_back( revision );
    }
    for ( TRevisionMap::const_iterator o=overrides.begin(); o!=overrides.end(); ++o )
    {
        if ( (*o).second <= 0 )
            continue;
        bool found = false;
        for ( size_t r=0; r<m_all.size() && !found; ++r )
        {
            if ( m_all[ r ].assetId != (*o).first || m_all[ r ].revision != (*o).second )
                continue;
            m_current.push_back( m_all[ r ] );
            m_current.back().state = CAssetRevision::StateCurrent;
            found = true;
        }
        if ( !found )
        {
            problem = "the revision store has no revision " + CORE::ToString( (*o).second ) + " of the asset " + (*o).first;
            return ASSETSTORE_STATUS_NOT_FOUND;
        }
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionMaterializer::HasRevisions( void ) const
{GUCEF_TRACE;

    return !m_all.empty();
}

/*-------------------------------------------------------------------------*/

const CAssetRevisionMaterializer::TRevisionVector&
CAssetRevisionMaterializer::GetCurrentRevisions( void ) const
{GUCEF_TRACE;

    return m_current;
}

/*-------------------------------------------------------------------------*/

const CAssetRevisionMaterializer::TRevisionVector&
CAssetRevisionMaterializer::GetAllRevisions( void ) const
{GUCEF_TRACE;

    return m_all;
}

/*-------------------------------------------------------------------------*/

const CAssetRevision*
CAssetRevisionMaterializer::FindCurrent( const CORE::CString& assetId ) const
{GUCEF_TRACE;

    for ( size_t r=0; r<m_current.size(); ++r )
        if ( m_current[ r ].assetId == assetId )
            return &m_current[ r ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionMaterializer::GetAssets( CORE::CString::StringMap& assetPaths ) const
{GUCEF_TRACE;

    assetPaths.clear();
    for ( size_t r=0; r<m_all.size(); ++r )
        assetPaths[ m_all[ r ].assetId ] = CAssetStoreSafeNames::NormalizeSeparators( m_all[ r ].assetPath );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionMaterializer::GetTierPath( const CORE::CString& assetPath, const CAssetRevisionEntry& entry, CORE::CString& tierPath, CORE::CString& problem ) const
{GUCEF_TRACE;

    tierPath.Clear();
    CORE::CString vfsPath;
    CORE::CString problemCode;
    const TAssetStoreStatus status = m_writer.ResolveEntryPath( assetPath, entry, vfsPath, problemCode, problem );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    const CORE::CString area = entry.IsTargetEntry() ? m_targets.GetEnabledArea( entry.targetId ) : CPackStorageLayout::IntermediateArea;
    const CORE::CString tierRoot = Join( Join( m_locationRoot, area ), m_layout.GetPackFolder() ) + "/";
    if ( 0 != vfsPath.HasSubstr( tierRoot, true ) )
    {
        problem = "the path " + vfsPath + " is not below " + tierRoot;
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    tierPath = vfsPath.CutChars( tierRoot.Length(), true );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionMaterializer::PlaceObject( const CORE::CString& sha256, UInt64 sizeBytes, const CORE::CString& vfsPath, CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    if ( !m_store.HasObject( sha256, sizeBytes, status ) || ASSETSTORE_STATUS_OK != status )
    {
        problem = "the revision store has no object " + sha256 + " of " + CORE::ToString( sizeBytes ) + " bytes";
        return ASSETSTORE_STATUS_OK != status ? status : ASSETSTORE_STATUS_NOT_FOUND;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = FolderOf( vfsPath );
    if ( !EnsureFolder( folder ) )
    {
        problem = "the folder " + folder + " cannot be made";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    CORE::CString suffix;
    for ( UInt32 i=0; i<2; ++i )
        suffix += CORE::ToString( CORE::CRandom::GetRandomUInt32() );
    const CORE::CString temporary = Join( folder, "." + NameOf( vfsPath ) + ".tmp-" + suffix );
    if ( !vfs.CopyFileContent( m_store.GetObjectPath( sha256 ), temporary, true ) )
    {
        vfs.DeleteFile( temporary, true );
        problem = "the object " + sha256 + " cannot be copied to " + folder;
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    if ( !vfs.MoveFileAtomically( temporary, vfsPath, true ) )
    {
        vfs.DeleteFile( temporary, true );
        problem = "the file " + vfsPath + " cannot be put in place";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionMaterializer::MaterializeIntermediate( const CORE::CString& intermediateFolder         ,
                                                     const CORE::CString::StringVector& assetGlobs   ,
                                                     UInt32& placed                                  ,
                                                     UInt32& removed                                 ,
                                                     CORE::CString& problem                          ) const
{GUCEF_TRACE;

    placed = 0;
    removed = 0;
    problem.Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringMap assets;
    GetAssets( assets );
    for ( CORE::CString::StringMap::const_iterator a=assets.begin(); a!=assets.end(); ++a )
    {
        const CORE::CString& assetId = (*a).first;
        const CORE::CString& assetPath = (*a).second;
        if ( !CAssetConversionRequest::IsInScope( assetGlobs, assetPath ) )
            continue;

        // the files the current revision has
        GUCEF::map< CORE::CString, const CAssetRevisionEntry* > wanted;
        const CAssetRevision* current = FindCurrent( assetId );
        if ( GUCEF_NULL != current )
        {
            for ( size_t e=0; e<current->entries.size(); ++e )
            {
                const CAssetRevisionEntry& entry = current->entries[ e ];
                if ( entry.IsTargetEntry() || entry.removes )
                    continue;
                CORE::CString tierPath;
                const TAssetStoreStatus status = GetTierPath( assetPath, entry, tierPath, problem );
                if ( ASSETSTORE_STATUS_OK != status )
                    return status;
                wanted[ tierPath ] = &entry;
            }
        }

        // the files earlier revisions placed, and those the entries remove, go
        CORE::CString::StringSet stale;
        for ( size_t r=0; r<m_all.size(); ++r )
        {
            if ( m_all[ r ].assetId != assetId )
                continue;
            for ( size_t e=0; e<m_all[ r ].entries.size(); ++e )
            {
                const CAssetRevisionEntry& entry = m_all[ r ].entries[ e ];
                if ( entry.IsTargetEntry() )
                    continue;
                CORE::CString tierPath;
                if ( ASSETSTORE_STATUS_OK != GetTierPath( assetPath, entry, tierPath, problem ) )
                    continue;
                if ( wanted.end() == wanted.find( tierPath ) )
                    stale.insert( tierPath );
            }
        }
        problem.Clear();
        for ( CORE::CString::StringSet::const_iterator s=stale.begin(); s!=stale.end(); ++s )
        {
            const CORE::CString path = Join( intermediateFolder, (*s) );
            if ( !vfs.FileExists( path ) )
                continue;
            if ( !vfs.DeleteFile( path, false ) )
            {
                problem = "the file " + path + " of an earlier revision cannot be deleted";
                return ASSETSTORE_STATUS_IO_ERROR;
            }
            ++removed;
            const CORE::CString folder = FolderOf( path );
            if ( folder != Join( intermediateFolder, FolderOf( assetPath ) ) )
                RemoveFolderWhenEmpty( folder );
        }

        // the files of the current revision, over a stray file of the same name
        for ( GUCEF::map< CORE::CString, const CAssetRevisionEntry* >::const_iterator w=wanted.begin(); w!=wanted.end(); ++w )
        {
            const CAssetRevisionEntry& entry = *(*w).second;
            const CORE::CString path = Join( intermediateFolder, (*w).first );
            CORE::CString digest;
            if ( vfs.FileExists( path ) && CAssetDigest::ComputeVfsFileDigest( path, CAssetDigest::Sha256, digest ) && CAssetDigest::AreEqual( digest, entry.sha256 ) )
                continue;
            const TAssetStoreStatus status = PlaceObject( entry.sha256, entry.sizeBytes, path, problem );
            if ( ASSETSTORE_STATUS_OK != status )
                return status;
            ++placed;
        }
    }
    if ( placed > 0 || removed > 0 )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionMaterializer: " << placed << " file(s) of current revisions placed and " << removed <<
                   " file(s) of earlier revisions removed in " << intermediateFolder );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

const CAssetRevisionStore&
CAssetRevisionMaterializer::GetStore( void ) const
{GUCEF_TRACE;

    return m_store;
}

/*-------------------------------------------------------------------------*/

const CAssetAdjustmentKindTable&
CAssetRevisionMaterializer::GetKinds( void ) const
{GUCEF_TRACE;

    return m_kinds;
}

/*-------------------------------------------------------------------------*/

const CAssetTargetTable&
CAssetRevisionMaterializer::GetTargets( void ) const
{GUCEF_TRACE;

    return m_targets;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
