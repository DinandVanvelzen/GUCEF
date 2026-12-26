/*
 *  AssetConverterLib: a publication that another program than the pack designer writes into the store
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHER_H
#include "AssetConverterLib_CPackPublisher.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#include "AssetConverterLib_CPackPublishLayout.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "AssetConverterLib_CPackPublishTransfer.h"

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

const CORE::CString CPackPublishTransfer::Operation = "packproject_receive";
const CORE::CString CPackPublishTransfer::ContentFolder = "contentFolder";
const CORE::CString CPackPublishTransfer::Owner = "owner";
const CORE::CString CPackPublishTransfer::Restore = "restore";
const CORE::CString CPackPublishTransfer::RequestFile = "requestFile";
const CORE::CString CPackPublishTransfer::RequestFileName = "request.json";
const CORE::CString CPackPublishTransfer::ContentFileName = "content.bin";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whether a publication may have the file: one of its own folders, or the project file */
bool
IsPublishable( const CORE::CString& path, const CORE::CString& projectName, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !CPackProjectPathRules::IsValid( path, reason ) )
        return false;
    if ( path == CPackPublishLayout::GetProjectFileName( projectName ) || path.StartsWith( CPackPublishLayout::PackagesFolder + "/" ) || path.StartsWith( CPackPublishLayout::SourcesFolder + "/" ) || path.StartsWith( CPackPublishLayout::ProfilesFolder + "/" ) )
        return true;
    reason = "The file \"" + path + "\" has no place in a publication";
    return false;
}

/*-------------------------------------------------------------------------*/

/** The members of a request that grow with the project */
const char* const ListMembers[] = { "files", "kept", "licences" };

const char* const OffsetMember = "offset";     /**< of a file in ContentFileName */

/** One letter per file in the order of the request: an answer has no limit to the number of files either */
const char LetterNew = 'n';
const char LetterSame = 's';
const char LetterDiffers = 'd';

/*-------------------------------------------------------------------------*/

/** 64 lower case hexadecimal digits */
bool
IsSha256( const CORE::CString& text )
{GUCEF_TRACE;

    if ( 65 != text.ByteSize() )
        return false;
    const char* c = text.C_String();
    for ( UInt32 i=0; i<64; ++i )
        if ( !( ( c[ i ] >= '0' && c[ i ] <= '9' ) || ( c[ i ] >= 'a' && c[ i ] <= 'f' ) ) )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPackPublishTransfer::WriteRequest( const CORE::CString& projectName, const TPackPublishFileVector& files, const CORE::CString::StringSet& keptOutputs, const CORE::CDataNode& licences, bool replace, bool dryRun, CORE::CDataNode& request )
{GUCEF_TRACE;

    request.Clear();
    request.SetName( "arguments" );
    request.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.SetAttribute( "project", projectName );
    request.SetAttribute( "replace", replace );
    request.SetAttribute( "dryRun", dryRun );
    CPackProject::WriteTextList( request, "kept", CORE::CString::StringVector( keptOutputs.begin(), keptOutputs.end() ) );
    CORE::CDataNode* licenceNode = request.AddChild( "licences", GUCEF_DATATYPE_OBJECT );
    *licenceNode = licences;
    licenceNode->SetName( "licences" );
    CORE::CDataNode* list = request.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        files[ f ].Serialize( *node );
        CPackProject::WriteText( *node, "recordDigest", files[ f ].GetRecordDigest() );
    }
}

/*-------------------------------------------------------------------------*/

void
CPackPublishTransfer::WriteRestoreRequest( const CORE::CString& projectName, bool dryRun, CORE::CDataNode& request )
{GUCEF_TRACE;

    request.Clear();
    request.SetName( "arguments" );
    request.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.SetAttribute( "project", projectName );
    request.SetAttribute( Restore, true );
    request.SetAttribute( "dryRun", dryRun );
}

/*-------------------------------------------------------------------------*/

void
CPackPublishTransfer::SplitRequest( CORE::CDataNode& request, const TPackPublishFileVector& sent, CORE::CDataNode& list )
{GUCEF_TRACE;

    list.Clear();
    list.SetName( "request" );
    list.SetNodeType( GUCEF_DATATYPE_OBJECT );
    for ( size_t m=0; m<sizeof( ListMembers ) / sizeof( ListMembers[ 0 ] ); ++m )
    {
        const CORE::CDataNode* member = request.FindChild( ListMembers[ m ] );
        if ( GUCEF_NULL == member )
            continue;
        *list.AddChild( ListMembers[ m ], member->GetNodeType() ) = *member;
        request.DelChild( ListMembers[ m ] );
    }
    request.SetAttribute( RequestFile, RequestFileName );
    GUCEF::map< CORE::CString, UInt64 > offsets;
    UInt64 offset = 0;
    for ( size_t f=0; f<sent.size(); ++f )
    {
        offsets[ sent[ f ].GetPath() ] = offset;
        offset += sent[ f ].GetSize();
    }
    CORE::CDataNode* files = list.FindChild( "files" );
    if ( GUCEF_NULL == files )
        return;
    for ( CORE::CDataNode::iterator f = files->Begin(); f != files->End(); ++f )
    {
        const GUCEF::map< CORE::CString, UInt64 >::const_iterator place = offsets.find( CPackProject::ReadText( *(*f), "path" ) );
        if ( place != offsets.end() )
            (*f)->SetAttribute( OffsetMember, (*place).second );
    }
}

/*-------------------------------------------------------------------------*/

void
CPackPublishTransfer::WriteOutcome( const CPackPublisher& publisher, CORE::CDataNode& answer )
{GUCEF_TRACE;

    CORE::CDataNode* counts = answer.AddChild( "counts", GUCEF_DATATYPE_OBJECT );
    const CORE::CString* const states[] = { &CPackPublishFile::StateNew, &CPackPublishFile::StateSame, &CPackPublishFile::StateDiffers, &CPackPublishFile::StateSurplus };
    for ( size_t s=0; s<sizeof( states ) / sizeof( states[ 0 ] ); ++s )
        counts->SetAttribute( *states[ s ], publisher.GetCount( *states[ s ] ) );

    CORE::CDataNode* list = answer.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    const CORE::CString* const listed[] = { &CPackPublishFile::StateDiffers, &CPackPublishFile::StateSurplus, &CPackPublishFile::StateNew };
    UInt32 count = 0;
    for ( size_t s=0; s<sizeof( listed ) / sizeof( listed[ 0 ] ); ++s )
        for ( size_t f=0; f<publisher.GetFiles().size() && count<MaxListedFiles; ++f )
            if ( publisher.GetFiles()[ f ].GetState() == *listed[ s ] )
            {
                publisher.GetFiles()[ f ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
                ++count;
            }
}

/*-------------------------------------------------------------------------*/

UInt32
CPackPublishTransfer::ReadCount( const CORE::CDataNode& answer, const CORE::CString& state )
{GUCEF_TRACE;

    const CORE::CDataNode* counts = answer.FindChild( "counts" );
    return GUCEF_NULL != counts ? (UInt32) CPackProject::ReadNumber( *counts, state, 0 ) : 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublishTransfer::MakeExistsReason( UInt32 differingFiles, const CORE::CString& projectName )
{GUCEF_TRACE;

    return CORE::UInt32ToString( differingFiles ) + " files of \"" + CPackPublishLayout::GetProjectFolder( CORE::CString::Empty, projectName ) +
           "\" in the asset store differ from what would be published: nothing was written. Ask for \"replace\" to publish; the present files are kept as the previous generation";
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishTransfer::Receive( const CORE::CDataNode& request, const CORE::CString& locationVfsFolder, CIPackBuildObserver* observer, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    answer.SetNodeType( GUCEF_DATATYPE_OBJECT );
    code = CPackProjectProblem::CodePath;
    const CORE::CString projectName = CPackProject::ReadText( request, "project" );
    if ( !CPackPublishLayout::IsFolderName( projectName, reason ) )
    {
        reason = "The name of the project cannot be that of its folder in an asset store: " + reason;
        return false;
    }
    const bool isDryRun = CPackProject::ReadFlag( request, "dryRun", false );
    const bool replace = CPackProject::ReadFlag( request, "replace", false );
    const CORE::CString contentFolder = CPackProject::ReadText( request, ContentFolder );
    const bool isRestore = CPackProject::ReadFlag( request, Restore, false );
    const bool isSplit = !CPackProject::ReadText( request, RequestFile ).IsNULLOrEmpty();
    const CORE::CString contentPath = CVfsPaths::Join( contentFolder, ContentFileName );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDataNode document;
    if ( isSplit && ( contentFolder.IsNULLOrEmpty() || !CCanonicalJson::Load( CVfsPaths::Join( contentFolder, RequestFileName ), document ) ) )
    {
        reason = "The list of the files of the publication was not sent, or cannot be read";
        return false;
    }
    const CORE::CDataNode& listed = isSplit ? document : request;
    const UInt64 contentSize = isSplit && vfs.FileExists( contentPath ) ? vfs.GetFileSize( contentPath ) : 0;
    TPackPublishFileVector files;
    CORE::CString::StringSet keys;
    const CORE::CDataNode none( "files", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* list = isRestore ? GUCEF_NULL : listed.FindChild( "files" );
    if ( GUCEF_NULL == list )
        list = &none;
    for ( CORE::CDataNode::const_iterator f = list->ConstBegin(); f != list->ConstEnd(); ++f )
    {
        CPackPublishFile file;
        if ( !file.Deserialize( *(*f) ) || !IsSha256( file.GetSha256() ) )
        {
            reason = "A file of the publication has no path or no digest";
            return false;
        }
        if ( !IsPublishable( file.GetPath(), projectName, reason ) )
            return false;
        if ( !keys.insert( CPackProjectPathRules::MakeCaseKey( file.GetPath() ) ).second )
        {
            reason = "Two files of the publication have the path \"" + file.GetPath() + "\", or differ in letter case only";
            return false;
        }
        if ( CPackPublishFile::KindRecord == file.GetKind() )
            file.SetRecordDigest( CPackProject::ReadText( *(*f), "recordDigest" ) );
        if ( isSplit && (*f)->IsAttribute( OffsetMember ) )
        {
            const UInt64 offset = CPackProject::ReadNumber( *(*f), OffsetMember, 0 );
            if ( offset > contentSize || file.GetSize() > contentSize - offset )
            {
                reason = "The content of the file \"" + file.GetPath() + "\" is not in what was sent";
                return false;
            }
            file.SetSourceVfsPath( contentPath );
            file.SetPart( offset );
        }
        else
        if ( !isSplit && !contentFolder.IsNULLOrEmpty() )
            file.SetSourceVfsPath( CVfsPaths::Join( contentFolder, file.GetPath() ) );
        files.push_back( file );
    }
    code = CPackProjectProblem::CodeOutput;
    if ( files.empty() && !isRestore )
    {
        reason = "The publication has no files";
        return false;
    }
    CORE::CString::StringVector kept;
    CPackProject::ReadTextList( listed, "kept", kept );
    CPackPublisher publisher( locationVfsFolder, projectName );
    const CORE::CDataNode* licences = listed.FindChild( "licences" );
    publisher.SetLicences( GUCEF_NULL != licences ? *licences : CORE::CDataNode( "licence", GUCEF_DATATYPE_OBJECT ), CPackProject::ReadText( request, Owner ) );

    bool isBusy = false;
    bool isWritten = false;
    bool isDone = isDryRun || publisher.Begin( isBusy, reason );
    if ( isDone && isRestore )
    {
        bool isThere = false;
        isDone = publisher.CompareWithPrevious( observer, isThere, reason );
        if ( !isThere )
            code = CPackProjectOperationResult::CodeNotAvailable;
    }
    else
    if ( isDone )
        isDone = publisher.Compare( files, CORE::CString::StringSet( kept.begin(), kept.end() ), observer, reason );
    if ( isDone )
    {
        WriteOutcome( publisher, answer );
        if ( !isRestore )
        {
            GUCEF::vector< char > letters( files.size() + 1, LetterNew );
            letters.back() = '\0';
            for ( size_t f=0; f<files.size(); ++f )
            {
                const CORE::CString& state = publisher.GetFiles()[ f ].GetState();
                if ( CPackPublishFile::StateNew != state )
                    letters[ f ] = CPackPublishFile::StateSame == state ? LetterSame : LetterDiffers;
            }
            answer.SetAttribute( "states", CORE::CString( &letters[ 0 ] ) );
        }
    }
    if ( isDone && !isDryRun )
    {
        if ( publisher.NeedsReplace() && !replace && !isRestore )
        {
            code = CPackProjectOperationResult::CodeExists;
            reason = MakeExistsReason( publisher.GetCount( CPackPublishFile::StateDiffers ), projectName );
            isDone = false;
        }
        for ( size_t f=0; f<publisher.GetFiles().size() && isDone; ++f )
        {
            const CPackPublishFile& file = publisher.GetFiles()[ f ];
            if ( ( CPackPublishFile::StateNew == file.GetState() || CPackPublishFile::StateDiffers == file.GetState() ) &&
                 !file.IsPart() && ( file.GetSourceVfsPath().IsNULLOrEmpty() || !vfs.FileExists( file.GetSourceVfsPath() ) ) )
            {
                reason = "The file \"" + file.GetPath() + "\" was not sent: the publication in the asset store changed meanwhile. Publish again";
                isDone = false;
            }
        }
        isDone = isDone && publisher.Publish( replace || isRestore, observer, isWritten, reason );
    }
    answer.SetAttribute( "published", isWritten );
    if ( isDone )
    {
        code.Clear();
        return true;
    }
    if ( isBusy )
        code = CPackProjectOperationResult::CodeBusy;
    else
    if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
        code = CPackProjectOperationResult::CodeCancelled;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishTransfer::ReadStates( const CORE::CDataNode& answer, TPackPublishFileVector& files )
{GUCEF_TRACE;

    const CORE::CString letters = CPackProject::ReadText( answer, "states" );
    if ( letters.ByteSize() != files.size() + 1 )
        return false;
    const char* letter = letters.C_String();
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( LetterNew != letter[ f ] && LetterSame != letter[ f ] && LetterDiffers != letter[ f ] )
            return false;
        files[ f ].SetState( LetterNew == letter[ f ] ? CPackPublishFile::StateNew : LetterSame == letter[ f ] ? CPackPublishFile::StateSame : CPackPublishFile::StateDiffers );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
