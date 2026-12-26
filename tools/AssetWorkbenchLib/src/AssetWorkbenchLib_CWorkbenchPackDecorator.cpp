/*
 *  AssetWorkbenchLib: the state of the pack files of the VFS roots of the workbench, and opening them as folders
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CREMOTEARCHIVEEVENTS_H
#include "gucefVFS_CRemoteArchiveEvents.h"
#define GUCEF_VFS_CREMOTEARCHIVEEVENTS_H
#endif /* GUCEF_VFS_CREMOTEARCHIVEEVENTS_H ? */

#ifndef GUCEF_VFS_CVFSARRIVALINFO_H
#include "gucefVFS_CVfsArrivalInfo.h"
#define GUCEF_VFS_CVFSARRIVALINFO_H
#endif /* GUCEF_VFS_CVFSARRIVALINFO_H ? */

#ifndef GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#include "gucefVFS_CVfsThreadPolicyScope.h"
#define GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#endif /* GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

#include "AssetWorkbenchLib_CWorkbenchPackDecorator.h"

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

const CORE::CEvent CWorkbenchPackDecorator::PackOpenFinishedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchPackDecorator::PackOpenFinishedEvent";
const CORE::CEvent CWorkbenchPackDecorator::PackClosedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchPackDecorator::PackClosedEvent";
const CORE::CString CWorkbenchPackDecorator::LeaseOwner = "workbench";
const CORE::CString CWorkbenchPackDecorator::PackGlyphName = "WorkbenchPackGlyph";
const CORE::CEvent CWorkbenchPackDecorator::ModelStateReadyEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchPackDecorator::ModelStateReadyEvent";
const CORE::CString CWorkbenchPackDecorator::ModelPoolName = "AssetWorkbenchModelState";

/** How long a state that was known is trusted: something that changed without an event of the VFS shows up after this */
static const UInt64 StateLifetimeInMs = 20000;

/** How long a state that is on its way is waited for before it is asked again */
static const UInt64 PendingLifetimeInMs = 5000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::RegisterEvents( void )
{GUCEF_TRACE;

    PackOpenFinishedEvent.Initialize();
    PackClosedEvent.Initialize();
    ModelStateReadyEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SPackInfo::SPackInfo( void )
    : state( PACKSTATE_UNKNOWN )
    , remote( false )
    , result( CORE::FILESYSTEMACCESS_SUCCESS )
    , text()
    , folderPath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SFolderPack::SFolderPack( void )
    : state( MEMBERSHIP_UNKNOWN )
    , future( CORE::TASKSTATUS_UNDEFINED )
    , stampInMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SModelInfo::SModelInfo( void )
    : state( MODELSTATE_UNKNOWN )
    , reason( CCookedOutputResolver::STALEREASON_NONE )
    , failure()
    , convertedDate()
    , originalDate()
    , remote( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SModelEntry::SModelEntry( void )
    : info()
    , cookedFiles()
    , cooked()
    , hasCooked( false )
    , revision()
    , cacheKey()
    , stampInMs( 0 )
    , answered( false )
    , requested( false )
    , wantsEvent( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SModelMark::SModelMark( void )
    : state( MODELSTATE_UNKNOWN )
    , failure()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SOperation::SOperation( void )
    : kind( OPERATION_OPEN )
    , future( CORE::TASKSTATUS_UNDEFINED )
    , result()
    , progress()
    , activityId( 0 )
    , retriedForChange( false )
    , remote( false )
    , shownSinceInMs( 0 )
    , shown( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SEntry::SEntry( void )
    : info()
    , stampInMs( 0 )
    , pending( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::CWorkbenchPackDecorator( VFS::CVFS& vfs )
    : GUI::CIContentItemDecorator()
    , m_vfs( &vfs )
    , m_cookTarget( "ogre" )
    , m_activity( GUCEF_NULL )
    , m_remoteFiles( GUCEF_NULL )
    , m_service( GUCEF_NULL )
    , m_folderPacks()
    , m_packQueries( 0 )
    , m_packSetRevision( 0 )
    , m_packProject( GUCEF_NULL )
    , m_onlyInProject( false )
    , m_modelLifetimeInMs( ModelStateLifetimeInMs )
    , m_entries()
    , m_operations()
    , m_models()
    , m_marks()
    , m_modelQueue()
    , m_modelLoader( GUCEF_NULL )
    , m_modelJob()
    , m_modelRunning()
    , m_modelJobs( 0 )
    , m_stateRequests( 0 )
    , m_lastCloseSucceeded( true )
    , m_lastCloseText()
{GUCEF_TRACE;

    RegisterEvents();
    m_modelLoader.SetThreadPoolName( ModelPoolName );
    TEventCallback modelCallback( this, &CWorkbenchPackDecorator::OnModelLoaded );
    SubscribeTo( &m_modelLoader, CAssetLoader::LoadFinishedEvent, modelCallback );

    // what arrives from a remote place answers the states that were not known: the form asks again for them
    TEventCallback arrivedCallback( this, &CWorkbenchPackDecorator::OnVfsArrival );
    SubscribeTo( m_vfs, VFS::CRemoteArchiveEvents::MetadataArrivedEvent, arrivedCallback );
    SubscribeTo( m_vfs, VFS::CRemoteArchiveEvents::ListingArrivedEvent, arrivedCallback );
    SubscribeTo( m_vfs, VFS::CRemoteArchiveEvents::FetchFailedEvent, arrivedCallback );
    SubscribeTo( m_vfs, VFS::CRemoteArchiveEvents::FileChangedEvent, arrivedCallback );
    SubscribeTo( m_vfs, VFS::CRemoteArchiveEvents::ConnectionStateChangedEvent, arrivedCallback );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetCookTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( !cookTarget.IsNULLOrEmpty() )
        m_cookTarget = cookTarget;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchPackDecorator::GetCookTarget( void ) const
{GUCEF_TRACE;

    return m_cookTarget;
}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::~CWorkbenchPackDecorator()
{GUCEF_TRACE;

    UnsubscribeFrom( m_vfs );
    UnsubscribeFrom( &m_modelLoader );
    m_modelLoader.Cancel();
    for ( TOperationMap::iterator i = m_operations.begin(); i != m_operations.end(); ++i )
    {
        if ( 0 != (*i).second.activityId && GUCEF_NULL != m_activity )
            m_activity->End( (*i).second.activityId );
        if ( (*i).second.future.HasAFuture() )
            (*i).second.future.Await( 10000 );
    }
    m_operations.clear();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetActivityService( GUI::CActivityService* activity )
{GUCEF_TRACE;

    m_activity = activity;
}

/*-------------------------------------------------------------------------*/

UInt64
CWorkbenchPackDecorator::NowInMs( void ) const
{GUCEF_TRACE;

    return MT::PrecisionTickCount() * 1000 / MT::PrecisionTimerResolution();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::NormalizePath( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    // a file path: no trailing separator, one leading separator
    CORE::CString path = vfsFilePath;
    while ( path.Length() > 1 && '/' == path[ path.Length() - 1 ] )
        path = path.SubstrFromRange( 0, path.Length() - 1 );
    if ( path.IsNULLOrEmpty() || '/' != path[ 0 ] )
        path = "/" + path;
    return path;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::IsStorePath( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const CORE::CString& local = CAssetMounter::LocalStoreRoot;
    if ( path.Length() > local.Length() && '/' == path[ local.Length() ] && 0 == path.HasSubstr( local, true ) )
        return true;
    return IsRemoteStorePath( vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::IsRemoteStorePath( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const CORE::CString& remote = CAssetMounter::RemoteStoreRoot;
    return path.Length() > remote.Length() && '/' == path[ remote.Length() ] && 0 == path.HasSubstr( remote, true );
}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SEntry&
CWorkbenchPackDecorator::Resolve( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt64 now = NowInMs();
    TEntryMap::iterator found = m_entries.find( path );
    if ( found != m_entries.end() )
    {
        SEntry& known = (*found).second;
        if ( PACKSTATE_FAILED == known.info.state || PACKSTATE_OPENING == known.info.state )
            return known;
        const UInt64 lifetime = known.pending ? PendingLifetimeInMs : StateLifetimeInMs;
        if ( now - known.stampInMs < lifetime )
            return known;
    }
    SEntry& entry = m_entries[ path ];
    const TPackInfo previous = entry.info;
    entry = SEntry();
    entry.stampInMs = now;
    entry.info.remote = IsRemoteStorePath( path );
    entry.info.state = PACKSTATE_UNKNOWN;

    // the thread that decorates is the one of the interface: whatever the remote place has to tell is a request that is on its way,
    // and its arrival is an event of the VFS
    VFS::CVfsThreadPolicy policy( VFS::MISSACTION_FAIL_AND_FETCH );
    VFS::CVfsThreadPolicyScope scope( policy );
    CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
    const VFS::CVfsCallResult result = m_vfs->GetSubArchiveState( path, state );
    ++m_stateRequests;
    if ( !result.IsSuccess() )
    {
        entry.pending = result.IsTemporary();
        return entry;
    }
    switch ( state )
    {
        case CORE::SUBARCHIVESTATE_CAN_OPEN:    entry.info.state = PACKSTATE_CAN_OPEN; break;
        case CORE::SUBARCHIVESTATE_OPEN:        entry.info.state = PACKSTATE_OPEN; entry.info.folderPath = path + "/"; break;
        case CORE::SUBARCHIVESTATE_NOT_ARCHIVE: entry.info.state = PACKSTATE_NOT_A_PACK; break;
        default:                                entry.info.state = PACKSTATE_UNKNOWN; break;
    }
    return entry;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::GetPackInfo( const CORE::CString& vfsFilePath, TPackInfo& info )
{GUCEF_TRACE;

    info = TPackInfo();
    if ( !IsStorePath( vfsFilePath ) )
        return false;
    const CORE::CString path = NormalizePath( vfsFilePath );
    SEntry& entry = Resolve( path );
    info = entry.info;
    TOperationMap::const_iterator operation = m_operations.find( path );
    if ( operation != m_operations.end() && OPERATION_OPEN == (*operation).second.kind )
        info.state = PACKSTATE_OPENING;
    return PACKSTATE_UNKNOWN != info.state;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::IsPack( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    TPackInfo info;
    if ( !GetPackInfo( vfsFilePath, info ) )
        return false;
    return PACKSTATE_CAN_OPEN == info.state || PACKSTATE_OPEN == info.state || PACKSTATE_OPENING == info.state || PACKSTATE_FAILED == info.state;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::StartOpen( const CORE::CString& path, bool retriedForChange )
{GUCEF_TRACE;

    SOperation operation;
    operation.kind = OPERATION_OPEN;
    operation.retriedForChange = retriedForChange;
    operation.remote = IsRemoteStorePath( path );

    // the revision the listing showed: a pack that changed on the server since is told so, and opened again as it is now
    CORE::CString revision;
    if ( !retriedForChange )
    {
        // a remote file has the revision its listing showed (the one the serving side compares with), a local one its size and time
        VFS::CVfsThreadPolicy policy( VFS::MISSACTION_FAIL );
        VFS::CVfsThreadPolicyScope scope( policy );
        CORE::CResourceMetaData metaData;
        if ( operation.remote && m_vfs->GetFileMetaData( path, metaData ) && metaData.hasVersion )
            revision = metaData.version;
        else
        if ( !operation.remote )
            m_vfs->GetSubArchiveRevision( path, revision );
    }
    operation.future = m_vfs->OpenSubArchiveAsync( path, LeaseOwner, revision, operation.result );
    if ( operation.future.HasNoFuture() )
    {
        SEntry& entry = m_entries[ path ];
        entry.info.state = PACKSTATE_FAILED;
        entry.info.remote = operation.remote;
        entry.info.result = CORE::FILESYSTEMACCESS_FAILED;
        entry.info.text = "the pack cannot be opened: the open could not be started";
        return false;
    }
    if ( GUCEF_NULL != m_activity )
    {
        const Int32 slash = path.HasChar( '/', false );
        const CORE::CString name = slash < 0 ? path : path.SubstrFromRange( (UInt32) slash + 1, path.Length() );
        operation.activityId = m_activity->Begin( operation.remote ? "Opening " + name + " on the server" : "Opening " + name );
    }
    m_entries[ path ].info.state = PACKSTATE_OPENING;
    m_entries[ path ].info.remote = operation.remote;
    m_entries[ path ].info.text.Clear();
    m_operations[ path ] = operation;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: Opening " << path << ( operation.remote ? " on the server" : "" ) );
    NotifyObservers( ItemsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::BeginOpen( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    if ( !IsStorePath( vfsFilePath ) )
        return false;
    const CORE::CString path = NormalizePath( vfsFilePath );
    if ( m_operations.find( path ) != m_operations.end() )
        return false;
    // a failed open is tried again from what the VFS says now
    TEntryMap::iterator known = m_entries.find( path );
    if ( known != m_entries.end() && PACKSTATE_FAILED == (*known).second.info.state )
        m_entries.erase( known );
    TPackInfo info;
    if ( !GetPackInfo( path, info ) || PACKSTATE_CAN_OPEN != info.state )
        return false;
    return StartOpen( path, false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::BeginClose( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    if ( !IsStorePath( vfsFilePath ) )
        return false;
    const CORE::CString path = NormalizePath( vfsFilePath );
    if ( m_operations.find( path ) != m_operations.end() )
        return false;
    SOperation operation;
    operation.kind = OPERATION_CLOSE;
    operation.remote = IsRemoteStorePath( path );
    operation.future = m_vfs->CloseSubArchiveAsync( path, LeaseOwner, operation.result );
    if ( operation.future.HasNoFuture() )
        return false;
    if ( GUCEF_NULL != m_activity )
    {
        const Int32 slash = path.HasChar( '/', false );
        const CORE::CString name = slash < 0 ? path : path.SubstrFromRange( (UInt32) slash + 1, path.Length() );
        operation.activityId = m_activity->Begin( operation.remote ? "Closing " + name + " on the server" : "Closing " + name );
    }
    m_operations[ path ] = operation;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::BeginDownload( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    if ( !IsStorePath( vfsFilePath ) )
        return false;
    const CORE::CString path = NormalizePath( vfsFilePath );
    if ( m_operations.find( path ) != m_operations.end() )
        return false;
    SOperation operation;
    operation.kind = OPERATION_DOWNLOAD;
    operation.remote = IsRemoteStorePath( path );
    VFS::CVfsFetchRequest request;
    operation.future = m_vfs->FetchFileAsync( path, request, operation.progress, operation.result );
    if ( operation.future.HasNoFuture() )
        return false;
    if ( GUCEF_NULL != m_activity )
    {
        const Int32 slash = path.HasChar( '/', false );
        const CORE::CString name = slash < 0 ? path : path.SubstrFromRange( (UInt32) slash + 1, path.Length() );
        operation.activityId = m_activity->Begin( "Downloading " + name );
    }
    m_operations[ path ] = operation;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::FinishOperation( const CORE::CString& path, SOperation& operation )
{GUCEF_TRACE;

    if ( 0 != operation.activityId && GUCEF_NULL != m_activity )
        m_activity->End( operation.activityId );
    VFS::CVfsCallResult result( CORE::FILESYSTEMACCESS_FAILED, "the call did not deliver a result" );
    if ( !operation.result.IsNULL() )
        result = operation.result->result;

    if ( OPERATION_DOWNLOAD == operation.kind )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: The download of " << path << " ended: " << result.ToString() );
        return;
    }

    if ( OPERATION_CLOSE == operation.kind )
    {
        m_lastCloseSucceeded = result.IsSuccess();
        m_lastCloseText = result.IsSuccess() ? CORE::CString::Empty : DescribeFailure( result.result, result.message, operation.remote );
        if ( !result.IsSuccess() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: Closing " << path << " failed: " << result.ToString() );
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: The lease of the workbench on " << path << " is ended" );
        }
        m_entries.erase( path );
        return;
    }

    if ( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED == result.result && !operation.retriedForChange )
    {
        // the pack is not the one that was listed: the new version is opened, once
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: " << path << " changed on the server, opening the new version" );
        m_operations.erase( path );
        if ( StartOpen( path, true ) )
            return;
    }

    SEntry& entry = m_entries[ path ];
    entry = SEntry();
    entry.stampInMs = NowInMs();
    entry.info.remote = operation.remote;
    if ( result.IsSuccess() )
    {
        entry.info.state = PACKSTATE_OPEN;
        entry.info.folderPath = operation.result->folderPath;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: " << path << " is open as " << entry.info.folderPath );
    }
    else
    {
        entry.info.state = PACKSTATE_FAILED;
        entry.info.result = result.result;
        entry.info.text = DescribeFailure( result.result, result.message, operation.remote );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: " << path << " cannot be opened: " << result.ToString() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::Update( void )
{GUCEF_TRACE;

    // the models: what the pool worked out is taken, and the next one is started
    m_modelLoader.Update();
    TakeMembershipAnswers();
    StartNextModel();

    // taken apart from the loop: a finished open can start the next one
    CORE::CString::StringVector finished;
    const UInt64 now = NowInMs();
    for ( TOperationMap::iterator i = m_operations.begin(); i != m_operations.end(); ++i )
    {
        SOperation& operation = (*i).second;
        if ( OPERATION_OPEN == operation.kind && !operation.shown )
        {
            // the first time the interface comes by: the open is busy from here on, for the least time, however late that is
            operation.shown = true;
            operation.shownSinceInMs = now;
        }
        if ( operation.future.IsReady() && ( OPERATION_OPEN != operation.kind || now - operation.shownSinceInMs >= MinBusyShownInMs ) )
            finished.push_back( (*i).first );
    }
    bool any = false;
    for ( size_t f=0; f<finished.size(); ++f )
    {
        TOperationMap::iterator found = m_operations.find( finished[ f ] );
        if ( found == m_operations.end() )
            continue;
        SOperation operation = (*found).second;
        const bool isOpen = OPERATION_OPEN == operation.kind;
        const bool isClose = OPERATION_CLOSE == operation.kind;
        m_operations.erase( found );
        FinishOperation( finished[ f ], operation );
        if ( m_operations.find( finished[ f ] ) != m_operations.end() )
            continue;       // opened again
        any = true;
        NotifyObservers( ItemsChangedEvent );
        if ( isOpen )
        {
            CORE::TCloneableString eventData( finished[ f ] );
            NotifyObservers( PackOpenFinishedEvent, &eventData );
        }
        else
        if ( isClose )
        {
            CORE::TCloneableString eventData( finished[ f ] );
            NotifyObservers( PackClosedEvent, &eventData );
        }
    }
    return any;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPackDecorator::GetBusyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_operations.size();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::IsBusy( const CORE::CString& vfsFilePath ) const
{GUCEF_TRACE;

    return m_operations.find( NormalizePath( vfsFilePath ) ) != m_operations.end();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::Invalidate( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    if ( vfsFilePath.IsNULLOrEmpty() )
        m_entries.clear();
    else
        m_entries.erase( NormalizePath( vfsFilePath ) );
    NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::WasLastCloseSuccessful( void ) const
{GUCEF_TRACE;

    return m_lastCloseSucceeded;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchPackDecorator::GetLastCloseText( void ) const
{GUCEF_TRACE;

    return m_lastCloseText;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPackDecorator::GetStateRequestCount( void ) const
{GUCEF_TRACE;

    return m_stateRequests;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::OnVfsArrival( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    bool changed = false;
    if ( VFS::CRemoteArchiveEvents::FileChangedEvent == eventId )
    {
        // a pack that changed: what is known of it is not true any more
        const VFS::CVfsArrivalInfo* info = static_cast< const VFS::CVfsArrivalInfo* >( eventData );
        if ( GUCEF_NULL != info )
        {
            TEntryMap::iterator found = m_entries.find( NormalizePath( info->path ) );
            if ( found != m_entries.end() && m_operations.find( (*found).first ) == m_operations.end() )
            {
                m_entries.erase( found );
                changed = true;
            }
            // the models in the file (a pack that changed holds other members) and the model itself
            if ( !m_models.empty() )
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: " << info->path << " changed (revision " << info->oldRevision << " to " << info->revision << "): the models below it are asked again" );
                ForgetModelsBelow( NormalizePath( info->path ) );
                changed = true;
            }
        }
    }
    else
    {
        // the states that were asked for and not known are asked again, and the ones that were known with the link that came or went
        const bool linkChanged = VFS::CRemoteArchiveEvents::ConnectionStateChangedEvent == eventId;
        if ( linkChanged )
            m_folderPacks.clear();
        TEntryMap::iterator i = m_entries.begin();
        while ( i != m_entries.end() )
        {
            const bool drop = ( (*i).second.pending || ( linkChanged && PACKSTATE_UNKNOWN == (*i).second.info.state ) ) && m_operations.find( (*i).first ) == m_operations.end();
            if ( drop )
            {
                m_entries.erase( i++ );
                changed = true;
            }
            else
                ++i;
        }
    }
    if ( changed )
        NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      MODELS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
FormatDateTime( const CORE::CDateTime& when )
{
    const UInt32 hours = when.GetHours();
    const UInt32 minutes = when.GetMinutes();
    return when.ToIso8601DateString( true ) + " " + ( hours < 10 ? "0" : "" ) + CORE::UInt32ToString( hours ) + ":" + ( minutes < 10 ? "0" : "" ) + CORE::UInt32ToString( minutes );
}

}

/**
 *  Works out how a model stands, on a thread of the pool: where the cooked output of the model is, whether it still stands for the source (which reads the
 *  source: a member of a pack that is open on the server is read through the files of the server), and when both were made. An answer that was worked out for
 *  this revision of the file and this entry of the converter is taken as it was, so that what did not change is not read again.
 */
class CWorkbenchPackDecorator::CModelStateJob : public CIAssetLoadJob
{
    public:

    CModelStateJob( const CORE::CString& key, const CORE::CString& knownRevision, const CORE::CString& knownCacheKey, bool knownCurrent, bool inPack, const CORE::CString& cookTarget )
        : CIAssetLoadJob()
        , key( key )
        , cookTarget( cookTarget )
        , inPack( inPack )
        , knownRevision( knownRevision )
        , knownCacheKey( knownCacheKey )
        , knownCurrent( knownCurrent )
        , state( MODELSTATE_UNKNOWN )
        , reason( CCookedOutputResolver::STALEREASON_NONE )
        , files()
        , cooked()
        , hasCooked( false )
        , revision()
        , cacheKey()
        , convertedDate()
        , originalDate()
    {GUCEF_TRACE;

    }

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString path = CAssetMounter::NormalizePath( key );

        // the revision of the file: what the VFS knows of it (the version of a remote file, its size and time)
        CORE::CResourceMetaData metaData;
        const bool hasMetaData = vfs.GetFileMetaData( path, metaData );
        CORE::CDateTime modified = hasMetaData ? metaData.modifiedDateTime : CORE::CDateTime();
        bool hasModified = hasMetaData && metaData.hasModifiedDateTime;
        if ( !hasModified )
        {
            modified = vfs.GetFileModificationTime( path );
            hasModified = modified.GetYear() > 1971;
        }
        const CORE::CString version = hasMetaData && metaData.hasVersion ? metaData.version : CORE::CString::Empty;
        const CORE::CString size = hasMetaData && metaData.resourceSizeInBytes > 0 ? CORE::UInt64ToString( metaData.resourceSizeInBytes ) : CORE::CString::Empty;
        const CORE::CString time = hasModified ? modified.ToIso8601DateString( true ) + modified.ToIso8601TimeString( true ) : CORE::CString::Empty;
        // a revision that says nothing is none: what is known of the file is then not trusted to stay as it was
        if ( !version.IsNULLOrEmpty() || !size.IsNULLOrEmpty() || !time.IsNULLOrEmpty() )
            revision = version + "|" + size + "|" + time;
        if ( hasModified )
            originalDate = FormatDateTime( modified );

        CORE::CString locationRoot, packFolder, relative;
        if ( !CCookedOutputResolver::SplitStorePath( path, locationRoot, packFolder, relative ) || relative.IsNULLOrEmpty() )
        {
            // a pack that nothing was converted of has no folders in the other areas yet: it is still a pack when the catalogue says the model is in one
            state = inPack ? MODELSTATE_NOT_CONVERTED : MODELSTATE_NOT_IN_PACK;
            return true;
        }

        CCookedOutputResolver::SOptions cookedOptions;
        cookedOptions.cookTarget = cookTarget;
        CCookedOutputResolver::LocateInStore( path, CORE::CString::Empty, cookedOptions, cooked );
        cacheKey = cooked.cacheKey;
        if ( !cooked.IsLocated() )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: " << path << ": " << CCookedOutputResolver::Describe( cooked ) );
            state = MODELSTATE_NOT_CONVERTED;
            return true;
        }
        files = cooked.files;
        if ( !cooked.sidecarFile.IsNULLOrEmpty() )
            files.push_back( cooked.sidecarFile );

        // when the entry of the converter was written is when the model was converted
        const CORE::CDateTime convertedAt = vfs.GetFileModificationTime( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( cooked.intermediateFolder, cooked.assetPath ) );
        if ( convertedAt.GetYear() > 1971 )
            convertedDate = FormatDateTime( convertedAt );

        const bool unchanged = knownCurrent && !revision.IsNULLOrEmpty() && revision == knownRevision && cooked.cacheKey == knownCacheKey && CCookedOutputResolver::STATE_STALE != cooked.state;
        if ( !unchanged && CCookedOutputResolver::STATE_STALE != cooked.state && !control.IsCancelled() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: comparing the cooked output of " << path << " with its source " << cooked.sourceVfsPath );
            CCookedOutputResolver::Verify( cooked );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: " << path << ": " << CCookedOutputResolver::Describe( cooked ) );
        hasCooked = true;
        if ( CCookedOutputResolver::STATE_STALE == cooked.state )
        {
            state = MODELSTATE_OUTDATED;
            reason = cooked.staleReason;
        }
        else
            state = MODELSTATE_CURRENT;
        return true;
    }

    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return STEP_DONE;
    }

    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    CORE::CString key;
    CORE::CString cookTarget;       /**< the cook target whose cooked output is looked for */
    bool inPack;                    /**< the catalogue says the folder of the model is in a pack */
    CORE::CString knownRevision;
    CORE::CString knownCacheKey;
    bool knownCurrent;

    TModelState state;
    CCookedOutputResolver::EStaleReason reason;
    CORE::CString::StringVector files;
    CCookedOutputResolver::SCookedOutput cooked;
    bool hasCooked;
    CORE::CString revision;
    CORE::CString cacheKey;
    CORE::CString convertedDate;
    CORE::CString originalDate;
};

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetRemoteFileSource( ASSETSTORE::CIRemoteFileSource* source )
{GUCEF_TRACE;

    m_remoteFiles = source;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::NormalizeModelPath( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    return "/" + CAssetMounter::NormalizePath( vfsFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::IsModelPath( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    if ( !IsStorePath( vfsFilePath ) || ASSETKIND_MODEL != CAssetTypeResolver::GetKind( vfsFilePath ) )
        return false;
    return !CCookedOutputResolver::IsCookedMainFile( vfsFilePath );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::QueueModel( const CORE::CString& path )
{GUCEF_TRACE;

    SModelEntry& entry = m_models[ path ];
    if ( entry.requested )
        return;
    entry.requested = true;
    m_modelQueue.push_back( path );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetService( ASSETSTORE::CIAssetStoreService* service )
{GUCEF_TRACE;

    if ( service == m_service )
        return;
    // what the catalogue of another service said is not what this one says
    m_service = service;
    m_folderPacks.clear();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetPackSetRevision( UInt32 revision )
{GUCEF_TRACE;

    if ( revision == m_packSetRevision )
        return;
    m_packSetRevision = revision;
    m_folderPacks.clear();
    ForgetModelsBelow( CORE::CString::Empty );
    NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetModelStateLifetime( UInt32 lifetimeInMs )
{GUCEF_TRACE;

    m_modelLifetimeInMs = lifetimeInMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPackDecorator::GetModelStateLifetime( void ) const
{GUCEF_TRACE;

    return m_modelLifetimeInMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPackDecorator::GetPackQueryCount( void ) const
{GUCEF_TRACE;

    return m_packQueries;
}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::EMembership
CWorkbenchPackDecorator::GetMembership( const CORE::CString& modelPath )
{GUCEF_TRACE;

    // only the original area of a store holds packs that have nothing cooked yet: elsewhere a model is in a pack when its cooked output says so
    const CORE::CString::StringVector parts = modelPath.ParseElements( '/', false );
    bool inOriginalArea = false;
    for ( size_t p=0; p+1<parts.size() && !inOriginalArea; ++p )
        inOriginalArea = parts[ p ] == ASSETSTORE::CPackStorageLayout::OriginalArea;
    if ( !inOriginalArea || GUCEF_NULL == m_service )
        return MEMBERSHIP_NOT_PACK;

    // the catalogue is asked about the folder of the model: the one answer stands for all the files in it
    const Int32 slash = modelPath.HasChar( '/', false );
    const CORE::CString folder = slash > 0 ? modelPath.SubstrFromRange( 0, (UInt32) slash ) : modelPath;
    SFolderPack& known = m_folderPacks[ folder ];
    if ( MEMBERSHIP_ASKING == known.state )
        return MEMBERSHIP_ASKING;
    if ( ( MEMBERSHIP_PACK == known.state || MEMBERSHIP_NOT_PACK == known.state ) && NowInMs() - known.stampInMs < m_modelLifetimeInMs )
        return known.state;

    // the path of the folder in the VFS of the service: the remote store maps below its own root, a store of this computer is the same VFS
    CORE::CString servicePath;
    if ( !( GUCEF_NULL != m_remoteFiles && IsRemoteStorePath( folder ) && m_remoteFiles->ToServicePath( folder, servicePath ) ) )
        servicePath = CAssetMounter::NormalizePath( folder );
    known.future = m_service->FindPackOfPathAsync( servicePath );
    known.stampInMs = NowInMs();
    ++m_packQueries;
    if ( known.future.HasNoFuture() )
    {
        known.state = MEMBERSHIP_NOT_PACK;
        return known.state;
    }
    known.state = MEMBERSHIP_ASKING;
    return known.state;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::TakeMembershipAnswers( void )
{GUCEF_TRACE;

    for ( TFolderPackMap::iterator i = m_folderPacks.begin(); i != m_folderPacks.end(); ++i )
    {
        SFolderPack& folder = (*i).second;
        if ( MEMBERSHIP_ASKING != folder.state || !folder.future.IsReady() )
            continue;
        ASSETSTORE::CAssetPackRecord pack;
        const bool isPack = ASSETSTORE::CIAssetStoreService::TryGetFutureResult( folder.future, pack ) && !pack.m_packId.IsNULLOrEmpty();
        // "there is no such pack" is an answer; a failure to ask is taken as none and asked again in a while, as any other answer
        const ASSETSTORE::TAssetStoreStatus status = isPack ? ASSETSTORE::ASSETSTORE_STATUS_OK : ASSETSTORE::CIAssetStoreService::GetStatusOfFuture( folder.future );
        if ( !isPack && ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND != status )
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CWorkbenchPackDecorator: The catalogue did not say which pack " << (*i).first << " is in: " << ASSETSTORE::AssetStoreStatusToString( status ) );
        folder.state = isPack ? MEMBERSHIP_PACK : MEMBERSHIP_NOT_PACK;
        folder.stampInMs = NowInMs();
        folder.future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::StartNextModel( void )
{GUCEF_TRACE;

    if ( m_modelLoader.IsBusy() || m_modelQueue.empty() )
        return;
    // the first model whose folder is known to be in a pack or not: a folder that is still being asked about does not hold up the others
    size_t at = 0;
    EMembership membership = MEMBERSHIP_ASKING;
    for ( ; at<m_modelQueue.size(); ++at )
    {
        membership = GetMembership( m_modelQueue[ at ] );
        if ( MEMBERSHIP_ASKING != membership )
            break;
    }
    if ( at >= m_modelQueue.size() )
        return;
    const CORE::CString path = m_modelQueue[ at ];
    m_modelQueue.erase( m_modelQueue.begin() + at );
    TModelEntryMap::iterator found = m_models.find( path );
    if ( found == m_models.end() )
        return;
    SModelEntry& entry = (*found).second;
    const bool knownCurrent = entry.answered && ( MODELSTATE_CURRENT == entry.info.state || MODELSTATE_CURRENT_CACHED == entry.info.state );
    m_modelJob = TAssetLoadJobPtr( GUCEF_NEW CModelStateJob( path, entry.revision, entry.cacheKey, knownCurrent, MEMBERSHIP_PACK == membership, m_cookTarget ) );
    m_modelRunning = path;
    ++m_modelJobs;
    if ( m_modelLoader.Begin( m_modelJob, "Cooked state of " + path ).HasNoFuture() )
    {
        // the pool did not take it: the next frame asks again
        m_modelJob = TAssetLoadJobPtr();
        m_modelRunning.Clear();
        entry.requested = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::RefreshCachedState( SModelEntry& entry )
{GUCEF_TRACE;

    if ( MODELSTATE_CURRENT != entry.info.state && MODELSTATE_CURRENT_CACHED != entry.info.state )
        return;
    bool allCached = entry.info.remote && GUCEF_NULL != m_remoteFiles && !entry.cookedFiles.empty();
    for ( size_t f=0; allCached && f<entry.cookedFiles.size(); ++f )
    {
        CORE::CString servicePath;
        ASSETSTORE::CIRemoteFileSource::SFileInfo fileInfo;
        allCached = m_remoteFiles->ToServicePath( "/" + CAssetMounter::NormalizePath( entry.cookedFiles[ f ] ), servicePath ) && m_remoteFiles->GetFileInfo( servicePath, fileInfo ) &&
                    !fileInfo.isDirectory && m_remoteFiles->IsFileCached( servicePath, fileInfo.size );
    }
    entry.info.state = allCached ? MODELSTATE_CURRENT_CACHED : MODELSTATE_CURRENT;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::TakeModelAnswer( CModelStateJob& job )
{GUCEF_TRACE;

    TModelEntryMap::iterator found = m_models.find( job.key );
    if ( found == m_models.end() )
        return;
    SModelEntry& entry = (*found).second;
    const bool wantsEvent = entry.wantsEvent;
    entry.requested = false;
    entry.wantsEvent = false;
    entry.answered = true;
    entry.stampInMs = NowInMs();
    entry.revision = job.revision;
    entry.cacheKey = job.cacheKey;
    entry.cookedFiles = job.files;
    entry.cooked = job.cooked;
    entry.hasCooked = job.hasCooked;
    entry.info = TModelInfo();
    entry.info.state = job.state;
    entry.info.reason = job.reason;
    entry.info.convertedDate = job.convertedDate;
    entry.info.originalDate = job.originalDate;
    entry.info.remote = IsRemoteStorePath( job.key );
    RefreshCachedState( entry );
    NotifyObservers( ItemsChangedEvent );
    if ( wantsEvent )
    {
        CORE::TCloneableString eventData( job.key );
        NotifyObservers( ModelStateReadyEvent, &eventData );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::OnModelLoaded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the request that ended: its answer when it succeeded, the same path asked again later when it did not
    if ( m_modelJob.IsNULL() )
        return;
    CModelStateJob* job = static_cast< CModelStateJob* >( m_modelJob.GetPointer() );
    const CORE::CString path = m_modelRunning;
    m_modelRunning.Clear();
    TAssetLoadJobPtr hold = m_modelJob;
    m_modelJob = TAssetLoadJobPtr();
    if ( CAssetLoader::OUTCOME_SUCCEEDED == m_modelLoader.GetLastOutcome() && MODELSTATE_UNKNOWN != job->state )
        TakeModelAnswer( *job );
    else
    {
        TModelEntryMap::iterator found = m_models.find( path );
        if ( found != m_models.end() )
        {
            (*found).second.requested = false;
            (*found).second.stampInMs = NowInMs();
        }
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: The cooked state of " << path << " could not be worked out: " << m_modelLoader.GetLastProblem() );
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchPackDecorator::SModelEntry&
CWorkbenchPackDecorator::ResolveModel( const CORE::CString& path )
{GUCEF_TRACE;

    TModelEntryMap::iterator found = m_models.find( path );
    if ( found == m_models.end() )
    {
        QueueModel( path );
        return m_models[ path ];
    }
    SModelEntry& entry = (*found).second;
    if ( !entry.requested && ( !entry.answered || NowInMs() - entry.stampInMs >= m_modelLifetimeInMs ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchPackDecorator: The state of " << path << " is asked again: " << ( entry.answered ? "the answer is old" : "there is no answer" ) );
        QueueModel( path );
    }
    return entry;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::GetModelInfo( const CORE::CString& vfsFilePath, TModelInfo& info )
{GUCEF_TRACE;

    info = TModelInfo();
    if ( !IsModelPath( vfsFilePath ) )
        return false;
    const CORE::CString path = NormalizeModelPath( vfsFilePath );
    SModelEntry& entry = ResolveModel( path );
    info = entry.info;
    info.remote = IsRemoteStorePath( path );
    TModelMarkMap::const_iterator mark = m_marks.find( path );
    if ( mark != m_marks.end() )
    {
        info.state = (*mark).second.state;
        info.failure = (*mark).second.failure;
        return true;
    }
    return entry.answered && MODELSTATE_UNKNOWN != info.state;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::GetModelCookedOutput( const CORE::CString& vfsFilePath, CCookedOutputResolver::SCookedOutput& cooked ) const
{GUCEF_TRACE;

    TModelEntryMap::const_iterator found = m_models.find( NormalizeModelPath( vfsFilePath ) );
    if ( found == m_models.end() || !(*found).second.hasCooked )
        return false;
    cooked = (*found).second.cooked;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CWorkbenchPackDecorator::GetModelCookedFiles( const CORE::CString& vfsFilePath ) const
{GUCEF_TRACE;

    TModelEntryMap::const_iterator found = m_models.find( NormalizeModelPath( vfsFilePath ) );
    return found == m_models.end() ? CORE::CString::StringVector() : (*found).second.cookedFiles;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::RequestModelState( const CORE::CString& vfsFilePath, bool forget )
{GUCEF_TRACE;

    if ( !IsModelPath( vfsFilePath ) )
        return false;
    const CORE::CString path = NormalizeModelPath( vfsFilePath );
    TModelEntryMap::iterator found = m_models.find( path );
    if ( !forget && found != m_models.end() && (*found).second.answered )
    {
        // only what is in the cache of this computer is looked at again
        RefreshCachedState( (*found).second );
        NotifyObservers( ItemsChangedEvent );
        return true;
    }
    if ( found != m_models.end() && forget && !(*found).second.requested )
        m_models.erase( found );
    SModelEntry& entry = ResolveModel( path );
    entry.wantsEvent = true;
    if ( forget && entry.answered )
    {
        // a job is on its way for what was asked: the old answer is not trusted any more
        entry.answered = false;
        entry.info.state = MODELSTATE_UNKNOWN;
        entry.revision.Clear();
        entry.cacheKey.Clear();
    }
    NotifyObservers( ItemsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::MarkModelConverting( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    SModelMark& mark = m_marks[ NormalizeModelPath( vfsFilePath ) ];
    mark.state = MODELSTATE_CONVERTING;
    mark.failure.Clear();
    NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::MarkModelFailed( const CORE::CString& vfsFilePath, const CORE::CString& failure )
{GUCEF_TRACE;

    SModelMark& mark = m_marks[ NormalizeModelPath( vfsFilePath ) ];
    mark.state = MODELSTATE_FAILED;
    mark.failure = failure.IsNULLOrEmpty() ? CORE::CString( "the conversion failed" ) : failure;
    NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::ClearModelMark( const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    const CORE::CString path = NormalizeModelPath( vfsFilePath );
    m_marks.erase( path );
    // what the conversion did is not what was known: asked again
    TModelEntryMap::iterator found = m_models.find( path );
    if ( found != m_models.end() && !(*found).second.requested )
        m_models.erase( found );
    NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::ForgetModelsBelow( const CORE::CString& path )
{GUCEF_TRACE;

    // the model itself, and the models inside a file that changed; one that a job works on is asked again when it ends
    const CORE::CString folder = path + "/";
    TModelEntryMap::iterator i = m_models.begin();
    while ( i != m_models.end() )
    {
        if ( ( (*i).first == path || 0 == (*i).first.HasSubstr( folder, true ) ) )
        {
            if ( (*i).second.requested )
            {
                (*i).second.answered = false;
                (*i).second.info.state = MODELSTATE_UNKNOWN;
                (*i).second.revision.Clear();
                ++i;
            }
            else
                m_models.erase( i++ );
        }
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPackDecorator::GetModelJobCount( void ) const
{GUCEF_TRACE;

    return m_modelJobs;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::GetModelBadgeText( const TModelInfo& info, const CORE::CString& cookTarget )
{GUCEF_TRACE;

    switch ( info.state )
    {
        case MODELSTATE_NOT_CONVERTED:  return "Not converted";
        case MODELSTATE_CURRENT:        return CCookedOutputResolver::GetCookTargetEngineName( cookTarget );
        case MODELSTATE_CURRENT_CACHED: return CCookedOutputResolver::GetCookTargetEngineName( cookTarget ) + ", cached";
        case MODELSTATE_OUTDATED:
        {
            const CORE::CString why = CCookedOutputResolver::GetStaleReasonText( info.reason );
            return why.IsNULLOrEmpty() ? CORE::CString( "Outdated" ) : "Outdated: " + why;
        }
        case MODELSTATE_CONVERTING:     return "Converting";
        case MODELSTATE_FAILED:         return "Failed";
        default:                        return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::GetModelTooltip( const TModelInfo& info, const CORE::CString& cookTarget )
{GUCEF_TRACE;

    const CORE::CString engine = CCookedOutputResolver::GetCookTargetEngineName( cookTarget );
    CORE::CString text;
    switch ( info.state )
    {
        case MODELSTATE_NOT_CONVERTED:
        {
            text = info.remote ? "Not converted for " + engine + ": double-click to convert it on the server and show it" : "Not converted for " + engine + ": double-click to convert it and show it";
            break;
        }
        case MODELSTATE_CURRENT:
        {
            text = info.remote ? "Converted for " + engine + ", current on the server: double-click to fetch the converted files and show them" : "Converted for " + engine + " and current: double-click to show it";
            break;
        }
        case MODELSTATE_CURRENT_CACHED:
        {
            text = "Converted for " + engine + ", current and complete in the cache of this computer: double-click to show it";
            break;
        }
        case MODELSTATE_OUTDATED:
        {
            const CORE::CString why = CCookedOutputResolver::GetStaleReasonText( info.reason );
            text = "Outdated" + ( why.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + why + ")" ) + ": double-click to convert it again before it is shown";
            break;
        }
        case MODELSTATE_CONVERTING:
        {
            text = info.remote ? "Converting for " + engine + " on the server" : "Converting for " + engine;
            break;
        }
        case MODELSTATE_FAILED:
            return info.failure;
        default:
            return CORE::CString::Empty;
    }
    if ( !info.convertedDate.IsNULLOrEmpty() || !info.originalDate.IsNULLOrEmpty() )
    {
        text += "\n";
        if ( !info.convertedDate.IsNULLOrEmpty() )
            text += "converted " + info.convertedDate;
        if ( !info.convertedDate.IsNULLOrEmpty() && !info.originalDate.IsNULLOrEmpty() )
            text += ", ";
        if ( !info.originalDate.IsNULLOrEmpty() )
            text += "original modified " + info.originalDate;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::DescribeFailure( CORE::TFileSystemAccessResult result, const CORE::CString& message, bool remote )
{GUCEF_TRACE;

    switch ( result )
    {
        case CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE:
            return remote ? CORE::CString( "is not a pack the server can open" ) : CORE::CString( "is not a pack that can be opened" );
        case CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED:
            return message.IsNULLOrEmpty() ? CORE::CString( "the archive is damaged" ) : "the archive is damaged: " + message;
        case CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED:
            return remote ? CORE::CString( "the server cannot open packs; update the server" ) : CORE::CString( "this kind of pack cannot be opened here" );
        case CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED:
            return remote ? CORE::CString( "the server has too many packs open; close one or try again later" ) : CORE::CString( "too many packs are open; close one or try again later" );
        case CORE::FILESYSTEMACCESS_ACCESS_DENIED:
            return "you may not open this pack";
        case CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED:
            return "the pack changed on the server; opening the new version";
        case CORE::FILESYSTEMACCESS_REMOTE_CONNECTION_PENDING:
            return "the server cannot be reached now; try again when the connection is back";
        case CORE::FILESYSTEMACCESS_NOT_FOUND:
            return "the pack is not there any more";
        default:
            return message.IsNULLOrEmpty() ? CORE::CString( "the pack cannot be opened" ) : "the pack cannot be opened: " + message;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::GetPackBadgeText( TPackState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case PACKSTATE_OPENING:     return "opening...";
        case PACKSTATE_OPEN:        return "open";
        case PACKSTATE_FAILED:      return "failed";
        default:                    return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::GetPackTooltip( TPackState state, bool remote )
{GUCEF_TRACE;

    switch ( state )
    {
        case PACKSTATE_CAN_OPEN:    return remote ? CORE::CString( "Pack: double-click to open it on the server and browse" ) : CORE::CString( "Pack: double-click to open and browse" );
        case PACKSTATE_OPENING:     return remote ? CORE::CString( "Opening on the server" ) : CORE::CString( "Opening" );
        case PACKSTATE_OPEN:        return remote ? CORE::CString( "Open on the server" ) : CORE::CString( "Open" );
        default:                    return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::DecorateItems( const CORE::CString& folderPath, TDecoratedItemVector& items )
{GUCEF_TRACE;

    const bool inStore = IsStorePath( folderPath );
    for ( size_t i=0; i<items.size(); ++i )
    {
        TDecoratedItem& item = items[ i ];
        item.flags = ITEMFLAG_NONE;
        item.badgeIconName.Clear();
        item.badgeText.Clear();
        item.statusText.Clear();
        if ( !inStore || item.isDirectory )
            continue;

        // a model says how it stands with the conversion for Ogre; a pack how it stands with being open
        if ( IsModelPath( item.path ) )
        {
            TModelInfo model;
            if ( !GetModelInfo( item.path, model ) )
                continue;
            switch ( model.state )
            {
                case MODELSTATE_NOT_CONVERTED:
                {
                    item.badgeIconName = BadgeCircle;
                    break;
                }
                case MODELSTATE_CURRENT:
                case MODELSTATE_CURRENT_CACHED:
                {
                    item.badgeIconName = BadgeCheck;
                    break;
                }
                case MODELSTATE_OUTDATED:
                {
                    item.flags = ITEMFLAG_ACCENT;
                    item.badgeIconName = BadgeCircle;
                    break;
                }
                case MODELSTATE_CONVERTING:
                {
                    item.flags = ITEMFLAG_BUSY;
                    break;
                }
                case MODELSTATE_FAILED:
                {
                    item.flags = ITEMFLAG_ERROR;
                    break;
                }
                default:
                    continue;
            }
            item.badgeText = GetModelBadgeText( model, m_cookTarget );
            item.statusText = GetModelTooltip( model, m_cookTarget );
            continue;
        }

        TPackInfo info;
        if ( !GetPackInfo( item.path, info ) )
            continue;
        switch ( info.state )
        {
            case PACKSTATE_CAN_OPEN:
            {
                item.flags = ITEMFLAG_BROWSABLE;
                break;
            }
            case PACKSTATE_OPEN:
            {
                item.flags = ITEMFLAG_BROWSABLE | ITEMFLAG_ACCENT;
                break;
            }
            case PACKSTATE_OPENING:
            {
                item.flags = ITEMFLAG_BROWSABLE | ITEMFLAG_BUSY;
                break;
            }
            case PACKSTATE_FAILED:
            {
                item.flags = ITEMFLAG_BROWSABLE | ITEMFLAG_ERROR;
                item.badgeIconName = PackGlyphName;
                item.badgeText = GetPackBadgeText( info.state );
                item.statusText = info.text;
                continue;
            }
            default:
                continue;
        }
        item.badgeIconName = PackGlyphName;
        item.badgeText = GetPackBadgeText( info.state );
        item.statusText = GetPackTooltip( info.state, info.remote );
    }
    if ( GUCEF_NULL == m_packProject )
        return;

    // what the open pack project has: the label of a file that has no trouble of its own, and always its tooltip
    for ( size_t i=0; i<items.size(); ++i )
    {
        TDecoratedItem& item = items[ i ];
        const CPackProjectSession::EAssetMark mark = item.isDirectory ? CPackProjectSession::ASSETMARK_NONE : m_packProject->GetAssetMark( item.path );
        if ( CPackProjectSession::ASSETMARK_NONE == mark )
            continue;
        const CORE::CString text = CPackProjectSession::ASSETMARK_LINKED == mark ? "In project" : "Saved";
        if ( 0 == ( item.flags & ( ITEMFLAG_BUSY | ITEMFLAG_ERROR ) ) )
            item.badgeText = text;
        item.statusText = ( CPackProjectSession::ASSETMARK_LINKED == mark ? "Used by the open pack project" : "Saved for later in the pack designer" ) +
                          ( item.statusText.IsNULLOrEmpty() ? CORE::CString() : "\n" + item.statusText );
        if ( item.badgeIconName.IsNULLOrEmpty() )
            item.badgeIconName = BadgeCheck;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::SetPackProject( const CPackProjectSession* session, bool onlyInProject )
{GUCEF_TRACE;

    m_packProject = session;
    m_onlyInProject = onlyInProject;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPackDecorator::RefreshPackProjectMarks( void )
{GUCEF_TRACE;

    NotifyObservers( ItemsChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPackDecorator::IsItemListed( const CORE::CString& path ) const
{GUCEF_TRACE;

    return !m_onlyInProject || GUCEF_NULL == m_packProject || !m_packProject->IsOpen() || CPackProjectSession::ASSETMARK_LINKED == m_packProject->GetAssetMark( path );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchPackDecorator::GetSegmentIconName( const CORE::CString& folderPath, const CORE::CString& segmentPath )
{GUCEF_TRACE;

    // only the segments that look like a pack are asked: the folders of the path are folders
    if ( !IsStorePath( segmentPath ) || CAssetMounter::GetArchiveType( segmentPath ).IsNULLOrEmpty() )
        return CORE::CString::Empty;
    TPackInfo info;
    if ( GetPackInfo( segmentPath, info ) && ( PACKSTATE_OPEN == info.state || PACKSTATE_OPENING == info.state ) )
        return PackGlyphName;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
