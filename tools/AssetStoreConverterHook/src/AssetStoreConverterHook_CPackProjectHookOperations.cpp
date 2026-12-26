/*
 *  AssetStoreConverterHook: carries out the operations on pack projects for the store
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#include "AssetConverterLib_CPackProjectFolderHost.h"
#define ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#include "AssetConverterLib_CPackProjectOperationRequest.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONSCHEMAS_H
#include "AssetConverterLib_CPackProjectOperationSchemas.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONSCHEMAS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONSCHEMAS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#include "AssetConverterLib_CPackPublishTransfer.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#include "gucefASSETSTORE_CIAssetConversionObserver.h"
#define GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCONVERTERPACK_H
#include "AssetStoreConverterHook_CConverterPack.h"
#define ASSETSTORECONVERTERHOOK_CCONVERTERPACK_H
#endif /* ASSETSTORECONVERTERHOOK_CCONVERTERPACK_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKHOST_H
#include "AssetStoreConverterHook_CPackProjectHookHost.h"
#define ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKHOST_H
#endif /* ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKHOST_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H
#include "AssetStoreConverterHook_CPipelineOperationCall.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H
#include "AssetStoreConverterHook_CPipelineOperationRunner.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#include "AssetStoreConverterHook_CStorePackConnection.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKCONNECTION_H ? */

#include "AssetStoreConverterHook_CPackProjectHookOperations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Members of a request that the service and the tools add and no operation has */
const char* const ServiceArguments[] = { "principal", "exposePurchaseDetails", "maxUntrustedTextChars", "waitMs", "requestKey", "jobKey", "forLearning", "machine", "caller", "changeToken" };

/** Members with a path of the VFS in the answers */
const char* const PathMembers[] = { "project", "file", "files", "record", "picture", "resultFolder", "inputFiles", "cache", "source" };

/** Passes the progress of a build to the observer of the job */
class CJobBuildObserver : public ASSETCONVERTER::CIPackBuildObserver
{
    public:

    explicit CJobBuildObserver( ASSETSTORE::CIAssetConversionObserver* observer )
        : ASSETCONVERTER::CIPackBuildObserver()
        , m_observer( observer )
    {GUCEF_TRACE;

    }

    virtual ~CJobBuildObserver() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL != m_observer && m_observer->IsCancelRequested();
    }

    virtual void OnStepStateChanged( const CORE::CString& stepId, ASSETCONVERTER::EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CPipelineOperationRunner::ReportProgress( m_observer, stepsDone, stepsTotal, activity );
    }

    private:

    ASSETSTORE::CIAssetConversionObserver* m_observer;
};

/** The project of a build or publication that runs, so that a second one of it is refused */
class CBuildClaim
{
    public:

    CBuildClaim( MT::CMutex& lock, CORE::CString::StringSet& projects, const CORE::CString& project )
        : m_lock( lock )
        , m_projects( projects )
        , m_project( project )
        , m_isHeld( false )
    {GUCEF_TRACE;

        MT::CScopeMutex scope( m_lock );
        m_isHeld = m_projects.insert( m_project ).second;
    }

    ~CBuildClaim()
    {GUCEF_TRACE;

        MT::CScopeMutex scope( m_lock );
        if ( m_isHeld )
            m_projects.erase( m_project );
    }

    bool IsHeld( void ) const { return m_isHeld; }

    private:

    CBuildClaim( const CBuildClaim& src );              /**< not implemented */
    CBuildClaim& operator=( const CBuildClaim& src );   /**< not implemented */

    MT::CMutex& m_lock;
    CORE::CString::StringSet& m_projects;
    CORE::CString m_project;
    bool m_isHeld;
};

bool
IsPathMember( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t m=0; m<sizeof( PathMembers ) / sizeof( PathMembers[ 0 ] ); ++m )
        if ( name == PathMembers[ m ] )
            return true;
    return false;
}

/** A path below a root as a rooted path; other text stays */
CORE::CString
ToRootedPath( const ASSETSTORE::TAssetToolRootVector& roots, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString rooted;
    CORE::CString relative;
    if ( path.HasChar( '/', true ) > 0 && path.HasChar( ':', true ) < 0 && CConverterPack::ToRooted( roots, path, rooted ) )
        return rooted;
    return path;
}

/** Folders of roots inside of a text for people as rooted paths */
CORE::CString
RootPathsOfText( const ASSETSTORE::TAssetToolRootVector& roots, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString result = text;
    for ( size_t r=0; r<roots.size(); ++r )
    {
        const CORE::CString folder = ASSETCONVERTER::CVfsPaths::Normalize( roots[ r ].vfsPath );
        if ( !folder.IsNULLOrEmpty() )
            result = result.ReplaceSubstr( folder + "/", roots[ r ].id + ":" );
    }
    return result;
}

/** Rooted paths, and the text of people and stores marked as untrusted */
void
PrepareAnswer( const CPipelineOperationCall& call, CORE::CDataNode& node, bool isPathList )
{GUCEF_TRACE;

    const bool isCandidate = GUCEF_NULL != node.FindChild( "link" ) && !node.GetAttributeValueOrChildValueByName( "score" ).IsNULLOrEmpty();
    CORE::CString::StringVector untrustedNames;
    CORE::CString::StringVector untrustedTexts;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin(); a != node.AttributeEnd(); ++a )
    {
        const CORE::CString& name = (*a).first;
        const CORE::CString text = (*a).second.IsString() ? (*a).second.AsString() : CORE::CString::Empty;
        if ( !text.IsNULLOrEmpty() && ( "notes" == name || "note" == name || ( isCandidate && "text" == name ) ) )
        {
            untrustedNames.push_back( name );
            untrustedTexts.push_back( text );
        }
    }
    for ( size_t m=0; m<sizeof( PathMembers ) / sizeof( PathMembers[ 0 ] ); ++m )
    {
        const CORE::CVariant path = node.GetAttributeValue( PathMembers[ m ] );
        if ( path.IsString() && !path.IsNULLOrEmpty() )
            node.SetAttribute( PathMembers[ m ], ToRootedPath( call.settings.roots, path.AsString() ) );
    }
    if ( !isCandidate )
    {
        const CORE::CVariant text = node.GetAttributeValue( "text" );
        if ( text.IsString() && !text.IsNULLOrEmpty() && !node.GetAttributeValue( "severity" ).IsNULLOrEmpty() )
            node.SetAttribute( "text", RootPathsOfText( call.settings.roots, text.AsString() ) );
    }
    if ( isPathList && node.GetValue().IsString() )
        node.SetValue( ToRootedPath( call.settings.roots, node.GetValue().AsString() ) );
    for ( CORE::CDataNode::iterator c = node.Begin(); c != node.End(); ++c )
        PrepareAnswer( call, *(*c), GUCEF_DATATYPE_ARRAY == node.GetNodeType() ? IsPathMember( node.GetName() ) : false );
    for ( size_t u=0; u<untrustedNames.size(); ++u )
    {
        const CORE::CDataNode value = call.Untrusted( untrustedNames[ u ], isCandidate ? "store" : "project", untrustedTexts[ u ] );
        node.DelAttribute( untrustedNames[ u ] );
        node.AddChild( value );
    }
}

/** The names of finished packs and records, which are relative to the folder of the outputs, with that folder */
void
AddOutputFolder( const CORE::CString& folder, CORE::CDataNode& node, bool isFileList )
{GUCEF_TRACE;

    static const char* const members[] = { "file", "record" };
    for ( size_t m=0; m<2; ++m )
    {
        const CORE::CVariant name = node.GetAttributeValue( members[ m ] );
        if ( name.IsString() && !name.IsNULLOrEmpty() && !name.AsString().StartsWith( folder + "/" ) )
            node.SetAttribute( members[ m ], ASSETCONVERTER::CVfsPaths::Join( folder, name.AsString() ) );
    }
    if ( isFileList && node.GetValue().IsString() && !node.GetValue().AsString().StartsWith( folder + "/" ) )
        node.SetValue( ASSETCONVERTER::CVfsPaths::Join( folder, node.GetValue().AsString() ) );
    for ( CORE::CDataNode::iterator c = node.Begin(); c != node.End(); ++c )
        if ( "record" != (*c)->GetName() )      // the whole record is given as it is in its file
            AddOutputFolder( folder, *(*c), "files" == node.GetName() && GUCEF_DATATYPE_ARRAY == node.GetNodeType() );
}

/** The error code of the tools for the code of an operation */
CORE::CString
ToolErrorOf( const CORE::CString& code )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CPackProjectOperationResult TResult;
    typedef ASSETCONVERTER::CPackProjectProblem TProblem;
    if ( TResult::CodeArguments == code )
        return CPipelineOperationCall::ErrorInvalidArguments;
    if ( TResult::CodeRefused == code )
        return CPipelineOperationCall::ErrorPathRefused;
    if ( TProblem::CodeRevision == code || TResult::CodeExists == code )
        return CPipelineOperationCall::ErrorChangeConflict;
    if ( TProblem::CodeUnknownId == code )
        return CPipelineOperationCall::ErrorNotFound;
    if ( TResult::CodeBusy == code )
        return CPipelineOperationCall::ErrorBusy;
    if ( TResult::CodeUnknownOperation == code || TResult::CodeNotAvailable == code )
        return CPipelineOperationCall::ErrorUnsupported;
    return CPipelineOperationCall::ErrorFailed;
}

/** Whether the operation gives pages */
bool
HasPages( const CORE::CString& operation )
{GUCEF_TRACE;

    CORE::CDataNode schema;
    if ( !ASSETCONVERTER::CPackProjectOperationSchemas::BuildInputSchema( operation, schema ) )
        return false;
    const CORE::CDataNode* properties = schema.FindChild( "properties" );
    return GUCEF_NULL != properties && GUCEF_NULL != properties->FindChild( "cursor" );
}

}

/*-------------------------------------------------------------------------*/

CPackProjectHookOperations::CPackProjectHookOperations( void )
    : m_projectLock()
    , m_openProjects( GUCEF_NULL )
    , m_buildLock()
    , m_buildingProjects()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CPackProjectHookOperations::~CPackProjectHookOperations()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookOperations::IsSupported( const CORE::CString& operation )
{GUCEF_TRACE;

    return ASSETCONVERTER::CPackProjectOperations::IsKnown( operation ) || ASSETCONVERTER::CPackPublishTransfer::Operation == operation;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectHookOperations::SetOpenProjects( ASSETCONVERTER::CIPackProjectHost* projects )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_projectLock );
    m_openProjects = projects;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookOperations::LoadOpenProject( const CORE::CString& vfsPath, ASSETCONVERTER::CPackProject& project, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems, bool& isOpen )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_projectLock );
    isOpen = false;
    if ( GUCEF_NULL == m_openProjects )
        return false;
    ASSETCONVERTER::TPackProjectProblemVector found;
    const bool isLoaded = m_openProjects->LoadProject( vfsPath, project, revision, found );
    isOpen = isLoaded || !found.empty();
    problems.insert( problems.end(), found.begin(), found.end() );
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectHookOperations::StoreProject( const CORE::CString& vfsPath, const ASSETCONVERTER::CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_projectLock );
    if ( GUCEF_NULL != m_openProjects )
    {
        ASSETCONVERTER::TPackProjectProblemVector found;
        const bool isStored = m_openProjects->StoreProject( vfsPath, project, expectedRevision, author, description, revision, found );
        problems.insert( problems.end(), found.begin(), found.end() );
        if ( isStored || !found.empty() )
            return isStored;
    }
    if ( expectedRevision.IsNULLOrEmpty() )
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( vfsPath ) );
    return ASSETCONVERTER::CPackProjectStorage::Save( vfsPath, project, expectedRevision, revision, problems );
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPackProjectHookOperations::Run( CPipelineOperationCall& call )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CPackProjectOperations TOps;

    const CORE::CString& operation = call.request.operation;
    if ( !IsSupported( operation ) )
        return call.Fail( CPipelineOperationCall::ErrorUnsupported, "the converter has no operation \"" + operation + "\"" );
    if ( ASSETCONVERTER::CPackPublishTransfer::Operation == operation )
        return Receive( call );
    CORE::CString problem;
    if ( !call.settings.IsValid( problem ) )
        return call.Fail( CPipelineOperationCall::ErrorBackendUnavailable, "the operations are not configured: " + problem );

    CORE::CDataNode arguments( call.request.arguments );
    arguments.SetName( "arguments" );
    arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    const bool isForLearning = call.GetBoolArgument( "forLearning", false );
    for ( size_t a=0; a<sizeof( ServiceArguments ) / sizeof( ServiceArguments[ 0 ] ); ++a )
        arguments.DelAttribute( ServiceArguments[ a ] );
    arguments.DelAttribute( "apply" );
    if ( TOps::IsWrite( operation ) )
        arguments.SetAttribute( "apply", call.request.apply );
    if ( call.request.maxEntries > 0 && HasPages( operation ) &&
         arguments.GetAttributeValue( "limit" ).AsUInt32( GUCEF_UINT32MAX, true ) > call.request.maxEntries )
        arguments.SetAttribute( "limit", call.request.maxEntries );
    if ( TOps::WritesFiles( operation, arguments ) && !call.request.apply )
        return call.Fail( CPipelineOperationCall::ErrorInvalidArguments, "the operation " + operation + " writes a file with these arguments and is to be applied" );
    if ( ( TOps::IsJob( operation ) || call.request.apply ) && call.principal.IsNULLOrEmpty() )
        return call.Fail( CPipelineOperationCall::ErrorInvalidArguments, "a write needs the principal it is made for" );

    // rooted paths; a path without a root is a name below the roots for projects or below the project
    static const char* const rootedArguments[] = { "project", "file", "picture", "record", "first", "second" };
    const CORE::CString recordKinds = CPackProjectHookHost::ProjectRootKinds + "|" + ASSETSTORE::CAssetToolRoot::KindOutput;
    for ( size_t a=0; a<6; ++a )
    {
        const CORE::CVariant value = arguments.GetAttributeValue( rootedArguments[ a ] );
        if ( !value.IsString() || value.AsString().HasChar( ':', true ) < 0 )
            continue;
        CORE::CString vfsPath;
        CORE::CString rooted;
        const ASSETSTORE::CAssetToolRoot* root = GUCEF_NULL;
        if ( !call.ResolveRootedPath( value.AsString(), a < 3 ? CPackProjectHookHost::ProjectRootKinds : recordKinds, false, vfsPath, root, rooted ) )
            return call.result.status;
        arguments.SetAttribute( rootedArguments[ a ], ASSETCONVERTER::CVfsPaths::Normalize( vfsPath ) );
    }
    CPackProjectHookHost host( call.request.service, call.settings, this );
    host.SetCaller( call.request.machineCaller, isForLearning );
    CORE::CString projectPath;
    const CORE::CString project = arguments.GetAttributeValue( "project" ).AsString( CORE::CString::Empty, true );
    if ( !project.IsNULLOrEmpty() && !host.ResolveProjectPath( project, projectPath, problem ) )
        return call.Fail( CPipelineOperationCall::ErrorPathRefused, RootPathsOfText( call.settings.roots, problem ) );
    static const char* const fileArguments[] = { "file", "picture" };
    for ( size_t a=0; a<2 && !projectPath.IsNULLOrEmpty(); ++a )
    {
        const CORE::CString name = arguments.GetAttributeValue( fileArguments[ a ] ).AsString( CORE::CString::Empty, true );
        if ( name.IsNULLOrEmpty() )
            continue;
        CORE::CString::StringVector folders;
        host.GetProjectFolders( folders );
        CORE::CString path;
        CORE::CString rooted;
        if ( ( !ASSETCONVERTER::CPackProjectFolderHost::IsBelow( folders, name, path ) &&
               !ASSETCONVERTER::CPackProjectFolderHost::IsBelow( folders, ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::FolderOf( projectPath ), name ), path ) ) ||
             !CConverterPack::ToRooted( call.settings.roots, path, rooted ) )
            return call.Fail( CPipelineOperationCall::ErrorPathRefused, "the path \"" + name + "\" is not in a root for pack projects" );
        CORE::CString vfsPath;
        const ASSETSTORE::CAssetToolRoot* root = GUCEF_NULL;
        if ( !call.ResolveRootedPath( rooted, CPackProjectHookHost::ProjectRootKinds, TOps::WritesFiles( operation, arguments ) && !TOps::IsWrite( operation ), vfsPath, root, rooted ) )
            return call.result.status;
        arguments.SetAttribute( fileArguments[ a ], path );
    }
    if ( !projectPath.IsNULLOrEmpty() && TOps::Create != operation && !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( projectPath ) )
    {
        bool isOpen = false;
        ASSETCONVERTER::CPackProject openProject;
        ASSETCONVERTER::TPackProjectProblemVector problems;
        CORE::CString revision;
        LoadOpenProject( projectPath, openProject, revision, problems, isOpen );
        if ( !isOpen )
            return call.Fail( CPipelineOperationCall::ErrorNotFound, "there is no pack project \"" + ToRootedPath( call.settings.roots, project ) + "\"" );
    }
    try
    {
        if ( TOps::Build != operation && TOps::Publish != operation )
            return RunOperation( call, host, arguments );
        CBuildClaim claim( m_buildLock, m_buildingProjects, projectPath );
        if ( !claim.IsHeld() )
        {
            call.Document().SetAttribute( "code", ASSETCONVERTER::CPackProjectOperationResult::CodeBusy );
            return call.Fail( CPipelineOperationCall::ErrorBusy, "another build or publication of the project runs" );
        }
        return RunOperation( call, host, arguments );
    }
    catch ( const timeout_exception& )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectHookOperations: " << operation << " met a lock that stayed busy" );
        return call.Fail( CPipelineOperationCall::ErrorBusy, "a lock stayed busy for longer than its wait" );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectHookOperations: An exception ended " << operation );
        return call.Fail( CPipelineOperationCall::ErrorBackendUnavailable, "an exception ended the operation" );
    }
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPackProjectHookOperations::Receive( CPipelineOperationCall& call )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CPackProjectOperationResult TResult;

    CORE::CDataNode& document = call.Document();
    document.SetName( "result" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CString location;
    CORE::CString code = TResult::CodeNotAvailable;
    CORE::CString reason;
    bool isDone = false;
    try
    {
        CJobBuildObserver observer( call.observer );
        isDone = CStorePackConnection::FindPublishFolder( call.request.service, call.settings.packPublishFolder, location, reason ) &&
                 ASSETCONVERTER::CPackPublishTransfer::Receive( call.request.arguments, location, &observer, document, code, reason );
    }
    catch ( const timeout_exception& )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectHookOperations: a publication met a lock that stayed busy" );
        code = TResult::CodeBusy;
        reason = "a lock stayed busy for longer than its wait";
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectHookOperations: An exception ended a publication" );
        code = ASSETCONVERTER::CPackProjectProblem::CodeOutput;
        reason = "an exception ended the publication";
    }
    if ( isDone )
        return call.Succeed( CORE::CString::Empty );
    document.SetAttribute( "code", code );
    if ( TResult::CodeCancelled == code )
    {
        call.result.status = ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
        call.result.message = reason;
        return call.result.status;
    }
    return call.Fail( ToolErrorOf( code ), reason );
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPackProjectHookOperations::RunOperation( CPipelineOperationCall& call, CPackProjectHookHost& host, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CPackProjectOperationResult TResult;

    CJobBuildObserver observer( call.observer );
    ASSETCONVERTER::CPackProjectOperationRequest request;
    request.SetOperation( call.request.operation );
    request.SetArguments( arguments );
    request.SetAuthor( call.principal );
    request.SetMayWrite( call.request.apply || ASSETCONVERTER::CPackProjectOperations::IsJob( request.GetOperation() ) );
    request.SetObserver( &observer );
    ASSETCONVERTER::CPackProjectOperations operations( host );
    TResult result;
    const bool isDone = operations.Run( request, result );

    call.result.document = result.GetDocument();
    CORE::CDataNode& document = call.Document();
    document.SetName( "result" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !isDone && !result.GetProblems().empty() && GUCEF_NULL == document.FindChild( "problems" ) )
    {
        CORE::CDataNode* list = document.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<result.GetProblems().size(); ++p )
            result.GetProblems()[ p ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    if ( ASSETCONVERTER::CPackProjectOperations::Records == request.GetOperation() || ASSETCONVERTER::CPackProjectOperations::Verify == request.GetOperation() )
    {
        CORE::CString projectPath;
        CORE::CString folder;
        CORE::CString reason;
        if ( host.ResolveProjectPath( arguments.GetAttributeValue( "project" ).AsString( CORE::CString::Empty, true ), projectPath, reason ) &&
             host.GetOutputFolder( projectPath, folder, reason ) )
            AddOutputFolder( folder, document, false );
    }
    PrepareAnswer( call, document, false );
    const CORE::CString message = RootPathsOfText( call.settings.roots, result.GetMessage() );
    if ( isDone )
        return call.Succeed( message );
    document.SetAttribute( "code", result.GetCode() );
    if ( TResult::CodeCancelled == result.GetCode() )
    {
        call.result.status = ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
        call.result.message = message;
        return call.result.status;
    }
    return call.Fail( ToolErrorOf( result.GetCode() ), message );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
