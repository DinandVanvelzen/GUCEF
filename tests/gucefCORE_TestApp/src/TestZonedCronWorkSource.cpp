/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#include <string.h>

#include "gucefMT_dvmtoswrap.h"
#include "CDynamicBuffer.h"
#include "CDynamicBufferAccess.h"
#include "dvcppstringutils.h"
#include "gucefCORE_CCoreGlobal.h"
#include "gucefCORE_CCronSchedule.h"
#include "gucefCORE_CIJobWorkItemSink.h"
#include "gucefCORE_CTimeZoneRules.h"
#include "gucefCORE_CZonedCronWorkSource.h"
#include "gucef_test_framework.h"
#include "TestJobSchedulerSupport.h"
#include "TestJsonDataNodeFidelity.h"
#ifndef GUCEF_CORE_CDATE_H
#include "gucefCORE_CDate.h"
#define GUCEF_CORE_CDATE_H
#endif /* GUCEF_CORE_CDATE_H ? */

#include "TestZonedCronWorkSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace CORETEST;

typedef CORE::CJobSchedulerTestAccess TAccess;
typedef GUCEF::vector< Int64 > TInstantVector;

namespace {

const char* NewYork = "America/New_York";

/*-------------------------------------------------------------------------*/

/** A UTC instant in seconds */
Int64
Utc( Int32 year, Int32 month, Int32 day, Int32 hour = 0, Int32 minute = 0, Int32 second = 0 )
{
    return CORE::CDate::CivilDateToDaysSinceUnixEpoch( year, month, day ) * 86400 + (Int64) hour * 3600 + (Int64) minute * 60 + second;
}

/*-------------------------------------------------------------------------*/

Int64
UtcMs( Int32 year, Int32 month, Int32 day, Int32 hour = 0, Int32 minute = 0, Int32 second = 0 )
{
    return Utc( year, month, day, hour, minute, second ) * 1000;
}

/*-------------------------------------------------------------------------*/

/**
 *  The rules of the tests, written here: the United States rule of 2007 on and three zones that use it for the years up to 'lastYear'.
 *  The zone UTC has no daylight saving
 */
CORE::CString
RulesDocument( Int32 lastYear )
{
    const CORE::CString last = CORE::Int64ToString( lastYear );
    return "{ \"rules\": [ { \"name\": \"US\", \"periods\": [ "
           "{ \"fromYear\": 2007, \"toYear\": 9999, \"saveMinutes\": 60, \"start\": \"Mar Sun>=8 2:00\", \"end\": \"Nov Sun>=1 2:00\" } ] } ], "
           "\"zones\": [ "
           "{ \"name\": \"America/New_York\", \"standardOffsetMinutes\": -300, \"periods\": [ { \"fromYear\": 2020, \"toYear\": " + last + ", \"rule\": \"US\" } ] }, "
           "{ \"name\": \"Asia/Tokyo\", \"standardOffsetMinutes\": 540, \"periods\": [ { \"fromYear\": 2020, \"toYear\": " + last + ", \"rule\": \"NONE\" } ] }, "
           "{ \"name\": \"UTC\", \"standardOffsetMinutes\": 0, \"periods\": [ { \"fromYear\": 1970, \"toYear\": 9999, \"rule\": \"NONE\" } ] } ] }";
}

/*-------------------------------------------------------------------------*/

bool
LoadRules( CORE::CTimeZoneRules& rules, Int32 lastYear )
{
    const CORE::CString document = RulesDocument( lastYear );
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( document.ByteSize() - 1, document.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    CORE::CString error;
    return rules.LoadFromIOAccess( access, "json", error );
}

/*-------------------------------------------------------------------------*/

/** The instant at an index; -1 past the end, so that a case with fewer occurrences than it expects fails its assertions and does not crash the run */
template < class TVector >
static Int64
InstantAt( const TVector& instants, size_t index )
{GUCEF_TRACE;

    return index < instants.size() ? instants[ index ] : -1;
}

/*-------------------------------------------------------------------------*/

/** The work item sink of a source without a scheduler: records the occurrence of every item (UTC seconds), takes or refuses them */
class CRecordingSink : public CORE::CIJobWorkItemSink
{
    public:

    CRecordingSink( void ) : CORE::CIJobWorkItemSink(), instants(), keys(), accept( true ), offered( 0 ) {}
    virtual ~CRecordingSink() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Dispatch( const CORE::SJobWorkItem& item ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++offered;
        if ( !accept )
            return false;
        const char* at = strchr( item.key.C_String(), '@' );
        Int64 seconds = 0;
        for ( ++at; GUCEF_NULL != at && *at >= '0' && *at <= '9'; ++at )
            seconds = seconds * 10 + ( *at - '0' );
        instants.push_back( seconds );
        keys.push_back( item.key );
        return true;
    }

    TInstantVector instants;
    CORE::CString::StringVector keys;
    bool accept;
    UInt32 offered;
};

/*-------------------------------------------------------------------------*/

/** Evaluates at every instant the source asks to be woken, from 'startMs' up to 'endMs'; the number of evaluations */
UInt32
Drive( CORE::CZonedCronWorkSource& source, CRecordingSink& sink, Int64 startMs, Int64 endMs )
{
    Int64 now = startMs;
    UInt32 evaluations = 0;
    while ( now <= endMs && evaluations < 100000 )
    {
        Int64 wake = 0;
        source.Evaluate( now, 0, sink, wake );
        ++evaluations;
        if ( 0 == wake || wake > endMs )
            break;
        if ( wake <= now )
        {
            GUCEF_TESTFW_ASSERT_TRUE( wake > now );     // a source that asks for a wake that is not later spins the scheduler
            break;
        }
        now = wake;
    }
    return evaluations;
}

/*-------------------------------------------------------------------------*/

/** Whether the text holds the part */
bool
Contains( const CORE::CString& text, const char* part )
{
    return GUCEF_NULL != strstr( text.C_String(), part );
}

/*-------------------------------------------------------------------------*/

/** The occurrences of a daily time of the local weekdays of New York of 2026, in UTC seconds, between the instants (inclusive) */
TInstantVector
ExpectedNewYork( Int64 startSeconds, Int64 endSeconds, Int32 hour, Int32 minute, bool weekdaysOnly )
{
    TInstantVector expected;
    const Int64 dstStartDay = CORE::CDate::CivilDateToDaysSinceUnixEpoch( 2026, 3, 8 );
    const Int64 dstEndDay = CORE::CDate::CivilDateToDaysSinceUnixEpoch( 2026, 11, 1 );
    for ( Int64 day = startSeconds / 86400 - 1; day <= endSeconds / 86400 + 1; ++day )
    {
        const Int32 weekday = CORE::CDate::GetDayOfWeekOfDaysSinceUnixEpoch( day );
        if ( weekdaysOnly && ( weekday < 1 || weekday > 5 ) )
            continue;
        const Int64 offsetHours = day >= dstStartDay && day < dstEndDay ? 4 : 5;     // the times of the tests are after 02:00
        const Int64 utc = day * 86400 + (Int64) hour * 3600 + (Int64) minute * 60 + offsetHours * 3600;
        if ( utc >= startSeconds && utc <= endSeconds )
            expected.push_back( utc );
    }
    return expected;
}

/*-------------------------------------------------------------------------*/

CORE::CZonedCronWorkSource*
NewSource( const CORE::CString& cron, const CORE::CString& zone, const CORE::CTimeZoneRules& rules )
{
    CORE::CZonedCronWorkSource* source = GUCEF_NEW CORE::CZonedCronWorkSource();
    source->SetRules( rules );
    CORE::CString error;
    GUCEF_TESTFW_ASSERT_TRUE( source->SetSchedule( cron, zone, error ) );
    return source;
}

/*-------------------------------------------------------------------------*/

void
PerformWeekdayTests( void )
{
    GUCEF_TESTFW_TESTCASE( "the weekdays at 20:30 in New York across the change to daylight saving time: local time kept, weekend skipped, nothing between occurrences" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        const Int64 start = UtcMs( 2026, 3, 4, 12, 0 );
        const Int64 end = UtcMs( 2026, 3, 12, 12, 0 );
        const UInt32 evaluations = Drive( *source, sink, start, end );
        const TInstantVector expected = ExpectedNewYork( start / 1000, end / 1000, 20, 30, true );
        ASSERT_TRUE( 6 == expected.size() );
        ASSERT_TRUE( sink.instants == expected );
        // 20:30 EST is 01:30 UTC the next day, 20:30 EDT is 00:30 UTC: the change fell on the weekend between the two
        ASSERT_TRUE( Utc( 2026, 3, 7, 1, 30 ) == InstantAt( sink.instants, 2 ) && Utc( 2026, 3, 10, 0, 30 ) == InstantAt( sink.instants, 3 ) );
        // one evaluation to learn the first due instant, one per occurrence: the source is not evaluated in between
        ASSERT_TRUE( evaluations == expected.size() + 1 );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the weekdays at 20:30 in New York across the change back to standard time" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        const Int64 start = UtcMs( 2026, 10, 28, 12, 0 );
        const Int64 end = UtcMs( 2026, 11, 6, 12, 0 );
        Drive( *source, sink, start, end );
        const TInstantVector expected = ExpectedNewYork( start / 1000, end / 1000, 20, 30, true );
        ASSERT_TRUE( 7 == expected.size() );
        ASSERT_TRUE( sink.instants == expected );
        ASSERT_TRUE( Utc( 2026, 10, 31, 0, 30 ) == InstantAt( sink.instants, 2 ) && Utc( 2026, 11, 3, 1, 30 ) == InstantAt( sink.instants, 3 ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an evaluation before the due instant dispatches nothing and answers the same wake, on a source with nothing to do again and again" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        Int64 wake = 0;
        source->Evaluate( UtcMs( 2026, 3, 4, 12, 0 ), 0, sink, wake );
        ASSERT_TRUE( UtcMs( 2026, 3, 5, 1, 30 ) == wake );
        for ( UInt32 i=0; i<1000; ++i )
        {
            Int64 again = 0;
            source->Evaluate( UtcMs( 2026, 3, 4, 12, 0 ) + i * 1000, 0, sink, again );
            ASSERT_TRUE( wake == again );
        }
        ASSERT_TRUE( sink.instants.empty() && 0 == sink.offered );
        ASSERT_TRUE( UtcMs( 2026, 3, 5, 1, 30 ) == source->GetNextDueUtcMs() );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformGapAndRepeatTests( void )
{
    GUCEF_TESTFW_TESTCASE( "02:30 on the day the clocks go forward runs once at the first valid minute after the gap, the days around it at 02:30" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 2 * * *", NewYork, rules );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2026, 3, 6, 12, 0 ), UtcMs( 2026, 3, 10, 12, 0 ) );
        ASSERT_TRUE( 4 == sink.instants.size() );
        ASSERT_TRUE( Utc( 2026, 3, 7, 7, 30 ) == InstantAt( sink.instants, 0 ) );      // 02:30 EST
        ASSERT_TRUE( Utc( 2026, 3, 8, 7, 0 ) == InstantAt( sink.instants, 1 ) );       // 03:00 EDT, the first minute after the gap
        ASSERT_TRUE( Utc( 2026, 3, 9, 6, 30 ) == InstantAt( sink.instants, 2 ) );      // 02:30 EDT
        ASSERT_TRUE( Utc( 2026, 3, 10, 6, 30 ) == InstantAt( sink.instants, 3 ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "several occurrences in the gap, and one at the end of it, run once together; 03:30 follows" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "0,30 2,3 * * *", NewYork, rules );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2026, 3, 8, 0, 0 ), UtcMs( 2026, 3, 8, 12, 0 ) );
        ASSERT_TRUE( 2 == sink.instants.size() );
        ASSERT_TRUE( Utc( 2026, 3, 8, 7, 0 ) == InstantAt( sink.instants, 0 ) && Utc( 2026, 3, 8, 7, 30 ) == InstantAt( sink.instants, 1 ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "01:30 on the day the clocks go back runs once, at its first occurrence" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 1 * * *", NewYork, rules );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2026, 10, 31, 12, 0 ), UtcMs( 2026, 11, 3, 12, 0 ) );
        ASSERT_TRUE( 3 == sink.instants.size() );
        ASSERT_TRUE( Utc( 2026, 11, 1, 5, 30 ) == InstantAt( sink.instants, 0 ) );     // 01:30 EDT; 01:30 EST (06:30 UTC) is not run
        ASSERT_TRUE( Utc( 2026, 11, 2, 6, 30 ) == InstantAt( sink.instants, 1 ) );     // 01:30 EST
        ASSERT_TRUE( Utc( 2026, 11, 3, 6, 30 ) == InstantAt( sink.instants, 2 ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "02:30 on the day the clocks go back is the only 02:30 of that day" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 2 * * *", NewYork, rules );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2026, 10, 31, 12, 0 ), UtcMs( 2026, 11, 2, 12, 0 ) );
        ASSERT_TRUE( 2 == sink.instants.size() );
        ASSERT_TRUE( Utc( 2026, 11, 1, 7, 30 ) == InstantAt( sink.instants, 0 ) );     // 02:30 EST
        ASSERT_TRUE( Utc( 2026, 11, 2, 7, 30 ) == InstantAt( sink.instants, 1 ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "every half hour over the local days of the two changes: 46 occurrences when the day has 23 hours, 48 when it has 25" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );

        CORE::CZonedCronWorkSource* spring = NewSource( "*/30 * * * *", NewYork, rules );
        CRecordingSink springSink;
        Drive( *spring, springSink, UtcMs( 2026, 3, 8, 5, 0 ), UtcMs( 2026, 3, 9, 3, 59, 59 ) );
        ASSERT_TRUE( 46 == springSink.instants.size() );
        for ( size_t i=1; i<springSink.instants.size(); ++i )
            ASSERT_TRUE( InstantAt( springSink.instants, i ) > InstantAt( springSink.instants, i - 1 ) );
        GUCEF_DELETE spring;

        CORE::CZonedCronWorkSource* fall = NewSource( "*/30 * * * *", NewYork, rules );
        CRecordingSink fallSink;
        Drive( *fall, fallSink, UtcMs( 2026, 11, 1, 4, 0 ), UtcMs( 2026, 11, 2, 4, 59, 59 ) );
        ASSERT_TRUE( 48 == fallSink.instants.size() );
        for ( size_t i=1; i<fallSink.instants.size(); ++i )
            ASSERT_TRUE( InstantAt( fallSink.instants, i ) > InstantAt( fallSink.instants, i - 1 ) );
        // the repeated hour passes without a run: 01:30 EDT, then 02:00 EST
        ASSERT_TRUE( Utc( 2026, 11, 1, 5, 30 ) == InstantAt( fallSink.instants, 3 ) && Utc( 2026, 11, 1, 7, 0 ) == InstantAt( fallSink.instants, 4 ) );
        GUCEF_DELETE fall;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformStateTests( void )
{
    CORE::CTimeZoneRules rules;
    LoadRules( rules, 2030 );

    // a source that handled Wednesday and Thursday, then the process ended; the state it kept
    CORE::CDataNode state;
    {
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2026, 3, 4, 12, 0 ), UtcMs( 2026, 3, 6, 1, 30 ) );
        ASSERT_TRUE( 2 == sink.instants.size() );
        ASSERT_TRUE( source->SaveState( state ) );
        Int64 lastHandled = 0;
        ASSERT_TRUE( source->GetLastHandledUtcMs( lastHandled ) && UtcMs( 2026, 3, 6, 1, 30 ) == lastHandled );
        GUCEF_DELETE source;
    }

    GUCEF_TESTFW_TESTCASE( "a restart repeats no occurrence: the kept state is loaded, the next due instant is the one after" )
    {
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CORE::CString error;
        ASSERT_TRUE( source->LoadState( state, error ) );
        CRecordingSink sink;
        Int64 wake = 0;
        source->Evaluate( UtcMs( 2026, 3, 6, 1, 30 ), 0, sink, wake );      // the instant of the occurrence that was handled
        ASSERT_TRUE( sink.instants.empty() );
        ASSERT_TRUE( UtcMs( 2026, 3, 7, 1, 30 ) == wake );
        source->Evaluate( UtcMs( 2026, 3, 6, 1, 30, 10 ), 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() );
        // and it runs the next one
        Drive( *source, sink, UtcMs( 2026, 3, 7, 0, 0 ), UtcMs( 2026, 3, 7, 12, 0 ) );
        ASSERT_TRUE( 1 == sink.instants.size() && Utc( 2026, 3, 7, 1, 30 ) == InstantAt( sink.instants, 0 ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    // the downtime of the next tests: Friday, Monday and Tuesday at 20:30 (local) passed, the process is back on Tuesday at 21:00 local
    const Int64 restartMs = UtcMs( 2026, 3, 11, 1, 0 );
    const Int64 friday = Utc( 2026, 3, 7, 1, 30 );
    const Int64 monday = Utc( 2026, 3, 10, 0, 30 );
    const Int64 tuesday = Utc( 2026, 3, 11, 0, 30 );

    GUCEF_TESTFW_TESTCASE( "after downtime the policy RUN_ONCE runs the latest missed occurrence once, no earlier one" )
    {
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        source->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_ONCE, 3, 0 );
        CORE::CString error;
        ASSERT_TRUE( source->LoadState( state, error ) );
        CRecordingSink sink;
        Int64 wake = 0;
        source->Evaluate( restartMs, 0, sink, wake );
        ASSERT_TRUE( 1 == sink.instants.size() && tuesday == InstantAt( sink.instants, 0 ) );
        ASSERT_TRUE( UtcMs( 2026, 3, 12, 0, 30 ) == wake );
        // handled: a second evaluation does not run it again
        source->Evaluate( restartMs + 1000, 0, sink, wake );
        ASSERT_TRUE( 1 == sink.instants.size() );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "after downtime the policy SKIP runs none of the occurrences it missed, and does not run them later" )
    {
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        source->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_SKIP, 3, 0 );
        CORE::CString error;
        ASSERT_TRUE( source->LoadState( state, error ) );
        CRecordingSink sink;
        Int64 wake = 0;
        source->Evaluate( restartMs, 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() );
        ASSERT_TRUE( UtcMs( 2026, 3, 12, 0, 30 ) == wake );
        source->Evaluate( restartMs + 1000, 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() );
        CORE::CDataNode status;
        source->GetStatus( status, restartMs, false );
        ASSERT_TRUE( 0 < status.GetAttributeValueOrChildValueByName( "skippedTotal" ).AsUInt64( 0, true ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "after downtime the policy RUN_EACH runs the missed occurrences oldest first, up to the maximum of catch up runs" )
    {
        CORE::CZonedCronWorkSource* all = NewSource( "30 20 * * 1-5", NewYork, rules );
        all->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_EACH, 3, 0 );
        CORE::CString error;
        ASSERT_TRUE( all->LoadState( state, error ) );
        CRecordingSink allSink;
        Int64 wake = 0;
        all->Evaluate( restartMs, 0, allSink, wake );
        ASSERT_TRUE( 3 == allSink.instants.size() );
        ASSERT_TRUE( friday == InstantAt( allSink.instants, 0 ) && monday == InstantAt( allSink.instants, 1 ) && tuesday == InstantAt( allSink.instants, 2 ) );
        GUCEF_DELETE all;

        CORE::CZonedCronWorkSource* two = NewSource( "30 20 * * 1-5", NewYork, rules );
        two->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_EACH, 2, 0 );
        ASSERT_TRUE( two->LoadState( state, error ) );
        CRecordingSink twoSink;
        two->Evaluate( restartMs, 0, twoSink, wake );
        ASSERT_TRUE( 2 == twoSink.instants.size() && monday == InstantAt( twoSink.instants, 0 ) && tuesday == InstantAt( twoSink.instants, 1 ) );
        GUCEF_DELETE two;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a maximum lateness makes the occurrence a missed one when it is found later than that" )
    {
        // the process runs from Tuesday 20:00 on; the evaluation of the 20:30 occurrence comes 40 minutes late
        CORE::CZonedCronWorkSource* late = NewSource( "30 20 * * 1-5", NewYork, rules );
        late->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_SKIP, 3, 10 * 60 * 1000 );
        CRecordingSink sink;
        Int64 wake = 0;
        late->Evaluate( UtcMs( 2026, 3, 10, 23, 0 ), 0, sink, wake );
        late->Evaluate( UtcMs( 2026, 3, 11, 1, 10 ), 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() );
        GUCEF_DELETE late;

        CORE::CZonedCronWorkSource* punctual = NewSource( "30 20 * * 1-5", NewYork, rules );
        punctual->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_SKIP, 3, 10 * 60 * 1000 );
        punctual->Evaluate( UtcMs( 2026, 3, 10, 23, 0 ), 0, sink, wake );
        punctual->Evaluate( UtcMs( 2026, 3, 11, 0, 35 ), 0, sink, wake );
        ASSERT_TRUE( 1 == sink.instants.size() && tuesday == InstantAt( sink.instants, 0 ) );
        GUCEF_DELETE punctual;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "no kept state, or the state of another schedule or zone: nothing is caught up, the schedule starts at the first evaluation" )
    {
        CORE::CZonedCronWorkSource* fresh = NewSource( "30 20 * * 1-5", NewYork, rules );
        fresh->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_EACH, 3, 0 );
        CRecordingSink sink;
        Int64 wake = 0;
        fresh->Evaluate( restartMs, 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() && UtcMs( 2026, 3, 12, 0, 30 ) == wake );
        GUCEF_DELETE fresh;

        CORE::CZonedCronWorkSource* otherCron = NewSource( "0 9 * * *", NewYork, rules );
        otherCron->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_EACH, 3, 0 );
        CORE::CString error;
        ASSERT_TRUE( otherCron->LoadState( state, error ) );
        otherCron->Evaluate( restartMs, 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() && UtcMs( 2026, 3, 11, 13, 0 ) == wake );
        GUCEF_DELETE otherCron;

        CORE::CZonedCronWorkSource* otherZone = NewSource( "30 20 * * 1-5", "Asia/Tokyo", rules );
        otherZone->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_EACH, 3, 0 );
        ASSERT_TRUE( otherZone->LoadState( state, error ) );
        otherZone->Evaluate( restartMs, 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() );
        GUCEF_DELETE otherZone;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the kept state round trips; a state of a newer version or with a time that is none is refused with the reason" )
    {
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CORE::CString error;
        ASSERT_TRUE( source->LoadState( state, error ) );
        CORE::CDataNode again;
        ASSERT_TRUE( source->SaveState( again ) );
        ASSERT_TRUE( again.GetAttributeValueOrChildValueByName( "lastHandledUtcMs" ).AsInt64( 0, true ) == state.GetAttributeValueOrChildValueByName( "lastHandledUtcMs" ).AsInt64( 1, true ) );
        ASSERT_TRUE( again.GetAttributeValueOrChildValueByName( "schedule" ).AsString( "", true ) == state.GetAttributeValueOrChildValueByName( "schedule" ).AsString( "x", true ) );

        CORE::CDataNode newer( state );
        newer.SetAttribute( "version", (UInt32) 99 );
        ASSERT_FALSE( source->LoadState( newer, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );

        CORE::CDataNode broken( state );
        broken.SetAttribute( "lastHandledUtcMs", (Int64) -5 );
        error = CORE::CString::Empty;
        ASSERT_FALSE( source->LoadState( broken, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );

        // a source that handled nothing yet keeps no occurrence, and loading that is fine
        CORE::CZonedCronWorkSource* untouched = NewSource( "30 20 * * 1-5", NewYork, rules );
        CORE::CDataNode empty;
        ASSERT_TRUE( untouched->SaveState( empty ) );
        ASSERT_TRUE( source->LoadState( empty, error ) );
        GUCEF_DELETE untouched;
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a dispatch the scheduler refuses is tried again after a pause, the occurrence is not lost and runs once" )
    {
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        sink.accept = false;
        Int64 wake = 0;
        source->Evaluate( UtcMs( 2026, 3, 4, 12, 0 ), 0, sink, wake );
        const Int64 due = UtcMs( 2026, 3, 5, 1, 30 );
        ASSERT_TRUE( due == wake );
        source->Evaluate( due, 0, sink, wake );
        ASSERT_TRUE( 1 == sink.offered && sink.instants.empty() );
        ASSERT_TRUE( due + 5000 == wake );
        source->Evaluate( due + 1000, 0, sink, wake );                      // not yet
        ASSERT_TRUE( 1 == sink.offered && due + 5000 == wake );
        sink.accept = true;
        source->Evaluate( due + 5000, 0, sink, wake );
        ASSERT_TRUE( 2 == sink.offered && 1 == sink.instants.size() && Utc( 2026, 3, 5, 1, 30 ) == InstantAt( sink.instants, 0 ) );
        ASSERT_TRUE( UtcMs( 2026, 3, 6, 1, 30 ) == wake );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformUnavailableTests( void )
{
    GUCEF_TESTFW_TESTCASE( "a year the rules of the zone do not cover: unavailable with the reason, nothing dispatched, no wake; available again with rules that cover it" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        source->SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_EACH, 3, 0 );
        CRecordingSink sink;
        Int64 wake = 12345;
        source->Evaluate( UtcMs( 2031, 6, 3, 12, 0 ), 0, sink, wake );
        ASSERT_TRUE( 0 == wake );
        ASSERT_TRUE( sink.instants.empty() && 0 == sink.offered );
        CORE::CString reason;
        ASSERT_FALSE( source->IsAvailable( reason ) );
        ASSERT_TRUE( Contains( reason, "2031" ) && Contains( reason, NewYork ) );
        CORE::CDataNode status;
        source->GetStatus( status, 0, false );
        ASSERT_FALSE( status.GetAttributeValueOrChildValueByName( "available" ).AsBool( true, true ) );
        ASSERT_TRUE( Contains( status.GetAttributeValueOrChildValueByName( "unavailableReason" ).AsString( "", true ), "2031" ) );

        // it stays unavailable, however often it is asked
        source->Evaluate( UtcMs( 2031, 6, 3, 12, 0, 30 ), 0, sink, wake );
        ASSERT_TRUE( 0 == wake && sink.instants.empty() );

        CORE::CTimeZoneRules longer;
        ASSERT_TRUE( LoadRules( longer, 2040 ) );
        source->SetRules( longer );
        source->Evaluate( UtcMs( 2031, 6, 3, 12, 0, 40 ), 0, sink, wake );
        ASSERT_TRUE( source->IsAvailable( reason ) && reason.IsNULLOrEmpty() );
        ASSERT_TRUE( UtcMs( 2031, 6, 4, 0, 30 ) == wake );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "running into a year the rules do not cover: what lies in the covered years is dispatched, then the source is unavailable" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2030, 12, 20, 12, 0 ), UtcMs( 2031, 1, 10, 12, 0 ) );
        ASSERT_TRUE( !sink.instants.empty() );
        for ( size_t i=0; i<sink.instants.size(); ++i )
            ASSERT_TRUE( InstantAt( sink.instants, i ) < Utc( 2031, 1, 1, 5, 0 ) );
        CORE::CString reason;
        ASSERT_FALSE( source->IsAvailable( reason ) );
        ASSERT_TRUE( Contains( reason, "2031" ) );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a zone the rules do not know: unavailable with the zone in the reason; a source without a schedule is unavailable too" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", "Nowhere/Nothing", rules );
        CRecordingSink sink;
        Int64 wake = 99;
        source->Evaluate( UtcMs( 2026, 3, 4, 12, 0 ), 0, sink, wake );
        ASSERT_TRUE( 0 == wake && sink.instants.empty() );
        CORE::CString reason;
        ASSERT_FALSE( source->IsAvailable( reason ) );
        ASSERT_TRUE( Contains( reason, "Nowhere/Nothing" ) );
        GUCEF_DELETE source;

        CORE::CZonedCronWorkSource none;
        wake = 99;
        none.Evaluate( UtcMs( 2026, 3, 4, 12, 0 ), 0, sink, wake );
        ASSERT_TRUE( 0 == wake && !none.IsAvailable( reason ) && !reason.IsNULLOrEmpty() );
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformReplacementTests( void )
{
    GUCEF_TESTFW_TESTCASE( "replacing the expression or the zone while the source runs: the next due instant follows the new schedule, nothing before the replacement is caught up" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CRecordingSink sink;
        Int64 wake = 0;
        source->Evaluate( UtcMs( 2026, 3, 5, 22, 0 ), 0, sink, wake );      // Thursday 17:00 local
        ASSERT_TRUE( UtcMs( 2026, 3, 6, 1, 30 ) == wake );

        CORE::CString error;
        ASSERT_TRUE( source->SetSchedule( "0 18 * * *", NewYork, error ) );
        ASSERT_TRUE( "0 18 * * *" == source->GetCronExpression() && NewYork == source->GetZoneName() );
        source->Evaluate( UtcMs( 2026, 3, 5, 22, 0 ), 0, sink, wake );
        ASSERT_TRUE( sink.instants.empty() && UtcMs( 2026, 3, 5, 23, 0 ) == wake );
        source->Evaluate( UtcMs( 2026, 3, 5, 23, 0 ), 0, sink, wake );
        ASSERT_TRUE( 1 == sink.instants.size() && Utc( 2026, 3, 5, 23, 0 ) == InstantAt( sink.instants, 0 ) );
        ASSERT_TRUE( UtcMs( 2026, 3, 6, 23, 0 ) == wake );

        // the zone changes: 18:00 in Tokyo is 09:00 UTC
        ASSERT_TRUE( source->SetSchedule( "0 18 * * *", "Asia/Tokyo", error ) );
        source->Evaluate( UtcMs( 2026, 3, 5, 23, 30 ), 0, sink, wake );
        ASSERT_TRUE( 1 == sink.instants.size() && UtcMs( 2026, 3, 6, 9, 0 ) == wake );

        // an expression that lies in the past of the replacement is not run for it
        ASSERT_TRUE( source->SetSchedule( "0 17 * * *", NewYork, error ) );
        source->Evaluate( UtcMs( 2026, 3, 5, 23, 30 ), 0, sink, wake );
        ASSERT_TRUE( 1 == sink.instants.size() && UtcMs( 2026, 3, 6, 22, 0 ) == wake );

        // not valid: refused, the schedule stays
        ASSERT_FALSE( source->SetSchedule( "this is not cron", "Asia/Tokyo", error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        ASSERT_TRUE( "0 17 * * *" == source->GetCronExpression() && NewYork == source->GetZoneName() );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the work item of an occurrence is the template with the key prefix and the occurrence in the key" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CORE::CZonedCronWorkSource* source = NewSource( "30 20 * * 1-5", NewYork, rules );
        CORE::SJobWorkItem item;
        item.key = "agent-nightly";
        item.laneName = "main";
        item.taskTypeName = "someTask";
        item.payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
        item.payload.SetAttribute( "value", "x" );
        source->SetWorkItemTemplate( item );
        CRecordingSink sink;
        Drive( *source, sink, UtcMs( 2026, 3, 4, 12, 0 ), UtcMs( 2026, 3, 5, 12, 0 ) );
        ASSERT_TRUE( 1 == sink.keys.size() && ( "agent-nightly@" + CORE::Int64ToString( Utc( 2026, 3, 5, 1, 30 ) ) ) == sink.keys[ 0 ] );
        GUCEF_DELETE source;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/** The occurrences of the UTC cron schedule the job scheduler evaluates, between the instants (inclusive) */
TInstantVector
UtcCronReference( const CORE::CString& cron, Int64 startSeconds, Int64 endSeconds )
{
    TInstantVector reference;
    CORE::CCronSchedule schedule;
    schedule.FromCronString( cron );
    CORE::CDateTime from;
    const Int64 before = startSeconds - 60;
    Int64 year = 0;
    UInt32 month = 0;
    UInt32 day = 0;
    const Int64 days = before / 86400;
    CORE::CDate::DaysSinceUnixEpochToCivilDate( days, year, month, day );
    const Int64 secondOfDay = before - days * 86400;
    from.Set( (Int16) year, (UInt8) month, (UInt8) day, (Int8) ( secondOfDay / 3600 ), (Int8) ( ( secondOfDay % 3600 ) / 60 ), 0, 0, 0 );
    while ( true )
    {
        CORE::CDateTime next;
        if ( !schedule.GetNextOccurrence( from, next ) )
            break;
        const Int64 utc = Utc( next.GetYear(), next.GetMonth(), next.GetDay(), next.GetHours(), next.GetMinutes(), 0 );
        if ( utc > endSeconds )
            break;
        reference.push_back( utc );
        from = next;
    }
    return reference;
}

/*-------------------------------------------------------------------------*/

void
PerformUtcTests( void )
{
    GUCEF_TESTFW_TESTCASE( "the zone UTC, named or not, gives the occurrences of the UTC cron schedule" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        const char* expressions[] = { "30 20 * * 1-5", "*/45 3-5 * * 1-5", "0 0 1 * *", "15 */6 * * 0" };
        const Int64 start = Utc( 2026, 1, 1, 0, 0 );
        const Int64 end = Utc( 2026, 3, 1, 0, 0 );
        for ( UInt32 e=0; e<sizeof( expressions ) / sizeof( expressions[ 0 ] ); ++e )
        {
            const TInstantVector reference = UtcCronReference( expressions[ e ], start, end );
            ASSERT_TRUE( !reference.empty() );

            CORE::CZonedCronWorkSource* named = NewSource( expressions[ e ], "UTC", rules );
            CRecordingSink namedSink;
            Drive( *named, namedSink, start * 1000, end * 1000 );
            ASSERT_TRUE( namedSink.instants == reference );
            GUCEF_DELETE named;

            CORE::CZonedCronWorkSource* unnamed = NewSource( expressions[ e ], "", CORE::CTimeZoneRules() );
            CRecordingSink unnamedSink;
            Drive( *unnamed, unnamedSink, start * 1000, end * 1000 );
            ASSERT_TRUE( unnamedSink.instants == reference );
            GUCEF_DELETE unnamed;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformSchedulerTests( void )
{
    GUCEF_TESTFW_TESTCASE( "in a job scheduler: runs at the local time across the weekend and the change of daylight saving time, nothing in between, the last handled occurrence is kept with the job" )
    {
        CORE::CTimeZoneRules rules;
        ASSERT_TRUE( LoadRules( rules, 2030 ) );
        CManualClocks clocks( UtcMs( 2026, 3, 5, 22, 0 ) );
        CMemoryJobStateStore store;
        CORE::JobSchedulerPtr scheduler = MakeJsScheduler( MakeJsSettings( "zc-t1" ), &clocks );
        scheduler->SetStateStore( &store );
        CORE::CZonedCronWorkSource source;
        source.SetRules( rules );
        CORE::CString error;
        ASSERT_TRUE( source.SetSchedule( "30 20 * * 1-5", NewYork, error ) );
        CORE::SJobWorkItem item;
        item.taskTypeName = CJsTestTaskData::TaskType;
        item.payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
        item.payload.SetAttribute( "value", "zc" );
        item.payload.SetAttribute( "cycles", 1 );
        source.SetWorkItemTemplate( item );
        CORE::CJobDefinition job = MakeJsJob( "zoned", CORE::CJobTrigger::WorkSource(), "zc" );
        ASSERT_TRUE( source.Attach( scheduler, job, error ) );
        ASSERT_TRUE( TAccess::StartManual( *scheduler, error ) );
        ClearJsRunLog();

        // Thursday 17:00 local: the next occurrence is 3.5 hours away
        TAccess::Cycle( *scheduler );
        ASSERT_TRUE( 0 == CountJsRuns( "zc" ) );
        ASSERT_TRUE( TAccess::GetLastPlannedDelayMs( *scheduler ) <= 3 * 3600 * 1000 + 30 * 60 * 1000 );
        ASSERT_TRUE( UtcMs( 2026, 3, 6, 1, 30 ) == source.GetNextDueUtcMs() );

        clocks.Advance( 3 * 3600 * 1000 + 30 * 60 * 1000 );
        TAccess::Cycle( *scheduler );
        ASSERT_TRUE( CycleUntilIdle( *scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "zc" ) );
        TAccess::Cycle( *scheduler );
        ASSERT_TRUE( CycleUntilIdle( *scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "zc" ) );

        // Friday's occurrence, then the weekend passes, Monday's is after the change to daylight saving time
        clocks.Advance( 24 * 3600 * 1000 );
        TAccess::Cycle( *scheduler );
        ASSERT_TRUE( CycleUntilIdle( *scheduler ) );
        ASSERT_TRUE( 2 == CountJsRuns( "zc" ) );
        clocks.Advance( 2 * 24 * 3600 * 1000 );
        TAccess::Cycle( *scheduler );
        ASSERT_TRUE( CycleUntilIdle( *scheduler ) );
        ASSERT_TRUE( 2 == CountJsRuns( "zc" ) );
        ASSERT_TRUE( UtcMs( 2026, 3, 10, 0, 30 ) == source.GetNextDueUtcMs() );
        clocks.Advance( 24 * 3600 * 1000 - 3600 * 1000 );
        TAccess::Cycle( *scheduler );
        ASSERT_TRUE( CycleUntilIdle( *scheduler ) );
        ASSERT_TRUE( 3 == CountJsRuns( "zc" ) );

        // the last handled occurrence is kept with the job
        clocks.Advance( 5000 );
        TAccess::Cycle( *scheduler );
        CORE::CDataNode saved;
        ASSERT_TRUE( store.GetState( saved ) );
        const CORE::CDataNode* jobs = saved.FindChild( "jobs" );
        const CORE::CDataNode* jobState = GUCEF_NULL != jobs ? jobs->FindChild( "zoned" ) : GUCEF_NULL;
        const CORE::CDataNode* sourceState = GUCEF_NULL != jobState ? jobState->FindChild( "workSource" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != sourceState );
        ASSERT_TRUE( GUCEF_NULL != sourceState && UtcMs( 2026, 3, 10, 0, 30 ) == sourceState->GetAttributeValueOrChildValueByName( "lastHandledUtcMs" ).AsInt64( 0, true ) );

        source.Detach();
        DropJsScheduler( scheduler );
    }
    GUCEF_TESTFW_TESTCASE_END;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformZonedCronWorkSourceTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ZonedCronWorkSource" );

    PerformWeekdayTests();
    PerformGapAndRepeatTests();
    PerformStateTests();
    PerformUnavailableTests();
    PerformReplacementTests();
    PerformUtcTests();

    RegisterJsTestTaskType();
    PerformSchedulerTests();
    UnregisterJsTestTaskType();
}
