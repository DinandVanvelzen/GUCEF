/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CIJOBWORKITEMSINK_H
#include "gucefCORE_CIJobWorkItemSink.h"
#define GUCEF_CORE_CIJOBWORKITEMSINK_H
#endif /* GUCEF_CORE_CIJOBWORKITEMSINK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefCORE_CZonedCronWorkSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CZonedCronWorkSource::ClassTypeName = "GUCEF::CORE::CZonedCronWorkSource";
const CString CZonedCronWorkSource::DefaultKeyPrefix = "cron";

/** A refused dispatch (an unknown lane, a key the scheduler still holds) is tried again after this, never at every cycle */
static const Int64 RefusedDispatchRetryMs = 5000;

/** The most local minutes looked at to find one occurrence on the UTC time line: more only for a schedule that never lands after a time */
static const UInt32 MaxCandidateSteps = 4096;

/** A local time that occurs twice does so within this many seconds of the instant that is inside the repeated period */
static const Int64 AmbiguousWindowSeconds = 7200;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Int64
FloorDiv( Int64 value, Int64 divisor )
{GUCEF_TRACE;

    Int64 quotient = value / divisor;
    if ( ( value % divisor ) != 0 && ( ( value < 0 ) != ( divisor < 0 ) ) )
        --quotient;
    return quotient;
}

/*-------------------------------------------------------------------------*/

/** The wall clock reading of 'localSeconds' (seconds since 1970-01-01T00:00:00 of the local calendar), without an offset */
static void
LocalSecondsToDateTime( Int64 localSeconds, CDateTime& dateTime )
{GUCEF_TRACE;

    const Int64 days = FloorDiv( localSeconds, 86400 );
    const Int64 secondOfDay = localSeconds - days * 86400;
    Int64 year = 0;
    Int32 month = 0;
    Int32 day = 0;
    CTimeZoneRules::CivilFromDays( days, year, month, day );
    dateTime.Set( (Int16) year, (UInt8) month, (UInt8) day, (Int8) ( secondOfDay / 3600 ), (Int8) ( ( secondOfDay % 3600 ) / 60 ), (Int8) ( secondOfDay % 60 ), 0, 0 );
}

/*-------------------------------------------------------------------------*/

static Int64
DateTimeToLocalSeconds( const CDateTime& dateTime )
{GUCEF_TRACE;

    return CTimeZoneRules::DaysFromCivil( dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay() ) * 86400 +
           (Int64) dateTime.GetHours() * 3600 + (Int64) dateTime.GetMinutes() * 60 + (Int64) dateTime.GetSeconds();
}

/*-------------------------------------------------------------------------*/

/** Why the rules cannot answer for the zone at the time: the rules refuse a time that has a year they do not cover within a day of it */
static CString
RulesRefusal( const CTimeZoneRules& rules, const CString& zoneName, Int64 seconds )
{GUCEF_TRACE;

    if ( !rules.HasZone( zoneName ) )
        return "the time zone rules have no zone " + zoneName;

    static const Int64 offsets[ 3 ] = { 0, 86400, -86400 };
    Int64 year = 0;
    for ( UInt32 i=0; i<3; ++i )
    {
        Int32 month = 0;
        Int32 day = 0;
        CTimeZoneRules::CivilFromDays( FloorDiv( seconds + offsets[ i ], 86400 ), year, month, day );
        if ( !rules.IsYearKnown( zoneName, (Int32) year ) )
            break;
    }
    return "the rules of the time zone " + zoneName + " do not cover the year " + Int64ToString( year );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CZonedCronWorkSource::CZonedCronWorkSource( void )
    : CIJobWorkSource()
    , m_lock()
    , m_cron()
    , m_zoneName()
    , m_rules()
    , m_hasSchedule( false )
    , m_itemTemplate()
    , m_missedRunPolicy( JOBMISSEDRUNPOLICY_RUN_ONCE )
    , m_maxCatchUpRuns( 3 )
    , m_maxLatenessMs( 0 )
    , m_started( false )
    , m_startUtcSeconds( 0 )
    , m_hasLastHandled( false )
    , m_lastHandledUtcSeconds( 0 )
    , m_handledScheduleKey()
    , m_nextKnown( false )
    , m_nextDueUtcSeconds( 0 )
    , m_wakeUtcMs( 0 )
    , m_wakeKnown( false )
    , m_retryAtUtcMs( 0 )
    , m_refusedUtcSeconds( 0 )
    , m_available( true )
    , m_unavailableReason()
    , m_occurrences()
    , m_plan()
    , m_scheduler()
    , m_jobId()
    , m_evaluations( 0 )
    , m_dispatchedTotal( 0 )
    , m_skippedTotal( 0 )
    , m_refusedTotal( 0 )
    , m_finishedTotal( 0 )
{GUCEF_TRACE;

    m_occurrences.reserve( 8 );
    m_plan.reserve( 8 );
}

/*-------------------------------------------------------------------------*/

CZonedCronWorkSource::~CZonedCronWorkSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::SetRules( const CTimeZoneRules& rules )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_rules = rules;
        Invalidate();
    }
    Wake();
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::SetSchedule( const CString& cronExpression, const CString& zoneName, CString& error )
{GUCEF_TRACE;

    CCronSchedule schedule;
    if ( !schedule.FromCronString( cronExpression ) )
    {
        error = "the cron expression is not valid: " + cronExpression;
        return false;
    }
    return SetSchedule( schedule, zoneName, error );
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::SetSchedule( const CCronSchedule& schedule, const CString& zoneName, CString& error )
{GUCEF_TRACE;

    if ( !schedule.IsValid() )
    {
        error = "the cron schedule has no occurrence";
        return false;
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_cron = schedule;
        m_zoneName = zoneName;
        m_hasSchedule = true;
        Invalidate();
    }
    Wake();
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CZonedCronWorkSource::GetCronExpression( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_hasSchedule ? m_cron.ToCronString() : CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CZonedCronWorkSource::GetZoneName( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_zoneName;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::SetWorkItemTemplate( const SJobWorkItem& item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_itemTemplate = item;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::SetMissedRunPolicy( TJobMissedRunPolicy policy, UInt32 maxCatchUpRuns, UInt64 maxLatenessMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_missedRunPolicy = policy;
    m_maxCatchUpRuns = maxCatchUpRuns;
    m_maxLatenessMs = maxLatenessMs;
    Invalidate();
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::IsAvailable( CString& reason ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    reason = m_available ? CString::Empty : m_unavailableReason;
    return m_available;
}

/*-------------------------------------------------------------------------*/

Int64
CZonedCronWorkSource::GetNextDueUtcMs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_nextKnown ? m_nextDueUtcSeconds * 1000 : 0;
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::GetLastHandledUtcMs( Int64& utcMs ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    utcMs = m_lastHandledUtcSeconds * 1000;
    return m_hasLastHandled;
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::Attach( const JobSchedulerPtr& scheduler, const CJobDefinition& job, CString& error )
{GUCEF_TRACE;

    if ( scheduler.IsNULL() )
    {
        error = "no scheduler";
        return false;
    }
    if ( JOBTRIGGER_WORK_SOURCE != job.GetTrigger().GetKind() )
    {
        error = "the job of a zoned cron source has the trigger WORK_SOURCE";
        return false;
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_scheduler = scheduler;
        m_jobId = job.GetId();
    }
    JobSchedulerPtr target = scheduler;
    if ( target->AddWorkSourceJob( job, this, error ) )
        return true;
    MT::CScopeMutex lock( m_lock );
    m_scheduler.Unlink();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::Detach( void )
{GUCEF_TRACE;

    JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        scheduler = m_scheduler;
        m_scheduler.Unlink();
    }
    scheduler.Unlink();
}

/*-------------------------------------------------------------------------*/

CString
CZonedCronWorkSource::GetJobId( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_jobId;
}

/*-------------------------------------------------------------------------*/

CString
CZonedCronWorkSource::ScheduleKey( void ) const
{GUCEF_TRACE;

    return m_cron.ToCronString() + "|" + m_zoneName;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::SetUnavailable( const CString& reason )
{GUCEF_TRACE;

    if ( m_available || m_unavailableReason != reason )
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ZonedCronWorkSource: unavailable: " << reason );
    m_available = false;
    m_unavailableReason = reason;
    m_nextKnown = false;
    m_wakeKnown = false;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::Invalidate( void )
{GUCEF_TRACE;

    m_nextKnown = false;
    m_wakeKnown = false;
    m_retryAtUtcMs = 0;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::Wake( void )
{GUCEF_TRACE;

    JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        scheduler = m_scheduler;
    }
    if ( !scheduler.IsNULL() )
        scheduler->RequestDispatch();
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::UtcToLocalSeconds( Int64 utcSeconds, Int64& localSeconds, CString& reason ) const
{GUCEF_TRACE;

    if ( m_zoneName.IsNULLOrEmpty() )
    {
        localSeconds = utcSeconds;
        return true;
    }
    Int32 offsetMinutes = 0;
    if ( !m_rules.GetOffsetAtInstant( m_zoneName, utcSeconds, offsetMinutes ) )
    {
        reason = RulesRefusal( m_rules, m_zoneName, utcSeconds );
        return false;
    }
    localSeconds = utcSeconds + (Int64) offsetMinutes * 60;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::LocalToUtcSeconds( Int64 localSeconds, Int64& utcSeconds, CString& reason ) const
{GUCEF_TRACE;

    if ( m_zoneName.IsNULLOrEmpty() )
    {
        utcSeconds = localSeconds;
        return true;
    }

    // a local time that occurs twice is read as its first occurrence
    CTimeZoneRules::TLocalTimeKind kind = CTimeZoneRules::LOCALTIME_UNIQUE;
    Int64 forwardSeconds = 0;
    if ( !m_rules.LocalToUtc( m_zoneName, localSeconds, CTimeZoneRules::AMBIGUOUSTIME_EARLIER, CTimeZoneRules::NONEXISTENTTIME_SHIFT_FORWARD, forwardSeconds, &kind ) )
    {
        reason = RulesRefusal( m_rules, m_zoneName, localSeconds );
        return false;
    }
    if ( CTimeZoneRules::LOCALTIME_NONEXISTENT != kind )
    {
        utcSeconds = forwardSeconds;
        return true;
    }

    // a local time that does not occur runs at the first valid minute after the gap: the instant of the transition. The local time read
    // with the offset from before the transition lies at or after it, read with the offset from after the transition it lies before it
    Int64 backwardSeconds = 0;
    Int32 offsetAfter = 0;
    if ( !m_rules.LocalToUtc( m_zoneName, localSeconds, CTimeZoneRules::AMBIGUOUSTIME_EARLIER, CTimeZoneRules::NONEXISTENTTIME_SHIFT_BACKWARD, backwardSeconds, GUCEF_NULL ) ||
         !m_rules.GetOffsetAtInstant( m_zoneName, forwardSeconds, offsetAfter ) )
    {
        reason = RulesRefusal( m_rules, m_zoneName, localSeconds );
        return false;
    }
    Int64 low = backwardSeconds;
    Int64 high = forwardSeconds;
    while ( high - low > 1 )
    {
        const Int64 middle = low + ( high - low ) / 2;
        Int32 middleOffset = 0;
        if ( !m_rules.GetOffsetAtInstant( m_zoneName, middle, middleOffset ) )
        {
            reason = RulesRefusal( m_rules, m_zoneName, middle );
            return false;
        }
        if ( middleOffset == offsetAfter )
            high = middle;
        else
            low = middle;
    }
    utcSeconds = high;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::FindNext( Int64 afterUtcSeconds, Int64& nextUtcSeconds, bool& found, CString& reason ) const
{GUCEF_TRACE;

    found = false;
    nextUtcSeconds = 0;

    Int64 localAfter = 0;
    if ( !UtcToLocalSeconds( afterUtcSeconds, localAfter, reason ) )
        return false;

    // the local minutes of the schedule come in order, and their instants never go back: the first one that lies after
    // 'afterUtcSeconds' is the next. One that lies at or before it (the repeated hour when the clocks went back) is passed
    CDateTime from;
    LocalSecondsToDateTime( localAfter, from );
    for ( UInt32 step=0; step<MaxCandidateSteps; ++step )
    {
        CDateTime candidate;
        if ( !m_cron.GetNextOccurrence( from, candidate ) )
            return true;

        Int64 candidateUtc = 0;
        if ( !LocalToUtcSeconds( DateTimeToLocalSeconds( candidate ), candidateUtc, reason ) )
            return false;
        if ( candidateUtc > afterUtcSeconds )
        {
            nextUtcSeconds = candidateUtc;
            found = true;
            return true;
        }
        from = candidate;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::FindLatest( Int64 nowUtcSeconds, Int64 afterUtcSeconds, UInt32 maxCount, TInstantVector& latestFirst, CString& reason ) const
{GUCEF_TRACE;

    latestFirst.clear();

    Int64 localNow = 0;
    if ( !UtcToLocalSeconds( nowUtcSeconds, localNow, reason ) )
        return false;

    // while the clocks have gone back and the repeated period runs, the local times later than now that lie in it
    // occurred before now (their first occurrence)
    Int64 upperLocal = localNow;
    if ( !m_zoneName.IsNULLOrEmpty() )
    {
        CTimeZoneRules::TLocalTimeKind kind = CTimeZoneRules::LOCALTIME_UNIQUE;
        if ( !m_rules.GetLocalTimeKind( m_zoneName, localNow, kind ) )
        {
            reason = RulesRefusal( m_rules, m_zoneName, localNow );
            return false;
        }
        if ( CTimeZoneRules::LOCALTIME_AMBIGUOUS == kind )
            upperLocal += AmbiguousWindowSeconds;
    }

    CDateTime from;
    LocalSecondsToDateTime( upperLocal + 60, from );
    for ( UInt32 step=0; step<MaxCandidateSteps && latestFirst.size() < (size_t) maxCount; ++step )
    {
        CDateTime candidate;
        if ( !m_cron.GetPreviousOccurrence( from, candidate ) )
            break;
        from = candidate;

        Int64 candidateUtc = 0;
        CString candidateReason;
        if ( !LocalToUtcSeconds( DateTimeToLocalSeconds( candidate ), candidateUtc, candidateReason ) )
        {
            // an occurrence in the past that the rules cannot place: what was found stands, else it is the answer
            if ( latestFirst.empty() )
                reason = candidateReason;
            return !latestFirst.empty();
        }
        if ( candidateUtc > nowUtcSeconds )
            continue;
        if ( candidateUtc <= afterUtcSeconds )
            break;
        if ( !latestFirst.empty() && latestFirst.back() == candidateUtc )
            continue;           // several local times that do not occur share the instant of the transition
        latestFirst.push_back( candidateUtc );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::Evaluate( Int64 nowUtcMs, UInt64 nowMonotonicMs, CIJobWorkItemSink& dispatch, Int64& nextWakeUtcMs )
{GUCEF_TRACE;

    nextWakeUtcMs = 0;
    const Int64 nowSeconds = FloorDiv( nowUtcMs, 1000 );

    TJobWorkItemVector items;
    Int64 latestUtcSeconds = 0;
    UInt64 skipped = 0;
    bool skippedAtLeast = false;
    {
        MT::CScopeMutex lock( m_lock );
        ++m_evaluations;

        if ( !m_hasSchedule )
        {
            SetUnavailable( "no schedule is set" );
            return;
        }

        // nothing is due before the instant of the last evaluation's answer: no calculation, no allocation
        if ( m_available && m_wakeKnown && ( 0 == m_wakeUtcMs || nowUtcMs < m_wakeUtcMs ) )
        {
            nextWakeUtcMs = m_wakeUtcMs;
            return;
        }

        if ( !m_started )
        {
            m_started = true;
            m_startUtcSeconds = nowSeconds;
        }

        // the occurrences of a schedule or zone other than the one that handled the last ones are not caught up
        const CString scheduleKey = ScheduleKey();
        if ( !m_hasLastHandled || m_handledScheduleKey != scheduleKey )
        {
            if ( !m_hasLastHandled || m_lastHandledUtcSeconds < nowSeconds - 1 )
                m_lastHandledUtcSeconds = nowSeconds - 1;
            m_hasLastHandled = true;
            m_handledScheduleKey = scheduleKey;
            m_nextKnown = false;
        }

        CString reason;
        if ( !m_nextKnown )
        {
            bool found = false;
            Int64 next = 0;
            if ( !FindNext( m_lastHandledUtcSeconds, next, found, reason ) )
            {
                SetUnavailable( reason );
                return;
            }
            m_nextKnown = true;
            m_nextDueUtcSeconds = found ? next : 0;
        }
        if ( !m_available )
            GUCEF_LOG( LOGLEVEL_NORMAL, "ZonedCronWorkSource: available again" );
        m_available = true;
        m_unavailableReason = CString::Empty;

        if ( 0 == m_nextDueUtcSeconds || nowUtcMs < m_nextDueUtcSeconds * 1000 )
        {
            m_wakeUtcMs = m_nextDueUtcSeconds * 1000;
            m_wakeKnown = true;
            nextWakeUtcMs = m_wakeUtcMs;
            return;
        }

        // something is due: the latest occurrences up to now, as far as the missed run policy wants them
        const UInt32 want = JOBMISSEDRUNPOLICY_RUN_EACH == m_missedRunPolicy ? m_maxCatchUpRuns + 1 : 1;
        if ( !FindLatest( nowSeconds, m_lastHandledUtcSeconds, want + 1, m_occurrences, reason ) )
        {
            SetUnavailable( reason );
            return;
        }
        if ( m_occurrences.empty() )
        {
            // the schedule moved on without an occurrence in ( last handled, now ]: continue after the due instant
            m_lastHandledUtcSeconds = m_nextDueUtcSeconds;
            m_nextKnown = false;
            m_wakeKnown = false;
            return;
        }

        latestUtcSeconds = m_occurrences[ 0 ];
        const UInt32 have = (UInt32) m_occurrences.size() > want ? want : (UInt32) m_occurrences.size();
        const bool more = (UInt32) m_occurrences.size() > want;
        const bool latestOnTime = latestUtcSeconds >= m_startUtcSeconds &&
                                  ( 0 == m_maxLatenessMs || (UInt64) ( nowUtcMs - latestUtcSeconds * 1000 ) <= m_maxLatenessMs );

        m_plan.clear();
        switch ( m_missedRunPolicy )
        {
            case JOBMISSEDRUNPOLICY_SKIP:
            {
                if ( latestOnTime )
                    m_plan.push_back( latestUtcSeconds );
                break;
            }
            case JOBMISSEDRUNPOLICY_RUN_EACH:
            {
                const UInt32 firstMissed = latestOnTime ? 1 : 0;
                const UInt32 missedAvailable = have - firstMissed;
                const UInt32 catchUps = missedAvailable < m_maxCatchUpRuns ? missedAvailable : m_maxCatchUpRuns;
                for ( UInt32 i=catchUps; i>0; --i )
                    m_plan.push_back( m_occurrences[ firstMissed + i - 1 ] );
                if ( latestOnTime )
                    m_plan.push_back( latestUtcSeconds );
                break;
            }
            case JOBMISSEDRUNPOLICY_RUN_ONCE:
            default:
            {
                m_plan.push_back( latestUtcSeconds );
                break;
            }
        }

        skipped = (UInt64) have + ( more ? 1 : 0 ) - (UInt64) m_plan.size();
        skippedAtLeast = more;
        const CString& prefix = m_itemTemplate.key.IsNULLOrEmpty() ? DefaultKeyPrefix : m_itemTemplate.key;
        items.reserve( m_plan.size() );
        for ( size_t i=0; i<m_plan.size(); ++i )
        {
            items.push_back( m_itemTemplate );
            items.back().key = prefix + "@" + Int64ToString( m_plan[ i ] );
        }
    }

    // the scheduler is called without the lock of the source
    size_t dispatched = 0;
    while ( dispatched < items.size() && dispatch.Dispatch( items[ dispatched ] ) )
        ++dispatched;

    MT::CScopeMutex lock( m_lock );
    m_dispatchedTotal += dispatched;

    if ( dispatched < items.size() )
    {
        // the occurrences that were handled stay handled; the others are tried again after a pause
        if ( dispatched > 0 && m_lastHandledUtcSeconds < m_plan[ dispatched - 1 ] )
            m_lastHandledUtcSeconds = m_plan[ dispatched - 1 ];
        ++m_refusedTotal;
        if ( m_refusedUtcSeconds != m_plan[ dispatched ] )
        {
            m_refusedUtcSeconds = m_plan[ dispatched ];
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ZonedCronWorkSource: the scheduler refused the item " << items[ dispatched ].key << ", it is tried again" );
        }
        m_retryAtUtcMs = nowUtcMs + RefusedDispatchRetryMs;
        m_nextKnown = false;
        m_wakeUtcMs = m_retryAtUtcMs;
        m_wakeKnown = true;
        nextWakeUtcMs = m_wakeUtcMs;
        return;
    }

    if ( skipped > 0 )
    {
        m_skippedTotal += skipped;
        GUCEF_LOG( LOGLEVEL_NORMAL, "ZonedCronWorkSource: " << ( skippedAtLeast ? "at least " : "" ) << skipped << " missed occurrences were not run, by the missed run policy" );
    }
    if ( m_lastHandledUtcSeconds < latestUtcSeconds )
        m_lastHandledUtcSeconds = latestUtcSeconds;
    m_retryAtUtcMs = 0;

    CString reason;
    bool found = false;
    Int64 next = 0;
    if ( !FindNext( m_lastHandledUtcSeconds > nowSeconds ? m_lastHandledUtcSeconds : nowSeconds, next, found, reason ) )
    {
        SetUnavailable( reason );
        return;
    }
    m_nextKnown = true;
    m_nextDueUtcSeconds = found ? next : 0;
    m_wakeUtcMs = m_nextDueUtcSeconds * 1000;
    m_wakeKnown = true;
    nextWakeUtcMs = m_wakeUtcMs;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::OnItemFinished( const SJobWorkItem& item, const SJobRunRecord& run, Int64 nowUtcMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_finishedTotal;
}

/*-------------------------------------------------------------------------*/

void
CZonedCronWorkSource::GetStatus( CDataNode& status, Int64 nowUtcMs, bool includeQueue ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    status.SetNodeType( GUCEF_DATATYPE_OBJECT );
    status.SetAttribute( "kind", "zonedCron" );
    status.SetAttribute( "cron", m_hasSchedule ? m_cron.ToCronString() : CString::Empty );
    status.SetAttribute( "zone", m_zoneName );
    status.SetAttribute( "available", m_available );
    status.SetAttribute( "unavailableReason", m_available ? CString::Empty : m_unavailableReason );
    status.SetAttribute( "lastHandledUtcMs", m_hasLastHandled ? m_lastHandledUtcSeconds * 1000 : (Int64) 0 );
    status.SetAttribute( "nextDueUtcMs", m_nextKnown ? m_nextDueUtcSeconds * 1000 : (Int64) 0 );
    status.SetAttribute( "dispatchedTotal", m_dispatchedTotal );
    status.SetAttribute( "skippedTotal", m_skippedTotal );
    status.SetAttribute( "refusedTotal", m_refusedTotal );
    status.SetAttribute( "finishedTotal", m_finishedTotal );
    status.SetAttribute( "evaluations", m_evaluations );
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::SaveState( CDataNode& state ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    state.Clear();
    state.SetName( "zonedCron" );
    state.SetNodeType( GUCEF_DATATYPE_OBJECT );
    state.SetAttribute( "version", StateVersion );
    if ( m_hasLastHandled )
    {
        state.SetAttribute( "schedule", m_handledScheduleKey );
        state.SetAttribute( "lastHandledUtcMs", m_lastHandledUtcSeconds * 1000 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZonedCronWorkSource::LoadState( const CDataNode& state, CString& error )
{GUCEF_TRACE;

    const UInt32 version = state.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( version > StateVersion )
    {
        error = "the kept state is of version " + ToString( version ) + ", this source reads up to " + ToString( StateVersion );
        return false;
    }
    if ( GUCEF_NULL == state.GetAttribute( "lastHandledUtcMs" ) )
        return true;

    const Int64 lastHandledUtcMs = state.GetAttributeValueOrChildValueByName( "lastHandledUtcMs" ).AsInt64( -1, true );
    if ( lastHandledUtcMs < 0 )
    {
        error = "the kept last handled occurrence is not a time";
        return false;
    }

    MT::CScopeMutex lock( m_lock );
    m_hasLastHandled = true;
    m_lastHandledUtcSeconds = FloorDiv( lastHandledUtcMs, 1000 );
    m_handledScheduleKey = state.GetAttributeValueOrChildValueByName( "schedule" ).AsString( CString::Empty, true );
    Invalidate();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
