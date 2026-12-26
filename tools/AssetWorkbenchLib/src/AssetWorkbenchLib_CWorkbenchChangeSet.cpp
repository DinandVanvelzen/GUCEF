/*
 *  AssetWorkbenchLib: the changes of the workbench to store assets that are not published yet, and their publication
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#include "gucefASSETSTORE_CAssetPackIndexLoader.h"
#define GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H
#include "gucefASSETSTORE_CAssetRevisionRequest.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILESET_H
#include "gucefASSETSTORE_CAssetFileSet.h"
#define GUCEF_ASSETSTORE_CASSETFILESET_H
#endif /* GUCEF_ASSETSTORE_CASSETFILESET_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

#include "AssetWorkbenchLib_CWorkbenchChangeSet.h"
#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchChangeSet::ChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangeSet::ChangedEvent";
const CORE::CEvent CWorkbenchChangeSet::PublishedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangeSet::PublishedEvent";
const CORE::CEvent CWorkbenchChangeSet::FilesReplacedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangeSet::FilesReplacedEvent";
const CORE::CEvent CWorkbenchChangeSet::PublishProgressEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchChangeSet::PublishProgressEvent";

const CORE::CString CWorkbenchChangeSet::LocalServiceKey = "local";
const CORE::CString CWorkbenchChangeSet::ThreadPoolName = "AssetWorkbench.Changes";

const CORE::CString CWorkbenchChangeSet::ResultOk = "ok";
const CORE::CString CWorkbenchChangeSet::ResultTooOld = "too-old";
const CORE::CString CWorkbenchChangeSet::ResultUnsupported = "unsupported";
const CORE::CString CWorkbenchChangeSet::ResultUnavailable = "backend-unavailable";
const CORE::CString CWorkbenchChangeSet::ResultNotSignedIn = "not-signed-in";
const CORE::CString CWorkbenchChangeSet::ResultConflict = "conflict";
const CORE::CString CWorkbenchChangeSet::ResultBusy = "busy";
const CORE::CString CWorkbenchChangeSet::ResultPreviewStale = "preview-stale";
const CORE::CString CWorkbenchChangeSet::ResultNoChanges = "no-changes";
const CORE::CString CWorkbenchChangeSet::ResultNotesRequired = "notes-required";
const CORE::CString CWorkbenchChangeSet::ResultNotFound = "not-found";
const CORE::CString CWorkbenchChangeSet::ResultRefused = "refused";
const CORE::CString CWorkbenchChangeSet::ResultLicenceRefused = "licence-refused";
const CORE::CString CWorkbenchChangeSet::ResultFailed = "failed";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The problem codes the revision operations of the service answer with */
const char* const ProblemRevisionConflict = "REVISION_CONFLICT";
const char* const ProblemPreviewStale = "PREVIEW_STALE";
const char* const ProblemInvalidNotes = "INVALID_NOTES";
const char* const ProblemNoChange = "NO_CHANGE";
const char* const ProblemLicenceRestricted = "LICENCE_RESTRICTED";

/** The largest part GetRevisionFile() gives */
const UInt32 RevisionFilePart = 4194304;

/** Wall clock time for the manifests */
Int64
UtcNowMs( void )
{
    return (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/** Whether the notes hold more than white space */
bool
HasText( const CORE::CString& text )
{
    const char* bytes = text.C_String();
    for ( UInt32 i=0; GUCEF_NULL != bytes && i+1<text.ByteSize(); ++i )
        if ( ' ' != bytes[ i ] && '\t' != bytes[ i ] && '\r' != bytes[ i ] && '\n' != bytes[ i ] )
            return true;
    return false;
}

/** The problem code of a refused revision request: the attribute of the document, else the text before the first colon of the message */
CORE::CString
ProblemCodeOf( const ASSETSTORE::CAssetServiceDocument& answer )
{
    CORE::CString code = answer.document.GetAttributeValueOrChildValueByName( "problemCode" ).AsString( CORE::CString::Empty, true );
    if ( code.IsNULLOrEmpty() )
    {
        const Int32 colon = answer.message.HasChar( ':' );
        if ( colon > 0 )
            code = answer.message.SubstrToIndex( (UInt32) colon, true );
    }
    return code;
}

/** The target id of an entry key "target/<targetId>/<path>", empty for one of the intermediate */
CORE::CString
TargetOfKey( const CORE::CString& entryKey, CORE::CString& relativePath )
{
    if ( 0 == entryKey.HasSubstr( "intermediate/", true ) )
    {
        relativePath = entryKey.CutChars( 13, true );
        return CORE::CString::Empty;
    }
    const CORE::CString rest = 0 == entryKey.HasSubstr( "target/", true ) ? entryKey.CutChars( 7, true ) : entryKey;
    const Int32 slash = rest.HasChar( '/' );
    if ( slash <= 0 )
    {
        relativePath = rest;
        return CORE::CString::Empty;
    }
    relativePath = rest.CutChars( (UInt32) slash + 1, true );
    return rest.SubstrToIndex( (UInt32) slash, true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchChangeSet::SPublishRequest::SPublishRequest( void )
    : notes()
    , servicePaths()
    , apply( false )
    , previewDigests()
    , caller( "workbench" )
    , machine( false )
    , authorClient()
    , commandId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSet::SPackPublication::SPackPublication( void )
    : packId()
    , servicePaths()
    , assetIds()
    , previewDigest()
    , preview()
    , uploadBytes( 0 )
    , totalBytes( 0 )
    , setId()
    , jobId()
    , code()
    , problemCode()
    , message()
    , conflicts( "conflicts", GUCEF_DATATYPE_ARRAY )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSet::SPublishResult::SPublishResult( void )
    : code()
    , message()
    , groupId()
    , packs()
    , uploadBytes( 0 )
    , totalBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::RegisterEvents( void )
{GUCEF_TRACE;

    ChangedEvent.Initialize();
    PublishedEvent.Initialize();
    FilesReplacedEvent.Initialize();
    PublishProgressEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSet::CWorkbenchChangeSet( void )
    : CORE::CObservingNotifier()
    , m_store()
    , m_kinds()
    , m_service( GUCEF_NULL )
    , m_serviceKey( LocalServiceKey )
    , m_eventThread( MT::GetCurrentThreadID() )
    , m_changedPending( false )
    , m_changedPath()
    , m_replacedPending( false )
    , m_replacedPath()
    , m_publishedPending( false )
    , m_progressPending( false )
    , m_progress()
    , m_hasUnresolved( false )
    , m_refreshCursor( 0 )
    , m_lastPublication()
    , m_openedKey()
    , m_openedPath()
    , m_openedRevision( -1 )
    , m_unsavedEditsPath()
    , m_lock()
    , m_copiesLock()
{GUCEF_TRACE;

    RegisterEvents();
    m_kinds.LoadBuiltIn();
    CWorkbenchChangeSetTaskConsumer::AcquireFactory();
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSet::~CWorkbenchChangeSet()
{GUCEF_TRACE;

    Close();
    CWorkbenchChangeSetTaskConsumer::ReleaseFactory();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::Open( const CORE::CString& diskFolder )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_eventThread = MT::GetCurrentThreadID();
    }
    if ( !m_store.Open( diskFolder ) )
        return false;
    UpdateUnresolved();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::Close( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_copiesLock );
    m_store.Close();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::IsOpen( void ) const
{GUCEF_TRACE;

    return m_store.IsOpen();
}

/*-------------------------------------------------------------------------*/

CAssetWorkingCopyStore&
CWorkbenchChangeSet::GetStore( void )
{GUCEF_TRACE;

    return m_store;
}

/*-------------------------------------------------------------------------*/

const CAssetWorkingCopyStore&
CWorkbenchChangeSet::GetStore( void ) const
{GUCEF_TRACE;

    return m_store;
}

/*-------------------------------------------------------------------------*/

const ASSETSTORE::CAssetAdjustmentKindTable&
CWorkbenchChangeSet::GetKinds( void ) const
{GUCEF_TRACE;

    return m_kinds;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::SetService( ASSETSTORE::CIAssetStoreService* service, const CORE::CString& serviceKey )
{GUCEF_TRACE;

    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        const CORE::CString key = serviceKey.IsNULLOrEmpty() ? LocalServiceKey : serviceKey;
        changed = key != m_serviceKey;
        m_service = service;
        m_serviceKey = key;
    }
    if ( changed )
    {
        UpdateUnresolved();
        NotifyChanged( CORE::CString::Empty );
    }
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CIAssetStoreService*
CWorkbenchChangeSet::GetService( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_service;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSet::GetServiceKey( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_serviceKey;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::IsEventThread( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return MT::GetCurrentThreadID() == m_eventThread;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::IsInFlight( const CORE::CString& servicePath ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_inFlight.end() != m_inFlight.find( servicePath );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::NotifyChanged( const CORE::CString& servicePath, bool filesReplaced )
{GUCEF_TRACE;

    if ( IsEventThread() )
    {
        CORE::TCloneableString data( servicePath );
        if ( filesReplaced )
            NotifyObservers( FilesReplacedEvent, &data );
        NotifyObservers( ChangedEvent, &data );
        return;
    }
    MT::CScopeMutex lock( m_lock );
    m_changedPath = m_changedPending && m_changedPath != servicePath ? CORE::CString::Empty : servicePath;
    m_changedPending = true;
    if ( filesReplaced )
    {
        m_replacedPath = m_replacedPending && m_replacedPath != servicePath ? CORE::CString::Empty : servicePath;
        m_replacedPending = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::NotifyPublished( const SPublishResult& result )
{GUCEF_TRACE;

    const bool eventThread = IsEventThread();
    {
        MT::CScopeMutex lock( m_lock );
        m_lastPublication = result;
        if ( !eventThread )
        {
            m_publishedPending = true;
            return;
        }
    }
    NotifyObservers( PublishedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::Update( void )
{GUCEF_TRACE;

    bool changed = false;
    bool replaced = false;
    bool published = false;
    bool progress = false;
    CORE::CString path;
    CORE::CString replacedPath;
    CORE::CString progressText;
    {
        MT::CScopeMutex lock( m_lock );
        if ( MT::GetCurrentThreadID() != m_eventThread )
            return;
        changed = m_changedPending;
        replaced = m_replacedPending;
        published = m_publishedPending;
        progress = m_progressPending;
        progressText = m_progress;
        path = m_changedPath;
        replacedPath = m_replacedPath;
        m_changedPending = false;
        m_replacedPending = false;
        m_publishedPending = false;
        m_progressPending = false;
        m_changedPath.Clear();
        m_replacedPath.Clear();
    }
    if ( replaced )
    {
        CORE::TCloneableString data( replacedPath );
        NotifyObservers( FilesReplacedEvent, &data );
    }
    if ( changed )
    {
        CORE::TCloneableString data( path );
        NotifyObservers( ChangedEvent, &data );
    }
    if ( progress )
    {
        CORE::TCloneableString data( progressText );
        NotifyObservers( PublishProgressEvent, &data );
    }
    if ( published )
        NotifyObservers( PublishedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::NotifyProgress( const CORE::CString& text )
{GUCEF_TRACE;

    const bool eventThread = IsEventThread();
    {
        MT::CScopeMutex lock( m_lock );
        m_progress = text;
        if ( !eventThread )
        {
            m_progressPending = true;
            return;
        }
    }
    CORE::TCloneableString data( text );
    NotifyObservers( PublishProgressEvent, &data );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSet::GetPublishProgress( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_progress;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::UpdateUnresolved( void )
{GUCEF_TRACE;

    TAssetWorkingCopyVector copies;
    bool unresolved = false;
    if ( m_store.IsOpen() && List( copies, false ) )
        for ( size_t i=0; i<copies.size() && !unresolved; ++i )
            unresolved = copies[ i ].identityUnchecked || copies[ i ].baseRevision < 0 || copies[ i ].assetId.IsNULLOrEmpty();
    MT::CScopeMutex lock( m_lock );
    m_hasUnresolved = unresolved;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::HasUnresolved( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_hasUnresolved;
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSet::SPublishResult
CWorkbenchChangeSet::GetLastPublication( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastPublication;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::MakeEntry( const CORE::CString& assetPath   ,
                                const CORE::CString& kind        ,
                                const CORE::CString& name        ,
                                const CORE::CString& targetId    ,
                                ASSETSTORE::CAssetRevisionEntry& entry ,
                                CORE::CString& problem           ) const
{GUCEF_TRACE;

    entry.Clear();
    const ASSETSTORE::CAssetAdjustmentKind* row = m_kinds.Find( kind );
    if ( GUCEF_NULL == row )
    {
        problem = "there is no adjustment kind " + kind;
        return false;
    }
    const bool target = ASSETSTORE::CAssetRevisionEntry::TierTarget == row->tier;
    if ( target && row->targets.end() == row->targets.find( targetId ) )
    {
        problem = "the kind " + kind + " is not for the target " + ( targetId.IsNULLOrEmpty() ? CORE::CString( "(none)" ) : targetId );
        return false;
    }
    const bool hasName = row->placement.HasSubstr( "{name}" ) >= 0;
    if ( hasName && ( name.IsNULLOrEmpty() || name.HasChar( '/' ) >= 0 || name.HasChar( '\\' ) >= 0 || ".." == name ) )
    {
        problem = "a file of the kind " + kind + " needs a plain name";
        return false;
    }
    CORE::CString relativePath = row->placement.ReplaceSubstr( "{stem}", ASSETCONVERTER::CVfsPaths::StemOf( assetPath ) );
    if ( hasName )
        relativePath = relativePath.ReplaceSubstr( "{name}", name );
    if ( !row->MatchesPattern( relativePath ) || !ASSETSTORE::CAssetStoreSafeNames::IsSafeRelativeName( relativePath, problem ) )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the name " + relativePath + " does not fit the kind " + kind;
        return false;
    }
    entry.kind = kind;
    entry.tier = row->tier;
    entry.targetId = target ? targetId : CORE::CString::Empty;
    entry.relativePath = relativePath;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSet::GetWorkingFilePath( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey ) const
{GUCEF_TRACE;

    return m_store.GetFilePath( serviceKey, servicePath, entryKey, false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSet::GetWorkingFilePath( const CORE::CString& serviceKey  ,
                                         const CORE::CString& servicePath ,
                                         const CORE::CString& assetPath   ,
                                         const CORE::CString& kind        ,
                                         const CORE::CString& name        ) const
{GUCEF_TRACE;

    ASSETSTORE::CAssetRevisionEntry entry;
    CORE::CString problem;
    const ASSETSTORE::CAssetAdjustmentKind* row = m_kinds.Find( kind );
    const CORE::CString targetId = GUCEF_NULL != row && !row->targets.empty() ? *row->targets.begin() : CORE::CString::Empty;
    if ( !MakeEntry( assetPath, kind, name, targetId, entry, problem ) )
        return CORE::CString::Empty;
    return m_store.GetFilePath( serviceKey, servicePath, entry.GetEntryKey(), false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::ReadRevisionFile( ASSETSTORE::CIAssetStoreService& service ,
                                       const CORE::CString& assetId             ,
                                       Int64 revision                           ,
                                       const CORE::CString& entryKey            ,
                                       ASSETSTORE::CAssetRevisionEntry& entry   ,
                                       CORE::CDynamicBuffer& content            ,
                                       CORE::CString& problem                   )
{GUCEF_TRACE;

    content.Clear();
    entry.Clear();
    UInt64 offset = 0;
    UInt64 size = 0;
    do
    {
        ASSETSTORE::CAssetServiceDocument answer;
        const ASSETSTORE::TAssetStoreStatus status = service.GetRevisionFile( assetId, revision, entryKey, offset, RevisionFilePart, answer );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
        {
            problem = "the file " + entryKey + " of revision " + CORE::ToString( revision ) + " cannot be read: " +
                      ( answer.message.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) ) : answer.message );
            return false;
        }
        const CORE::CDataNode& document = answer.document;
        if ( 0 == offset )
        {
            entry.kind = document.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true );
            entry.sha256 = document.GetAttributeValueOrChildValueByName( "sha256" ).AsString( CORE::CString::Empty, true ).Lowercase();
            entry.sizeBytes = document.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsUInt64( 0, true );
            entry.baseDigest = document.GetAttributeValueOrChildValueByName( "baseDigest" ).AsString( CORE::CString::Empty, true );
            entry.cookerId = document.GetAttributeValueOrChildValueByName( "cookerId" ).AsString( CORE::CString::Empty, true );
            entry.cookerVersion = document.GetAttributeValueOrChildValueByName( "cookerVersion" ).AsInt64( 0, true );
            entry.targetId = TargetOfKey( entryKey, entry.relativePath );
            entry.tier = entry.targetId.IsNULLOrEmpty() ? ASSETSTORE::CAssetRevisionEntry::TierIntermediate : ASSETSTORE::CAssetRevisionEntry::TierTarget;
            size = entry.sizeBytes;
            content.SetBufferSize( (UInt32) size, false );
        }
        const CORE::CString data = document.GetAttributeValueOrChildValueByName( "data" ).AsString( CORE::CString::Empty, true );
        const UInt64 length = document.GetAttributeValueOrChildValueByName( "length" ).AsUInt64( 0, true );
        if ( 0 == length )
            break;
        CORE::CDynamicBuffer part( (UInt32) data.ByteSize() + 4, false );
        UInt32 used = 0;
        if ( !CORE::Base64Decode( data, part.GetBufferPtr(), part.GetBufferSize(), used ) || used != length )
        {
            problem = "the file " + entryKey + " of revision " + CORE::ToString( revision ) + " came damaged";
            return false;
        }
        content.Append( part.GetConstBufferPtr(), used );
        offset += used;
    }
    while ( offset < size );
    if ( content.GetDataSize() != size || CAssetWorkingCopyStore::Sha256Of( content ) != entry.sha256 )
    {
        problem = "the file " + entryKey + " of revision " + CORE::ToString( revision ) + " does not have the digest the service gives";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::FetchCurrentRevision( ASSETSTORE::CIAssetStoreService& service       ,
                                           const CAssetWorkingCopy& copy                 ,
                                           Int64& revision                               ,
                                           ASSETSTORE::CAssetRevision::TEntryVector& entries ,
                                           CORE::CString& problem                        ,
                                           Int64 wanted                                  )
{GUCEF_TRACE;

    revision = 0;
    entries.clear();
    CORE::CString::StringVector keys;
    bool found = false;
    for ( UInt32 page=0; page<1000 && !found; ++page )
    {
        ASSETSTORE::CAssetServiceDocument answer;
        const ASSETSTORE::TAssetStoreStatus status = service.GetAssetRevisions( copy.assetId, page, 200, answer );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
        {
            problem = "the revisions of " + copy.assetId + " cannot be read: " +
                      ( answer.message.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) ) : answer.message );
            return false;
        }
        revision = answer.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
        if ( wanted >= 0 && wanted <= revision )
            revision = wanted;
        if ( 0 == revision )
            return true;
        const CORE::CDataNode* revisions = answer.document.FindChild( "revisions" );
        if ( GUCEF_NULL == revisions || 0 == revisions->GetNrOfDirectChildNodes() )
            break;
        for ( CORE::CDataNode::const_iterator r = revisions->ConstBegin(); r != revisions->ConstEnd() && !found; ++r )
        {
            if ( (*r)->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true ) != revision )
                continue;
            (*r)->GetValuesOfChildByName( "entries", keys );
            found = true;
        }
    }
    if ( !found )
    {
        problem = "the revision " + CORE::ToString( revision ) + " of " + copy.assetId + " is not in its history";
        return false;
    }
    for ( size_t k=0; k<keys.size(); ++k )
    {
        ASSETSTORE::CAssetRevisionEntry entry;
        CORE::CDynamicBuffer content;
        if ( !ReadRevisionFile( service, copy.assetId, revision, keys[ k ], entry, content, problem ) ||
             !m_store.WriteFile( copy, entry.GetEntryKey(), true, content ) )
        {
            if ( problem.IsNULLOrEmpty() )
                problem = "the base file " + keys[ k ] + " cannot be kept in the working copy";
            return false;
        }
        // a service that does not name the kind: the row of the table whose placement the file has
        const ASSETSTORE::CAssetAdjustmentKindTable::TKindVector& rows = m_kinds.GetKinds();
        for ( size_t r=0; r<rows.size() && entry.kind.IsNULLOrEmpty(); ++r )
            if ( rows[ r ].tier == entry.tier && rows[ r ].MatchesPlacement( entry.relativePath, copy.GetAssetStem() ) )
                entry.kind = rows[ r ].kind;
        entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::ResolveIdentity( ASSETSTORE::CIAssetStoreService& service, CAssetWorkingCopy& copy, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !copy.packId.IsNULLOrEmpty() && !copy.assetId.IsNULLOrEmpty() )
        return true;
    ASSETSTORE::CAssetPackRecord pack;
    const ASSETSTORE::TAssetStoreStatus status = service.FindPackOfPath( copy.servicePath, pack );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status || pack.m_packId.IsNULLOrEmpty() )
    {
        problem = "the service knows no pack of " + copy.servicePath + " (" + ASSETSTORE::AssetStoreStatusToString( status ) + ")";
        return false;
    }
    // the id the store gives the asset at its path in the pack; else the asset whose original is that path
    CORE::CString assetId = ASSETSTORE::CAssetPackIndexLoader::MakeResourceId( pack.m_packId, copy.assetPath );
    ASSETSTORE::CAssetRecord asset;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.GetAsset( assetId, asset ) || asset.m_packId != pack.m_packId )
    {
        assetId.Clear();
        CORE::CString token;
        for ( UInt32 page=0; page<10000 && assetId.IsNULLOrEmpty(); ++page )
        {
            ASSETSTORE::CAssetRecordPage assets;
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.GetAssets( pack.m_packId, token, 500, assets ) )
                break;
            for ( size_t a=0; a<assets.entries.size() && assetId.IsNULLOrEmpty(); ++a )
            {
                const CORE::CString original = ASSETSTORE::CAssetStoreSafeNames::NormalizeSeparators( assets.entries[ a ].m_originalPath );
                if ( original == copy.assetPath || original.EndsWith( "/" + copy.assetPath ) )
                    assetId = assets.entries[ a ].m_assetId;
            }
            token = assets.nextPageToken;
            if ( token.IsNULLOrEmpty() )
                break;
        }
    }
    if ( assetId.IsNULLOrEmpty() )
    {
        problem = "the pack " + pack.m_packId + " has no asset " + copy.assetPath;
        return false;
    }
    copy.packId = pack.m_packId;
    copy.assetId = assetId;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::ApplyBase( CAssetWorkingCopy& copy, Int64 revision, const ASSETSTORE::CAssetRevision::TEntryVector& entries, CORE::CString& problem )
{GUCEF_TRACE;

    copy.baseRevision = revision;
    copy.baseEntries = entries;
    // the copy starts from the current revision: its files the copy does not have yet become entries of it
    for ( size_t e=0; e<entries.size(); ++e )
    {
        const CORE::CString key = entries[ e ].GetEntryKey();
        if ( GUCEF_NULL != copy.FindFile( key ) )
            continue;
        CORE::CDynamicBuffer content;
        if ( !m_store.ReadFile( copy, key, true, content ) || !m_store.WriteFile( copy, key, false, content ) )
        {
            problem = "the file " + key + " of the base cannot be put in the working copy";
            return false;
        }
        copy.SetFile( entries[ e ], UtcNowMs() );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The working copy of " << copy.assetPath << " (" << copy.assetId << ") is based on revision " <<
               revision << " with " << (UInt32) entries.size() << " files" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::ResolveOne( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& serviceKey, const CORE::CString& servicePath, CORE::CString& problem )
{GUCEF_TRACE;

    CAssetWorkingCopy snapshot;
    {
        MT::CScopeMutex lock( m_copiesLock );
        if ( !m_store.Load( serviceKey, servicePath, snapshot ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
    }
    if ( !snapshot.identityUnchecked && snapshot.baseRevision >= 0 && !snapshot.assetId.IsNULLOrEmpty() )
        return true;

    // the service is asked without the lock: the interface records and lists copies meanwhile
    NotifyProgress( "Resolving the base revision of " + snapshot.assetPath );
    // a pack that was taken in again has other ids at the same paths
    bool otherAsset = false;
    if ( snapshot.identityUnchecked && !snapshot.assetId.IsNULLOrEmpty() )
    {
        ASSETSTORE::CAssetRecord asset;
        const ASSETSTORE::TAssetStoreStatus status = service.GetAsset( snapshot.assetId, asset );
        if ( ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND == status || ( ASSETSTORE::ASSETSTORE_STATUS_OK == status && asset.m_packId != snapshot.packId ) )
        {
            otherAsset = true;
            snapshot.assetId.Clear();
            snapshot.packId.Clear();
            snapshot.baseRevision = -1;
            snapshot.openedRevision = -1;
        }
        else
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
        {
            problem = "the service cannot say whether it has the asset " + snapshot.assetId + " (" + ASSETSTORE::AssetStoreStatusToString( status ) + ")";
            return false;
        }
    }
    if ( !ResolveIdentity( service, snapshot, problem ) )
        return false;
    Int64 revision = snapshot.baseRevision;
    ASSETSTORE::CAssetRevision::TEntryVector entries = snapshot.baseEntries;
    if ( snapshot.baseRevision < 0 && !FetchCurrentRevision( service, snapshot, revision, entries, problem, snapshot.openedRevision ) )
        return false;

    MT::CScopeMutex lock( m_copiesLock );
    CAssetWorkingCopy copy;
    if ( !m_store.Load( serviceKey, servicePath, copy ) )
    {
        problem = "the working copy of " + snapshot.assetPath + " went while its base was resolved";
        return false;
    }
    if ( otherAsset )
    {
        // only what was changed since belongs to the asset that is there now
        CAssetWorkingCopy::TChangeVector changes;
        copy.GetChanges( changes );
        const CAssetWorkingCopy::TFileVector held = copy.files;
        for ( size_t f=0; f<held.size(); ++f )
        {
            const CORE::CString key = held[ f ].entry.GetEntryKey();
            bool changed = false;
            for ( size_t c=0; c<changes.size() && !changed; ++c )
                changed = changes[ c ].entryKey == key;
            if ( !changed )
            {
                m_store.DeleteFile( copy, key, false );
                copy.RemoveFile( key );
            }
        }
        for ( size_t b=0; b<copy.baseEntries.size(); ++b )
            m_store.DeleteFile( copy, copy.baseEntries[ b ].GetEntryKey(), true );
        copy.baseEntries.clear();
        copy.baseRevision = -1;
        copy.openedRevision = -1;
        copy.publishedEntries.clear();
        copy.publishedRevision = 0;
        copy.setId.Clear();
        copy.jobId.Clear();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The service has another asset at " << servicePath << " than the working copy was of" );
    }
    copy.identityUnchecked = false;
    copy.packId = snapshot.packId;
    copy.assetId = snapshot.assetId;
    if ( copy.baseRevision < 0 && !ApplyBase( copy, revision, entries, problem ) )
        return false;
    if ( !m_store.Save( copy ) )
    {
        problem = "the working copy of " + copy.assetPath + " cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::ResolvePending( ASSETSTORE::CIAssetStoreService& service, CORE::CString& problem )
{GUCEF_TRACE;

    TAssetWorkingCopyVector copies;
    if ( !List( copies, false ) )
    {
        problem = "the working copies cannot be listed";
        return false;
    }
    bool succeeded = true;
    GUCEF::vector< CORE::CString > resolved;
    for ( size_t i=0; i<copies.size(); ++i )
    {
        if ( !copies[ i ].identityUnchecked && copies[ i ].baseRevision >= 0 && !copies[ i ].assetId.IsNULLOrEmpty() )
            continue;
        CORE::CString why;
        if ( ResolveOne( service, copies[ i ].serviceKey, copies[ i ].servicePath, why ) )
        {
            resolved.push_back( copies[ i ].servicePath );
            continue;
        }
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The base of the working copy of " << copies[ i ].servicePath << " is not known yet: " << why );
        if ( succeeded )
            problem = why;
        succeeded = false;
    }
    UpdateUnresolved();
    NotifyProgress( CORE::CString::Empty );
    for ( size_t r=0; r<resolved.size(); ++r )
        NotifyChanged( resolved[ r ] );
    return succeeded;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::NoteOpenedRevision( const CORE::CString& serviceKey, const CORE::CString& servicePath, Int64 revision )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_openedKey = serviceKey;
    m_openedPath = servicePath;
    m_openedRevision = revision;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::ForgetOpenedRevision( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_openedKey.Clear();
    m_openedPath.Clear();
    m_openedRevision = -1;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::RecordFile( const CORE::CString& serviceKey  ,
                                 const CORE::CString& servicePath ,
                                 const CORE::CString& assetPath   ,
                                 const CORE::CString& kind        ,
                                 const CORE::CString& name        ,
                                 const CORE::CString& targetId    ,
                                 CORE::CString& problem           )
{GUCEF_TRACE;

    ASSETSTORE::CAssetRevisionEntry entry;
    if ( !MakeEntry( assetPath, kind, name, targetId, entry, problem ) )
        return false;
    {
        MT::CScopeMutex lock( m_copiesLock );
        CAssetWorkingCopy copy;
        const bool known = m_store.Load( serviceKey, servicePath, copy );
        if ( !known )
        {
            copy.Clear();
            copy.serviceKey = serviceKey;
            copy.servicePath = servicePath;
            copy.assetPath = assetPath;
            copy.createdMs = UtcNowMs();
            MT::CScopeMutex membersLock( m_lock );
            if ( m_openedKey == serviceKey && m_openedPath == servicePath )
                copy.openedRevision = m_openedRevision;
        }
        if ( !m_store.DigestFile( copy, entry.GetEntryKey(), false, entry.sha256, entry.sizeBytes ) )
        {
            problem = "the file " + entry.GetEntryKey() + " is not in the working copy of " + assetPath;
            return false;
        }
        // a copy without changes may be of a pack that was taken in again since
        if ( known && !copy.assetId.IsNULLOrEmpty() && CAssetWorkingCopy::StateEditing == copy.state && !copy.HasChanges() )
            copy.identityUnchecked = true;
        copy.SetFile( entry, UtcNowMs() );
        // the service is not asked here: ResolvePending() takes the base on a thread of the pool
        if ( !m_store.Save( copy ) )
        {
            problem = "the working copy of " + assetPath + " cannot be written";
            return false;
        }
        if ( copy.identityUnchecked || copy.baseRevision < 0 || copy.assetId.IsNULLOrEmpty() )
        {
            MT::CScopeMutex membersLock( m_lock );
            m_hasUnresolved = true;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Recorded " << entry.GetEntryKey() << " (" << kind << ", " << entry.sizeBytes << " bytes) in the working copy of " << servicePath );
    }
    NotifyChanged( servicePath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::StoreFile( const CORE::CString& serviceKey     ,
                                const CORE::CString& servicePath    ,
                                const CORE::CString& assetPath      ,
                                const CORE::CString& kind           ,
                                const CORE::CString& name           ,
                                const CORE::CString& targetId       ,
                                const CORE::CDynamicBuffer& content ,
                                CORE::CString& filePath             ,
                                CORE::CString& problem              )
{GUCEF_TRACE;

    ASSETSTORE::CAssetRevisionEntry entry;
    if ( !MakeEntry( assetPath, kind, name, targetId, entry, problem ) )
        return false;
    const ASSETSTORE::CAssetAdjustmentKind* row = m_kinds.Find( kind );
    if ( GUCEF_NULL != row && row->maxBytes > 0 && content.GetDataSize() > row->maxBytes )
    {
        problem = "a file of the kind " + kind + " is at most " + CORE::ToString( row->maxBytes ) + " bytes";
        return false;
    }
    CAssetWorkingCopy target;
    target.serviceKey = serviceKey;
    target.servicePath = servicePath;
    filePath = m_store.GetFilePath( serviceKey, servicePath, entry.GetEntryKey(), false );
    if ( filePath.IsNULLOrEmpty() || !m_store.WriteFile( target, entry.GetEntryKey(), false, content ) )
    {
        problem = "the file " + entry.GetEntryKey() + " cannot be written into the working copy";
        return false;
    }
    return RecordFile( serviceKey, servicePath, assetPath, kind, name, targetId, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::RemoveEntry( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey, CORE::CString& problem )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_copiesLock );
        CAssetWorkingCopy copy;
        if ( !m_store.Load( serviceKey, servicePath, copy ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
        if ( !copy.RemoveFile( entryKey ) )
        {
            problem = "the working copy has no entry " + entryKey;
            return false;
        }
        m_store.DeleteFile( copy, entryKey, false );
        copy.modifiedMs = UtcNowMs();
        if ( !m_store.Save( copy ) )
        {
            problem = "the working copy cannot be written";
            return false;
        }
    }
    NotifyChanged( servicePath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::List( TAssetWorkingCopyVector& copies, bool withChangesOnly ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_copiesLock );
    TAssetWorkingCopyVector all;
    if ( !m_store.List( GetServiceKey(), all ) )
    {
        copies.clear();
        return false;
    }
    if ( !withChangesOnly )
    {
        copies = all;
        return true;
    }
    copies.clear();
    for ( size_t i=0; i<all.size(); ++i )
        if ( CAssetWorkingCopy::StatePublishing == all[ i ].state || all[ i ].HasChanges() )
            copies.push_back( all[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::GetCopy( const CORE::CString& serviceKey, const CORE::CString& servicePath, CAssetWorkingCopy& copy ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_copiesLock );
    return m_store.Load( serviceKey, servicePath, copy );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::FindCopyOfAsset( const CORE::CString& assetId, CAssetWorkingCopy& copy ) const
{GUCEF_TRACE;

    TAssetWorkingCopyVector copies;
    if ( assetId.IsNULLOrEmpty() || !List( copies, false ) )
        return false;
    for ( size_t i=0; i<copies.size(); ++i )
    {
        if ( copies[ i ].assetId == assetId )
        {
            copy = copies[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchChangeSet::CountChanges( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const
{GUCEF_TRACE;

    CAssetWorkingCopy copy;
    if ( !GetCopy( serviceKey, servicePath, copy ) )
        return 0;
    CAssetWorkingCopy::TChangeVector changes;
    copy.GetChanges( changes );
    return (UInt32) changes.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchChangeSet::CountAllChanges( void ) const
{GUCEF_TRACE;

    TAssetWorkingCopyVector copies;
    List( copies, true );
    UInt32 count = 0;
    for ( size_t i=0; i<copies.size(); ++i )
    {
        CAssetWorkingCopy::TChangeVector changes;
        copies[ i ].GetChanges( changes );
        count += (UInt32) changes.size();
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::GetEntryContent( const CORE::CString& serviceKey  ,
                                      const CORE::CString& servicePath ,
                                      const CORE::CString& entryKey    ,
                                      bool base                        ,
                                      CORE::CDynamicBuffer& content    ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_copiesLock );
    CAssetWorkingCopy copy;
    return m_store.Load( serviceKey, servicePath, copy ) && m_store.ReadFile( copy, entryKey, base, content );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::Discard( const CORE::CString& serviceKey              ,
                              const CORE::CString& servicePath             ,
                              const CORE::CString::StringVector& entryKeys ,
                              CORE::CString::StringVector& discarded       ,
                              CORE::CString& problem                       )
{GUCEF_TRACE;

    discarded.clear();
    {
        MT::CScopeMutex lock( m_copiesLock );
        CAssetWorkingCopy copy;
        if ( !m_store.Load( serviceKey, servicePath, copy ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
        if ( CAssetWorkingCopy::StatePublishing == copy.state || IsInFlight( servicePath ) )
        {
            problem = "the changes of " + copy.assetPath + " are being published; they can be discarded when the publication ended";
            return false;
        }
        CAssetWorkingCopy::TChangeVector changes;
        copy.GetChanges( changes );
        for ( size_t k=0; k<entryKeys.size(); ++k )
        {
            bool isChange = false;
            for ( size_t c=0; c<changes.size() && !isChange; ++c )
                isChange = changes[ c ].entryKey == entryKeys[ k ];
            if ( !isChange )
            {
                problem = "the entry " + entryKeys[ k ] + " of " + copy.assetPath + " has no change";
                return false;
            }
        }
        for ( size_t c=0; c<changes.size(); ++c )
        {
            const CORE::CString& key = changes[ c ].entryKey;
            bool wanted = entryKeys.empty();
            for ( size_t k=0; k<entryKeys.size() && !wanted; ++k )
                wanted = entryKeys[ k ] == key;
            if ( !wanted )
                continue;
            const ASSETSTORE::CAssetRevisionEntry* base = copy.FindBaseEntry( key );
            if ( GUCEF_NULL == base )
            {
                m_store.DeleteFile( copy, key, false );
                copy.RemoveFile( key );
            }
            else
            {
                CORE::CDynamicBuffer content;
                if ( !m_store.ReadFile( copy, key, true, content ) || !m_store.WriteFile( copy, key, false, content ) )
                {
                    problem = "the file " + key + " of the base cannot be put back";
                    return false;
                }
                copy.SetFile( *base, UtcNowMs() );
            }
            discarded.push_back( key );
        }
        if ( !copy.HasChanges() && CAssetWorkingCopy::StateEditing == copy.state )
        {
            // nothing of it differs from the service: what is shown is the version of the service again
            if ( !m_store.Remove( serviceKey, servicePath ) )
            {
                problem = "the working copy of " + copy.assetPath + " cannot be taken away";
                return false;
            }
        }
        else
        if ( !m_store.Save( copy ) )
        {
            problem = "the working copy cannot be written";
            return false;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Discarded " << (UInt32) discarded.size() << " changes of " << servicePath );
    }
    NotifyChanged( servicePath, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSet::SRebasePlan::SRebasePlan( void )
    : fromRevision( 0 )
    , toRevision( 0 )
    , kept()
    , replaces()
    , updated()
    , removed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSet::SetUnsavedEditsPath( const CORE::CString& servicePath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_unsavedEditsPath != servicePath )
        m_unsavedEditsPath = servicePath;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::HasUnsavedEdits( const CORE::CString& servicePath ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !servicePath.IsNULLOrEmpty() && m_unsavedEditsPath == servicePath;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::PlanRebase( ASSETSTORE::CIAssetStoreService& service ,
                                 const CORE::CString& serviceKey          ,
                                 const CORE::CString& servicePath         ,
                                 SRebasePlan& plan                        ,
                                 CORE::CString& problem                   )
{GUCEF_TRACE;

    plan = SRebasePlan();
    CAssetWorkingCopy copy;
    {
        MT::CScopeMutex lock( m_copiesLock );
        if ( !m_store.Load( serviceKey, servicePath, copy ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
        if ( CAssetWorkingCopy::StatePublishing == copy.state || IsInFlight( servicePath ) )
        {
            problem = "the changes of " + copy.assetPath + " are being published";
            return false;
        }
    }
    if ( !ResolveOne( service, serviceKey, servicePath, problem ) )
        return false;
    {
        MT::CScopeMutex lock( m_copiesLock );
        if ( !m_store.Load( serviceKey, servicePath, copy ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
    }
    // revision 0 asks for no files: the current revision first, then its files
    CORE::CString::StringVector keys;
    Int64 current = 0;
    if ( !ReadRevisionKeys( service, copy.assetId, 0, keys, current, problem ) )
        return false;
    Int64 again = 0;
    if ( current > 0 && !ReadRevisionKeys( service, copy.assetId, current, keys, again, problem ) )
        return false;
    plan.fromRevision = copy.baseRevision;
    plan.toRevision = current;

    CAssetWorkingCopy::TChangeVector changes;
    copy.GetChanges( changes );
    CORE::CString::StringSet changed;
    for ( size_t c=0; c<changes.size(); ++c )
    {
        changed.insert( changes[ c ].entryKey );
        plan.kept.push_back( changes[ c ].entryKey );
    }
    if ( plan.fromRevision == plan.toRevision )
        return true;

    CORE::CString::StringSet inCurrent;
    for ( size_t k=0; k<keys.size(); ++k )
    {
        ASSETSTORE::CAssetRevisionEntry entry;
        CORE::CDynamicBuffer content;
        if ( !ReadRevisionFile( service, copy.assetId, current, keys[ k ], entry, content, problem ) )
            return false;
        inCurrent.insert( keys[ k ] );
        const ASSETSTORE::CAssetRevisionEntry* base = copy.FindBaseEntry( keys[ k ] );
        if ( GUCEF_NULL != base && base->sha256 == entry.sha256 && base->sizeBytes == entry.sizeBytes )
            continue;
        if ( changed.end() == changed.find( keys[ k ] ) )
        {
            plan.updated.push_back( keys[ k ] );
            continue;
        }
        const CAssetWorkingCopy::SFile* file = copy.FindFile( keys[ k ] );
        if ( GUCEF_NULL == file || file->entry.sha256 != entry.sha256 )
            plan.replaces.push_back( keys[ k ] );
    }
    for ( size_t b=0; b<copy.baseEntries.size(); ++b )
    {
        const CORE::CString key = copy.baseEntries[ b ].GetEntryKey();
        if ( inCurrent.end() != inCurrent.find( key ) )
            continue;
        if ( changed.end() == changed.find( key ) )
            plan.removed.push_back( key );
        else
        if ( GUCEF_NULL != copy.FindFile( key ) )
            plan.replaces.push_back( key );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::Rebase( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& serviceKey, const CORE::CString& servicePath, CORE::CString& problem,
                             Int64 toRevision )
{GUCEF_TRACE;

    if ( HasUnsavedEdits( servicePath ) )
    {
        problem = "the open rig edit of the asset has steps that are not saved: save or undo them first";
        return false;
    }
    CAssetWorkingCopy snapshot;
    {
        MT::CScopeMutex lock( m_copiesLock );
        if ( !m_store.Load( serviceKey, servicePath, snapshot ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
        if ( CAssetWorkingCopy::StatePublishing == snapshot.state || IsInFlight( servicePath ) )
        {
            problem = "the changes of " + snapshot.assetPath + " are being published";
            return false;
        }
    }
    // the service is asked without the lock of the manifests; it writes only the base folder of the copy
    if ( !ResolveOne( service, serviceKey, servicePath, problem ) )
        return false;
    {
        MT::CScopeMutex lock( m_copiesLock );
        if ( !m_store.Load( serviceKey, servicePath, snapshot ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
    }
    CAssetWorkingCopy::TChangeVector changes;
    snapshot.GetChanges( changes );
    CORE::CString::StringSet changed;
    for ( size_t c=0; c<changes.size(); ++c )
        changed.insert( changes[ c ].entryKey );
    Int64 revision = 0;
    ASSETSTORE::CAssetRevision::TEntryVector entries;
    if ( !FetchCurrentRevision( service, snapshot, revision, entries, problem, toRevision ) )
        return false;

    {
        MT::CScopeMutex lock( m_copiesLock );
        CAssetWorkingCopy copy;
        if ( !m_store.Load( serviceKey, servicePath, copy ) )
        {
            problem = "there is no working copy of " + servicePath;
            return false;
        }
        if ( CAssetWorkingCopy::StatePublishing == copy.state || IsInFlight( servicePath ) )
        {
            problem = "the changes of " + copy.assetPath + " are being published";
            return false;
        }
        // what was changed while the service was asked counts as changed too
        CAssetWorkingCopy::TChangeVector now;
        copy.GetChanges( now );
        for ( size_t c=0; c<now.size(); ++c )
            changed.insert( now[ c ].entryKey );
        // what the copy changed against the old base stays; the rest follows the current revision
        const ASSETSTORE::CAssetRevision::TEntryVector oldBase = copy.baseEntries;
        for ( size_t e=0; e<entries.size(); ++e )
        {
            const CORE::CString key = entries[ e ].GetEntryKey();
            if ( changed.end() != changed.find( key ) )
                continue;
            CORE::CDynamicBuffer content;
            if ( !m_store.ReadFile( copy, key, true, content ) || !m_store.WriteFile( copy, key, false, content ) )
            {
                problem = "the file " + key + " of the current revision cannot be put in the working copy";
                return false;
            }
            copy.SetFile( entries[ e ], UtcNowMs() );
        }
        // files of the old base the current revision does not have any more, and that the copy did not change, go
        for ( size_t o=0; o<oldBase.size(); ++o )
        {
            const CORE::CString key = oldBase[ o ].GetEntryKey();
            bool kept = false;
            for ( size_t e=0; e<entries.size() && !kept; ++e )
                kept = entries[ e ].GetEntryKey() == key;
            if ( kept || changed.end() != changed.find( key ) )
                continue;
            m_store.DeleteFile( copy, key, false );
            copy.RemoveFile( key );
        }
        // base files of the old base that the new one does not have
        for ( size_t o=0; o<oldBase.size(); ++o )
        {
            bool kept = false;
            for ( size_t e=0; e<entries.size() && !kept; ++e )
                kept = entries[ e ].GetEntryKey() == oldBase[ o ].GetEntryKey();
            if ( !kept )
                m_store.DeleteFile( copy, oldBase[ o ].GetEntryKey(), true );
        }
        copy.baseRevision = revision;
        copy.baseEntries = entries;
        copy.problem.Clear();
        copy.modifiedMs = UtcNowMs();
        if ( !m_store.Save( copy ) )
        {
            problem = "the working copy cannot be written";
            return false;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The working copy of " << servicePath << " is based on revision " << revision << " now" );
    }
    NotifyChanged( servicePath, true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::PlaceIntermediateFiles( const CORE::CString& serviceKey           ,
                                             const CORE::CString& servicePath          ,
                                             const CORE::CString& assetPath            ,
                                             const CORE::CString& intermediateVfsFolder ,
                                             CORE::CString& problem                    ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_copiesLock );
    CAssetWorkingCopy copy;
    if ( !m_store.Load( serviceKey, servicePath, copy ) )
        return true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString assetFolder = ASSETCONVERTER::CVfsPaths::FolderOf( assetPath );
    const CORE::CString place = assetFolder.IsNULLOrEmpty() ? intermediateVfsFolder : ASSETCONVERTER::CVfsPaths::Join( intermediateVfsFolder, assetFolder );
    for ( size_t b=0; b<copy.baseEntries.size(); ++b )
    {
        const ASSETSTORE::CAssetRevisionEntry& base = copy.baseEntries[ b ];
        if ( !base.IsTargetEntry() && GUCEF_NULL == copy.FindFile( base.GetEntryKey() ) )
            vfs.DeleteFile( ASSETCONVERTER::CVfsPaths::Join( place, base.relativePath ), true );
    }
    for ( size_t f=0; f<copy.files.size(); ++f )
    {
        const ASSETSTORE::CAssetRevisionEntry& entry = copy.files[ f ].entry;
        if ( entry.IsTargetEntry() || entry.removes )
            continue;
        CORE::CDynamicBuffer content;
        const CORE::CString target = ASSETCONVERTER::CVfsPaths::Join( place, entry.relativePath );
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
        if ( !m_store.ReadFile( copy, entry.GetEntryKey(), false, content ) || !vfs.StoreAsFileAtomically( target, content, true ) )
        {
            problem = "the file " + entry.GetEntryKey() + " cannot be placed at " + target;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::CheckServiceInfo( ASSETSTORE::TAssetStoreStatus status, const ASSETSTORE::CAssetServiceInfo& info, CORE::CString& code, CORE::CString& message )
{GUCEF_TRACE;

    if ( ASSETSTORE::ASSETSTORE_STATUS_NOT_SIGNED_IN == status || ASSETSTORE::ASSETSTORE_STATUS_SESSION_EXPIRED == status )
    {
        code = ResultNotSignedIn;
        message = "This device is not signed in to the service: sign in, then publish";
        return false;
    }
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        code = ResultUnavailable;
        message = CORE::CString( "The service cannot be reached (" ) + ASSETSTORE::AssetStoreStatusToString( status ) +
                  "); the changes stay in the working copies until it can";
        return false;
    }
    if ( !info.CanUseRevisionOperation( ASSETSTORE::CAssetServiceOperations::PublishRevision, message ) )
    {
        code = info.hasOperations ? ResultUnsupported : ResultTooOld;
        return false;
    }
    code = ResultOk;
    message.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::CheckService( ASSETSTORE::CIAssetStoreService& service, CORE::CString& code, CORE::CString& message )
{GUCEF_TRACE;

    ASSETSTORE::CAssetServiceInfo info;
    const ASSETSTORE::TAssetStoreStatus status = service.GetServiceInfo( info );
    return CheckServiceInfo( status, info, code, message );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::FetchRevision( ASSETSTORE::CIAssetStoreService& service ,
                                    const CORE::CString& assetId             ,
                                    Int64 revision                           ,
                                    const CORE::CString& vfsFolder           ,
                                    CORE::CString::StringVector& written     ,
                                    CORE::CString& problem                   )
{GUCEF_TRACE;

    written.clear();
    if ( revision <= 0 )
        return true;
    CORE::CString::StringVector keys;
    Int64 current = 0;
    if ( !ReadRevisionKeys( service, assetId, revision, keys, current, problem ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t k=0; k<keys.size(); ++k )
    {
        ASSETSTORE::CAssetRevisionEntry entry;
        CORE::CDynamicBuffer content;
        if ( !ReadRevisionFile( service, assetId, revision, keys[ k ], entry, content, problem ) )
            return false;
        if ( !ASSETSTORE::CAssetStoreSafeNames::IsSafeRelativeName( keys[ k ] ) )
        {
            problem = "the entry " + keys[ k ] + " of revision " + CORE::ToString( revision ) + " is not a safe path";
            return false;
        }
        const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( vfsFolder, keys[ k ] );
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
        if ( !vfs.StoreAsFileAtomically( path, content, true ) )
        {
            problem = "the file " + keys[ k ] + " of revision " + CORE::ToString( revision ) + " cannot be written to " + path;
            return false;
        }
        written.push_back( path );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::ReadRevisionKeys( ASSETSTORE::CIAssetStoreService& service ,
                                       const CORE::CString& assetId             ,
                                       Int64 revision                           ,
                                       CORE::CString::StringVector& keys        ,
                                       Int64& currentRevision                   ,
                                       CORE::CString& problem                   )
{GUCEF_TRACE;

    keys.clear();
    currentRevision = 0;
    bool found = revision <= 0;
    for ( UInt32 page=0; page<1000; ++page )
    {
        ASSETSTORE::CAssetServiceDocument answer;
        const ASSETSTORE::TAssetStoreStatus status = service.GetAssetRevisions( assetId, page, 200, answer );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
        {
            problem = "the revisions of " + assetId + " cannot be read: " +
                      ( answer.message.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) ) : answer.message );
            return false;
        }
        if ( 0 == page )
            currentRevision = answer.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
        // revision 0, the plain conversion, has no files
        if ( found )
            return true;
        const CORE::CDataNode* revisions = answer.document.FindChild( "revisions" );
        if ( GUCEF_NULL == revisions || 0 == revisions->GetNrOfDirectChildNodes() )
            break;
        for ( CORE::CDataNode::const_iterator r = revisions->ConstBegin(); r != revisions->ConstEnd() && !found; ++r )
        {
            if ( (*r)->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true ) != revision )
                continue;
            (*r)->GetValuesOfChildByName( "entries", keys );
            found = true;
        }
        if ( found )
            return true;
    }
    problem = "the asset " + assetId + " has no revision " + CORE::ToString( revision );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::FetchComparison( ASSETSTORE::CIAssetStoreService& service         ,
                                      const CORE::CString& assetId                     ,
                                      Int64 revision                                   ,
                                      const CORE::CString& vfsFolder                   ,
                                      CORE::CString::StringVector& written             ,
                                      CORE::CString::StringVector& currentWritten      ,
                                      Int64& currentRevision                           ,
                                      CORE::CString& problem                           )
{GUCEF_TRACE;

    written.clear();
    currentWritten.clear();
    CORE::CString::StringVector keys;
    if ( !ReadRevisionKeys( service, assetId, revision, keys, currentRevision, problem ) )
        return false;
    // each side in a folder of its own: the same entry key can be in both; what an earlier comparison left there goes
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString revisionFolder = ASSETCONVERTER::CVfsPaths::Join( vfsFolder, "r" + CORE::Int64ToString( revision ) );
    const CORE::CString currentFolder = ASSETCONVERTER::CVfsPaths::Join( vfsFolder, "current" );
    if ( vfs.DirExists( revisionFolder ) )
        vfs.DeleteDir( revisionFolder, true );
    if ( vfs.DirExists( currentFolder ) )
        vfs.DeleteDir( currentFolder, true );
    return FetchRevision( service, assetId, revision, revisionFolder, written, problem ) &&
           FetchRevision( service, assetId, currentRevision, currentFolder, currentWritten, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::FindPlaceOfAsset( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId, CORE::CString& servicePath,
                                       CORE::CString& assetPath, CORE::CString& problem )
{GUCEF_TRACE;

    servicePath.Clear();
    assetPath.Clear();
    ASSETSTORE::CAssetRecord asset;
    ASSETSTORE::TAssetStoreStatus status = service.GetAsset( assetId, asset );
    ASSETSTORE::CAssetFileSet files;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status )
        status = service.GetAssetFileSet( assetId, files );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status || ASSETSTORE::ASSETSTORE_STATUS_UNAVAILABLE == files.mainStatus )
    {
        problem = "the place of " + assetId + " in the store cannot be told: " +
                  ( files.mainMessage.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( ASSETSTORE::ASSETSTORE_STATUS_OK != status ? status : files.mainStatus ) ) : files.mainMessage );
        return false;
    }
    servicePath = CAssetMounter::NormalizePath( files.mainVfsPath );
    assetPath = CAssetMounter::NormalizePath( asset.m_originalPath );
    if ( servicePath.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
    {
        problem = "the store knows no file of " + assetId;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::StartFromRevision( ASSETSTORE::CIAssetStoreService& service ,
                                        const CORE::CString& serviceKey          ,
                                        const CORE::CString& servicePath         ,
                                        const CORE::CString& assetPath           ,
                                        const CORE::CString& assetId             ,
                                        Int64 revision                           ,
                                        Int64& currentRevision                   ,
                                        CORE::CString& problem                   )
{GUCEF_TRACE;

    currentRevision = -1;
    if ( revision < 0 || servicePath.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() || assetId.IsNULLOrEmpty() )
    {
        problem = "an asset with its path and a revision of 0 or more are needed";
        return false;
    }
    CAssetWorkingCopy snapshot;
    {
        MT::CScopeMutex lock( m_copiesLock );
        if ( !m_store.Load( serviceKey, servicePath, snapshot ) )
        {
            snapshot.Clear();
            snapshot.serviceKey = serviceKey;
            snapshot.servicePath = servicePath;
            snapshot.assetPath = assetPath;
        }
        if ( CAssetWorkingCopy::StatePublishing == snapshot.state || IsInFlight( servicePath ) )
        {
            problem = "the changes of " + snapshot.assetPath + " are being published; edit from a revision when the publication ended";
            return false;
        }
    }

    // the service is asked without the lock of the manifests; it writes only the base folder of the copy
    NotifyProgress( "Reading revision " + CORE::Int64ToString( revision ) + " of " + assetPath );
    if ( !ResolveIdentity( service, snapshot, problem ) )
    {
        NotifyProgress( CORE::CString::Empty );
        return false;
    }
    if ( snapshot.assetId != assetId )
    {
        NotifyProgress( CORE::CString::Empty );
        problem = "the asset at " + servicePath + " is " + snapshot.assetId + ", not " + assetId;
        return false;
    }
    CORE::CString::StringVector keys;
    Int64 listedCurrent = 0;
    GUCEF::vector< ASSETSTORE::CAssetRevisionEntry > entries;
    GUCEF::vector< CORE::CDynamicBuffer > contents;
    bool read = ReadRevisionKeys( service, assetId, revision, keys, listedCurrent, problem );
    for ( size_t k=0; read && k<keys.size(); ++k )
    {
        if ( !ASSETSTORE::CAssetStoreSafeNames::IsSafeRelativeName( keys[ k ] ) )
        {
            problem = "the entry " + keys[ k ] + " of revision " + CORE::ToString( revision ) + " is not a safe path";
            read = false;
            break;
        }
        ASSETSTORE::CAssetRevisionEntry entry;
        CORE::CDynamicBuffer content;
        read = ReadRevisionFile( service, assetId, revision, keys[ k ], entry, content, problem );
        if ( !read )
            break;
        const ASSETSTORE::CAssetAdjustmentKindTable::TKindVector& rows = m_kinds.GetKinds();
        for ( size_t r=0; r<rows.size() && entry.kind.IsNULLOrEmpty(); ++r )
            if ( rows[ r ].tier == entry.tier && rows[ r ].MatchesPlacement( entry.relativePath, snapshot.GetAssetStem() ) )
                entry.kind = rows[ r ].kind;
        entries.push_back( entry );
        contents.push_back( content );
    }
    Int64 current = 0;
    ASSETSTORE::CAssetRevision::TEntryVector currentEntries;
    if ( !read || !FetchCurrentRevision( service, snapshot, current, currentEntries, problem ) )
    {
        NotifyProgress( CORE::CString::Empty );
        return false;
    }
    NotifyProgress( CORE::CString::Empty );

    bool kept = true;
    {
        MT::CScopeMutex lock( m_copiesLock );
        CAssetWorkingCopy copy;
        if ( !m_store.Load( serviceKey, servicePath, copy ) )
        {
            copy.Clear();
            copy.serviceKey = serviceKey;
            copy.servicePath = servicePath;
            copy.assetPath = assetPath;
            copy.createdMs = UtcNowMs();
        }
        if ( CAssetWorkingCopy::StatePublishing == copy.state || IsInFlight( servicePath ) )
        {
            problem = "the changes of " + copy.assetPath + " are being published; edit from a revision when the publication ended";
            return false;
        }
        // base files of the old base that the current revision does not have
        for ( size_t o=0; o<copy.baseEntries.size(); ++o )
        {
            bool inCurrent = false;
            for ( size_t e=0; e<currentEntries.size() && !inCurrent; ++e )
                inCurrent = currentEntries[ e ].GetEntryKey() == copy.baseEntries[ o ].GetEntryKey();
            if ( !inCurrent )
                m_store.DeleteFile( copy, copy.baseEntries[ o ].GetEntryKey(), true );
        }
        // the files of the copy become those of the revision: what the revision does not have goes
        const CAssetWorkingCopy::TFileVector files = copy.files;
        for ( size_t f=0; f<files.size(); ++f )
        {
            const CORE::CString key = files[ f ].entry.GetEntryKey();
            bool inRevision = false;
            for ( size_t e=0; e<entries.size() && !inRevision; ++e )
                inRevision = entries[ e ].GetEntryKey() == key;
            if ( inRevision )
                continue;
            m_store.DeleteFile( copy, key, false );
            copy.RemoveFile( key );
        }
        const Int64 now = UtcNowMs();
        for ( size_t e=0; e<entries.size(); ++e )
        {
            if ( !m_store.WriteFile( copy, entries[ e ].GetEntryKey(), false, contents[ e ] ) )
            {
                problem = "the file " + entries[ e ].GetEntryKey() + " of revision " + CORE::ToString( revision ) + " cannot be put in the working copy";
                return false;
            }
            copy.SetFile( entries[ e ], now );
        }
        // based on the current revision: a publication is checked against it, as an edit of it
        copy.packId = snapshot.packId;
        copy.assetId = snapshot.assetId;
        copy.baseRevision = current;
        copy.baseEntries = currentEntries;
        copy.state = CAssetWorkingCopy::StateEditing;
        copy.problem.Clear();
        copy.modifiedMs = now;
        kept = copy.HasChanges();
        if ( !kept )
        {
            // the revision is the current one: nothing differs from the service, there is nothing to keep
            if ( !m_store.Remove( serviceKey, servicePath ) )
            {
                problem = "the working copy of " + copy.assetPath + " cannot be taken away";
                return false;
            }
        }
        else
        if ( !m_store.Save( copy ) )
        {
            problem = "the working copy of " + copy.assetPath + " cannot be written";
            return false;
        }
    }
    currentRevision = current;
    if ( kept )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The working copy of " << servicePath << " has the files of revision " << revision <<
                   " (" << (UInt32) entries.size() << " files), based on the current revision " << current );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Revision " << revision << " of " << servicePath << " is the current revision " << current <<
                   ": the working copy has no changes and was taken away" );
    }
    UpdateUnresolved();
    NotifyChanged( servicePath, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSet::GetPlainMessage( const CORE::CString& message )
{GUCEF_TRACE;

    // a code is upper case letters, digits and '_' before ": "
    const char* text = message.C_String();
    UInt32 i = 0;
    while ( GUCEF_NULL != text && i+1 < message.ByteSize() && ( ( text[ i ] >= 'A' && text[ i ] <= 'Z' ) || ( text[ i ] >= '0' && text[ i ] <= '9' ) || '_' == text[ i ] ) )
        ++i;
    if ( i > 0 && i+2 < message.ByteSize() && ':' == text[ i ] && ' ' == text[ i+1 ] )
        return CORE::CString( text + i + 2, message.ByteSize() - 1 - ( i + 2 ) );
    return message;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSet::GetResultCodeOf( ASSETSTORE::TAssetStoreStatus status, const CORE::CString& problemCode )
{GUCEF_TRACE;

    if ( ProblemRevisionConflict == problemCode )
        return ResultConflict;
    if ( ProblemPreviewStale == problemCode )
        return ResultPreviewStale;
    if ( ProblemNoChange == problemCode )
        return ResultNoChanges;
    if ( ProblemInvalidNotes == problemCode )
        return ResultNotesRequired;
    if ( ProblemLicenceRestricted == problemCode )
        return ResultLicenceRefused;
    if ( ASSETSTORE::ASSETSTORE_STATUS_RATE_LIMITED == status )
        return ResultBusy;
    if ( ASSETSTORE::ASSETSTORE_STATUS_NOT_SIGNED_IN == status || ASSETSTORE::ASSETSTORE_STATUS_SESSION_EXPIRED == status )
        return ResultNotSignedIn;
    if ( ASSETSTORE::ASSETSTORE_STATUS_UNSUPPORTED == status )
        return ResultUnsupported;
    if ( ASSETSTORE::ASSETSTORE_STATUS_NETWORK_ERROR == status || ASSETSTORE::ASSETSTORE_STATUS_UNAVAILABLE == status || ASSETSTORE::ASSETSTORE_STATUS_TIMED_OUT == status )
        return ResultUnavailable;
    return problemCode.IsNULLOrEmpty() ? ResultFailed : ResultRefused;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::MakeCurrent( ASSETSTORE::CIAssetStoreService& service ,
                                  const CORE::CString& assetId             ,
                                  Int64 revision                           ,
                                  const CORE::CString& notes               ,
                                  const CORE::CString& caller              ,
                                  bool machine                             ,
                                  const CORE::CString& authorClient        ,
                                  SPackPublication& outcome                )
{GUCEF_TRACE;

    outcome = SPackPublication();
    if ( !HasText( notes ) )
    {
        outcome.code = ResultNotesRequired;
        outcome.message = "notes are required: say why the revision becomes current again";
        return false;
    }
    ASSETSTORE::CAssetServiceInfo info;
    const ASSETSTORE::TAssetStoreStatus infoStatus = service.GetServiceInfo( info );
    if ( !CheckServiceInfo( infoStatus, info, outcome.code, outcome.message ) )
        return false;
    if ( !info.CanUseRevisionOperation( ASSETSTORE::CAssetServiceOperations::SetCurrentRevision, outcome.message ) )
    {
        outcome.code = info.hasOperations ? ResultUnsupported : ResultTooOld;
        return false;
    }
    ASSETSTORE::CAssetRecord asset;
    ASSETSTORE::TAssetStoreStatus status = service.GetAsset( assetId, asset );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        outcome.code = ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND == status ? ResultNotFound : GetResultCodeOf( status, CORE::CString::Empty );
        outcome.message = "there is no asset " + assetId + " (" + ASSETSTORE::AssetStoreStatusToString( status ) + ")";
        return false;
    }
    ASSETSTORE::CAssetServiceDocument revisions;
    status = service.GetAssetRevisions( assetId, 0, 1, revisions );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        outcome.code = GetResultCodeOf( status, ProblemCodeOf( revisions ) );
        outcome.message = revisions.message;
        return false;
    }
    ASSETSTORE::CAssetRevisionRequest request;
    request.m_packId = asset.m_packId;
    request.m_notes = notes;
    request.m_caller = caller;
    request.m_machine = machine;
    request.m_authorClient = authorClient;
    ASSETSTORE::CAssetRevision item;
    item.assetId = assetId;
    item.parentRevision = revisions.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( 0, true );
    item.revertsTo = revision;
    request.m_assets.push_back( item );
    outcome.packId = asset.m_packId;
    outcome.assetIds.push_back( assetId );

    request.m_mode = ASSETSTORE::CAssetRevisionRequest::ModePreview;
    ASSETSTORE::CAssetServiceDocument preview;
    status = service.SetCurrentRevision( CORE::CString::Empty, request, preview );
    outcome.preview = preview.document;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status )
    {
        outcome.applyRefused = preview.document.GetAttributeValueOrChildValueByName( "applyRefused" ).AsString( CORE::CString::Empty, true );
        if ( !outcome.applyRefused.IsNULLOrEmpty() )
        {
            outcome.code = ResultBusy;
            outcome.message = outcome.applyRefused;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Revision " << revision << " of " << assetId << " would not be made current now: " << outcome.applyRefused );
            return false;
        }
        request.m_mode = ASSETSTORE::CAssetRevisionRequest::ModeApply;
        request.m_previewDigest = preview.document.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( CORE::CString::Empty, true );
        outcome.previewDigest = request.m_previewDigest;
        ASSETSTORE::CAssetServiceDocument applied;
        status = service.SetCurrentRevision( CORE::CString::Empty, request, applied );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status )
        {
            outcome.setId = applied.document.GetAttributeValueOrChildValueByName( "setId" ).AsString( CORE::CString::Empty, true );
            outcome.jobId = applied.jobId.IsNULLOrEmpty() ? applied.document.GetAttributeValueOrChildValueByName( "jobId" ).AsString( CORE::CString::Empty, true ) : applied.jobId;
            outcome.code = ResultOk;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Revision " << revision << " of " << assetId << " is made current again as set " << outcome.setId );
            return true;
        }
        preview = applied;
    }
    outcome.problemCode = ProblemCodeOf( preview );
    outcome.code = GetResultCodeOf( status, outcome.problemCode );
    outcome.message = GetPlainMessage( preview.message );
    const CORE::CDataNode* conflicts = preview.document.FindChild( "conflicts" );
    if ( GUCEF_NULL != conflicts )
        outcome.conflicts = *conflicts;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Revision " << revision << " of " << assetId << " was not made current (" << outcome.code << "): " << outcome.message );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::MakeCurrentAsync( const ASSETSTORE::TAssetStoreServicePtr& service, const CORE::CString& assetId, Int64 revision, const SPublishRequest& request )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_MAKE_CURRENT;
    data.service = service;
    data.assetId = assetId;
    data.revision = revision;
    data.request = request;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::FetchRevisionAsync( const ASSETSTORE::TAssetStoreServicePtr& service, const CORE::CString& assetId, Int64 revision,
                                         const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_FETCH;
    data.service = service;
    data.assetId = assetId;
    data.revision = revision;
    data.vfsFolder = vfsFolder;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::FetchComparisonAsync( const ASSETSTORE::TAssetStoreServicePtr& service, const CORE::CString& assetId, Int64 revision,
                                           const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_COMPARE;
    data.service = service;
    data.assetId = assetId;
    data.revision = revision;
    data.vfsFolder = vfsFolder;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::StartFromRevisionAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service,
                                             const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& assetPath,
                                             const CORE::CString& assetId, Int64 revision, bool replacePending )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_EDIT_FROM;
    data.replacePending = replacePending;
    data.changes = changes;
    data.service = service;
    data.serviceKey = serviceKey;
    data.servicePath = servicePath;
    data.assetPath = assetPath;
    data.assetId = assetId;
    data.revision = revision;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::PublishPack( ASSETSTORE::CIAssetStoreService& service     ,
                                  const SPublishRequest& request               ,
                                  const CORE::CString& groupId                 ,
                                  GUCEF::vector< CAssetWorkingCopy >& copies   ,
                                  SPackPublication& pack                       )
{GUCEF_TRACE;

    ASSETSTORE::CAssetRevisionRequest revision;
    revision.m_packId = pack.packId;
    revision.m_notes = request.notes;
    revision.m_groupId = groupId;
    revision.m_caller = request.caller;
    revision.m_machine = request.machine;
    revision.m_authorClient = request.authorClient;
    for ( size_t c=0; c<copies.size(); ++c )
    {
        ASSETSTORE::CAssetRevision item;
        item.assetId = copies[ c ].assetId;
        item.parentRevision = copies[ c ].baseRevision;
        copies[ c ].GetEntries( item.entries );
        revision.m_assets.push_back( item );
    }

    revision.m_mode = ASSETSTORE::CAssetRevisionRequest::ModePreview;
    ASSETSTORE::CAssetServiceDocument preview;
    ASSETSTORE::TAssetStoreStatus status = service.PublishRevision( CORE::CString::Empty, revision, preview );
    pack.preview = preview.document;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        pack.problemCode = ProblemCodeOf( preview );
        pack.message = GetPlainMessage( preview.message );
        pack.code = GetResultCodeOf( status, pack.problemCode );
        const CORE::CDataNode* conflicts = preview.document.FindChild( "conflicts" );
        if ( GUCEF_NULL != conflicts )
            pack.conflicts = *conflicts;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The preview of pack " << pack.packId << " was refused (" << pack.code << "): " << pack.message );
        return false;
    }
    pack.previewDigest = preview.document.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( CORE::CString::Empty, true );
    pack.applyRefused = preview.document.GetAttributeValueOrChildValueByName( "applyRefused" ).AsString( CORE::CString::Empty, true );
    const CORE::CDataNode* plan = preview.document.FindChild( "plan" );
    if ( GUCEF_NULL != plan )
    {
        pack.uploadBytes = plan->GetAttributeValueOrChildValueByName( "uploadBytes" ).AsUInt64( 0, true );
        pack.totalBytes = plan->GetAttributeValueOrChildValueByName( "totalBytes" ).AsUInt64( 0, true );
    }
    if ( !request.apply )
    {
        pack.code = ResultOk;
        return true;
    }
    if ( !pack.applyRefused.IsNULLOrEmpty() )
    {
        // nothing is staged or sent for what the service says it would refuse
        pack.code = ResultBusy;
        pack.message = pack.applyRefused;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The publication of pack " << pack.packId << " would be refused: " << pack.applyRefused );
        return false;
    }
    CORE::CString::StringMap::const_iterator confirmed = request.previewDigests.find( pack.packId );
    if ( confirmed != request.previewDigests.end() && (*confirmed).second != pack.previewDigest )
    {
        pack.code = ResultPreviewStale;
        pack.message = "the plan of pack " + pack.packId + " changed since the preview that was confirmed: preview again";
        return false;
    }

    // the content goes to the service named by its SHA-256, each object once
    NotifyProgress( "Staging the files of pack " + pack.packId );
    const CORE::CString stage = m_store.MakeStagingFolder();
    if ( stage.IsNULLOrEmpty() )
    {
        pack.code = ResultFailed;
        pack.message = "no staging folder for the files of the publication";
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t c=0; c<copies.size(); ++c )
    {
        for ( size_t f=0; f<copies[ c ].files.size(); ++f )
        {
            const ASSETSTORE::CAssetRevisionEntry& entry = copies[ c ].files[ f ].entry;
            if ( entry.removes || vfs.FileExists( stage + "/" + entry.sha256 ) )
                continue;
            CORE::CDynamicBuffer content;
            if ( !m_store.ReadFile( copies[ c ], entry.GetEntryKey(), false, content ) || CAssetWorkingCopyStore::Sha256Of( content ) != entry.sha256 )
            {
                m_store.RemoveStagingFolder( stage );
                pack.code = ResultFailed;
                pack.message = "the file " + entry.GetEntryKey() + " of " + copies[ c ].assetPath + " changed while it was published: publish again";
                return false;
            }
            if ( !vfs.StoreAsFile( stage + "/" + entry.sha256, content, 0, true ) )
            {
                m_store.RemoveStagingFolder( stage );
                pack.code = ResultFailed;
                pack.message = "the file " + entry.GetEntryKey() + " cannot be staged";
                return false;
            }
        }
    }
    NotifyProgress( "Sending pack " + pack.packId + " to the service (" + CORE::UInt64ToString( pack.uploadBytes ) + " bytes the service does not have)" );
    revision.m_mode = ASSETSTORE::CAssetRevisionRequest::ModeApply;
    revision.m_previewDigest = pack.previewDigest;
    revision.m_sourceVfsFolder = stage;
    ASSETSTORE::CAssetServiceDocument applied;
    // an id of its own per pack, in the form a remote service takes (at most 64 characters of A-Z, a-z, 0-9, '.', '_', '-')
    const CORE::CString commandId = request.commandId.IsNULLOrEmpty() ? CORE::CString::Empty : ASSETSTORE::CAssetToolContext::MakeCommandId( request.commandId, "publish", pack.packId );
    status = service.PublishRevision( commandId, revision, applied );
    m_store.RemoveStagingFolder( stage );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        pack.problemCode = ProblemCodeOf( applied );
        pack.message = GetPlainMessage( applied.message );
        pack.code = GetResultCodeOf( status, pack.problemCode );
        const CORE::CDataNode* conflicts = applied.document.FindChild( "conflicts" );
        if ( GUCEF_NULL != conflicts )
            pack.conflicts = *conflicts;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The publication of pack " << pack.packId << " was refused (" << pack.code << "): " << pack.message );
        return false;
    }
    pack.setId = applied.document.GetAttributeValueOrChildValueByName( "setId" ).AsString( CORE::CString::Empty, true );
    pack.jobId = applied.jobId.IsNULLOrEmpty() ? applied.document.GetAttributeValueOrChildValueByName( "jobId" ).AsString( CORE::CString::Empty, true ) : applied.jobId;
    pack.code = ResultOk;

    // the copies wait for the job of the set; Refresh() makes the published revision their base. Files recorded while the
    // publication ran stay in the copy as changes against that base
    MT::CScopeMutex lock( m_copiesLock );
    for ( size_t c=0; c<copies.size(); ++c )
    {
        CAssetWorkingCopy copy;
        if ( !m_store.Load( copies[ c ].serviceKey, copies[ c ].servicePath, copy ) )
            copy = copies[ c ];
        copy.state = CAssetWorkingCopy::StatePublishing;
        copy.setId = pack.setId;
        copy.jobId = pack.jobId;
        copy.problem.Clear();
        copies[ c ].GetEntries( copy.publishedEntries );
        if ( !m_store.Save( copy ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchChangeSet: The working copy of " << copy.servicePath << " cannot note its publication as set " << pack.setId );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Published " << (UInt32) copies.size() << " assets of pack " << pack.packId << " as set " << pack.setId <<
               " (job " << pack.jobId << ", " << pack.uploadBytes << " bytes to upload)" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::Publish( ASSETSTORE::CIAssetStoreService& service, const SPublishRequest& request, SPublishResult& result )
{GUCEF_TRACE;

    result = SPublishResult();
    if ( !HasText( request.notes ) )
    {
        result.code = ResultNotesRequired;
        result.message = "notes are required: say what changed and why";
        return false;
    }
    NotifyProgress( "Asking the service what it offers" );
    if ( !CheckService( service, result.code, result.message ) )
    {
        NotifyProgress( CORE::CString::Empty );
        return false;
    }

    GUCEF::vector< CORE::CString > changedPaths;
    typedef GUCEF::map< CORE::CString, TAssetWorkingCopyVector > TPackMap;
    TPackMap packs;
    CORE::CString::StringSet claimed;
    const CORE::CString serviceKey = GetServiceKey();
    CORE::CString::StringVector paths;
    {
        MT::CScopeMutex lock( m_copiesLock );
        TAssetWorkingCopyVector copies;
        if ( request.servicePaths.empty() )
        {
            m_store.List( serviceKey, copies );
            for ( size_t c=0; c<copies.size(); ++c )
                if ( CAssetWorkingCopy::StatePublishing != copies[ c ].state && !IsInFlight( copies[ c ].servicePath ) )
                    paths.push_back( copies[ c ].servicePath );
        }
        else
        {
            for ( size_t p=0; p<request.servicePaths.size(); ++p )
            {
                CAssetWorkingCopy copy;
                if ( !m_store.Load( serviceKey, request.servicePaths[ p ], copy ) )
                {
                    result.code = ResultNotFound;
                    result.message = "there is no working copy of " + request.servicePaths[ p ];
                    NotifyProgress( CORE::CString::Empty );
                    return false;
                }
                if ( CAssetWorkingCopy::StatePublishing == copy.state || IsInFlight( copy.servicePath ) )
                {
                    result.code = ResultFailed;
                    result.message = "the changes of " + copy.assetPath + " are being published already";
                    NotifyProgress( CORE::CString::Empty );
                    return false;
                }
                paths.push_back( copy.servicePath );
            }
        }
    }

    // a copy whose base is not known yet takes the current revision; the service is asked without the lock of the manifests
    for ( size_t p=0; p<paths.size(); ++p )
    {
        CORE::CString problem;
        if ( !ResolveOne( service, serviceKey, paths[ p ], problem ) )
        {
            result.code = ResultFailed;
            result.message = problem;
            NotifyProgress( CORE::CString::Empty );
            return false;
        }
    }
    UpdateUnresolved();

    {
        MT::CScopeMutex lock( m_copiesLock );
        // the copies with changes, by pack
        for ( size_t p=0; p<paths.size(); ++p )
        {
            CAssetWorkingCopy copy;
            if ( !m_store.Load( serviceKey, paths[ p ], copy ) || CAssetWorkingCopy::StatePublishing == copy.state || IsInFlight( copy.servicePath ) )
                continue;
            if ( !copy.HasChanges() )
                continue;
            packs[ copy.packId ].push_back( copy );
        }
        if ( packs.empty() )
        {
            result.code = ResultNoChanges;
            result.message = "no working copy has changes to publish";
            NotifyProgress( CORE::CString::Empty );
            return false;
        }
        if ( packs.size() > 1 )
        {
            ASSETSTORE::CAssetDigest digest( ASSETSTORE::CAssetDigest::Sha256 );
            const CORE::CString seed = request.notes + "\n" + CORE::ToString( UtcNowMs() ) + "\n" + CORE::UInt64ToString( MT::PrecisionTickCount() );
            digest.Update( seed.C_String(), seed.ByteSize() - 1 );
            result.groupId = "rg" + digest.FinalHex().SubstrToIndex( 20, true );
        }
        // the copies are this publication's until it ended: another one leaves them alone
        MT::CScopeMutex membersLock( m_lock );
        for ( TPackMap::iterator p = packs.begin(); p != packs.end(); ++p )
            for ( size_t c=0; c<(*p).second.size(); ++c )
                if ( m_inFlight.insert( (*p).second[ c ].servicePath ).second )
                    claimed.insert( (*p).second[ c ].servicePath );
    }

    // the service is asked without holding the copies: the workbench saves on while files go up
    result.code = ResultOk;
    for ( TPackMap::iterator p = packs.begin(); p != packs.end(); ++p )
    {
        SPackPublication pack;
        pack.packId = (*p).first;
        for ( size_t c=0; c<(*p).second.size(); ++c )
        {
            pack.servicePaths.push_back( (*p).second[ c ].servicePath );
            pack.assetIds.push_back( (*p).second[ c ].assetId );
        }
        NotifyProgress( ( request.apply ? CORE::CString( "Publishing " ) : CORE::CString( "Previewing " ) ) + CORE::UInt32ToString( (UInt32) (*p).second.size() ) +
                        " assets of pack " + pack.packId );
        const bool ok = PublishPack( service, request, result.groupId, (*p).second, pack );
        result.uploadBytes += pack.uploadBytes;
        result.totalBytes += pack.totalBytes;
        if ( !ok && ResultOk == result.code )
        {
            result.code = pack.code;
            result.message = pack.message;
        }
        if ( ok && request.apply )
            changedPaths.insert( changedPaths.end(), pack.servicePaths.begin(), pack.servicePaths.end() );
        result.packs.push_back( pack );
        // a publication across packs stops at the first pack that is refused; the packs before it are published
        if ( !ok && request.apply )
            break;
    }
    {
        MT::CScopeMutex membersLock( m_lock );
        for ( CORE::CString::StringSet::const_iterator i = claimed.begin(); i != claimed.end(); ++i )
            m_inFlight.erase( *i );
    }
    NotifyProgress( CORE::CString::Empty );
    for ( size_t p=0; p<changedPaths.size(); ++p )
        NotifyChanged( changedPaths[ p ] );
    if ( request.apply && !changedPaths.empty() )
        NotifyPublished( result );
    return ResultOk == result.code;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::IsPublishing( void ) const
{GUCEF_TRACE;

    TAssetWorkingCopyVector copies;
    List( copies, true );
    for ( size_t i=0; i<copies.size(); ++i )
        if ( CAssetWorkingCopy::StatePublishing == copies[ i ].state )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSet::Refresh( ASSETSTORE::CIAssetStoreService& service )
{GUCEF_TRACE;

    TAssetWorkingCopyVector publishing;
    {
        MT::CScopeMutex lock( m_copiesLock );
        TAssetWorkingCopyVector copies;
        m_store.List( GetServiceKey(), copies );
        for ( size_t i=0; i<copies.size(); ++i )
            if ( CAssetWorkingCopy::StatePublishing == copies[ i ].state && !copies[ i ].setId.IsNULLOrEmpty() )
                publishing.push_back( copies[ i ] );
    }
    if ( publishing.empty() )
        return false;
    // at most MaxRefreshSets per call, in turn, so many publications do not make one call long
    UInt32 start = 0;
    {
        MT::CScopeMutex lock( m_lock );
        start = m_refreshCursor % (UInt32) publishing.size();
        m_refreshCursor = start + MaxRefreshSets;
    }
    const UInt32 count = (UInt32) publishing.size() < MaxRefreshSets ? (UInt32) publishing.size() : MaxRefreshSets;

    GUCEF::vector< CORE::CString > ended;
    for ( UInt32 n=0; n<count; ++n )
    {
        const CAssetWorkingCopy& asked = publishing[ ( start + n ) % (UInt32) publishing.size() ];
        // the service is asked without the lock of the manifests
        ASSETSTORE::CAssetServiceDocument answer;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.GetRevisionSet( asked.setId, answer ) )
            continue;
        ASSETSTORE::CAssetRevisionSet set;
        const CORE::CDataNode* setNode = answer.document.FindChild( "set" );
        CORE::CDataNodeSerializableSettings settings;
        if ( GUCEF_NULL == setNode || !set.Deserialize( *setNode, settings ) )
            continue;
        const bool applied = ASSETSTORE::CAssetRevisionSet::StateApplied == set.state;
        const bool failed = ASSETSTORE::CAssetRevisionSet::StateFailed == set.state;
        if ( !applied && !failed )
            continue;

        Int64 made = -1;
        typedef GUCEF::map< CORE::CString, CORE::CDynamicBuffer > TContentMap;
        TContentMap fetched;
        bool complete = true;
        if ( applied )
        {
            const CORE::CDataNode* revisions = answer.document.FindChild( "revisions" );
            if ( GUCEF_NULL != revisions )
            {
                for ( CORE::CDataNode::const_iterator r = revisions->ConstBegin(); r != revisions->ConstEnd(); ++r )
                    if ( (*r)->GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty, true ) == asked.assetId )
                        made = (*r)->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true );
            }
            if ( made < 0 )
            {
                ASSETSTORE::CAssetRevisionSet::TRevisionMap::const_iterator m = set.revisions.find( asked.assetId );
                made = m == set.revisions.end() ? -1 : (*m).second;
            }
            // the published files the copy does not hold any more come from the service
            for ( size_t e=0; e<asked.publishedEntries.size() && complete && made > 0; ++e )
            {
                const ASSETSTORE::CAssetRevisionEntry& entry = asked.publishedEntries[ e ];
                const CAssetWorkingCopy::SFile* file = asked.FindFile( entry.GetEntryKey() );
                if ( GUCEF_NULL != file && file->entry.sha256 == entry.sha256 )
                    continue;
                ASSETSTORE::CAssetRevisionEntry described;
                CORE::CString problem;
                complete = ReadRevisionFile( service, asked.assetId, made, entry.GetEntryKey(), described, fetched[ entry.GetEntryKey() ], problem );
            }
            if ( !complete || made < 0 )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The published revision of " << asked.servicePath << " cannot be taken as its base yet" );
                continue;
            }
        }

        MT::CScopeMutex lock( m_copiesLock );
        CAssetWorkingCopy copy;
        if ( !m_store.Load( asked.serviceKey, asked.servicePath, copy ) || CAssetWorkingCopy::StatePublishing != copy.state || copy.setId != asked.setId )
            continue;
        if ( applied )
        {
            // the published files are the base now: from the copy when it still holds them, else as the service gave them
            bool written = true;
            for ( size_t e=0; e<copy.publishedEntries.size() && written; ++e )
            {
                const ASSETSTORE::CAssetRevisionEntry& entry = copy.publishedEntries[ e ];
                const CORE::CString key = entry.GetEntryKey();
                const CAssetWorkingCopy::SFile* file = copy.FindFile( key );
                CORE::CDynamicBuffer content;
                TContentMap::const_iterator f = fetched.find( key );
                if ( GUCEF_NULL != file && file->entry.sha256 == entry.sha256 && m_store.ReadFile( copy, key, false, content ) )
                    written = m_store.WriteFile( copy, key, true, content );
                else
                    written = f != fetched.end() && m_store.WriteFile( copy, key, true, (*f).second );
            }
            if ( !written )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: The published revision of " << copy.servicePath << " cannot be taken as its base yet" );
                continue;
            }
            for ( size_t b=0; b<copy.baseEntries.size(); ++b )
            {
                bool kept = false;
                for ( size_t e=0; e<copy.publishedEntries.size() && !kept; ++e )
                    kept = copy.publishedEntries[ e ].GetEntryKey() == copy.baseEntries[ b ].GetEntryKey();
                if ( !kept )
                    m_store.DeleteFile( copy, copy.baseEntries[ b ].GetEntryKey(), true );
            }
            copy.baseEntries = copy.publishedEntries;
            copy.baseRevision = made;
            copy.publishedRevision = made;
            copy.publishedEntries.clear();
            copy.state = CAssetWorkingCopy::StateEditing;
            copy.problem.Clear();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Set " << copy.setId << " is applied: " << copy.servicePath << " is at revision " << made );
        }
        else
        {
            copy.state = CAssetWorkingCopy::StateEditing;
            copy.publishedEntries.clear();
            const CORE::CDataNode* job = answer.document.FindChild( "job" );
            const CORE::CString jobMessage = GUCEF_NULL == job ? CORE::CString::Empty : job->GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
            copy.problem = set.problem.IsNULLOrEmpty() ? ( jobMessage.IsNULLOrEmpty() ? CORE::CString( "the change set failed" ) : jobMessage ) : set.problem;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchChangeSet: Set " << copy.setId << " failed; the changes of " << copy.servicePath << " stay: " << copy.problem );
        }
        if ( !m_store.Save( copy ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchChangeSet: The working copy of " << copy.servicePath << " cannot be written" );
        ended.push_back( copy.servicePath );
    }
    for ( size_t e=0; e<ended.size(); ++e )
        NotifyChanged( ended[ e ] );
    return !ended.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::QueueTask( const CORE::CICloneable& taskData )
{GUCEF_TRACE;

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( ThreadPoolName );
    if ( pool.IsNULL() )
        return CORE::CFutureResult( CORE::TASKSTATUS_TASKDATA_INVALID );
    return pool->QueueTask( CWorkbenchChangeSetTaskConsumer::TaskType, const_cast< CORE::CICloneable* >( &taskData ) );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::PublishAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service, const SPublishRequest& request )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_PUBLISH;
    data.changes = changes;
    data.service = service;
    data.request = request;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::RefreshAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_REFRESH;
    data.changes = changes;
    data.service = service;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::ResolveAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_RESOLVE;
    data.changes = changes;
    data.service = service;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchChangeSet::RebaseAsync( const TWorkbenchChangeSetPtr& changes, const ASSETSTORE::TAssetStoreServicePtr& service,
                                  const CORE::CString& serviceKey, const CORE::CString& servicePath )
{GUCEF_TRACE;

    CWorkbenchChangeSetTaskData data;
    data.kind = CWorkbenchChangeSetTaskData::KIND_REBASE;
    data.changes = changes;
    data.service = service;
    data.serviceKey = serviceKey;
    data.servicePath = servicePath;
    return QueueTask( data );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchChangeSet::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchChangeSet";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
