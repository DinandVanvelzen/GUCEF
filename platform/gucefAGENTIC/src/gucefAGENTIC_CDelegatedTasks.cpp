/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#include <cstdio>
#include <fstream>

#include "gucefMT_CScopeMutex.h"
#include "dvcppfileutils.h"
#include "dvcppstringutils.h"
#include "gucefCORE_CDateTime.h"
#include "gucefCORE_CUtf8String.h"
#include "gucefCORE_Logging.h"
#include "gucefCOM_CJsonRpcEndpoint.h"
#include "gucefCOM_CMcpSchemaBuilder.h"
#include "gucefAGENTIC_HttpJson.h"
#include "gucefAGENTIC_CDelegatedTasks.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDelegatedTask::StateRunning = "running";
const CORE::CString CDelegatedTask::StateDone = "done";
const CORE::CString CDelegatedTask::StateFailed = "failed";
const CORE::CString CDelegatedTask::StateCancelled = "cancelled";
const CORE::CString CDelegatedTask::StateLost = "lost";

const UInt32 CDelegatedTasks::MaxTaskChars = 16384;
const UInt32 CDelegatedTasks::MaxTitleChars = 80;
const UInt32 CDelegatedTasks::MaxReportChars = 16384;
const UInt32 CDelegatedTasks::DefaultPollIntervalInMs = 5000;
const UInt32 CDelegatedTasks::KeptFinishedPerOwner = 10;

static const char* AgentTaskTool = "run_agent_task";
static const char* StateFormat = "GUCEF.DelegatedTasks";
static const UInt32 MaxPollFailures = 720;          /**< an hour of polls every 5 s without an answer: lost */
static const UInt32 MinPollIntervalInMs = 1000;
static const UInt32 MaxPollIntervalInMs = 60000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowUnixMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

/** 'text' cut to at most 'maxBytes' bytes, before a UTF-8 sequence that would not fit */
static CORE::CString
CutText( const CORE::CString& text, UInt32 maxBytes, bool& cut )
{
    const std::string bytes = text.STL_String();
    cut = bytes.size() > maxBytes;
    if ( !cut )
        return text;
    return CORE::CString( bytes.substr( 0, CORE::CUtf8String::TruncatedByteSize( bytes.c_str(), (UInt32) bytes.size(), maxBytes ) ) );
}

/*-------------------------------------------------------------------------*/

/** One line: control characters, line ends included, become spaces */
static CORE::CString
OneLine( const CORE::CString& text )
{
    std::string line = text.STL_String();
    for ( size_t i=0; i<line.size(); ++i )
        if ( (unsigned char) line[ i ] < 0x20 || 0x7f == line[ i ] )
            line[ i ] = ' ';
    return CORE::CString( line ).Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

/** "4 min", "2 h 5 min", "12 s" */
static CORE::CString
Duration( UInt64 ms )
{
    const UInt64 seconds = ms / 1000;
    if ( seconds < 60 )
        return CORE::UInt64ToString( seconds ) + " s";
    if ( seconds < 3600 )
        return CORE::UInt64ToString( seconds / 60 ) + " min";
    return CORE::UInt64ToString( seconds / 3600 ) + " h " + CORE::UInt64ToString( ( seconds % 3600 ) / 60 ) + " min";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

CDelegatedTaskKind::CDelegatedTaskKind( void )
    : name()
    , use()
    , profile()
    , client()
{
}

/*-------------------------------------------------------------------------*/

CDelegatedTask::CDelegatedTask( void )
    : id()
    , owner()
    , kind()
    , title()
    , origin()
    , state( StateRunning )
    , outcome()
    , statusMessage()
    , report()
    , changes()
    , startedAtUnixMs( 0 )
    , endedAtUnixMs( 0 )
    , remoteId()
{
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTask::IsRunning( void ) const
{
    return StateRunning == state;
}

/*-------------------------------------------------------------------------*/

CDelegatedTasks::SEntry::SEntry( void )
    : task()
    , pending( CORE::TASKSTATUS_QUEUEING_FAILED )
    , polling( false )
    , nextPollAtMs( 0 )
    , pollIntervalInMs( DefaultPollIntervalInMs )
    , failures( 0 )
    , reported( false )
    , starting( false )
    , removed( false )
{
}

/*-------------------------------------------------------------------------*/

CDelegatedTasks::CDelegatedTasks( void )
    : m_lock()
    , m_kinds()
    , m_entries()
    , m_maxPerOwner( 1 )
    , m_nextNumber( 1 )
    , m_stateFile()
    , m_persistence( GUCEF_NULL )
    , m_snapshotSequence( 0 )
    , m_writeLock()
    , m_writtenSequence( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDelegatedTasks::~CDelegatedTasks()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::AddKind( const CDelegatedTaskKind& kind )
{GUCEF_TRACE;

    if ( kind.name.IsNULLOrEmpty() || kind.profile.IsNULLOrEmpty() || kind.client.IsNULL() )
        return false;
    MT::CScopeMutex lock( m_lock );
    if ( GUCEF_NULL != FindKind( kind.name ) )
        return false;
    m_kinds.push_back( kind );
    return true;
}

/*-------------------------------------------------------------------------*/

std::vector< CDelegatedTaskKind >
CDelegatedTasks::GetKinds( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_kinds;
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::SetMaxPerOwner( UInt32 maxTasks )
{
    MT::CScopeMutex lock( m_lock );
    m_maxPerOwner = maxTasks > 0 ? maxTasks : 1;
}

/*-------------------------------------------------------------------------*/

const CDelegatedTaskKind*
CDelegatedTasks::FindKind( const CORE::CString& name ) const
{
    for ( size_t i=0; i<m_kinds.size(); ++i )
        if ( m_kinds[ i ].name == name )
            return &m_kinds[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::Start( const CORE::CString& owner                  ,
                        const CORE::CString::StringMap& origin      ,
                        const CORE::CString& kindName               ,
                        const CORE::CString& title                  ,
                        const CORE::CString& task                   ,
                        CDelegatedTask& started                     ,
                        CORE::CString& error                        )
{GUCEF_TRACE;

    if ( owner.IsNULLOrEmpty() || task.Trim( true ).Trim( false ).IsNULLOrEmpty() )
    {
        error = "A task needs a text that says what to do.";
        return false;
    }
    if ( task.Length() > MaxTaskChars )
    {
        error = "The task is longer than " + CORE::UInt32ToString( MaxTaskChars ) + " characters.";
        return false;
    }

    CDelegatedTaskKind kind;
    CORE::CString id;
    {
        MT::CScopeMutex lock( m_lock );
        const CDelegatedTaskKind* found = FindKind( kindName );
        if ( GUCEF_NULL == found )
        {
            error = "There is no kind of task called '" + OneLine( kindName ) + "'.";
            return false;
        }
        kind = *found;
        UInt32 running = 0;
        for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
            if ( (*i).second.task.owner == owner && (*i).second.task.IsRunning() )
                ++running;
        if ( running >= m_maxPerOwner )
        {
            error = "This person already has " + CORE::UInt32ToString( running ) + " task(s) running, the most at a time. Wait for it, or cancel it.";
            return false;
        }
        id = "T" + CORE::UInt32ToString( m_nextNumber++ );

        // The place is taken before the server is asked, which takes a while: a Start() of the same owner on another
        // thread in the meantime counts this one
        SEntry reservation;
        reservation.starting = true;
        reservation.task.id = id;
        reservation.task.owner = owner;
        reservation.task.kind = kind.name;
        reservation.task.title = "starting";
        reservation.task.startedAtUnixMs = NowUnixMs();
        m_entries[ id ] = reservation;
    }

    bool cut = false;
    started = CDelegatedTask();
    started.id = id;
    started.owner = owner;
    started.kind = kind.name;
    started.title = CutText( OneLine( title.IsNULLOrEmpty() ? CORE::CString( "task" ) : title ), MaxTitleChars, cut );
    started.origin = origin;
    started.startedAtUnixMs = NowUnixMs();

    CORE::CDataNode arguments( GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "profile", kind.profile );
    arguments.SetAttribute( "task", task );
    COM::CMcpClientToolResult result;
    if ( !kind.client->CallTool( AgentTaskTool, arguments, result ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: Task " + id + " of " + owner + " (" + kind.profile + ") did not start: " + result.errorMessage );
        error = "The task server cannot be reached or refused the request: " + OneLine( result.errorMessage );
        DropReservation( id );
        return false;
    }

    SEntry entry;
    entry.task = started;
    if ( result.isTask )
    {
        entry.task.remoteId = result.taskId;
        entry.task.statusMessage = OneLine( result.taskStatusMessage );
        if ( result.pollIntervalMs > 0 )
            entry.pollIntervalInMs = result.pollIntervalMs < MinPollIntervalInMs ? MinPollIntervalInMs : ( result.pollIntervalMs > MaxPollIntervalInMs ? MaxPollIntervalInMs : result.pollIntervalMs );
        entry.nextPollAtMs = NowUnixMs() + entry.pollIntervalInMs;
        if ( result.IsTaskFinal() )
            entry.nextPollAtMs = 0;
    }
    else
    {
        // a server without tasks answers when the run is over
        const CORE::CString outcome = result.hasStructuredContent ? result.structuredContent.GetAttributeValue( "outcome" ).AsString() : CORE::CString::Empty;
        if ( result.isError && ( "no_slot" == outcome || "unavailable" == outcome || outcome.IsNULLOrEmpty() ) )
        {
            const CORE::CString why = result.hasStructuredContent ? result.structuredContent.GetAttributeValue( "endedBy" ).AsString() : result.text;
            error = "The task did not start: " + OneLine( why ).SubstrToIndex( 300, true );
            DropReservation( id );
            return false;
        }
        Finish( entry, result );
    }
    CORE::CString statePath;
    CORE::CString stateText;
    UInt64 stateSequence = 0;
    bool save = false;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator reservation = m_entries.find( id );
        if ( reservation != m_entries.end() && (*reservation).second.removed )
        {
            // the owner had all of its tasks removed while the server was asked: this one goes too, and never reaches the state file
            m_entries.erase( reservation );
            lock.EarlyUnlock();
            if ( entry.task.IsRunning() && !entry.task.remoteId.IsNULLOrEmpty() )
                kind.client->CancelTaskAsync( entry.task.remoteId );
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: Task " + id + " of " + owner + " is dropped: the tasks of its owner were removed while it started" );
            error = "The task was removed: all tasks of this person were removed while it started.";
            started = CDelegatedTask();
            return false;
        }
        m_entries[ id ] = entry;
        Forget( owner );
        save = SnapshotState( statePath, stateText, stateSequence );
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: Task " + id + " of " + owner + " started with profile " + kind.profile +
                      ( entry.task.remoteId.IsNULLOrEmpty() ? CORE::CString::Empty : " as task " + entry.task.remoteId ) );
    if ( save )
        WriteState( statePath, stateText, stateSequence );
    started = entry.task;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::Finish( SEntry& entry, const COM::CMcpClientToolResult& result )
{GUCEF_TRACE;

    CDelegatedTask& task = entry.task;
    task.endedAtUnixMs = NowUnixMs();
    entry.polling = false;
    if ( result.isTask && COM::CMcpClientToolResult::TaskStatusCancelled == result.taskStatus )
    {
        task.state = CDelegatedTask::StateCancelled;
        task.outcome = "cancelled";
        task.statusMessage = "cancelled";
        return;
    }
    if ( result.isTask && COM::CMcpClientToolResult::TaskStatusFailed == result.taskStatus && !result.hasToolResult )
    {
        task.state = CDelegatedTask::StateFailed;
        task.outcome = "failed";
        task.statusMessage = OneLine( result.taskStatusMessage );
        return;
    }

    const CORE::CDataNode& structured = result.structuredContent;
    task.outcome = result.hasStructuredContent ? structured.GetAttributeValue( "outcome" ).AsString() : CORE::CString( result.isError ? "failed" : "done" );
    task.statusMessage = OneLine( result.hasStructuredContent ? structured.GetAttributeValue( "endedBy" ).AsString() : CORE::CString::Empty );
    task.state = "done" == task.outcome ? CDelegatedTask::StateDone : ( "cancelled" == task.outcome ? CDelegatedTask::StateCancelled : CDelegatedTask::StateFailed );
    bool cut = false;
    const CORE::CString report = result.hasStructuredContent ? structured.GetAttributeValue( "report" ).AsString() : result.text;
    task.report = CutText( report, MaxReportChars, cut );
    if ( cut )
        task.report += "\n[the report is longer and was cut]";

    task.changes.Clear();
    const CORE::CDataNode* changes = result.hasStructuredContent ? structured.FindChild( "changes" ) : GUCEF_NULL;
    if ( GUCEF_NULL != changes )
    {
        for ( CORE::CDataNode::const_iterator i = changes->ConstBegin(); i != changes->ConstEnd(); ++i )
        {
            const CORE::CDataNode& change = *(*i);
            const UInt64 files = change.GetAttributeValue( "files" ).AsUInt64( 0 );
            if ( 0 == files )
                continue;
            const CORE::CString patch = OneLine( change.GetAttributeValue( "patch" ).AsString() );
            task.changes += OneLine( change.GetAttributeValue( "source" ).AsString() ) + ": " + CORE::UInt64ToString( files ) + " files changed, +" +
                            CORE::UInt64ToString( change.GetAttributeValue( "added" ).AsUInt64( 0 ) ) + " -" +
                            CORE::UInt64ToString( change.GetAttributeValue( "deleted" ).AsUInt64( 0 ) ) + ", " +
                            ( patch.IsNULLOrEmpty() ? "not kept: " + OneLine( change.GetAttributeValue( "note" ).AsString() )
                                                    : "kept for review as " + patch ) + "\n";
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::DropReservation( const CORE::CString& id )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::iterator i = m_entries.find( id );
    if ( i != m_entries.end() && (*i).second.starting )
        m_entries.erase( i );
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::Forget( const CORE::CString& owner )
{GUCEF_TRACE;

    // the newest finished tasks of an owner that were reported stay for task_status
    std::vector< CORE::CString > finished;
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        if ( (*i).second.task.owner == owner && !(*i).second.task.IsRunning() && (*i).second.reported )
            finished.push_back( (*i).first );
    while ( finished.size() > KeptFinishedPerOwner )
    {
        // ids are T<n>: the lowest number is the oldest
        size_t oldest = 0;
        for ( size_t i=1; i<finished.size(); ++i )
            if ( m_entries[ finished[ i ] ].task.startedAtUnixMs < m_entries[ finished[ oldest ] ].task.startedAtUnixMs )
                oldest = i;
        m_entries.erase( finished[ oldest ] );
        finished.erase( finished.begin() + oldest );
    }
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::GetTasksOf( const CORE::CString& owner, TDelegatedTaskVector& tasks ) const
{GUCEF_TRACE;

    tasks.clear();
    MT::CScopeMutex lock( m_lock );
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        if ( (*i).second.task.owner == owner )
            tasks.push_back( (*i).second.task );
    // in the order they started
    for ( size_t i=1; i<tasks.size(); ++i )
        for ( size_t j=i; j>0 && tasks[ j-1 ].startedAtUnixMs > tasks[ j ].startedAtUnixMs; --j )
            std::swap( tasks[ j-1 ], tasks[ j ] );
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::Cancel( const CORE::CString& owner, const CORE::CString& taskId, CORE::CString& message )
{GUCEF_TRACE;

    COM::CMcpClientPtr client;
    CORE::CString remoteId;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator i = m_entries.find( taskId.Trim( true ).Trim( false ) );
        // a task of someone else is not there for this owner
        if ( i == m_entries.end() || (*i).second.task.owner != owner )
        {
            message = "There is no task " + OneLine( taskId ).SubstrToIndex( 20, true ) + " of yours.";
            return false;
        }
        if ( !(*i).second.task.IsRunning() )
        {
            message = "Task " + (*i).first + " is no longer running: " + (*i).second.task.state + ".";
            return false;
        }
        const CDelegatedTaskKind* kind = FindKind( (*i).second.task.kind );
        if ( GUCEF_NULL == kind || (*i).second.task.remoteId.IsNULLOrEmpty() )
        {
            message = "Task " + (*i).first + " cannot be cancelled.";
            return false;
        }
        client = kind->client;
        remoteId = (*i).second.task.remoteId;
    }
    COM::CMcpClientToolResult result;
    if ( !client->CancelTask( remoteId, result ) )
    {
        message = "The task server did not take the cancellation: " + OneLine( result.errorMessage );
        return false;
    }
    {
        // the next poll sees it end
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator i = m_entries.find( taskId.Trim( true ).Trim( false ) );
        if ( i != m_entries.end() )
            (*i).second.nextPollAtMs = 0;
    }
    message = "Task " + taskId + " is being stopped.";
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::Pulse( void )
{GUCEF_TRACE;

    const UInt64 now = NowUnixMs();
    bool changed = false;
    CORE::CString statePath;
    CORE::CString stateText;
    UInt64 stateSequence = 0;
    bool save = false;
    {
    MT::CScopeMutex lock( m_lock );
    for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        SEntry& entry = (*i).second;
        if ( !entry.task.IsRunning() || entry.starting )
            continue;
        const CDelegatedTaskKind* kind = FindKind( entry.task.kind );
        if ( GUCEF_NULL == kind || entry.task.remoteId.IsNULLOrEmpty() )
        {
            entry.task.state = CDelegatedTask::StateLost;
            entry.task.statusMessage = "the kind of task is no longer configured";
            entry.task.endedAtUnixMs = now;
            changed = true;
            continue;
        }
        if ( entry.polling )
        {
            COM::CMcpClientToolResult result;
            if ( !COM::CMcpClient::TryGetAsyncResult( entry.pending, result ) )
                continue;
            entry.polling = false;
            entry.nextPollAtMs = now + entry.pollIntervalInMs;
            if ( result.isTask && result.IsTaskFinal() )
            {
                Finish( entry, result );
                changed = true;
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: Task " + entry.task.id + " of " + entry.task.owner + " ended: " + entry.task.state +
                                  ( entry.task.outcome.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + entry.task.outcome + ")" ) );
            }
            else
            if ( result.isTask )
            {
                entry.failures = 0;
                entry.task.statusMessage = OneLine( result.taskStatusMessage ).SubstrToIndex( 200, true );
            }
            else
            if ( !result.IsTransient() && 0 != result.rpcErrorCode )
            {
                // the server does not know the task: it was restarted without its task directory, or the task expired
                entry.task.state = CDelegatedTask::StateLost;
                entry.task.statusMessage = "the task server no longer knows the task";
                entry.task.endedAtUnixMs = now;
                changed = true;
            }
            else
            if ( ++entry.failures >= MaxPollFailures )
            {
                entry.task.state = CDelegatedTask::StateLost;
                entry.task.statusMessage = "the task server has not answered for a long time";
                entry.task.endedAtUnixMs = now;
                changed = true;
            }
            continue;
        }
        if ( now >= entry.nextPollAtMs )
        {
            COM::CMcpClientPtr client( kind->client );
            entry.pending = client->GetTaskAsync( entry.task.remoteId );
            entry.polling = true;
        }
    }
    if ( changed )
        save = SnapshotState( statePath, stateText, stateSequence );
    }
    if ( save )
        WriteState( statePath, stateText, stateSequence );
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::TakeFinished( TDelegatedTaskVector& finished )
{GUCEF_TRACE;

    finished.clear();
    CORE::CString statePath;
    CORE::CString stateText;
    UInt64 stateSequence = 0;
    bool save = false;
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString::StringSet owners;
        for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        {
            if ( (*i).second.task.IsRunning() || (*i).second.reported )
                continue;
            (*i).second.reported = true;
            finished.push_back( (*i).second.task );
            owners.insert( (*i).second.task.owner );
        }
        for ( CORE::CString::StringSet::const_iterator o = owners.begin(); o != owners.end(); ++o )
            Forget( *o );
        if ( !finished.empty() )
            save = SnapshotState( statePath, stateText, stateSequence );
    }
    if ( save )
        WriteState( statePath, stateText, stateSequence );
}

/*-------------------------------------------------------------------------*/

UInt32
CDelegatedTasks::RemoveTasksOf( const CORE::CString& owner )
{GUCEF_TRACE;

    if ( owner.IsNULLOrEmpty() )
        return 0;
    UInt32 removed = 0;
    std::vector< std::pair< COM::CMcpClientPtr, CORE::CString > > toCancel;
    CORE::CString statePath;
    CORE::CString stateText;
    UInt64 stateSequence = 0;
    bool save = false;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator i = m_entries.begin();
        while ( i != m_entries.end() )
        {
            SEntry& entry = (*i).second;
            if ( entry.task.owner != owner )
            {
                ++i;
                continue;
            }
            // a Start() that waits for the server drops its task when the answer comes
            if ( entry.starting )
            {
                if ( !entry.removed )
                {
                    entry.removed = true;
                    ++removed;
                }
                ++i;
                continue;
            }
            if ( entry.task.IsRunning() && !entry.task.remoteId.IsNULLOrEmpty() )
            {
                const CDelegatedTaskKind* kind = FindKind( entry.task.kind );
                if ( GUCEF_NULL != kind && !kind->client.IsNULL() )
                    toCancel.push_back( std::make_pair( kind->client, entry.task.remoteId ) );
            }
            m_entries.erase( i++ );
            ++removed;
        }
        if ( removed > 0 )
            save = SnapshotState( statePath, stateText, stateSequence );
    }
    if ( save )
        WriteState( statePath, stateText, stateSequence );
    for ( size_t c=0; c<toCancel.size(); ++c )
    {
        COM::CMcpClientPtr client( toCancel[ c ].first );
        client->CancelTaskAsync( toCancel[ c ].second );
    }
    if ( removed > 0 )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: Removed " + CORE::UInt32ToString( removed ) + " task(s) of " + owner + " on request" );
    return removed;
}

/*-------------------------------------------------------------------------*/

IDelegatedTaskPersistence::~IDelegatedTaskPersistence()
{
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::SetPersistence( const IDelegatedTaskPersistence* persistence )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_persistence = persistence;
}

/*-------------------------------------------------------------------------*/

void
CDelegatedTasks::RewriteState( void )
{GUCEF_TRACE;

    CORE::CString statePath;
    CORE::CString stateText;
    UInt64 stateSequence = 0;
    bool save = false;
    {
        MT::CScopeMutex lock( m_lock );
        save = SnapshotState( statePath, stateText, stateSequence );
    }
    if ( save )
        WriteState( statePath, stateText, stateSequence );
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::SetStateFile( const CORE::CString& path )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_stateFile = path;
    return m_stateFile.IsNULLOrEmpty() || !CORE::FileExists( m_stateFile ) || Load();
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::SnapshotState( CORE::CString& path, CORE::CString& text, UInt64& sequence )
{GUCEF_TRACE;

    if ( m_stateFile.IsNULLOrEmpty() )
        return false;
    CORE::CDataNode root( GUCEF_DATATYPE_OBJECT );
    root.SetAttribute( "format", StateFormat );
    root.SetAttribute( "version", (Int32) 1 );
    root.SetAttribute( "nextNumber", m_nextNumber );
    CORE::CDataNode* list = root.AddChild( "tasks", GUCEF_DATATYPE_ARRAY );
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        // a task that has not started yet is not a task after a restart
        if ( (*i).second.starting )
            continue;
        const CDelegatedTask& task = (*i).second.task;
        // the tasks of an owner that wants nothing on disk
        if ( GUCEF_NULL != m_persistence && m_persistence->IsMemoryOnly( task.owner ) )
            continue;
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "id", task.id );
        node->SetAttribute( "owner", task.owner );
        node->SetAttribute( "kind", task.kind );
        node->SetAttribute( "title", task.title );
        node->SetAttribute( "state", task.state );
        node->SetAttribute( "outcome", task.outcome );
        node->SetAttribute( "statusMessage", task.statusMessage );
        node->SetAttribute( "report", task.report );
        node->SetAttribute( "changes", task.changes );
        node->SetAttribute( "startedAtUnixMs", task.startedAtUnixMs );
        node->SetAttribute( "endedAtUnixMs", task.endedAtUnixMs );
        node->SetAttribute( "remoteId", task.remoteId );
        node->SetAttribute( "reported", (*i).second.reported );
        CORE::CDataNode* origin = node->AddChild( "origin", GUCEF_DATATYPE_OBJECT );
        for ( CORE::CString::StringMap::const_iterator o = task.origin.begin(); o != task.origin.end(); ++o )
            origin->SetAttribute( (*o).first, (*o).second );
    }
    if ( !JsonToText( root, text ) )
        return false;
    path = m_stateFile;
    sequence = ++m_snapshotSequence;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::WriteState( const CORE::CString& path, const CORE::CString& text, UInt64 sequence )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_writeLock );
    // snapshots are taken in order but can reach this point out of order: the file keeps the newest
    if ( sequence <= m_writtenSequence )
        return true;

    // a new file of the owner only, which then takes the place of the old one
    const CORE::CString temporary = path + ".new";
    CORE::DeleteFile( temporary );
    CORE::CString problem;
    if ( !CORE::CreateOwnerOnlyFile( temporary, text.C_String(), text.ByteSize() - 1, problem ) ||
         0 != ::rename( temporary.C_String(), path.C_String() ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: The tasks cannot be kept in " + path + ": " + problem );
        CORE::DeleteFile( temporary );
        return false;
    }
    m_writtenSequence = sequence;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTasks::Load( void )
{GUCEF_TRACE;

    std::ifstream stream( m_stateFile.C_String(), std::ios::in | std::ios::binary );
    const std::string content( ( std::istreambuf_iterator< char >( stream ) ), std::istreambuf_iterator< char >() );
    CORE::CDataNode root;
    if ( content.empty() || !COM::CJsonRpcEndpoint::ParseJsonText( CORE::CString( content ), root ) ||
         root.GetAttributeValue( "format" ).AsString() != StateFormat )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDelegatedTasks: " + m_stateFile + " does not hold tasks; it is replaced" );
        return false;
    }
    const UInt32 next = root.GetAttributeValue( "nextNumber" ).AsUInt32( 1 );
    m_nextNumber = next > m_nextNumber ? next : m_nextNumber;
    const CORE::CDataNode* list = root.FindChild( "tasks" );
    if ( GUCEF_NULL == list )
        return true;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        const CORE::CDataNode& node = *(*i);
        SEntry entry;
        CDelegatedTask& task = entry.task;
        task.id = node.GetAttributeValue( "id" ).AsString();
        task.owner = node.GetAttributeValue( "owner" ).AsString();
        task.kind = node.GetAttributeValue( "kind" ).AsString();
        task.title = node.GetAttributeValue( "title" ).AsString();
        task.state = node.GetAttributeValue( "state" ).AsString();
        task.outcome = node.GetAttributeValue( "outcome" ).AsString();
        task.statusMessage = node.GetAttributeValue( "statusMessage" ).AsString();
        task.report = node.GetAttributeValue( "report" ).AsString();
        task.changes = node.GetAttributeValue( "changes" ).AsString();
        task.startedAtUnixMs = node.GetAttributeValue( "startedAtUnixMs" ).AsUInt64( 0 );
        task.endedAtUnixMs = node.GetAttributeValue( "endedAtUnixMs" ).AsUInt64( 0 );
        task.remoteId = node.GetAttributeValue( "remoteId" ).AsString();
        entry.reported = node.GetAttributeValue( "reported" ).AsBool( false );
        const CORE::CDataNode* origin = node.FindChild( "origin" );
        for ( UInt32 a=0; GUCEF_NULL != origin && a<origin->GetAttCount(); ++a )
            task.origin[ (*origin->GetAttribute( a )).first ] = (*origin->GetAttribute( a )).second.AsString();
        if ( task.id.IsNULLOrEmpty() || task.owner.IsNULLOrEmpty() || task.state.IsNULLOrEmpty() )
            continue;
        m_entries[ task.id ] = entry;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CDelegatedTaskTools::CDelegatedTaskTools( const CDelegatedTasksPtr& tasks, const CORE::CString& owner, const CORE::CString::StringMap& origin )
    : CIAgentToolProvider()
    , m_tasks( tasks )
    , m_owner( owner )
    , m_origin( origin )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDelegatedTaskTools::~CDelegatedTaskTools()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTaskTools::CanChangeThings( void ) const
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTaskTools::ListTools( TChatToolVector& tools, CORE::CString& error )
{GUCEF_TRACE;

    const std::vector< CDelegatedTaskKind > kinds = m_tasks->GetKinds();
    if ( kinds.empty() )
    {
        error = "no kinds of task are configured";
        return false;
    }
    CORE::CString::StringVector names;
    CORE::CString uses;
    for ( size_t i=0; i<kinds.size(); ++i )
    {
        names.push_back( kinds[ i ].name );
        uses += " '" + kinds[ i ].name + "': " + kinds[ i ].use + ".";
    }

    CChatTool start;
    start.name = "task_start";
    start.description = "Starts a longer job that an agent does in the background, in a sandbox: minutes to an hour. Use it only "
                        "when the person asks for such a job (look into code, change code, research something); not for what "
                        "you can answer yourself. You get an id back at once: tell the person the task started and that its "
                        "result comes in this chat when it is done. Kinds:" + uses;
    start.inputSchema = COM::CMcpSchemaBuilder::Object();
    COM::CMcpSchemaBuilder::AddProperty( start.inputSchema, "kind", COM::CMcpSchemaBuilder::Enum( names, "The kind of task" ), true );
    COM::CMcpSchemaBuilder::AddProperty( start.inputSchema, "title", COM::CMcpSchemaBuilder::String( 1, CDelegatedTasks::MaxTitleChars,
                                         "A few words that name the task for the person" ), true );
    COM::CMcpSchemaBuilder::AddProperty( start.inputSchema, "task", COM::CMcpSchemaBuilder::String( 1, CDelegatedTasks::MaxTaskChars,
                                         "The task for the agent, complete and self-contained: it sees nothing of this conversation" ), true );
    tools.push_back( start );

    CChatTool status;
    status.name = "task_status";
    status.description = "Lists the person's background tasks: running ones and recent finished ones, with how long and how they ended. "
                         "The reports themselves are in the chat, not here.";
    status.inputSchema = COM::CMcpSchemaBuilder::Object();
    tools.push_back( status );

    CChatTool cancel;
    cancel.name = "task_cancel";
    cancel.description = "Stops a running background task of the person, by its id (T<number>).";
    cancel.inputSchema = COM::CMcpSchemaBuilder::Object();
    COM::CMcpSchemaBuilder::AddProperty( cancel.inputSchema, "task", COM::CMcpSchemaBuilder::String( 1, 20, "The id of the task, such as T3" ), true );
    tools.push_back( cancel );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDelegatedTaskTools::DescribeTask( const CDelegatedTask& task, UInt64 nowUnixMs )
{
    CORE::CString line = task.id + " \"" + task.title + "\" (" + task.kind + "): ";
    if ( task.IsRunning() )
    {
        line += "running for " + Duration( nowUnixMs > task.startedAtUnixMs ? nowUnixMs - task.startedAtUnixMs : 0 );
        if ( !task.statusMessage.IsNULLOrEmpty() )
            line += ", " + task.statusMessage;
        return line;
    }
    line += task.state;
    if ( !task.outcome.IsNULLOrEmpty() && task.outcome != task.state )
        line += " (" + task.outcome + ")";
    if ( task.endedAtUnixMs > task.startedAtUnixMs )
        line += " after " + Duration( task.endedAtUnixMs - task.startedAtUnixMs );
    if ( task.endedAtUnixMs > 0 && nowUnixMs > task.endedAtUnixMs )
        line += ", " + Duration( nowUnixMs - task.endedAtUnixMs ) + " ago";
    return line;
}

/*-------------------------------------------------------------------------*/

bool
CDelegatedTaskTools::CallTool( const CToolCall& call                              ,
                               const WEB::CIHttpClientCancelQuery* cancel         ,
                               CORE::CString& result                              )
{GUCEF_TRACE;

    CORE::CDataNode arguments( GUCEF_DATATYPE_OBJECT );
    if ( !call.arguments.IsNULLOrEmpty() && !COM::CJsonRpcEndpoint::ParseJsonText( call.arguments, arguments ) )
    {
        result = "The arguments are not a JSON object.";
        return false;
    }
    if ( "task_start" == call.name )
    {
        CDelegatedTask started;
        CORE::CString error;
        if ( !m_tasks->Start( m_owner, m_origin, arguments.GetAttributeValue( "kind" ).AsString(), arguments.GetAttributeValue( "title" ).AsString(),
                              arguments.GetAttributeValue( "task" ).AsString(), started, error ) )
        {
            result = error;
            return false;
        }
        result = started.IsRunning() ? "Started task " + started.id + " \"" + started.title + "\". It runs in the background; its result will be "
                                       "posted in this chat when it is done. Tell the person it has started."
                                     : "Task " + started.id + " \"" + started.title + "\" is already over (" + started.state + "); its result "
                                       "will be posted in this chat.";
        return true;
    }
    if ( "task_status" == call.name )
    {
        TDelegatedTaskVector tasks;
        m_tasks->GetTasksOf( m_owner, tasks );
        if ( tasks.empty() )
        {
            result = "The person has no background tasks.";
            return true;
        }
        const UInt64 now = NowUnixMs();
        result.Clear();
        for ( size_t i=0; i<tasks.size(); ++i )
            result += DescribeTask( tasks[ i ], now ) + "\n";
        return true;
    }
    if ( "task_cancel" == call.name )
        return m_tasks->Cancel( m_owner, arguments.GetAttributeValue( "task" ).AsString(), result );

    result = "There is no tool " + call.name + ".";
    return false;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
