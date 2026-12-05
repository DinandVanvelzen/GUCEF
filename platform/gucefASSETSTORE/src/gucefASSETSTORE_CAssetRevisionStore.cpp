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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#include "gucefASSETSTORE_CAssetRevisionStore.h"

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

inline UInt32
ByteLengthOf( const CORE::CString& text )
{
    const UInt32 size = text.ByteSize();
    return size > 0 ? size - 1 : 0;
}

CORE::CString
Join( const CORE::CString& a, const CORE::CString& b )
{
    return CPackStorageLayout::Join( a, b );
}

CORE::CString
LastPartOf( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash >= 0 ? path.CutChars( (UInt32) slash + 1, true ) : path;
}

CORE::CString
FolderOf( const CORE::CString& path )
{
    const Int32 slash = path.HasChar( '/', false );
    return slash > 0 ? path.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString::Empty;
}

/** Whether the name has the form "r<four or more digits>.json" */
bool
IsRevisionFileName( const CORE::CString& name )
{
    const UInt32 length = ByteLengthOf( name );
    const char* chars = name.C_String();
    if ( length < 10 || 'r' != chars[ 0 ] || !name.EndsWith( ".json" ) )
        return false;
    for ( UInt32 i=1; i<length-5; ++i )
        if ( chars[ i ] < '0' || chars[ i ] > '9' )
            return false;
    return true;
}

CORE::CString
DigestOfBytes( const CORE::CDynamicBuffer& bytes )
{
    CAssetDigest digest( CAssetDigest::Sha256 );
    digest.Update( bytes.GetConstBufferPtr(), bytes.GetDataSize() );
    return digest.FinalHex();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionStore::ObjectsFolderName = "objects";
const CORE::CString CAssetRevisionStore::AssetsFolderName = "assets";
const CORE::CString CAssetRevisionStore::SetsFolderName = "sets";
const CORE::CString CAssetRevisionStore::JournalFolderName = "journal";
const CORE::CString CAssetRevisionStore::JournalStoring = "storing";
const CORE::CString CAssetRevisionStore::JournalStored = "stored";
const CORE::CString CAssetRevisionStore::JournalSwapped = "swapped";

/*-------------------------------------------------------------------------*/

CAssetRevisionStore::CAssetRevisionStore( const CPackStorageLayout& layout, const CORE::CString& locationRoot )
    : m_layout( layout )
    , m_root( layout.GetRevisionsFolder( locationRoot ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionStore::IsSupported( void ) const
{GUCEF_TRACE;

    return m_layout.IsAreaLayout() && !m_root.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetRevisionStore::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionStore::IsValidDigest( const CORE::CString& sha256 )
{GUCEF_TRACE;

    if ( 64 != ByteLengthOf( sha256 ) )
        return false;
    const char* chars = sha256.C_String();
    for ( UInt32 i=0; i<64; ++i )
    {
        const char c = chars[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionStore::MakeRevisionFileName( Int64 revision )
{GUCEF_TRACE;

    CORE::CString digits = CORE::ToString( revision < 0 ? (Int64) 0 : revision );
    while ( ByteLengthOf( digits ) < 4 )
        digits = "0" + digits;
    return "r" + digits + ".json";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionStore::GetObjectPath( const CORE::CString& sha256 ) const
{GUCEF_TRACE;

    if ( !IsSupported() || !IsValidDigest( sha256 ) )
        return CORE::CString::Empty;
    return Join( Join( Join( m_root, ObjectsFolderName ), sha256.SubstrFromRange( 0, 2 ) ), sha256 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionStore::GetRevisionDocumentPath( const CORE::CString& assetPath, Int64 revision ) const
{GUCEF_TRACE;

    if ( !IsSupported() || revision <= 0 || !CAssetStoreSafeNames::IsSafeRelativeName( assetPath ) )
        return CORE::CString::Empty;
    return Join( Join( Join( m_root, AssetsFolderName ), CAssetStoreSafeNames::NormalizeSeparators( assetPath ) ), MakeRevisionFileName( revision ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionStore::GetSetDocumentPath( const CORE::CString& setId ) const
{GUCEF_TRACE;

    if ( !IsSupported() || !CAssetRevisionSet::IsValidSetId( setId ) )
        return CORE::CString::Empty;
    return Join( Join( m_root, SetsFolderName ), setId + ".json" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionStore::GetJournalPath( const CORE::CString& setId ) const
{GUCEF_TRACE;

    if ( !IsSupported() || !CAssetRevisionSet::IsValidSetId( setId ) )
        return CORE::CString::Empty;
    return Join( Join( m_root, JournalFolderName ), setId + ".json" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionStore::LoadDocument( const CORE::CString& vfsPath, CORE::CDataNode& document, CORE::CString* digest ) const
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer bytes;
    if ( vfsPath.IsNULLOrEmpty() || !vfs.FileExists( vfsPath ) || !vfs.LoadFile( bytes, vfsPath, "rb" ) )
        return false;
    if ( GUCEF_NULL != digest )
        *digest = DigestOfBytes( bytes );
    const CORE::CString text( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
    document.Clear();
    return CAssetStoreJson::FromText( text, document ) && GUCEF_DATATYPE_OBJECT == document.GetNodeType();
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionStore::StoreDocument( const CORE::CString& vfsPath, const CORE::CDataNode& document, bool overwrite, CORE::CString* digest ) const
{GUCEF_TRACE;

    CORE::CString text;
    if ( vfsPath.IsNULLOrEmpty() || !CAssetStoreJson::ToText( document, text ) )
        return false;
    CORE::CDynamicBuffer bytes;
    bytes.Append( text.C_String(), ByteLengthOf( text ) );
    if ( GUCEF_NULL != digest )
        *digest = DigestOfBytes( bytes );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = FolderOf( vfsPath );
    if ( !folder.IsNULLOrEmpty() && !vfs.DirExists( folder ) )
        vfs.CreateDir( folder );
    return vfs.StoreAsFileAtomically( vfsPath, bytes, overwrite );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionStore::HasObject( const CORE::CString& sha256, UInt64 sizeBytes, TAssetStoreStatus& status ) const
{GUCEF_TRACE;

    status = ASSETSTORE_STATUS_OK;
    const CORE::CString path = GetObjectPath( sha256 );
    if ( path.IsNULLOrEmpty() )
    {
        status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( path ) )
        return false;
    if ( sizeBytes > 0 && vfs.GetFileSize( path ) != sizeBytes )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionStore: The object " << path << " has " << vfs.GetFileSize( path ) << " bytes, " << sizeBytes << " were expected: the revision store is damaged" );
        status = ASSETSTORE_STATUS_IO_ERROR;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::PutObject( const CORE::CString& sourceVfsPath, const CORE::CString& sha256, UInt64 sizeBytes, bool moveSource, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CString path = GetObjectPath( sha256 );
    if ( path.IsNULLOrEmpty() )
    {
        problem = "'" + sha256 + "' is no SHA-256 of an object of a revision store of layout 2";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    if ( HasObject( sha256, sizeBytes, status ) )
    {
        if ( ASSETSTORE_STATUS_OK != status )
            problem = "the stored object " + sha256 + " does not have " + CORE::ToString( sizeBytes ) + " bytes";
        return status;
    }

    // the content must be what its name says
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( sourceVfsPath.IsNULLOrEmpty() || !vfs.FileExists( sourceVfsPath ) )
    {
        problem = "the file of the object " + sha256 + " is not there";
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    CORE::CString digest;
    UInt64 size = 0;
    if ( !CAssetDigest::ComputeVfsFileDigest( sourceVfsPath, CAssetDigest::Sha256, digest, &size ) )
    {
        problem = "the file " + sourceVfsPath + " cannot be read";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    if ( !CAssetDigest::AreEqual( digest, sha256 ) )
    {
        problem = "the file " + sourceVfsPath + " does not have the SHA-256 " + sha256;
        return ASSETSTORE_STATUS_DIGEST_MISMATCH;
    }
    if ( size != sizeBytes )
    {
        problem = "the file " + sourceVfsPath + " has " + CORE::ToString( size ) + " bytes, not " + CORE::ToString( sizeBytes );
        return ASSETSTORE_STATUS_SIZE_MISMATCH;
    }

    const CORE::CString folder = FolderOf( path );
    if ( !vfs.DirExists( folder ) && !vfs.CreateDir( folder ) )
    {
        problem = "the folder " + folder + " cannot be made";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    CORE::CString moveFrom = sourceVfsPath;
    if ( !moveSource )
    {
        // a copy beside the object, so the placement itself is one rename on one mount
        CORE::CString suffix;
        for ( UInt32 i=0; i<2; ++i )
            suffix += CORE::ToString( CORE::CRandom::GetRandomUInt32() );
        moveFrom = Join( folder, "." + sha256 + ".tmp-" + suffix );
        if ( !vfs.CopyFileContent( sourceVfsPath, moveFrom, true ) )
        {
            problem = "the file " + sourceVfsPath + " cannot be copied into the revision store";
            return ASSETSTORE_STATUS_IO_ERROR;
        }
    }
    if ( !vfs.MoveFileAtomically( moveFrom, path, false ) )
    {
        if ( !moveSource )
            vfs.DeleteFile( moveFrom, true );
        // another writer placed the same object first: keep it when it has the size
        if ( HasObject( sha256, sizeBytes, status ) )
        {
            if ( ASSETSTORE_STATUS_OK != status )
                problem = "the stored object " + sha256 + " does not have " + CORE::ToString( sizeBytes ) + " bytes";
            return status;
        }
        problem = "the object " + sha256 + " cannot be placed at " + path;
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::WriteRevision( CAssetRevision& revision, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CString path = GetRevisionDocumentPath( revision.assetPath, revision.revision );
    if ( path.IsNULLOrEmpty() )
    {
        problem = "the revision " + CORE::ToString( revision.revision ) + " of '" + revision.assetPath + "' has no safe place in the revision store";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    CORE::CDataNode document( "revision", GUCEF_DATATYPE_OBJECT );
    if ( !revision.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        problem = "the revision document cannot be made";
        return ASSETSTORE_STATUS_FAILED;
    }
    CORE::CString digest;
    if ( StoreDocument( path, document, false, &digest ) )
    {
        revision.documentDigest = digest;
        return ASSETSTORE_STATUS_OK;
    }

    // written before: the same content is the same revision
    CORE::CDataNode stored;
    CORE::CString storedDigest;
    if ( LoadDocument( path, stored, &storedDigest ) )
    {
        if ( storedDigest == digest )
        {
            revision.documentDigest = digest;
            return ASSETSTORE_STATUS_OK;
        }
        problem = "the revision " + CORE::ToString( revision.revision ) + " of '" + revision.assetPath + "' is stored with other content";
        return ASSETSTORE_STATUS_ALREADY_EXISTS;
    }
    problem = "the revision document " + path + " cannot be written";
    return ASSETSTORE_STATUS_IO_ERROR;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::ReadRevision( const CORE::CString& assetPath, Int64 revision, CAssetRevision& result ) const
{GUCEF_TRACE;

    result.Clear();
    const CORE::CString path = GetRevisionDocumentPath( assetPath, revision );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    CORE::CDataNode document;
    CORE::CString digest;
    if ( !LoadDocument( path, document, &digest ) || !result.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        return ASSETSTORE_STATUS_IO_ERROR;
    result.documentDigest = digest;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::RemoveRevision( const CORE::CString& assetPath, Int64 revision )
{GUCEF_TRACE;

    const CORE::CString path = GetRevisionDocumentPath( assetPath, revision );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    return VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( path, true ) ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_IO_ERROR;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::ListRevisions( TRevisionVector& revisions ) const
{GUCEF_TRACE;

    revisions.clear();
    if ( !IsSupported() )
        return ASSETSTORE_STATUS_UNSUPPORTED;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = Join( m_root, AssetsFolderName );
    if ( !vfs.DirExists( folder ) )
        return ASSETSTORE_STATUS_OK;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !IsRevisionFileName( LastPartOf( files[ f ] ) ) )
            continue;
        CORE::CDataNode document;
        CAssetRevision revision;
        CORE::CString digest;
        if ( !LoadDocument( files[ f ], document, &digest ) || !revision.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionStore: The revision document " << files[ f ] << " cannot be read" );
            status = ASSETSTORE_STATUS_IO_ERROR;
            continue;
        }
        revision.documentDigest = digest;
        revisions.push_back( revision );
    }
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::WriteSet( const CAssetRevisionSet& set, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CString path = GetSetDocumentPath( set.setId );
    if ( path.IsNULLOrEmpty() )
    {
        problem = "'" + set.setId + "' is no set id of a revision store of layout 2";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    CAssetRevisionSet written( set );
    if ( CAssetRevisionSet::StateApplied == written.state && written.appliedSequence <= 0 )
    {
        // an applied set takes the next place in the order of application of the pack, or keeps the one it has
        TSetVector sets;
        ListSets( sets );
        Int64 last = 0;
        for ( size_t s=0; s<sets.size(); ++s )
        {
            if ( sets[ s ].setId == written.setId && sets[ s ].appliedSequence > 0 )
            {
                last = sets[ s ].appliedSequence - 1;
                break;
            }
            if ( sets[ s ].appliedSequence > last )
                last = sets[ s ].appliedSequence;
        }
        written.appliedSequence = last + 1;
    }
    CORE::CDataNode document( "set", GUCEF_DATATYPE_OBJECT );
    if ( !written.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        problem = "the set document cannot be made";
        return ASSETSTORE_STATUS_FAILED;
    }
    if ( !StoreDocument( path, document, true, GUCEF_NULL ) )
    {
        problem = "the set document " + path + " cannot be written";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::ReadSet( const CORE::CString& setId, CAssetRevisionSet& set ) const
{GUCEF_TRACE;

    set.Clear();
    const CORE::CString path = GetSetDocumentPath( setId );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    CORE::CDataNode document;
    if ( !LoadDocument( path, document, GUCEF_NULL ) || !set.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        return ASSETSTORE_STATUS_IO_ERROR;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::RemoveSet( const CORE::CString& setId )
{GUCEF_TRACE;

    const CORE::CString path = GetSetDocumentPath( setId );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    return VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( path, true ) ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_IO_ERROR;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::ListSets( TSetVector& sets ) const
{GUCEF_TRACE;

    sets.clear();
    if ( !IsSupported() )
        return ASSETSTORE_STATUS_UNSUPPORTED;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = Join( m_root, SetsFolderName );
    if ( !vfs.DirExists( folder ) )
        return ASSETSTORE_STATUS_OK;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, false, false, CORE::CString::Empty, GUCEF_UINT32MAX );
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString name = LastPartOf( files[ f ] );
        if ( !name.EndsWith( ".json" ) )
            continue;
        const CORE::CString setId = name.CutChars( 5, false );
        if ( !CAssetRevisionSet::IsValidSetId( setId ) )
            continue;
        CAssetRevisionSet set;
        if ( ASSETSTORE_STATUS_OK != ReadSet( setId, set ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetRevisionStore: The set document of " << setId << " in " << folder << " cannot be read" );
            status = ASSETSTORE_STATUS_IO_ERROR;
            continue;
        }
        sets.push_back( set );
    }
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::WriteJournal( const CAssetRevisionSet& set, const CORE::CString& state, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CString path = GetJournalPath( set.setId );
    if ( path.IsNULLOrEmpty() )
    {
        problem = "'" + set.setId + "' is no set id of a revision store of layout 2";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    CORE::CDataNode document( "journal", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "state", state );
    CORE::CDataNode* setNode = document.AddChild( "set", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == setNode || !set.Serialize( *setNode, CORE::CDataNodeSerializableSettings() ) || !StoreDocument( path, document, true, GUCEF_NULL ) )
    {
        problem = "the journal marker " + path + " cannot be written";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::ReadJournal( const CORE::CString& setId, CORE::CString& state, CAssetRevisionSet& set ) const
{GUCEF_TRACE;

    state.Clear();
    set.Clear();
    const CORE::CString path = GetJournalPath( setId );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    CORE::CDataNode document;
    if ( !LoadDocument( path, document, GUCEF_NULL ) )
        return ASSETSTORE_STATUS_IO_ERROR;
    state = document.GetAttributeValueOrChildValueByName( "state" ).AsString();
    const CORE::CDataNode* setNode = document.FindChild( "set" );
    if ( GUCEF_NULL == setNode || !set.Deserialize( *setNode, CORE::CDataNodeSerializableSettings() ) || set.setId != setId )
        return ASSETSTORE_STATUS_IO_ERROR;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::RemoveJournal( const CORE::CString& setId )
{GUCEF_TRACE;

    const CORE::CString path = GetJournalPath( setId );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    return VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( path, true ) ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_IO_ERROR;
}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionStore::ListJournal( CORE::CString::StringVector& setIds ) const
{GUCEF_TRACE;

    setIds.clear();
    if ( !IsSupported() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = Join( m_root, JournalFolderName );
    if ( !vfs.DirExists( folder ) )
        return;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, false, false, CORE::CString::Empty, GUCEF_UINT32MAX );
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString name = LastPartOf( files[ f ] );
        if ( !name.EndsWith( ".json" ) )
            continue;
        const CORE::CString setId = name.CutChars( 5, false );
        if ( CAssetRevisionSet::IsValidSetId( setId ) )
            setIds.push_back( setId );
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetRevisionStore::MeasureObjects( UInt64& bytes, UInt32& count ) const
{GUCEF_TRACE;

    bytes = 0;
    count = 0;
    if ( !IsSupported() )
        return ASSETSTORE_STATUS_UNSUPPORTED;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = Join( m_root, ObjectsFolderName );
    if ( !vfs.DirExists( folder ) )
        return ASSETSTORE_STATUS_OK;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, true, true, CORE::CString::Empty, 2 );
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !IsValidDigest( LastPartOf( files[ f ] ) ) )
            continue;
        bytes += vfs.GetFileSize( files[ f ] );
        ++count;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
