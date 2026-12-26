/*
 *  AssetConverterLib: puts the files of a pack project in an asset store and keeps what they replace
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

#include <algorithm>

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#include "AssetConverterLib_CIntermediateLock.h"
#define ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#endif /* ASSETCONVERTERLIB_CINTERMEDIATELOCK_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#include "AssetConverterLib_CPackBuildRecord.h"
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H
#include "AssetConverterLib_CPackPublishContent.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#include "AssetConverterLib_CPackPublishLayout.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "AssetConverterLib_CPackPublisher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackPublisher::FormatName = "gucef-pack-publication";
const UInt32 CPackPublisher::FormatVersion;
const CORE::CString CPackPublisher::PreviousFolderName = "previous";
const CORE::CString CPackPublisher::GenerationFileName = "generation.json";
const CORE::CString CPackPublisher::MarkerFileName = "swap.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const IncomingFolder = "incoming";     /**< the replaced files until the swap is complete */
const char* const OlderFolder = "older";           /**< the generation before, until the new one is in its place */
const char* const LicenceFormatName = "gucef-project-licence";
const char* const CompleteFile = "complete.json";  /**< there once every file of a swap is in its place */

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
StoreText( const CORE::CString& vfsPath, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    bytes.Append( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    return VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( vfsPath ) ) && VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( vfsPath, bytes, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
LoadText( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) || !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
MoveInto( const CORE::CString& from, const CORE::CString& to )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( to ) ) && VFS::CVfsGlobal::Instance()->GetVfs().MoveFile( from, to, false );
}

/*-------------------------------------------------------------------------*/

bool
RemoveFolder( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    return !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( vfsFolder ) || VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( vfsFolder, true );
}

/*-------------------------------------------------------------------------*/

/** Writes a file that is a part of another one; false when it cannot be read to its end */
bool
CopyPart( const CPackPublishFile& file, const CORE::CString& target )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr source = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( file.GetSourceVfsPath(), "rb", false );
    if ( 0 == file.GetSize() )
        return StoreText( target, CORE::CString::Empty );
    if ( source.IsNULL() || source->GetAccess().IsNULL() || 0 != source->GetAccess()->Setpos( file.GetPartOffset() ) )
        return false;
    VFS::TBasicVfsResourcePtr copy = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( target, "wb", true );
    return !copy.IsNULL() && !copy->GetAccess().IsNULL() && file.GetSize() == copy->GetAccess()->Write( *source->GetAccess(), (Int64) file.GetSize() );
}

/*-------------------------------------------------------------------------*/

/** The digest of a build record without how long the build took; empty for a text that is none */
CORE::CString
RecordDigestOf( const CORE::CString& text )
{GUCEF_TRACE;

    CPackBuildRecord record;
    CORE::CDataNode document;
    if ( text.IsNULLOrEmpty() || !CCanonicalJson::Parse( text, document ) || !record.Deserialize( document ) )
        return CORE::CString::Empty;
    record.SetTiming( CORE::CDataNode( "timing", GUCEF_DATATYPE_OBJECT ) );
    CORE::CDataNode node( "record", GUCEF_DATATYPE_OBJECT );
    return record.Serialize( node ) ? CContentHash::HashText( CCanonicalJson::ToJson( node ) ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
IsCancelled( CIPackBuildObserver* observer, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == observer || !observer->IsCancelRequested() )
        return false;
    reason = "The publication was cancelled";
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackPublisher::CPackPublisher( const CORE::CString& locationVfsFolder, const CORE::CString& projectName )
    : m_projectName( projectName )
    , m_folder( CPackPublishLayout::GetProjectFolder( locationVfsFolder, projectName ) )
    , m_generations( CPackPublishLayout::GetGenerationsFolder( locationVfsFolder, projectName ) )
    , m_staging( CPackPublishLayout::GetStagingFolder( locationVfsFolder, projectName ) )
    , m_lock( GUCEF_NULL )
    , m_files()
    , m_kept()
    , m_licences( "licence", GUCEF_DATATYPE_OBJECT )
    , m_owner()
    , m_present()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackPublisher::~CPackPublisher()
{GUCEF_TRACE;

    GUCEF_DELETE m_lock;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublisher::GetPreviousFolder( void ) const
{GUCEF_TRACE;

    return CVfsPaths::Join( m_generations, PreviousFolderName );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Begin( bool& isBusy, CORE::CString& reason )
{GUCEF_TRACE;

    isBusy = false;
    if ( GUCEF_NULL != m_lock )
        return true;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( m_generations ) )
    {
        reason = "The asset store cannot be written";
        return false;
    }
    m_lock = GUCEF_NEW CIntermediateLock( m_generations );
    if ( !m_lock->IsHeld() )
    {
        reason = "Another publication of the project runs: " + m_lock->GetHolder();
        isBusy = true;
        GUCEF_DELETE m_lock;
        m_lock = GUCEF_NULL;
        return false;
    }
    return Recover( reason );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Recover( CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString markerPath = CVfsPaths::Join( m_generations, MarkerFileName );
    if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( m_generations, CompleteFile ) ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackPublisher: The last publication of \"" << m_projectName << "\" was cut off after its files were in place: it is finished" );
        if ( Finish() )
        {
            RemoveFolder( m_staging );
            return true;
        }
        reason = "The last publication was cut off and what it replaced cannot be put in its place";
        return false;
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( markerPath ) )
    {
        RemoveFolder( m_staging );
        return true;
    }
    CORE::CDataNode marker;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackPublisher: The last publication of \"" << m_projectName << "\" was cut off: it is undone" );
    if ( CCanonicalJson::Load( markerPath, marker ) && Undo( marker ) )
        return true;
    reason = "The last publication was cut off and cannot be undone: the files it replaced are in the folder \"" + CORE::CString( IncomingFolder ) + "\" of the generations of the project";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Measure( TPackPublishFileVector& files, CIPackBuildObserver* observer, CORE::CString& reason )
{GUCEF_TRACE;

    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( IsCancelled( observer, reason ) )
            return false;
        CPackPublishFile& file = files[ f ];
        if ( GUCEF_NULL != observer )
            observer->OnProgress( (UInt32) f, (UInt32) files.size(), "Reading " + file.GetPath() );
        const bool isText = file.GetSourceVfsPath().IsNULLOrEmpty();
        const CORE::CString& text = file.GetText();
        file.SetSize( isText ? (UInt64) ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ) : VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( file.GetSourceVfsPath() ) );
        file.SetSha256( isText ? CContentHash::HashText( text ) : CContentHash::HashFile( file.GetSourceVfsPath() ) );
        if ( isText && CPackPublishFile::KindRecord == file.GetKind() )
            file.SetRecordDigest( RecordDigestOf( text ) );
        if ( file.GetSha256().IsNULLOrEmpty() )
        {
            reason = "The file \"" + CVfsPaths::NameOf( file.GetSourceVfsPath() ) + "\" cannot be read";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Compare( const CPackPublishContent& content, const CORE::CString::StringSet& keptOutputs, CIPackBuildObserver* observer, CORE::CString& reason )
{GUCEF_TRACE;

    TPackPublishFileVector files = content.GetFiles();
    return Measure( files, observer, reason ) && Compare( files, keptOutputs, observer, reason );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Compare( const TPackPublishFileVector& files, const CORE::CString::StringSet& keptOutputs, CIPackBuildObserver* observer, CORE::CString& reason )
{GUCEF_TRACE;

    m_files = files;
    m_kept.clear();
    CORE::CString::StringSet paths;
    for ( size_t f=0; f<m_files.size(); ++f )
    {
        if ( IsCancelled( observer, reason ) )
            return false;
        CPackPublishFile& file = m_files[ f ];
        paths.insert( file.GetPath() );
        if ( GUCEF_NULL != observer )
            observer->OnProgress( (UInt32) f, (UInt32) m_files.size(), "Comparing " + file.GetPath() );
        const CORE::CString present = CVfsPaths::Join( m_folder, file.GetPath() );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( present ) )
        {
            file.SetState( CPackPublishFile::StateNew );
            continue;
        }
        const bool isRecord = !file.GetRecordDigest().IsNULLOrEmpty();
        const UInt64 presentSize = VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( present );
        const CORE::CString presentHash = presentSize == file.GetSize() || isRecord ? CContentHash::HashFile( present ) : CORE::CString::Empty;
        bool isSame = presentSize == file.GetSize() && presentHash == file.GetSha256();
        if ( !isSame && isRecord && RecordDigestOf( LoadText( present ) ) == file.GetRecordDigest() )
        {
            isSame = true;
            file.SetSize( presentSize );
            file.SetSha256( presentHash );
        }
        file.SetState( isSame ? CPackPublishFile::StateSame : CPackPublishFile::StateDiffers );
    }

    // what earlier publications put there
    m_present = LoadText( CVfsPaths::Join( m_folder, CPackPublishLayout::PublicationFileName ) );
    CORE::CDataNode publication;
    const CORE::CDataNode* listed = !m_present.IsNULLOrEmpty() && CCanonicalJson::Parse( m_present, publication ) ? publication.FindChild( "files" ) : GUCEF_NULL;
    if ( GUCEF_NULL == listed )
        return true;
    for ( CORE::CDataNode::const_iterator l = listed->ConstBegin(); l != listed->ConstEnd(); ++l )
    {
        CPackPublishFile file;
        CORE::CString problem;
        if ( !file.Deserialize( *(*l) ) || paths.end() != paths.find( file.GetPath() ) || !CPackProjectPathRules::IsValid( file.GetPath(), problem ) || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( m_folder, file.GetPath() ) ) )
            continue;
        paths.insert( file.GetPath() );
        if ( !file.GetPackId().IsNULLOrEmpty() && keptOutputs.end() != keptOutputs.find( file.GetPackId() + "\n" + file.GetVariant() ) )
        {
            file.SetState( CORE::CString::Empty );
            m_kept.push_back( file );
            continue;
        }
        file.SetState( CPackPublishFile::StateSurplus );
        m_files.push_back( file );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::CompareWithPrevious( CIPackBuildObserver* observer, bool& isThere, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString previous = GetPreviousFolder();
    CORE::CDataNode generation;
    isThere = VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( previous, GenerationFileName ) );
    if ( !isThere )
    {
        reason = "The asset store has no previous generation of the project \"" + m_projectName + "\"";
        return false;
    }
    if ( !CCanonicalJson::Load( CVfsPaths::Join( previous, GenerationFileName ), generation ) )
    {
        reason = "The previous generation of the project cannot be read";
        return false;
    }
    CORE::CString::StringVector replaced;
    CORE::CString::StringVector added;
    CPackProject::ReadTextList( generation, "replaced", replaced );
    CPackProject::ReadTextList( generation, "added", added );

    // what was there: the files that its publication lists, and those that were replaced. A publication file that is not in the
    // generation did not change, or was not there before
    CORE::CString list = LoadText( CVfsPaths::Join( previous, CPackPublishLayout::PublicationFileName ) );
    if ( list.IsNULLOrEmpty() && added.end() == std::find( added.begin(), added.end(), CPackPublishLayout::PublicationFileName ) )
        list = LoadText( CVfsPaths::Join( m_folder, CPackPublishLayout::PublicationFileName ) );
    CORE::CDataNode publication;
    const CORE::CDataNode* listed = !list.IsNULLOrEmpty() && CCanonicalJson::Parse( list, publication ) ? publication.FindChild( "files" ) : GUCEF_NULL;
    TPackPublishFileVector files;
    CORE::CString::StringSet paths;
    if ( GUCEF_NULL != listed )
        for ( CORE::CDataNode::const_iterator l = listed->ConstBegin(); l != listed->ConstEnd(); ++l )
        {
            CPackPublishFile file;
            if ( file.Deserialize( *(*l) ) && paths.insert( file.GetPath() ).second )
                files.push_back( file );
        }
    for ( size_t r=0; r<replaced.size(); ++r )
        if ( paths.insert( replaced[ r ] ).second )
        {
            CPackPublishFile file;
            file.SetPath( replaced[ r ] );
            files.push_back( file );
        }
    CORE::CString::StringSet unchanged;
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CString problem;
        if ( !CPackProjectPathRules::IsValid( files[ f ].GetPath(), problem ) )
        {
            reason = "The previous generation of the project cannot be read: " + problem;
            return false;
        }
        const CORE::CString kept = CVfsPaths::Join( previous, files[ f ].GetPath() );
        const bool isKept = VFS::CVfsGlobal::Instance()->GetVfs().FileExists( kept );
        files[ f ].SetSourceVfsPath( isKept ? kept : CVfsPaths::Join( m_folder, files[ f ].GetPath() ) );
        if ( !isKept )
            unchanged.insert( files[ f ].GetPath() );
    }
    TPackPublishFileVector measured( files );
    if ( !Measure( measured, observer, reason ) )
        return false;
    // a file that both generations have is only in the present one
    for ( size_t f=0; f<files.size(); ++f )
        if ( unchanged.end() != unchanged.find( files[ f ].GetPath() ) && measured[ f ].GetSha256() != files[ f ].GetSha256() )
        {
            reason = "The file \"" + files[ f ].GetPath() + "\" of the previous generation was changed in the asset store since then: it cannot be put back";
            return false;
        }

    CORE::CString licence = LoadText( CVfsPaths::Join( previous, CPackPublishLayout::LicenceFileName ) );
    if ( licence.IsNULLOrEmpty() )
        licence = LoadText( CVfsPaths::Join( m_folder, CPackPublishLayout::LicenceFileName ) );
    CORE::CDataNode record;
    if ( !CCanonicalJson::Parse( licence, record ) )
    {
        reason = "The previous generation of the project has no licence record that can be read";
        return false;
    }
    m_licences = record;
    return Compare( measured, CORE::CString::StringSet(), observer, reason );
}

/*-------------------------------------------------------------------------*/

UInt32
CPackPublisher::GetCount( const CORE::CString& state ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t f=0; f<m_files.size(); ++f )
        count += m_files[ f ].GetState() == state ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::NeedsReplace( void ) const
{GUCEF_TRACE;

    return 0 != GetCount( CPackPublishFile::StateDiffers );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublisher::MakePublication( bool withSurplus ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, const CPackPublishFile* > sorted;
    for ( size_t f=0; f<m_files.size(); ++f )
        if ( withSurplus || CPackPublishFile::StateSurplus != m_files[ f ].GetState() )
            sorted[ m_files[ f ].GetPath() ] = &m_files[ f ];
    for ( size_t f=0; f<m_kept.size(); ++f )
        sorted[ m_kept[ f ].GetPath() ] = &m_kept[ f ];
    CORE::CDataNode document( "publication", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", FormatName );
    document.SetAttribute( "formatVersion", UInt32( FormatVersion ) );
    document.SetAttribute( "project", m_projectName );
    CORE::CDataNode* files = document.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    for ( GUCEF::map< CORE::CString, const CPackPublishFile* >::const_iterator f = sorted.begin(); f != sorted.end(); ++f )
    {
        CPackPublishFile file( *(*f).second );
        file.SetState( CORE::CString::Empty );
        file.Serialize( *files->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    return CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

void
CPackPublisher::SetLicences( const CORE::CDataNode& licences, const CORE::CString& owner )
{GUCEF_TRACE;

    m_licences = licences;
    m_owner = owner;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublisher::MakeLicenceRecord( const CORE::CString& present ) const
{GUCEF_TRACE;

    CORE::CDataNode earlier;
    CORE::CString owner;
    if ( !present.IsNULLOrEmpty() && CCanonicalJson::Parse( present, earlier ) )
        owner = CPackProject::ReadText( earlier, "owner" );
    CORE::CDataNode document( m_licences );
    document.SetName( "licence" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", LicenceFormatName );
    document.SetAttribute( "formatVersion", UInt32( FormatVersion ) );
    document.SetAttribute( "project", m_projectName );
    CPackProject::WriteText( document, "owner", owner.IsNULLOrEmpty() ? m_owner : owner );
    return CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Stage( const CPackPublishFile& file, CORE::CString& reason ) const
{GUCEF_TRACE;

    const CORE::CString staged = CVfsPaths::Join( m_staging, file.GetPath() );
    bool isStaged = false;
    if ( file.GetSourceVfsPath().IsNULLOrEmpty() )
        isStaged = StoreText( staged, file.GetText() );
    else
        isStaged = VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CVfsPaths::FolderOf( staged ) ) && ( file.IsPart() ? CopyPart( file, staged ) : VFS::CVfsGlobal::Instance()->GetVfs().CopyFileContent( file.GetSourceVfsPath(), staged, true ) );
    if ( isStaged && CContentHash::HashFile( staged ) == file.GetSha256() )
        return true;
    reason = "The file \"" + file.GetPath() + "\" cannot be written to the asset store";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Publish( bool replace, CIPackBuildObserver* observer, bool& isWritten, CORE::CString& reason )
{GUCEF_TRACE;

    isWritten = false;
    if ( GUCEF_NULL == m_lock )
    {
        reason = "The publication was not begun";
        return false;
    }
    if ( !replace && NeedsReplace() )
    {
        reason = "Files in the asset store differ";
        return false;
    }

    // what goes where: the files to stage, those that make room and those of them that are worth keeping
    CORE::CString::StringVector setAside;
    CORE::CString::StringVector placed;
    CORE::CString::StringVector kept;
    GUCEF::vector< size_t > staged;
    for ( size_t f=0; f<m_files.size(); ++f )
    {
        const CORE::CString& state = m_files[ f ].GetState();
        if ( CPackPublishFile::StateDiffers == state || ( replace && CPackPublishFile::StateSurplus == state ) )
        {
            setAside.push_back( m_files[ f ].GetPath() );
            kept.push_back( m_files[ f ].GetPath() );
        }
        if ( CPackPublishFile::StateDiffers == state || CPackPublishFile::StateNew == state )
        {
            placed.push_back( m_files[ f ].GetPath() );
            staged.push_back( f );
        }
    }
    // the two files about the publication itself follow from it: they are written when they change
    const CORE::CString* const aboutNames[] = { &CPackPublishLayout::PublicationFileName, &CPackPublishLayout::LicenceFileName };
    const CORE::CString presentLicence = LoadText( CVfsPaths::Join( m_folder, CPackPublishLayout::LicenceFileName ) );
    const CORE::CString aboutPresent[] = { m_present, presentLicence };
    const CORE::CString aboutWanted[] = { MakePublication( !replace ), MakeLicenceRecord( presentLicence ) };
    if ( aboutPresent[ 0 ] == aboutWanted[ 0 ] && aboutPresent[ 1 ] == aboutWanted[ 1 ] && setAside.empty() && placed.empty() )
        return true;

    bool isStaged = true;
    for ( size_t s=0; s<staged.size() && isStaged; ++s )
    {
        if ( GUCEF_NULL != observer )
            observer->OnProgress( (UInt32) s, (UInt32) staged.size(), "Writing " + m_files[ staged[ s ] ].GetPath() );
        isStaged = !IsCancelled( observer, reason ) && Stage( m_files[ staged[ s ] ], reason );
    }
    for ( size_t a=0; a<2 && isStaged; ++a )
    {
        if ( aboutPresent[ a ] == aboutWanted[ a ] )
            continue;
        if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( m_folder, *aboutNames[ a ] ) ) )
            setAside.push_back( *aboutNames[ a ] );
        placed.push_back( *aboutNames[ a ] );
        isStaged = StoreText( CVfsPaths::Join( m_staging, *aboutNames[ a ] ), aboutWanted[ a ] );
        if ( !isStaged )
            reason = "The file \"" + *aboutNames[ a ] + "\" cannot be written to the asset store";
    }
    isWritten = isStaged && !IsCancelled( observer, reason ) && Swap( setAside, placed, kept, reason );
    if ( !RemoveFolder( m_staging ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackPublisher: The staging folder \"" << m_staging << "\" cannot be removed" );
    if ( isWritten )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackPublisher: Published \"" << m_projectName << "\" to \"" << m_folder << "\": " << placed.size() << " files written, " << kept.size() << " files replaced or removed" );
    return isWritten;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Swap( const CORE::CString::StringVector& setAside, const CORE::CString::StringVector& placed, const CORE::CString::StringVector& kept, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString incoming = CVfsPaths::Join( m_generations, IncomingFolder );
    CORE::CDataNode marker( "swap", GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteTextList( marker, "setAside", setAside );
    CPackProject::WriteTextList( marker, "placed", placed );
    if ( !RemoveFolder( incoming ) || !CCanonicalJson::Store( CVfsPaths::Join( m_generations, MarkerFileName ), marker ) )
    {
        reason = "The asset store cannot be written";
        return false;
    }
    bool isDone = true;
    for ( size_t f=0; f<setAside.size() && isDone; ++f )
        isDone = MoveInto( CVfsPaths::Join( m_folder, setAside[ f ] ), CVfsPaths::Join( incoming, setAside[ f ] ) );
    for ( size_t f=0; f<placed.size() && isDone; ++f )
        isDone = MoveInto( CVfsPaths::Join( m_staging, placed[ f ] ), CVfsPaths::Join( m_folder, placed[ f ] ) );
    if ( isDone && !kept.empty() )
    {
        // a generation names its files, and those that were not there before it
        CORE::CDataNode generation( "generation", GUCEF_DATATYPE_OBJECT );
        generation.SetAttribute( "format", FormatName );
        generation.SetAttribute( "formatVersion", UInt32( FormatVersion ) );
        generation.SetAttribute( "project", m_projectName );
        CPackProject::WriteTextList( generation, "replaced", kept );
        CORE::CString::StringVector added;
        const CORE::CString::StringSet wereThere( setAside.begin(), setAside.end() );
        for ( size_t p=0; p<placed.size(); ++p )
            if ( wereThere.end() == wereThere.find( placed[ p ] ) )
                added.push_back( placed[ p ] );
        CPackProject::WriteTextList( generation, "added", added );
        isDone = CCanonicalJson::Store( CVfsPaths::Join( incoming, GenerationFileName ), generation );
    }
    CORE::CDataNode complete( "complete", GUCEF_DATATYPE_OBJECT );
    complete.SetAttribute( "project", m_projectName );
    if ( !isDone || !CCanonicalJson::Store( CVfsPaths::Join( m_generations, CompleteFile ), complete ) )
    {
        reason = Undo( marker ) ? "The files cannot be put in their place in the asset store: it is as it was" :
                                  "The files cannot be put in their place in the asset store, and not all that were moved aside are back: they are in the folder \"" + CORE::CString( IncomingFolder ) + "\" of the generations of the project";
        return false;
    }
    if ( !Finish() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "PackPublisher: The files that the publication of \"" << m_projectName << "\" replaced are still in \"" << incoming << "\": the next publication puts them in their place" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Undo( const CORE::CDataNode& marker )
{GUCEF_TRACE;

    const CORE::CString incoming = CVfsPaths::Join( m_generations, IncomingFolder );
    CORE::CString::StringVector setAside;
    CORE::CString::StringVector placed;
    CPackProject::ReadTextList( marker, "setAside", setAside );
    CPackProject::ReadTextList( marker, "placed", placed );
    CORE::CString::StringSet stayed;
    for ( size_t f=0; f<setAside.size(); ++f )
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( incoming, setAside[ f ] ) ) )
            stayed.insert( setAside[ f ] );     // it was not moved: what is in its place is the file itself
    bool isUndone = true;
    for ( size_t f=0; f<placed.size(); ++f )
        if ( stayed.end() == stayed.find( placed[ f ] ) && !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( m_staging, placed[ f ] ) ) )     // one that is still staged was not placed
            isUndone = VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CVfsPaths::Join( m_folder, placed[ f ] ), true ) && isUndone;
    for ( size_t f=0; f<setAside.size(); ++f )
        if ( stayed.end() == stayed.find( setAside[ f ] ) )
            isUndone = MoveInto( CVfsPaths::Join( incoming, setAside[ f ] ), CVfsPaths::Join( m_folder, setAside[ f ] ) ) && isUndone;
    if ( !isUndone )
        return false;
    RemoveFolder( incoming );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CVfsPaths::Join( m_generations, MarkerFileName ), true ) )
        return false;
    RemoveFolder( m_staging );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublisher::Finish( void )
{GUCEF_TRACE;

    const CORE::CString incoming = CVfsPaths::Join( m_generations, IncomingFolder );
    const CORE::CString older = CVfsPaths::Join( m_generations, OlderFolder );
    const CORE::CString previous = GetPreviousFolder();
    if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Join( incoming, GenerationFileName ) ) )
    {
        if ( VFS::CVfsGlobal::Instance()->GetVfs().DirExists( previous ) && ( !RemoveFolder( older ) || !VFS::CVfsGlobal::Instance()->GetVfs().MoveDir( previous, older ) ) )
            return false;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().MoveDir( incoming, previous ) )
            return false;
    }
    // without a generation there is nothing in it that a publication does not write anew
    if ( !RemoveFolder( incoming ) || !RemoveFolder( older ) )
        return false;
    return VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CVfsPaths::Join( m_generations, MarkerFileName ), true ) && VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CVfsPaths::Join( m_generations, CompleteFile ), true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
