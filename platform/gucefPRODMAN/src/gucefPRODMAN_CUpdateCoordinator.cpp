/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMAN_CUpdateCoordinator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CUpdateCoordinator::TargetJobEndedEvent = "GUCEF::PRODMAN::CUpdateCoordinator::TargetJobEndedEvent";

const UInt32 CUpdateCoordinator::DefaultMaxParallelPrepares;
const UInt32 CUpdateCoordinator::MaxJournalEntries;
const UInt32 CUpdateCoordinator::DefaultShutdownApplyWaitMs;

/** At most this many occurrences are walked per evaluation; a longer gap skips to the latest one, as the job scheduler does */
static const UInt32 MaxOccurrencesPerEvaluation = 1000;

typedef PATCHER::CProductUpdaterEvents TE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::map< CORE::CString, const CUpdateTargetSettings* > TSettingsById;
typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TEdgeMap;

/*-------------------------------------------------------------------------*/

CORE::CDateTime
FromUtcMs( UInt64 utcMs )
{GUCEF_TRACE;

    CORE::CDateTime dt;
    dt.FromUnixEpochBasedTicksInMillisecs( utcMs );
    return dt;
}

/*-------------------------------------------------------------------------*/

/** The next occurrence of the schedule strictly after 'afterUtcMs'; 0 = none */
UInt64
NextOccurrenceAfter( const CORE::CSchedule& schedule, UInt64 afterUtcMs )
{GUCEF_TRACE;

    CORE::CDateTime next;
    if ( !schedule.GetNextOccurrence( FromUtcMs( afterUtcMs ), next ) )
        return 0;
    UInt64 nextUtcMs = next.ToUnixEpochBasedTicksInMillisecs();
    if ( nextUtcMs <= afterUtcMs )
    {
        // a schedule that answers 'from' itself: look from just after it
        if ( !schedule.GetNextOccurrence( FromUtcMs( afterUtcMs + 1000 ), next ) )
            return 0;
        nextUtcMs = next.ToUnixEpochBasedTicksInMillisecs();
        if ( nextUtcMs <= afterUtcMs )
            return 0;
    }
    return nextUtcMs;
}

/*-------------------------------------------------------------------------*/

/** Depth first search for a cycle; 'path' holds the ids on the way, 'state' 0 unseen, 1 on the path, 2 done */
bool
FindCycle( const CORE::CString& id                          ,
           const TSettingsById& byId                        ,
           GUCEF::map< CORE::CString, int >& state          ,
           CORE::CString::StringVector& path                ,
           CORE::CString& cycle                             )
{GUCEF_TRACE;

    state[ id ] = 1;
    path.push_back( id );
    const CUpdateTargetSettings* settings = (*byId.find( id )).second;
    CORE::CString::StringVector dependencies = settings->dependsOn;
    std::sort( dependencies.begin(), dependencies.end() );
    for ( size_t i=0; i<dependencies.size(); ++i )
    {
        const CORE::CString& next = dependencies[ i ];
        const int nextState = state[ next ];
        if ( 1 == nextState )
        {
            // the cycle runs from where 'next' is on the path back to it
            size_t start = 0;
            while ( start < path.size() && path[ start ] != next )
                ++start;
            cycle.Clear();
            for ( size_t p=start; p<path.size(); ++p )
                cycle += path[ p ] + " -> ";
            cycle += next;
            return true;
        }
        if ( 0 == nextState && FindCycle( next, byId, state, path, cycle ) )
            return true;
    }
    path.pop_back();
    state[ id ] = 2;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Kahn's topological sort over the edges, taking the smallest id that is free each time */
void
TopologicalOrder( const CORE::CString::StringSet& ids, const TEdgeMap& edges, CORE::CString::StringVector& order )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 > inDegree;
    for ( CORE::CString::StringSet::const_iterator i = ids.begin(); i != ids.end(); ++i )
        inDegree[ (*i) ] = 0;
    for ( TEdgeMap::const_iterator e = edges.begin(); e != edges.end(); ++e )
        for ( size_t t=0; t<(*e).second.size(); ++t )
            ++inDegree[ (*e).second[ t ] ];

    CORE::CString::StringSet ready;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = inDegree.begin(); i != inDegree.end(); ++i )
        if ( 0 == (*i).second )
            ready.insert( (*i).first );

    order.clear();
    while ( !ready.empty() )
    {
        const CORE::CString id = *ready.begin();
        ready.erase( ready.begin() );
        order.push_back( id );
        TEdgeMap::const_iterator e = edges.find( id );
        if ( e == edges.end() )
            continue;
        for ( size_t t=0; t<(*e).second.size(); ++t )
        {
            UInt32& degree = inDegree[ (*e).second[ t ] ];
            if ( degree > 0 && 0 == --degree )
                ready.insert( (*e).second[ t ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Every id reachable from the id over the edges, the id itself not counted */
void
Closure( const CORE::CString& id, const TEdgeMap& edges, CORE::CString::StringSet& reached )
{GUCEF_TRACE;

    TEdgeMap::const_iterator e = edges.find( id );
    if ( e == edges.end() )
        return;
    for ( size_t t=0; t<(*e).second.size(); ++t )
    {
        const CORE::CString& next = (*e).second[ t ];
        if ( reached.find( next ) == reached.end() )
        {
            reached.insert( next );
            Closure( next, edges, reached );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt64
MonotonicNowMs( void )
{GUCEF_TRACE;

    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateCoordinator::SScheduleInfo::SScheduleInfo( void )
    : hasSchedule( false )
    , nextDueUtcMs( 0 )
    , lastOccurrenceUtcMs( 0 )
    , runs( 0 )
    , coalesced( 0 )
    , skipped( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateCoordinator::SRequest::SRequest( void )
    : kind( REQUEST_CHECK )
    , targetId()
    , tag()
    , force( false )
    , stage( STAGE_QUEUED )
    , number( 0 )
    , heldBackSinceUtcMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::RegisterEvents( void )
{GUCEF_TRACE;

    TargetJobEndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CUpdateCoordinator::CUpdateCoordinator( CORE::CIServiceControl* serviceControl, IUpdateHealthProbeFactory* probeFactory )
    : CORE::CTSGNotifier( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), true, false )
    , m_pulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_serviceControl( serviceControl )
    , m_probeFactory( probeFactory )
    , m_selfUpdateLauncher( GUCEF_NULL )
    , m_contentRegistry( GUCEF_NULL )
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CUpdateCoordinator::CUpdateCoordinator( CORE::PulseGeneratorPtr pulseGenerator          ,
                                        CORE::CIServiceControl* serviceControl          ,
                                        IUpdateHealthProbeFactory* probeFactory         )
    : CORE::CTSGNotifier( pulseGenerator, true, false )
    , m_pulseGenerator( pulseGenerator )
    , m_serviceControl( serviceControl )
    , m_probeFactory( probeFactory )
    , m_selfUpdateLauncher( GUCEF_NULL )
    , m_contentRegistry( GUCEF_NULL )
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::Initialize( void )
{GUCEF_TRACE;

    RegisterEvents();
    CUpdateTarget::RegisterEvents();
    m_nextRequestNumber = 1;
    m_nextSerial = 1;
    m_maxParallelPrepares = DefaultMaxParallelPrepares;
    m_maxParallelScans = DefaultMaxParallelScans;
    m_applyLockWaitMs = 0;
    m_peakParallelPrepares = 0;
    m_relatedApplyOverlaps = 0;
    m_shutDown = false;
}

/*-------------------------------------------------------------------------*/

CUpdateCoordinator::~CUpdateCoordinator()
{GUCEF_TRACE;

    SignalUpcomingDestruction();
    Shutdown( DefaultShutdownApplyWaitMs );
    DeleteTargets();
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::DeleteTargets( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targets.size(); ++i )
        GUCEF_DELETE m_targets[ i ];
    m_targets.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::ValidateTargets( const TUpdateTargetSettingsVector& targets, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    TSettingsById byId;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CORE::CString reason;
        if ( !targets[ i ].IsValid( reason ) )
        {
            error = reason;
            return false;
        }
        if ( byId.find( targets[ i ].id ) != byId.end() )
        {
            error = "the id \"" + targets[ i ].id + "\" is used by more than one target";
            return false;
        }
        byId[ targets[ i ].id ] = &targets[ i ];
    }
    for ( size_t i=0; i<targets.size(); ++i )
    {
        for ( size_t d=0; d<targets[ i ].dependsOn.size(); ++d )
        {
            if ( byId.find( targets[ i ].dependsOn[ d ] ) == byId.end() )
            {
                error = "the target \"" + targets[ i ].id + "\" depends on \"" + targets[ i ].dependsOn[ d ] + "\", which is not a target";
                return false;
            }
        }
    }

    // a cycle, looked for from every id in the order of the ids so the one reported is the same every time
    GUCEF::map< CORE::CString, int > state;
    for ( TSettingsById::const_iterator i = byId.begin(); i != byId.end(); ++i )
    {
        if ( 0 != state[ (*i).first ] )
            continue;
        CORE::CString::StringVector path;
        CORE::CString cycle;
        if ( FindCycle( (*i).first, byId, state, path, cycle ) )
        {
            error = "the dependencies of the targets make a cycle: " + cycle;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::ComputeOrders( const TUpdateTargetSettingsVector& targets   ,
                                   CORE::CString::StringVector& stopOrder       ,
                                   CORE::CString::StringVector& startOrder      ,
                                   CORE::CString& error                         )
{GUCEF_TRACE;

    stopOrder.clear();
    startOrder.clear();
    if ( !ValidateTargets( targets, error ) )
        return false;

    CORE::CString::StringSet ids;
    TEdgeMap dependencyToDependents;    // a dependency starts before its dependents
    TEdgeMap dependentToDependencies;   // a dependent stops before its dependencies
    for ( size_t i=0; i<targets.size(); ++i )
    {
        ids.insert( targets[ i ].id );
        for ( size_t d=0; d<targets[ i ].dependsOn.size(); ++d )
        {
            dependencyToDependents[ targets[ i ].dependsOn[ d ] ].push_back( targets[ i ].id );
            dependentToDependencies[ targets[ i ].id ].push_back( targets[ i ].dependsOn[ d ] );
        }
    }
    TopologicalOrder( ids, dependencyToDependents, startOrder );
    TopologicalOrder( ids, dependentToDependencies, stopOrder );
    return startOrder.size() == ids.size() && stopOrder.size() == ids.size();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::SetTargets( const TUpdateTargetSettingsVector& targets, CORE::CString& error )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        if ( m_targets[ i ]->IsBusy() )
        {
            error = "the target \"" + m_targets[ i ]->GetId() + "\" runs a job: the targets cannot be replaced now";
            return false;
        }
    }
    CORE::CString::StringVector stopOrder;
    CORE::CString::StringVector startOrder;
    if ( !ComputeOrders( targets, stopOrder, startOrder, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateCoordinator: The targets are refused: " << error );
        return false;
    }

    MT::CScopeMutex lock( m_lock );
    DeleteTargets();
    m_requests.clear();
    m_schedules.clear();
    m_related.clear();
    m_stopOrder = stopOrder;
    m_startOrder = startOrder;

    TEdgeMap dependencyToDependents;
    TEdgeMap dependentToDependencies;
    GUCEF::map< CORE::CString, const CUpdateTargetSettings* > byId;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        byId[ targets[ i ].id ] = &targets[ i ];
        for ( size_t d=0; d<targets[ i ].dependsOn.size(); ++d )
        {
            dependencyToDependents[ targets[ i ].dependsOn[ d ] ].push_back( targets[ i ].id );
            dependentToDependencies[ targets[ i ].id ].push_back( targets[ i ].dependsOn[ d ] );
        }
    }

    // the targets in the start order
    GUCEF::map< CORE::CString, CUpdateTarget* > made;
    for ( size_t i=0; i<startOrder.size(); ++i )
    {
        CUpdateTarget* target = GUCEF_NEW CUpdateTarget( *byId[ startOrder[ i ] ], m_serviceControl, m_probeFactory, m_pulseGenerator );
        target->SetAutoApply( false );
        target->SetSelfUpdateLauncher( m_selfUpdateLauncher );
        target->SetContentUpdateRegistry( m_contentRegistry );
        m_targets.push_back( target );
        made[ startOrder[ i ] ] = target;
    }

    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        const CORE::CString& id = m_targets[ i ]->GetId();
        CORE::CString::StringSet dependents;
        Closure( id, dependencyToDependents, dependents );
        CORE::CString::StringSet dependencies;
        Closure( id, dependentToDependencies, dependencies );

        // the dependents of the target, in the stop order
        CUpdateTarget::TUpdateTargetPtrVector stopList;
        for ( size_t s=0; s<stopOrder.size(); ++s )
            if ( dependents.find( stopOrder[ s ] ) != dependents.end() )
                stopList.push_back( made[ stopOrder[ s ] ] );
        m_targets[ i ]->SetDependents( stopList );

        CORE::CString::StringSet& related = m_related[ id ];
        related.insert( dependents.begin(), dependents.end() );
        related.insert( dependencies.begin(), dependencies.end() );

        const CUpdateTargetSettings& settings = m_targets[ i ]->GetSettings();
        if ( settings.HasSchedule() )
        {
            SScheduleEntry& entry = m_schedules[ id ];
            entry.schedule = CORE::CSchedule( CORE::CCronSchedule( settings.scheduleCron ) );
            entry.info.hasSchedule = true;
            entry.planned = false;
        }
    }

    CORE::CString orderText;
    for ( size_t i=0; i<startOrder.size(); ++i )
        orderText += ( 0 == i ? "" : ", " ) + startOrder[ i ];
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: " << (UInt32) m_targets.size() << " targets, started in the order " << orderText );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::AddTarget( const CUpdateTargetSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    if ( !settings.dependsOn.empty() )
    {
        error = "the target \"" + settings.id + "\" has dependencies: targets with dependencies are set with SetTargets()";
        return false;
    }

    // the set as it would be: the checks of the whole set decide, as they do for SetTargets()
    TUpdateTargetSettingsVector all;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_shutDown )
        {
            error = "the coordinator is shut down";
            return false;
        }
        for ( size_t i=0; i<m_targets.size(); ++i )
            all.push_back( m_targets[ i ]->GetSettings() );
    }
    all.push_back( settings );
    CORE::CString::StringVector stopOrder;
    CORE::CString::StringVector startOrder;
    if ( !ComputeOrders( all, stopOrder, startOrder, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateCoordinator: The target \"" << settings.id << "\" is refused: " << error );
        return false;
    }

    MT::CScopeMutex lock( m_lock );
    if ( m_shutDown )
    {
        error = "the coordinator is shut down";
        return false;
    }
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        if ( m_targets[ i ]->GetId() == settings.id )
        {
            error = "the target \"" + settings.id + "\" is there already";
            return false;
        }
    }
    CUpdateTarget* target = GUCEF_NEW CUpdateTarget( settings, m_serviceControl, m_probeFactory, m_pulseGenerator );
    target->SetAutoApply( false );
    target->SetSelfUpdateLauncher( m_selfUpdateLauncher );
    target->SetContentUpdateRegistry( m_contentRegistry );

    // the targets in the new start order; the others are the same objects
    TTargetVector ordered;
    for ( size_t s=0; s<startOrder.size(); ++s )
    {
        if ( startOrder[ s ] == settings.id )
        {
            ordered.push_back( target );
            continue;
        }
        for ( size_t i=0; i<m_targets.size(); ++i )
        {
            if ( m_targets[ i ]->GetId() == startOrder[ s ] )
            {
                ordered.push_back( m_targets[ i ] );
                break;
            }
        }
    }
    m_targets = ordered;
    m_stopOrder = stopOrder;
    m_startOrder = startOrder;
    m_related[ settings.id ];
    if ( settings.HasSchedule() )
    {
        SScheduleEntry& entry = m_schedules[ settings.id ];
        entry.schedule = CORE::CSchedule( CORE::CCronSchedule( settings.scheduleCron ) );
        entry.info.hasSchedule = true;
        entry.planned = false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: Added the target \"" << settings.id << "\", " << (UInt32) m_targets.size() << " targets now" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RemoveTarget( const CORE::CString& targetId, CORE::CString& error )
{GUCEF_TRACE;

    CUpdateTarget* removed = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        size_t index = m_targets.size();
        for ( size_t i=0; i<m_targets.size(); ++i )
        {
            if ( m_targets[ i ]->GetId() == targetId )
            {
                index = i;
                break;
            }
        }
        if ( index == m_targets.size() )
        {
            error = "there is no target \"" + targetId + "\"";
            return false;
        }
        if ( m_targets[ index ]->IsBusy() || HasRequestFor( targetId ) )
        {
            error = "the target \"" + targetId + "\" runs a job or has a request queued";
            return false;
        }
        TRelationMap::const_iterator related = m_related.find( targetId );
        if ( related != m_related.end() && !(*related).second.empty() )
        {
            error = "other targets depend on the target \"" + targetId + "\" or it on them";
            return false;
        }
        removed = m_targets[ index ];
        m_targets.erase( m_targets.begin() + index );
        m_related.erase( targetId );
        m_schedules.erase( targetId );
        for ( CORE::CString::StringVector::iterator i = m_stopOrder.begin(); i != m_stopOrder.end(); ++i )
        {
            if ( (*i) == targetId )
            {
                m_stopOrder.erase( i );
                break;
            }
        }
        for ( CORE::CString::StringVector::iterator i = m_startOrder.begin(); i != m_startOrder.end(); ++i )
        {
            if ( (*i) == targetId )
            {
                m_startOrder.erase( i );
                break;
            }
        }
    }
    GUCEF_DELETE removed;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::SetApplyLockWaitMs( UInt64 waitMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_applyLockWaitMs = waitMs;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::SetMaxParallelPrepares( UInt32 maxPrepares )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxParallelPrepares = maxPrepares > 0 ? maxPrepares : 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetMaxParallelPrepares( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxParallelPrepares;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::SetMaxParallelScans( UInt32 maxScans )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxParallelScans = maxScans > 0 ? maxScans : 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetMaxParallelScans( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxParallelScans;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetTargetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_targets.size();
}

/*-------------------------------------------------------------------------*/

CUpdateTarget*
CUpdateCoordinator::GetTarget( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_targets.size() ? m_targets[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::SetSelfUpdateLauncher( ISelfUpdateLauncher* launcher )
{GUCEF_TRACE;

    m_selfUpdateLauncher = launcher;
    for ( size_t i=0; i<m_targets.size(); ++i )
        m_targets[ i ]->SetSelfUpdateLauncher( launcher );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::SetContentUpdateRegistry( const PATCHER::CContentUpdateRegistry* registry )
{GUCEF_TRACE;

    m_contentRegistry = registry;
    for ( size_t i=0; i<m_targets.size(); ++i )
        m_targets[ i ]->SetContentUpdateRegistry( registry );
}

/*-------------------------------------------------------------------------*/

CUpdateTarget*
CUpdateCoordinator::FindTarget( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targets.size(); ++i )
        if ( m_targets[ i ]->GetId() == targetId )
            return m_targets[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CUpdateTarget*
CUpdateCoordinator::FindTargetFor( const CORE::CString& product, const CORE::CString& channel ) const
{GUCEF_TRACE;

    CUpdateTarget* anyChannel = GUCEF_NULL;
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        const CUpdateTargetSettings& settings = m_targets[ i ]->GetSettings();
        if ( settings.product != product )
            continue;
        if ( settings.channel == channel )
            return m_targets[ i ];
        if ( settings.channel.IsNULLOrEmpty() && GUCEF_NULL == anyChannel )
            anyChannel = m_targets[ i ];
    }
    return anyChannel;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUpdateCoordinator::GetStopOrder( void ) const
{GUCEF_TRACE;

    return m_stopOrder;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUpdateCoordinator::GetStartOrder( void ) const
{GUCEF_TRACE;

    return m_startOrder;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::AreRelated( const CORE::CString& targetA, const CORE::CString& targetB ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRelationMap::const_iterator i = m_related.find( targetA );
    return i != m_related.end() && (*i).second.find( targetB ) != (*i).second.end();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::QueueRequest( TRequestKind kind, const CORE::CString& targetId, const CORE::CString& tag, bool force, CORE::CString* reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_shutDown )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the coordinator is shut down";
        return false;
    }
    if ( GUCEF_NULL == FindTarget( targetId ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "there is no target \"" + targetId + "\"";
        return false;
    }
    SRequest request;
    request.kind = kind;
    request.targetId = targetId;
    request.tag = tag;
    request.force = force;
    request.number = m_nextRequestNumber++;
    m_requests.push_back( request );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: Queued " << RequestKindToString( kind ) << " of \"" << targetId << "\"" <<
        ( tag.IsNULLOrEmpty() ? CORE::CString::Empty : " for " + tag ) << ( force ? " (forced)" : "" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestCheck( const CORE::CString& targetId, const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return QueueRequest( REQUEST_CHECK, targetId, tag, false, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestPrepare( const CORE::CString& targetId, const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return QueueRequest( REQUEST_PREPARE, targetId, tag, false, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestApply( const CORE::CString& targetId, const CORE::CString& tag, bool force, CORE::CString* reason )
{GUCEF_TRACE;

    return QueueRequest( REQUEST_APPLY, targetId, tag, force, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestUpdate( const CORE::CString& targetId, const CORE::CString& tag, bool force, CORE::CString* reason )
{GUCEF_TRACE;

    return QueueRequest( REQUEST_UPDATE, targetId, tag, force, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestVerify( const CORE::CString& targetId, const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return QueueRequest( REQUEST_VERIFY, targetId, tag, true, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestRepair( const CORE::CString& targetId, const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    return QueueRequest( REQUEST_REPAIR, targetId, tag, true, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::RequestPolicyRun( const CORE::CString& targetId, const CORE::CString& tag, CORE::CString* reason )
{GUCEF_TRACE;

    TRequestKind kind = REQUEST_UPDATE;
    {
        MT::CScopeMutex lock( m_lock );
        CUpdateTarget* target = FindTarget( targetId );
        if ( GUCEF_NULL != target )
        {
            if ( target->IsBusy() || HasRequestFor( targetId ) )
            {
                if ( GUCEF_NULL != reason )
                    *reason = "the target \"" + targetId + "\" is busy or has a request queued";
                return false;
            }
            switch ( target->GetSettings().policy )
            {
                case CUpdateTargetSettings::UPDATEPOLICY_MANUAL: kind = REQUEST_CHECK; break;
                case CUpdateTargetSettings::UPDATEPOLICY_DOWNLOAD_ONLY: kind = REQUEST_PREPARE; break;
                case CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC:
                default: kind = REQUEST_UPDATE; break;
            }
        }
    }
    return QueueRequest( kind, targetId, tag, false, reason );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::CancelRequest( const CORE::CString& targetId, const CORE::CString& tag )
{GUCEF_TRACE;

    bool done = false;
    {
        MT::CScopeMutex lock( m_lock );
        TRequestVector::iterator i = m_requests.begin();
        while ( i != m_requests.end() )
        {
            if ( (*i).targetId == targetId && (*i).tag == tag )
            {
                i = m_requests.erase( i );
                done = true;
            }
            else
                ++i;
        }
    }
    CUpdateTarget* target = FindTarget( targetId );
    if ( GUCEF_NULL != target )
    {
        const CUpdateTarget::SStatus status = target->GetStatus();
        if ( status.busy && status.jobTag == tag && CUpdateTarget::TARGETJOB_APPLY != status.job && CUpdateTarget::TARGETJOB_RECOVER != status.job &&
             CUpdateTarget::TARGETJOB_REPAIR != status.job )
        {
            target->RequestCancellation();
            done = true;
        }
    }
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::HasRequestFor( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_requests.size(); ++i )
        if ( m_requests[ i ].targetId == targetId )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::HasPendingRequest( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return HasRequestFor( targetId );
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetPendingRequestCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_requests.size();
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::Journal( CUpdateTarget& target, SJobEnd& end )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        end.serial = m_nextSerial++;
        m_journal.push_back( end );
        if ( m_journal.size() > MaxJournalEntries )
            m_journal.erase( m_journal.begin(), m_journal.begin() + ( m_journal.size() - MaxJournalEntries ) );

        // an update goes on to its apply once its prepare staged a release, and ends otherwise
        TRequestVector::iterator i = m_requests.begin();
        while ( i != m_requests.end() )
        {
            if ( (*i).targetId == end.targetId && (*i).tag == end.tag && STAGE_PREPARING == (*i).stage )
            {
                if ( CUpdateTarget::TARGETJOB_PREPARE == end.job && end.success && TE::OUTCOME_PREPARED == end.outcome )
                {
                    (*i).stage = STAGE_AWAITING_APPLY;
                    ++i;
                }
                else
                    i = m_requests.erase( i );
            }
            else
                ++i;
        }
    }
    CUpdateTarget::TJobEndData data( end );
    NotifyObserversFromThread( TargetJobEndedEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::PollTargets( UInt64 nowUtcMs )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        CUpdateTarget& target = *m_targets[ i ];
        const UInt64 endedBefore = target.GetStatus().jobsEnded;
        target.Update( nowUtcMs );
        if ( target.GetStatus().jobsEnded != endedBefore )
        {
            SJobEnd end;
            if ( target.GetLastJobEnd( end ) )
                Journal( target, end );
        }
    }

    // diagnostics: an apply never runs while a target related to it runs an apply too
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        const CUpdateTarget::SStatus status = m_targets[ i ]->GetStatus();
        if ( !status.busy || CUpdateTarget::TARGETJOB_APPLY != status.job )
            continue;
        for ( size_t j=i+1; j<m_targets.size(); ++j )
        {
            const CUpdateTarget::SStatus other = m_targets[ j ]->GetStatus();
            if ( other.busy && CUpdateTarget::TARGETJOB_APPLY == other.job && AreRelated( status.id, other.id ) )
            {
                MT::CScopeMutex lock( m_lock );
                ++m_relatedApplyOverlaps;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::EvaluateSchedules( UInt64 nowUtcMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( TScheduleMap::iterator s = m_schedules.begin(); s != m_schedules.end(); ++s )
    {
        const CORE::CString& targetId = (*s).first;
        SScheduleEntry& entry = (*s).second;
        if ( !entry.planned || nowUtcMs < entry.info.lastOccurrenceUtcMs )
        {
            // the first look, or the clock went back before the latest occurrence handled: the occurrences from now on
            // count, the ones before are not runs
            entry.info.nextDueUtcMs = NextOccurrenceAfter( entry.schedule, nowUtcMs );
            entry.info.lastOccurrenceUtcMs = nowUtcMs;
            entry.planned = true;
            continue;
        }
        if ( 0 == entry.info.nextDueUtcMs || nowUtcMs < entry.info.nextDueUtcMs )
            continue;

        // the occurrences in ( last handled, now ] become one run: the latest, the others coalesced into it
        UInt64 latest = entry.info.nextDueUtcMs;
        UInt32 count = 1;
        UInt64 next = NextOccurrenceAfter( entry.schedule, latest );
        while ( 0 != next && next <= nowUtcMs && count < MaxOccurrencesPerEvaluation )
        {
            latest = next;
            ++count;
            next = NextOccurrenceAfter( entry.schedule, latest );
        }
        if ( 0 != next && next <= nowUtcMs )
        {
            // a long gap: the latest occurrence before now
            CORE::CDateTime previous;
            if ( entry.schedule.GetPreviousOccurrence( FromUtcMs( nowUtcMs + 1 ), previous ) && previous.ToUnixEpochBasedTicksInMillisecs() > latest )
                latest = previous.ToUnixEpochBasedTicksInMillisecs();
            ++count;
        }
        entry.info.lastOccurrenceUtcMs = latest;
        entry.info.nextDueUtcMs = NextOccurrenceAfter( entry.schedule, latest > nowUtcMs ? latest : nowUtcMs );
        entry.info.coalesced += count - 1;

        CUpdateTarget* target = FindTarget( targetId );
        if ( GUCEF_NULL == target )
            continue;
        if ( target->IsBusy() || HasRequestFor( targetId ) )
        {
            ++entry.info.skipped;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: The schedule of \"" << targetId << "\" is due but the target is busy: the run is skipped" );
            continue;
        }

        SRequest request;
        switch ( target->GetSettings().policy )
        {
            case CUpdateTargetSettings::UPDATEPOLICY_MANUAL: request.kind = REQUEST_CHECK; break;
            case CUpdateTargetSettings::UPDATEPOLICY_DOWNLOAD_ONLY: request.kind = REQUEST_PREPARE; break;
            case CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC:
            default: request.kind = REQUEST_UPDATE; break;
        }
        request.targetId = targetId;
        request.force = false;
        request.number = m_nextRequestNumber++;
        m_requests.push_back( request );
        ++entry.info.runs;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: The schedule of \"" << targetId << "\" queues a " << RequestKindToString( request.kind ) <<
            ( count > 1 ? " for " + CORE::ToString( count ) + " occurrences, coalesced" : CORE::CString::Empty ) );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::CountRunningScans( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        const CUpdateTarget::SStatus status = m_targets[ i ]->GetStatus();
        if ( status.busy && ( CUpdateTarget::TARGETJOB_VERIFY == status.job || CUpdateTarget::TARGETJOB_REPAIR == status.job ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::CountRunningPrepares( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        const CUpdateTarget::SStatus status = m_targets[ i ]->GetStatus();
        if ( status.busy && CUpdateTarget::TARGETJOB_PREPARE == status.job )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::IsRelatedBusy( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    TRelationMap::const_iterator r = m_related.find( targetId );
    if ( r == m_related.end() )
        return false;
    for ( CORE::CString::StringSet::const_iterator i = (*r).second.begin(); i != (*r).second.end(); ++i )
    {
        const CUpdateTarget* other = FindTarget( (*i) );
        if ( GUCEF_NULL != other && other->IsBusy() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::StartRequests( UInt64 nowUtcMs )
{GUCEF_TRACE;

    // the requests that could not start end with a job end that says why; they are journaled once the lock is let go
    GUCEF::vector< SJobEnd > failedStarts;
    {
    MT::CScopeMutex lock( m_lock );
    UInt32 runningPrepares = CountRunningPrepares();
    UInt32 runningScans = CountRunningScans();
    TRequestVector::iterator i = m_requests.begin();
    while ( i != m_requests.end() )
    {
        SRequest& request = (*i);
        if ( STAGE_PREPARING == request.stage )
        {
            ++i;
            continue;
        }
        CUpdateTarget* target = FindTarget( request.targetId );
        if ( GUCEF_NULL == target )
        {
            i = m_requests.erase( i );
            continue;
        }
        if ( target->IsBusy() )
        {
            ++i;
            continue;
        }

        const bool wantsPrepare = REQUEST_PREPARE == request.kind || ( REQUEST_UPDATE == request.kind && STAGE_QUEUED == request.stage );
        const bool wantsApply = REQUEST_APPLY == request.kind || ( REQUEST_UPDATE == request.kind && STAGE_AWAITING_APPLY == request.stage );
        bool started = false;
        bool drop = false;
        CORE::CString reason;
        const bool wantsScan = REQUEST_VERIFY == request.kind || REQUEST_REPAIR == request.kind;
        if ( REQUEST_CHECK == request.kind )
        {
            started = target->CheckAsync( request.tag, &reason );
            drop = true;
        }
        else
        if ( wantsScan )
        {
            if ( runningScans >= m_maxParallelScans )
            {
                ++i;
                continue;
            }
            const bool repair = REQUEST_REPAIR == request.kind;
            // a repair stops and starts the target and its dependents as an apply does: never beside a related target
            if ( repair && IsRelatedBusy( request.targetId ) )
            {
                ++i;
                continue;
            }
            started = repair ? target->RepairAsync( request.tag, &reason ) : target->VerifyAsync( request.tag, &reason );
            drop = true;
            if ( started )
            {
                ++runningScans;
            }
            else
            if ( repair && target->IsApplyHeldBackByLock() )
            {
                // an install script has the install: waited for within the time the owner gave, as for an apply
                if ( 0 == request.heldBackSinceUtcMs )
                    request.heldBackSinceUtcMs = nowUtcMs;
                if ( nowUtcMs - request.heldBackSinceUtcMs < m_applyLockWaitMs )
                {
                    ++i;
                    continue;
                }
            }
        }
        else
        if ( wantsPrepare )
        {
            if ( runningPrepares >= m_maxParallelPrepares )
            {
                ++i;
                continue;
            }
            started = target->PrepareAsync( request.tag, &reason );
            if ( started )
            {
                ++runningPrepares;
                if ( runningPrepares > m_peakParallelPrepares )
                    m_peakParallelPrepares = runningPrepares;
            }
            if ( REQUEST_UPDATE == request.kind && started )
                request.stage = STAGE_PREPARING;
            else
                drop = true;
        }
        else
        if ( wantsApply )
        {
            if ( !request.force && !target->IsApplyAllowedNow( nowUtcMs ) )
            {
                // the policy or the maintenance window does not allow it yet: it waits
                ++i;
                continue;
            }
            if ( IsRelatedBusy( request.targetId ) )
            {
                // a target it depends on, or one that depends on it, is busy: never two related applies at once
                ++i;
                continue;
            }
            started = target->ApplyAsync( request.tag, &reason );
            drop = true;
            // an install script has the install: a resident service waits for it, within the time it is given
            if ( !started && target->IsApplyHeldBackByLock() )
            {
                if ( 0 == request.heldBackSinceUtcMs )
                    request.heldBackSinceUtcMs = nowUtcMs;
                if ( nowUtcMs - request.heldBackSinceUtcMs < m_applyLockWaitMs )
                {
                    ++i;
                    continue;
                }
            }
        }
        else
        {
            drop = true;
        }

        if ( !started )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: The " << RequestKindToString( request.kind ) << " of \"" << request.targetId << "\" did not start: " << reason );
            if ( drop )
            {
                SJobEnd end;
                end.targetId = request.targetId;
                end.job = wantsApply ? CUpdateTarget::TARGETJOB_APPLY : ( wantsPrepare ? CUpdateTarget::TARGETJOB_PREPARE :
                          ( REQUEST_REPAIR == request.kind ? CUpdateTarget::TARGETJOB_REPAIR : ( REQUEST_VERIFY == request.kind ? CUpdateTarget::TARGETJOB_VERIFY : CUpdateTarget::TARGETJOB_CHECK ) ) );
                end.tag = request.tag;
                end.success = false;
                end.error = reason;
                end.installedSequence = target->GetStatus().installedSequence;
                end.state = target->GetState();
                failedStarts.push_back( end );
            }
        }
        if ( drop )
            i = m_requests.erase( i );
        else
            ++i;
    }
    }

    for ( size_t f=0; f<failedStarts.size(); ++f )
    {
        CUpdateTarget* target = FindTarget( failedStarts[ f ].targetId );
        if ( GUCEF_NULL != target )
            Journal( *target, failedStarts[ f ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::Recover( CORE::CString::StringVector* errors )
{GUCEF_TRACE;

    bool allRecovered = true;
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        CUpdateTarget& target = *m_targets[ i ];
        CORE::CString reason;
        if ( !target.Recover( &reason ) )
        {
            allRecovered = false;
            if ( GUCEF_NULL != errors )
                errors->push_back( "\"" + target.GetId() + "\": " + reason );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateCoordinator: The target \"" << target.GetId() << "\" could not be recovered: " << reason );
        }
        SJobEnd end;
        if ( target.GetLastJobEnd( end ) && CUpdateTarget::TARGETJOB_RECOVER == end.job )
            Journal( target, end );
    }
    return allRecovered;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::Update( UInt64 nowUtcMs )
{GUCEF_TRACE;

    PollTargets( nowUtcMs );
    if ( IsShutDown() )
        return;
    EvaluateSchedules( nowUtcMs );
    StartRequests( nowUtcMs );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::Shutdown( UInt32 applyWaitMs )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_shutDown )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: Shutting down" );
        m_shutDown = true;
        m_requests.clear();
    }

    // what can stop at once stops: checks and prepares; an apply may finish within the wait
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        const CUpdateTarget::SStatus status = m_targets[ i ]->GetStatus();
        if ( status.busy && CUpdateTarget::TARGETJOB_APPLY != status.job && CUpdateTarget::TARGETJOB_RECOVER != status.job &&
             CUpdateTarget::TARGETJOB_REPAIR != status.job )
            m_targets[ i ]->RequestCancellation();
    }

    const UInt64 start = MonotonicNowMs();
    bool appliesCancelled = false;
    for ( ;; )
    {
        bool anyBusy = false;
        for ( size_t i=0; i<m_targets.size(); ++i )
        {
            if ( m_targets[ i ]->IsBusy() )
            {
                anyBusy = true;
                m_targets[ i ]->AwaitJob( 20 );
            }
        }
        PollTargets( NowUtcMs() );
        if ( !anyBusy )
            break;
        if ( !appliesCancelled && MonotonicNowMs() - start >= applyWaitMs )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinator: An apply did not end within " << applyWaitMs << " ms of the shutdown: it is cancelled and rolled back" );
            for ( size_t i=0; i<m_targets.size(); ++i )
                m_targets[ i ]->RequestCancellation();
            appliesCancelled = true;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::IsShutDown( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_shutDown;
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::GetStatus( TStatusVector& status ) const
{GUCEF_TRACE;

    status.clear();
    for ( size_t i=0; i<m_targets.size(); ++i )
        status.push_back( m_targets[ i ]->GetStatus() );
}

/*-------------------------------------------------------------------------*/

void
CUpdateCoordinator::GetFleetTargets( TFleetNodeTargetVector& targets ) const
{GUCEF_TRACE;

    targets.clear();
    for ( size_t i=0; i<m_targets.size(); ++i )
        targets.push_back( m_targets[ i ]->GetFleetTarget() );
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetJobEndsSince( UInt64 serial, TJobEndVector& ends ) const
{GUCEF_TRACE;

    ends.clear();
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_journal.size(); ++i )
        if ( m_journal[ i ].serial > serial )
            ends.push_back( m_journal[ i ] );
    return (UInt32) ends.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CUpdateCoordinator::GetLastJobEndSerial( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_nextSerial - 1;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateCoordinator::GetScheduleInfo( const CORE::CString& targetId, SScheduleInfo& info ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TScheduleMap::const_iterator i = m_schedules.find( targetId );
    if ( i == m_schedules.end() )
    {
        info = SScheduleInfo();
        return GUCEF_NULL != FindTarget( targetId );
    }
    info = (*i).second.info;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetRunningPrepareCount( void ) const
{GUCEF_TRACE;

    return CountRunningPrepares();
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetPeakParallelPrepares( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_peakParallelPrepares;
}

/*-------------------------------------------------------------------------*/

UInt32
CUpdateCoordinator::GetRelatedApplyOverlapCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_relatedApplyOverlaps;
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateCoordinator::RequestKindToString( TRequestKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case REQUEST_CHECK: return "check";
        case REQUEST_PREPARE: return "prepare";
        case REQUEST_APPLY: return "apply";
        case REQUEST_UPDATE: return "update";
        case REQUEST_VERIFY: return "verify";
        case REQUEST_REPAIR: return "repair";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateCoordinator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateCoordinator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
