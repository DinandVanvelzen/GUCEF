/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include <time.h>

#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDateTime.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString testDateTimeString1 = "2020-07-10 15:01:02.300";
static const Int32 testDateTimeString1ResultItems[] = { 2020, 7, 10, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString1Result( testDateTimeString1ResultItems, testDateTimeString1ResultItems + ( sizeof( testDateTimeString1ResultItems ) / sizeof( testDateTimeString1ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString1TzOffsetResult = 0;

static const CORE::CString testDateTimeString2 = "2013-07-16T19:23:51Z";
static const Int32 testDateTimeString2ResultItems[] = { 2013, 7, 16, 19, 23, 51, 0 };
static const GUCEF::vector< Int32 > testDateTimeString2Result( testDateTimeString2ResultItems, testDateTimeString2ResultItems + ( sizeof( testDateTimeString2ResultItems ) / sizeof( testDateTimeString2ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString2TzOffsetResult = 0;

static const CORE::CString testDateTimeString3 = "2020-07-10 15:01:02.300Z";
static const Int32 testDateTimeString3ResultItems[] = { 2020, 7, 10, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString3Result( testDateTimeString3ResultItems, testDateTimeString3ResultItems + ( sizeof( testDateTimeString3ResultItems ) / sizeof( testDateTimeString3ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString3TzOffsetResult = 0;

static const CORE::CString testDateTimeString4 = "2020/07/10 15:01:02.300Z";
static const Int32 testDateTimeString4ResultItems[] = { 2020, 7, 10, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString4Result( testDateTimeString4ResultItems, testDateTimeString4ResultItems + ( sizeof( testDateTimeString4ResultItems ) / sizeof( testDateTimeString4ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString4TzOffsetResult = 0;

static const CORE::CString testDateTimeString5 = "2020:07:10 15:01:02.300Z";
static const Int32 testDateTimeString5ResultItems[] = { 2020, 7, 10, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString5Result( testDateTimeString5ResultItems, testDateTimeString5ResultItems + ( sizeof( testDateTimeString5ResultItems ) / sizeof( testDateTimeString5ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString5TzOffsetResult = 0;

static const CORE::CString testDateTimeString6 = "2020.07.10 15.01.02.300Z";
static const Int32 testDateTimeString6ResultItems[] = { 2020, 7, 10, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString6Result( testDateTimeString6ResultItems, testDateTimeString6ResultItems + ( sizeof( testDateTimeString6ResultItems ) / sizeof( testDateTimeString6ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString6TzOffsetResult = 0;

static const CORE::CString testDateTimeString7 = "+20:07:10";
static const Int32 testDateTimeString7ResultItems[] = { 0, 0, 0, 20, 7, 10, 0 };
static const GUCEF::vector< Int32 > testDateTimeString7Result( testDateTimeString7ResultItems, testDateTimeString7ResultItems + ( sizeof( testDateTimeString7ResultItems ) / sizeof( testDateTimeString7ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString7TzOffsetResult = 0;

static const CORE::CString testDateTimeString8 = "-20:07:10";
static const Int32 testDateTimeString8ResultItems[] = { 0, 0, 0, -20, -07, -10, 0 };
static const GUCEF::vector< Int32 > testDateTimeString8Result( testDateTimeString8ResultItems, testDateTimeString8ResultItems + ( sizeof( testDateTimeString8ResultItems ) / sizeof( testDateTimeString8ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString8TzOffsetResult = 0;

static const CORE::CString testDateTimeString9 = "+20:07:10.300";
static const Int32 testDateTimeString9ResultItems[] = { 0, 0, 0, 20, 7, 10, 300 };
static const GUCEF::vector< Int32 > testDateTimeString9Result( testDateTimeString9ResultItems, testDateTimeString9ResultItems + ( sizeof( testDateTimeString9ResultItems ) / sizeof( testDateTimeString9ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString9TzOffsetResult = 0;

static const CORE::CString testDateTimeString10 = "2013-07-16T19:23:51+04:30";
static const Int32 testDateTimeString10ResultItems[] = { 2013, 7, 16, 19, 23, 51, 0 };
static const GUCEF::vector< Int32 > testDateTimeString10Result( testDateTimeString10ResultItems, testDateTimeString10ResultItems + ( sizeof( testDateTimeString10ResultItems ) / sizeof( testDateTimeString10ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString10TzOffsetResult = 30+(4*60);

static const CORE::CString testDateTimeString11 = "2013-07-16T19:23:51-04:30";
static const Int32 testDateTimeString11ResultItems[] = { 2013, 7, 16, 19, 23, 51, 0 };
static const GUCEF::vector< Int32 > testDateTimeString11Result( testDateTimeString11ResultItems, testDateTimeString11ResultItems + ( sizeof( testDateTimeString11ResultItems ) / sizeof( testDateTimeString11ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString11TzOffsetResult = -(30+(4*60));

static const CORE::CString testDateTimeString12 = "2020/07/10";
static const Int32 testDateTimeString12ResultItems[] = { 2020, 7, 10, 0, 0, 0, 0 };
static const GUCEF::vector< Int32 > testDateTimeString12Result( testDateTimeString12ResultItems, testDateTimeString12ResultItems + ( sizeof( testDateTimeString12ResultItems ) / sizeof( testDateTimeString12ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString12TzOffsetResult = 0;

static const CORE::CString testDateTimeString13 = "2020-07-10";
static const Int32 testDateTimeString13ResultItems[] = { 2020, 7, 10, 0, 0, 0, 0 };
static const GUCEF::vector< Int32 > testDateTimeString13Result( testDateTimeString13ResultItems, testDateTimeString13ResultItems + ( sizeof( testDateTimeString13ResultItems ) / sizeof( testDateTimeString13ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString13TzOffsetResult = 0;

static const CORE::CString testDateTimeString14 = "2020 07 10";
static const Int32 testDateTimeString14ResultItems[] = { 2020, 7, 10, 0, 0, 0, 0 };
static const GUCEF::vector< Int32 > testDateTimeString14Result( testDateTimeString14ResultItems, testDateTimeString14ResultItems + ( sizeof( testDateTimeString14ResultItems ) / sizeof( testDateTimeString14ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString14TzOffsetResult = 0;

static const CORE::CString testDateTimeString15 = "20 07 10";
static const Int32 testDateTimeString15ResultItems[] = { 0, 0, 0, 20, 7, 10, 0 };
static const GUCEF::vector< Int32 > testDateTimeString15Result( testDateTimeString15ResultItems, testDateTimeString15ResultItems + ( sizeof( testDateTimeString15ResultItems ) / sizeof( testDateTimeString15ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString15TzOffsetResult = 0;

static const CORE::CString testDateTimeString16 = "200710";
static const Int32 testDateTimeString16ResultItems[] = { 0, 0, 0, 20, 7, 10, 0 };
static const GUCEF::vector< Int32 > testDateTimeString16Result( testDateTimeString16ResultItems, testDateTimeString16ResultItems + ( sizeof( testDateTimeString16ResultItems ) / sizeof( testDateTimeString16ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString16TzOffsetResult = 0;

static const CORE::CString testDateTimeString17 = "20200710";
static const Int32 testDateTimeString17ResultItems[] = { 2020, 7, 10, 0, 0, 0, 0 };
static const GUCEF::vector< Int32 > testDateTimeString17Result( testDateTimeString17ResultItems, testDateTimeString17ResultItems + ( sizeof( testDateTimeString17ResultItems ) / sizeof( testDateTimeString17ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString17TzOffsetResult = 0;

static const CORE::CString testDateTimeString18 = "20200710060730";
static const Int32 testDateTimeString18ResultItems[] = { 2020, 7, 10, 6, 7, 30, 0 };
static const GUCEF::vector< Int32 > testDateTimeString18Result( testDateTimeString18ResultItems, testDateTimeString18ResultItems + ( sizeof( testDateTimeString18ResultItems ) / sizeof( testDateTimeString18ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString18TzOffsetResult = 0;

static const CORE::CString testDateTimeString19 = "20200710060730.600";
static const Int32 testDateTimeString19ResultItems[] = { 2020, 7, 10, 6, 7, 30, 600 };
static const GUCEF::vector< Int32 > testDateTimeString19Result( testDateTimeString19ResultItems, testDateTimeString19ResultItems + ( sizeof( testDateTimeString19ResultItems ) / sizeof( testDateTimeString19ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString19TzOffsetResult = 0;

static const CORE::CString testDateTimeString20 = "2020-7-1";
static const Int32 testDateTimeString20ResultItems[] = { 2020, 7, 1, 0, 0, 0, 0 };
static const GUCEF::vector< Int32 > testDateTimeString20Result( testDateTimeString20ResultItems, testDateTimeString20ResultItems + ( sizeof( testDateTimeString20ResultItems ) / sizeof( testDateTimeString20ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString20TzOffsetResult = 0;

static const CORE::CString testDateTimeString21 = "+20:7:1";
static const Int32 testDateTimeString21ResultItems[] = { 0, 0, 0, 20, 7, 1, 0 };
static const GUCEF::vector< Int32 > testDateTimeString21Result( testDateTimeString21ResultItems, testDateTimeString21ResultItems + ( sizeof( testDateTimeString21ResultItems ) / sizeof( testDateTimeString21ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString21TzOffsetResult = 0;

static const CORE::CString testDateTimeString22 = "2020-7-1 15:1:2.300";
static const Int32 testDateTimeString22ResultItems[] = { 2020, 7, 1, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString22Result( testDateTimeString22ResultItems, testDateTimeString22ResultItems + ( sizeof( testDateTimeString22ResultItems ) / sizeof( testDateTimeString22ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString22TzOffsetResult = 0;

static const CORE::CString testDateTimeString23 = "2020-7-1 15:1:2.300+04:30";
static const Int32 testDateTimeString23ResultItems[] = { 2020, 7, 1, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString23Result( testDateTimeString23ResultItems, testDateTimeString23ResultItems + ( sizeof( testDateTimeString23ResultItems ) / sizeof( testDateTimeString23ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString23TzOffsetResult = 30+(4*60);

static const CORE::CString testDateTimeString24 = "2020-7-1 15:1:2.300-4:30";
static const Int32 testDateTimeString24ResultItems[] = { 2020, 7, 1, 15, 1, 2, 300 };
static const GUCEF::vector< Int32 > testDateTimeString24Result( testDateTimeString24ResultItems, testDateTimeString24ResultItems + ( sizeof( testDateTimeString24ResultItems ) / sizeof( testDateTimeString24ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString24TzOffsetResult = -(30+(4*60));

static const CORE::CString testDateTimeString25 = "2024-265";
static const Int32 testDateTimeString25ResultItems[] = { 2024, 9, 21, 0, 0, 0, 0 };
static const GUCEF::vector< Int32 > testDateTimeString25Result( testDateTimeString25ResultItems, testDateTimeString25ResultItems + ( sizeof( testDateTimeString25ResultItems ) / sizeof( testDateTimeString25ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString25TzOffsetResult = 0;

static const CORE::CString testDateTimeString26 = "2013-07-16T19:23:51Z\0This is a test, this should not be included";
static const Int32 testDateTimeString26ResultItems[] = { 2013, 7, 16, 19, 23, 51, 0 };
static const GUCEF::vector< Int32 > testDateTimeString26Result( testDateTimeString26ResultItems, testDateTimeString26ResultItems + ( sizeof( testDateTimeString26ResultItems ) / sizeof( testDateTimeString26ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString26TzOffsetResult = 0;

static const CORE::CString testDateTimeString27 = "2013-07-16T19:23:51Z This is a test, this should not be included";
static const Int32 testDateTimeString27ResultItems[] = { 2013, 7, 16, 19, 23, 51, 0 };
static const GUCEF::vector< Int32 > testDateTimeString27Result( testDateTimeString27ResultItems, testDateTimeString27ResultItems + ( sizeof( testDateTimeString27ResultItems ) / sizeof( testDateTimeString27ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString27TzOffsetResult = 0;

static const CORE::CString testDateTimeString28 = "2013-07-16T19:23:51Z. This is a test, this should not be included";
static const Int32 testDateTimeString28ResultItems[] = { 2013, 7, 16, 19, 23, 51, 0 };
static const GUCEF::vector< Int32 > testDateTimeString28Result( testDateTimeString28ResultItems, testDateTimeString28ResultItems + ( sizeof( testDateTimeString28ResultItems ) / sizeof( testDateTimeString28ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString28TzOffsetResult = 0;

static const CORE::CString testDateTimeString29 = "20241017090031.330Z";
static const Int32 testDateTimeString29ResultItems[] = { 2024, 10, 17, 9, 0, 31, 330 };
static const GUCEF::vector< Int32 > testDateTimeString29Result( testDateTimeString29ResultItems, testDateTimeString29ResultItems + ( sizeof( testDateTimeString29ResultItems ) / sizeof( testDateTimeString29ResultItems[ 0 ] ) ) );
static const Int32 testDateTimeString29TzOffsetResult = 0;

struct StringParseTestCase
{
    const CORE::CString& dateTimeString;
    const GUCEF::vector< Int32 >& dateTimeStringResult;
    const Int32& tzOffsetResult;
};

static const StringParseTestCase stringParseTestCases[] = {
    { testDateTimeString1, testDateTimeString1Result, testDateTimeString1TzOffsetResult },
    { testDateTimeString2, testDateTimeString2Result, testDateTimeString2TzOffsetResult },
    { testDateTimeString3, testDateTimeString3Result, testDateTimeString3TzOffsetResult },
    { testDateTimeString4, testDateTimeString4Result, testDateTimeString4TzOffsetResult },
    { testDateTimeString5, testDateTimeString5Result, testDateTimeString5TzOffsetResult },
    { testDateTimeString6, testDateTimeString6Result, testDateTimeString6TzOffsetResult },
    { testDateTimeString7, testDateTimeString7Result, testDateTimeString7TzOffsetResult },
    { testDateTimeString8, testDateTimeString8Result, testDateTimeString8TzOffsetResult },
    { testDateTimeString9, testDateTimeString9Result, testDateTimeString9TzOffsetResult },
    { testDateTimeString10, testDateTimeString10Result, testDateTimeString10TzOffsetResult },
    { testDateTimeString11, testDateTimeString11Result, testDateTimeString11TzOffsetResult },
    { testDateTimeString12, testDateTimeString12Result, testDateTimeString12TzOffsetResult },
    { testDateTimeString13, testDateTimeString13Result, testDateTimeString13TzOffsetResult },
    { testDateTimeString14, testDateTimeString14Result, testDateTimeString14TzOffsetResult },
    { testDateTimeString15, testDateTimeString15Result, testDateTimeString15TzOffsetResult },
    { testDateTimeString16, testDateTimeString16Result, testDateTimeString16TzOffsetResult },
    { testDateTimeString17, testDateTimeString17Result, testDateTimeString17TzOffsetResult },
    { testDateTimeString18, testDateTimeString18Result, testDateTimeString18TzOffsetResult },
    { testDateTimeString19, testDateTimeString19Result, testDateTimeString19TzOffsetResult },
    { testDateTimeString20, testDateTimeString20Result, testDateTimeString20TzOffsetResult },
    { testDateTimeString21, testDateTimeString21Result, testDateTimeString21TzOffsetResult },
    { testDateTimeString22, testDateTimeString22Result, testDateTimeString22TzOffsetResult },
    { testDateTimeString23, testDateTimeString23Result, testDateTimeString23TzOffsetResult },
    { testDateTimeString24, testDateTimeString24Result, testDateTimeString24TzOffsetResult },
    { testDateTimeString25, testDateTimeString25Result, testDateTimeString25TzOffsetResult },
    { testDateTimeString26, testDateTimeString26Result, testDateTimeString26TzOffsetResult },
    { testDateTimeString27, testDateTimeString27Result, testDateTimeString27TzOffsetResult },
    { testDateTimeString28, testDateTimeString28Result, testDateTimeString28TzOffsetResult },
    { testDateTimeString29, testDateTimeString29Result, testDateTimeString29TzOffsetResult }

};

static const UInt32 stringParseTestCaseCount = (UInt32) ( sizeof( stringParseTestCases ) / sizeof( stringParseTestCases[ 0 ] ) );

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDateTimeStringParsingTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: DateTime string parsing" )
        try
        {
            for ( UInt32 i=0; i<stringParseTestCaseCount; ++i )
            {
                const StringParseTestCase& testCase = stringParseTestCases[ i ];
                CORE::CDateTime dateTime;

                ASSERT_TRUE( dateTime.FromIso8601DateTimeString( testCase.dateTimeString ) );
                ASSERT_TRUE( dateTime.GetYear() == testCase.dateTimeStringResult[ 0 ] );
                ASSERT_TRUE( dateTime.GetMonth() == testCase.dateTimeStringResult[ 1 ] );
                ASSERT_TRUE( dateTime.GetDay() == testCase.dateTimeStringResult[ 2 ] );
                ASSERT_TRUE( dateTime.GetHours() == testCase.dateTimeStringResult[ 3 ] );
                ASSERT_TRUE( dateTime.GetMinutes() == testCase.dateTimeStringResult[ 4 ] );
                ASSERT_TRUE( dateTime.GetSeconds() == testCase.dateTimeStringResult[ 5 ] );
                ASSERT_TRUE( dateTime.GetMilliseconds() == testCase.dateTimeStringResult[ 6 ] );
                ASSERT_TRUE( dateTime.GetTimeZoneUTCOffsetInMins() == testCase.tzOffsetResult );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDateCalendarTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: Date validity" )
        try
        {
            ASSERT_TRUE( CORE::CDate( 2024, 2, 29 ).IsValid() );
            ASSERT_FALSE( CORE::CDate( 2023, 2, 29 ).IsValid() );
            ASSERT_FALSE( CORE::CDate( 1900, 2, 29 ).IsValid() );
            ASSERT_TRUE( CORE::CDate( 2000, 2, 29 ).IsValid() );
            ASSERT_FALSE( CORE::CDate( 2024, 0, 10 ).IsValid() );
            ASSERT_FALSE( CORE::CDate( 2024, 13, 10 ).IsValid() );
            ASSERT_FALSE( CORE::CDate( 2024, 4, 31 ).IsValid() );
            ASSERT_FALSE( CORE::CDate( 2024, 4, 0 ).IsValid() );
            ASSERT_FALSE( CORE::CDate().IsValid() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Date ordering" )
        try
        {
            CORE::CDate a( 2024, 3, 15 );
            CORE::CDate b( 2024, 3, 16 );
            CORE::CDate c( 2024, 4, 1 );
            CORE::CDate d( 2025, 1, 1 );
            ASSERT_TRUE( a < b && b < c && c < d );
            ASSERT_TRUE( a <= a && a <= b );
            ASSERT_TRUE( d > c && c > b && b > a );
            ASSERT_TRUE( a >= a && d >= a );
            ASSERT_FALSE( b < a );
            ASSERT_FALSE( a < a );
            ASSERT_FALSE( a > a );
            ASSERT_FALSE( a > b );
            ASSERT_FALSE( a >= b );
            ASSERT_FALSE( b <= a );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Days since unix epoch, known values" )
        try
        {
            ASSERT_TRUE( 0 == CORE::CDate( 1970, 1, 1 ).ToDaysSinceUnixEpoch() );
            ASSERT_TRUE( -1 == CORE::CDate( 1969, 12, 31 ).ToDaysSinceUnixEpoch() );
            ASSERT_TRUE( 11017 == CORE::CDate( 2000, 3, 1 ).ToDaysSinceUnixEpoch() );
            ASSERT_TRUE( 18793 == CORE::CDate( 2021, 6, 15 ).ToDaysSinceUnixEpoch() );
            ASSERT_TRUE( -25567 == CORE::CDate( 1900, 1, 1 ).ToDaysSinceUnixEpoch() );

            CORE::CDate date;
            ASSERT_TRUE( date.FromDaysSinceUnixEpoch( 18793 ) );
            ASSERT_TRUE( date == CORE::CDate( 2021, 6, 15 ) );
            ASSERT_TRUE( date.FromDaysSinceUnixEpoch( -25567 ) );
            ASSERT_TRUE( date == CORE::CDate( 1900, 1, 1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Every day from year 1600 to 2400 steps by exactly one, round trips, and agrees with the C library where it can
    GUCEF_TESTFW_TESTCASE( "Test: Days since unix epoch, exhaustive consecutive days and round trip" )
        try
        {
            CORE::CDate date( 1600, 1, 1 );
            Int32 previous = date.ToDaysSinceUnixEpoch();
            const CORE::CDate last( 2400, 12, 31 );
            Int32 lastDays = last.ToDaysSinceUnixEpoch();
            bool allOk = true;
            for ( Int32 days = previous + 1; days <= lastDays; ++days )
            {
                CORE::CDate next;
                if ( !next.FromDaysSinceUnixEpoch( days ) || !next.IsValid() || !( date < next ) ||
                     next.ToDaysSinceUnixEpoch() != days || date.GetDaysTowards( next ) != 1 )
                {
                    allOk = false;
                    break;
                }

                // within the range every platform time_t can handle
                if ( days >= 0 && days <= 25000 )
                {
                    time_t t = (time_t) days * 86400;
                    struct tm* utc = ::gmtime( &t );
                    if ( utc == GUCEF_NULL || utc->tm_year + 1900 != next.GetYear() ||
                         utc->tm_mon + 1 != next.GetMonth() || utc->tm_mday != next.GetDay() ||
                         utc->tm_wday != next.GetDayOfWeek() )
                    {
                        allOk = false;
                        break;
                    }
                }
                date = next;
            }
            ASSERT_TRUE( allOk );
            ASSERT_TRUE( date == last );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Days between dates" )
        try
        {
            CORE::CDate a( 2024, 1, 1 );
            CORE::CDate b( 2025, 1, 1 );
            ASSERT_TRUE( 366 == a.GetDaysTowards( b ) );
            ASSERT_TRUE( -366 == b.GetDaysTowards( a ) );
            ASSERT_TRUE( 0 == a.GetDaysTowards( a ) );
            ASSERT_TRUE( 365 == CORE::CDate( 2025, 1, 1 ).GetDaysTowards( CORE::CDate( 2026, 1, 1 ) ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Adding days and weeks" )
        try
        {
            CORE::CDate date( 2024, 2, 28 );
            ASSERT_TRUE( date.AddDays( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 2, 29 ) );
            ASSERT_TRUE( date.AddDays( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 3, 1 ) );
            ASSERT_TRUE( date.AddDays( -366 ) );
            ASSERT_TRUE( date == CORE::CDate( 2023, 3, 1 ) );
            ASSERT_TRUE( date.AddWeeks( 2 ) );
            ASSERT_TRUE( date == CORE::CDate( 2023, 3, 15 ) );
            ASSERT_TRUE( date.AddWeeks( -3 ) );
            ASSERT_TRUE( date == CORE::CDate( 2023, 2, 22 ) );

            CORE::CDate invalid( 2023, 2, 30 );
            ASSERT_FALSE( invalid.AddDays( 1 ) );
            ASSERT_TRUE( invalid == CORE::CDate( 2023, 2, 30 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Adding months clamps to the end of the month" )
        try
        {
            CORE::CDate date( 2023, 1, 31 );
            ASSERT_TRUE( date.AddMonths( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2023, 2, 28 ) );

            date = CORE::CDate( 2024, 1, 31 );
            ASSERT_TRUE( date.AddMonths( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 2, 29 ) );

            date = CORE::CDate( 2024, 1, 31 );
            ASSERT_TRUE( date.AddMonths( 13 ) );
            ASSERT_TRUE( date == CORE::CDate( 2025, 2, 28 ) );

            date = CORE::CDate( 2024, 3, 31 );
            ASSERT_TRUE( date.AddMonths( -1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 2, 29 ) );

            date = CORE::CDate( 2024, 12, 15 );
            ASSERT_TRUE( date.AddMonths( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2025, 1, 15 ) );

            date = CORE::CDate( 2025, 1, 15 );
            ASSERT_TRUE( date.AddMonths( -1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 12, 15 ) );

            date = CORE::CDate( 2025, 1, 15 );
            ASSERT_TRUE( date.AddMonths( -12 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 1, 15 ) );

            date = CORE::CDate( 2025, 1, 15 );
            ASSERT_TRUE( date.AddMonths( 0 ) );
            ASSERT_TRUE( date == CORE::CDate( 2025, 1, 15 ) );

            date = CORE::CDate( 2025, 1, 15 );
            ASSERT_TRUE( date.AddMonths( -13 ) );
            ASSERT_TRUE( date == CORE::CDate( 2023, 12, 15 ) );

            // month end to month end stays the clamped day, it does not remember the original day
            date = CORE::CDate( 2024, 1, 31 );
            ASSERT_TRUE( date.AddMonths( 1 ) );
            ASSERT_TRUE( date.AddMonths( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2024, 3, 29 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Adding years" )
        try
        {
            CORE::CDate date( 2024, 2, 29 );
            ASSERT_TRUE( date.AddYears( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2025, 2, 28 ) );

            date = CORE::CDate( 2024, 2, 29 );
            ASSERT_TRUE( date.AddYears( 4 ) );
            ASSERT_TRUE( date == CORE::CDate( 2028, 2, 29 ) );

            date = CORE::CDate( 2024, 2, 29 );
            ASSERT_TRUE( date.AddYears( -1 ) );
            ASSERT_TRUE( date == CORE::CDate( 2023, 2, 28 ) );

            date = CORE::CDate( 2024, 7, 4 );
            ASSERT_TRUE( date.AddYears( -100 ) );
            ASSERT_TRUE( date == CORE::CDate( 1924, 7, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Calendar arithmetic refuses out of range and invalid dates and leaves the date unchanged" )
        try
        {
            CORE::CDate date( 32767, 6, 15 );
            ASSERT_FALSE( date.AddYears( 1 ) );
            ASSERT_TRUE( date == CORE::CDate( 32767, 6, 15 ) );
            ASSERT_FALSE( date.AddMonths( 7 ) );
            ASSERT_TRUE( date == CORE::CDate( 32767, 6, 15 ) );
            ASSERT_TRUE( date.AddMonths( 6 ) );
            ASSERT_TRUE( date == CORE::CDate( 32767, 12, 15 ) );

            CORE::CDate invalid( 2024, 13, 1 );
            ASSERT_FALSE( invalid.AddMonths( 1 ) );
            ASSERT_FALSE( invalid.AddYears( 1 ) );
            ASSERT_TRUE( invalid == CORE::CDate( 2024, 13, 1 ) );

            CORE::CDate big( 2024, 1, 1 );
            ASSERT_FALSE( big.AddDays( GUCEF_INT32MAX ) );
            ASSERT_TRUE( big == CORE::CDate( 2024, 1, 1 ) );
            ASSERT_FALSE( big.AddMonths( GUCEF_INT32MAX ) );
            ASSERT_FALSE( big.AddYears( GUCEF_INT32MAX ) );
            ASSERT_FALSE( big.AddWeeks( GUCEF_INT32MIN ) );
            ASSERT_TRUE( big == CORE::CDate( 2024, 1, 1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Adding months to a date time keeps the time of day" )
        try
        {
            CORE::CDateTime dt( 2024, 1, 31, 13, 45, 12, 250, 0 );
            ASSERT_TRUE( dt.AddMonths( 1 ) );
            ASSERT_TRUE( 2024 == dt.GetYear() && 2 == dt.GetMonth() && 29 == dt.GetDay() );
            ASSERT_TRUE( 13 == dt.GetHours() && 45 == dt.GetMinutes() && 12 == dt.GetSeconds() && 250 == dt.GetMilliseconds() );
            ASSERT_TRUE( dt.AddYears( 1 ) );
            ASSERT_TRUE( 2025 == dt.GetYear() && 2 == dt.GetMonth() && 28 == dt.GetDay() );
            ASSERT_TRUE( 13 == dt.GetHours() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // The day count plus the era offset must not overflow a signed 32 bit integer: run under UBSan to see it
    GUCEF_TESTFW_TESTCASE( "Test: Day counts at the Int32 limits are refused without overflow and leave the date unchanged" )
        try
        {
            CORE::CDate date( 1970, 1, 1 );
            ASSERT_FALSE( date.AddDays( GUCEF_INT32MAX ) );
            ASSERT_TRUE( date == CORE::CDate( 1970, 1, 1 ) );
            ASSERT_FALSE( date.AddDays( GUCEF_INT32MIN ) );
            ASSERT_TRUE( date == CORE::CDate( 1970, 1, 1 ) );
            ASSERT_FALSE( date.FromDaysSinceUnixEpoch( GUCEF_INT32MAX ) );
            ASSERT_TRUE( date == CORE::CDate( 1970, 1, 1 ) );
            ASSERT_FALSE( date.FromDaysSinceUnixEpoch( GUCEF_INT32MAX - 719468 + 1 ) );
            ASSERT_FALSE( date.FromDaysSinceUnixEpoch( GUCEF_INT32MIN ) );
            ASSERT_TRUE( date == CORE::CDate( 1970, 1, 1 ) );
            ASSERT_FALSE( date.AddWeeks( GUCEF_INT32MAX / 7 ) );
            ASSERT_FALSE( date.AddWeeks( GUCEF_INT32MIN / 7 ) );
            ASSERT_TRUE( date == CORE::CDate( 1970, 1, 1 ) );

            // the largest date still in range keeps working
            CORE::CDate last( 32767, 12, 31 );
            Int32 lastDays = last.ToDaysSinceUnixEpoch();
            ASSERT_TRUE( date.FromDaysSinceUnixEpoch( lastDays ) && date == last );
            ASSERT_FALSE( date.FromDaysSinceUnixEpoch( lastDays + 1 ) );
            ASSERT_TRUE( date == last );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  A thread that converts many points in time to calendar fields and counts the conversions that do not match what the
 *  reentrant system call gives. gmtime() and localtime() share one buffer between threads and gave the fields of another
 *  thread's time now and then.
 */
class CTimeConversionThread : public MT::CActiveObject
{
    public:

    CTimeConversionThread( Int64 base, UInt32 conversions )
        : MT::CActiveObject(), m_base( base ), m_conversions( conversions ), m_wrong( 0 ), m_done( false )
    {}

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        for ( UInt32 i=0; i<m_conversions; ++i )
        {
            const time_t seconds = (time_t) ( m_base + (Int64) ( i % 1000 ) * 5 );
            struct tm expected;
            if ( !CORE::GetBrokenDownTime( seconds, true, expected ) )
            {
                m_wrong.FetchAdd( 1, MT::MEMORDER_RELAXED );
                continue;
            }
            CORE::CDateTime converted( seconds, true );
            if ( converted.GetSeconds() != expected.tm_sec || converted.GetMinutes() != expected.tm_min ||
                 converted.GetHours() != expected.tm_hour || converted.GetDay() != expected.tm_mday )
                m_wrong.FetchAdd( 1, MT::MEMORDER_RELAXED );
        }
        m_done.Store( true, MT::MEMORDER_RELEASE );
        return true;
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    UInt32 GetWrong( void ) const { return (UInt32) m_wrong.Load( MT::MEMORDER_ACQUIRE ); }

    bool WaitUntilDone( UInt32 timeoutInMs )
    {
        UInt32 waited = 0;
        while ( ( !m_done.Load( MT::MEMORDER_ACQUIRE ) || IsActive() ) && waited < timeoutInMs )
        {
            MT::PrecisionDelay( 1 );
            ++waited;
        }
        return m_done.Load( MT::MEMORDER_ACQUIRE ) && !IsActive();
    }

    private:

    Int64 m_base;
    UInt32 m_conversions;
    MT::CTAtomic< Int32 > m_wrong;
    MT::CTAtomic< bool > m_done;
};

/*-------------------------------------------------------------------------*/

static void
PerformUnixEpochCalendarTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: civil dates, days and wall clock seconds since the Unix epoch" )
        try
        {
            ASSERT_TRUE( 0 == CORE::CDate::CivilDateToDaysSinceUnixEpoch( 1970, 1, 1 ) );
            ASSERT_TRUE( -1 == CORE::CDate::CivilDateToDaysSinceUnixEpoch( 1969, 12, 31 ) );
            ASSERT_TRUE( 11017 == CORE::CDate::CivilDateToDaysSinceUnixEpoch( 2000, 3, 1 ) );
            Int64 year = 0;
            UInt32 month = 0;
            UInt32 day = 0;
            CORE::CDate::DaysSinceUnixEpochToCivilDate( 11016, year, month, day );
            ASSERT_TRUE( 2000 == year && 2 == month && 29 == day );
            CORE::CDate::DaysSinceUnixEpochToCivilDate( -1, year, month, day );
            ASSERT_TRUE( 1969 == year && 12 == month && 31 == day );

            ASSERT_TRUE( 4 == CORE::CDate::GetDayOfWeekOfDaysSinceUnixEpoch( 0 ) );      // Thursday
            ASSERT_TRUE( 3 == CORE::CDate::GetDayOfWeekOfDaysSinceUnixEpoch( -1 ) );     // Wednesday
            ASSERT_TRUE( CORE::CDate::IsLeapYear( (Int64) 2000 ) && !CORE::CDate::IsLeapYear( (Int64) 1900 ) && CORE::CDate::IsLeapYear( (Int64) 2024 ) );
            ASSERT_TRUE( 29 == CORE::CDate::GetDaysInMonthOfYear( 2024, 2 ) && 28 == CORE::CDate::GetDaysInMonthOfYear( 2023, 2 ) && 0 == CORE::CDate::GetDaysInMonthOfYear( 2023, 13 ) );

            Int32 days = 7;
            ASSERT_TRUE( CORE::CDate::TryCivilDateToDaysSinceUnixEpoch( 2021, 6, 15, days ) && 18793 == days );
            ASSERT_FALSE( CORE::CDate::TryCivilDateToDaysSinceUnixEpoch( 2021, 2, 29, days ) );
            ASSERT_FALSE( CORE::CDate::TryCivilDateToDaysSinceUnixEpoch( 2021, 0, 1, days ) );
            ASSERT_TRUE( 18793 == days );

            CORE::CDateTime dateTime;
            dateTime.FromWallClockSecondsSinceUnixEpoch( 1700000000 );
            ASSERT_TRUE( 2023 == dateTime.GetYear() && 11 == dateTime.GetMonth() && 14 == dateTime.GetDay() );
            ASSERT_TRUE( 22 == dateTime.GetHours() && 13 == dateTime.GetMinutes() && 20 == dateTime.GetSeconds() );
            ASSERT_TRUE( 1700000000 == dateTime.ToWallClockSecondsSinceUnixEpoch() );
            dateTime.FromWallClockSecondsSinceUnixEpoch( -1 );
            ASSERT_TRUE( 1969 == dateTime.GetYear() && 23 == dateTime.GetHours() && 59 == dateTime.GetSeconds() );
            ASSERT_TRUE( -1 == dateTime.ToWallClockSecondsSinceUnixEpoch() );

            dateTime.Set( 2024, 3, 7, 5, 6, 9, 42, 0 );
            ASSERT_TRUE( CORE::CString( "2024-03-07 05:06:09.042" ) == dateTime.ToPatternString( "%Y-%m-%d %H:%M:%S.%f" ) );
            ASSERT_TRUE( CORE::CString( "20240307T050609Z" ) == dateTime.ToPatternString( "%Y%m%dT%H%M%SZ" ) );
            ASSERT_TRUE( CORE::CString( "100% %q %" ) == dateTime.ToPatternString( "100%% %q %" ) );
            ASSERT_TRUE( dateTime.ToPatternString( CORE::CString() ).IsNULLOrEmpty() );
            ASSERT_TRUE( CORE::CString( "+00:00" ) == dateTime.ToPatternString( "%z" ) );
            dateTime.SetTimeZoneUTCOffsetInMins( -330 );
            ASSERT_TRUE( CORE::CString( "05:06-05:30" ) == dateTime.ToPatternString( "%H:%M%z" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDateTimeTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DateTime TESTS" );
    
    GUCEF_TESTFW_SUITE_SCOPE( "CDateTime" );

    PerformDateTimeStringParsingTests();
    PerformDateCalendarTests();
    PerformUnixEpochCalendarTests();

    GUCEF_TESTFW_TESTCASE( "Test: GetBrokenDownTime gives the calendar fields of a time in UTC" )
        try
        {
            struct tm fields;
            ASSERT_TRUE( CORE::GetBrokenDownTime( (time_t) 0, true, fields ) );
            ASSERT_TRUE( 70 == fields.tm_year && 0 == fields.tm_mon && 1 == fields.tm_mday && 0 == fields.tm_hour && 0 == fields.tm_min && 0 == fields.tm_sec );
            ASSERT_TRUE( CORE::GetBrokenDownTime( (time_t) 1700000000, true, fields ) );
            ASSERT_TRUE( 123 == fields.tm_year && 10 == fields.tm_mon && 14 == fields.tm_mday && 22 == fields.tm_hour && 13 == fields.tm_min && 20 == fields.tm_sec );

            CORE::CDateTime converted( (time_t) 1700000000, true );
            ASSERT_TRUE( 22 == converted.GetHours() && 13 == converted.GetMinutes() && 20 == converted.GetSeconds() && 14 == converted.GetDay() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Times converted by several threads at once come out right" )
        try
        {
            const UInt32 threadCount = 8;
            CTimeConversionThread* threads[ threadCount ];
            for ( UInt32 i=0; i<threadCount; ++i )
            {
                threads[ i ] = GUCEF_NEW CTimeConversionThread( 1700000000 + (Int64) i * 7919, 200000 );
                ASSERT_TRUE( threads[ i ]->Activate( GUCEF_NULL, 0, 0 ) );
            }

            UInt32 wrong = 0;
            bool allDone = true;
            for ( UInt32 i=0; i<threadCount; ++i )
            {
                allDone = threads[ i ]->WaitUntilDone( 120000 ) && allDone;
                wrong += threads[ i ]->GetWrong();
                GUCEF_DELETE threads[ i ];
            }
            ASSERT_TRUE( allDone );
            ASSERT_TRUE( 0 == wrong );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the time difference 'from A towards B' is positive when B is later
    GUCEF_TESTFW_TESTCASE( "Test: Time difference towards a later time is positive" )
        try
        {
            CORE::CDateTime earlier( 2030, 1, 1, 0, 0, 0, 0, 0 );
            CORE::CDateTime later( 2030, 1, 1, 0, 0, 1, 500, 0 );
            ASSERT_TRUE( 1500 == earlier.GetTimeDifferenceInMillisecondsTowards( later ) );
            ASSERT_TRUE( -1500 == later.GetTimeDifferenceInMillisecondsTowards( earlier ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the conversions to and from the O/S keep the day of the month
    GUCEF_TESTFW_TESTCASE( "Test: Conversion to and from unix time keeps the date" )
        try
        {
            // 2021-06-15 12:34:56 UTC
            const UInt64 knownTicks = 1623760496000ULL;
            CORE::CDateTime utc( 2021, 6, 15, 12, 34, 56, 0, 0 );
            ASSERT_TRUE( knownTicks == utc.ToUnixEpochBasedTicksInMillisecs() );

            CORE::CDateTime fromTicks;
            fromTicks.FromUnixEpochBasedTicksInMillisecs( knownTicks );
            ASSERT_TRUE( 2021 == fromTicks.GetYear() && 6 == fromTicks.GetMonth() && 15 == fromTicks.GetDay() );
            ASSERT_TRUE( 12 == fromTicks.GetHours() && 34 == fromTicks.GetMinutes() && 56 == fromTicks.GetSeconds() );

            CORE::CDateTime fromTimeT( (time_t) ( knownTicks / 1000 ), true );
            ASSERT_TRUE( 2021 == fromTimeT.GetYear() && 6 == fromTimeT.GetMonth() && 15 == fromTimeT.GetDay() );
            ASSERT_TRUE( 12 == fromTimeT.GetHours() && 34 == fromTimeT.GetMinutes() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the conversion to UTC applies the timezone offset
    GUCEF_TESTFW_TESTCASE( "Test: A local time with a timezone offset converts to the right UTC time" )
        try
        {
            // 07:34:56 at UTC-5 is 12:34:56 UTC
            CORE::CDateTime local( 2021, 6, 15, 7, 34, 56, 0, -300 );
            ASSERT_TRUE( 1623760496000ULL == local.ToUnixEpochBasedTicksInMillisecs() );

            CORE::CDateTime utc = local.ToUTC();
            ASSERT_TRUE( 0 == utc.GetTimeZoneUTCOffsetInMins() );
            ASSERT_TRUE( 15 == utc.GetDay() && 12 == utc.GetHours() && 34 == utc.GetMinutes() );

            // the same moment in different timezones compares equal
            ASSERT_TRUE( local == CORE::CDateTime( 2021, 6, 15, 12, 34, 56, 0, 0 ) );

            // 23:30 at UTC-5 is the next day in UTC
            CORE::CDateTime lateEvening( 2021, 6, 15, 23, 30, 0, 0, -300 );
            CORE::CDateTime nextDay = lateEvening.ToUTC();
            ASSERT_TRUE( 16 == nextDay.GetDay() && 4 == nextDay.GetHours() && 30 == nextDay.GetMinutes() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the current date carries the day of the month
    GUCEF_TESTFW_TESTCASE( "Test: The current local and UTC date-times match the C library" )
        try
        {
            time_t now = ::time( GUCEF_NULL );
            struct tm localNow = *::localtime( &now );
            struct tm utcNow = *::gmtime( &now );

            CORE::CDateTime local = CORE::CDateTime::NowLocalDateTime();
            CORE::CDateTime utc = CORE::CDateTime::NowUTCDateTime();
            CORE::CDate today = CORE::CDate::TodaysLocalDate();
            CORE::CDate todayUtc = CORE::CDate::TodaysUTCDate();

            // allow for the clock passing midnight during the test
            ASSERT_TRUE( localNow.tm_mday == local.GetDay() || ::time( GUCEF_NULL ) != now );
            ASSERT_TRUE( localNow.tm_hour == local.GetHours() || ::time( GUCEF_NULL ) != now );
            ASSERT_TRUE( utcNow.tm_mday == utc.GetDay() || ::time( GUCEF_NULL ) != now );
            ASSERT_TRUE( utcNow.tm_hour == utc.GetHours() || ::time( GUCEF_NULL ) != now );
            ASSERT_TRUE( localNow.tm_mday == today.GetDay() || ::time( GUCEF_NULL ) != now );
            ASSERT_TRUE( utcNow.tm_mday == todayUtc.GetDay() || ::time( GUCEF_NULL ) != now );

            // both describe the same moment
            Int64 differenceInMs = local.GetTimeDifferenceInMillisecondsTowards( utc );
            ASSERT_TRUE( differenceInMs > -2000 && differenceInMs < 2000 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Whatever a date-time holds, its ISO 8601 texts keep their width and stay within the buffer" )
        try
        {
            static const char* const texts[] = { "2024-200-200T200:200:200.65535Z", "2024-99999999999-99999999999T99999999999:99999999999:99999999999.99999999999+99999999999:99999999999",
                                                 "-99999999999:99999999999:99999999999.99999999999", "9999-99999999999", "0-0-0T0:0:0", "99999-255-255 255:255:255", "-1:1:1.1", "-128:128:128.32768" };
            for ( UInt32 i=0; i<sizeof( texts ) / sizeof( texts[ 0 ] ) + 2; ++i )
            {
                CORE::CDateTime dt;
                if ( i < sizeof( texts ) / sizeof( texts[ 0 ] ) )
                    dt.FromIso8601DateTimeString( CORE::CString( texts[ i ] ) );
                else
                if ( 0 == i % 2 )
                    dt.Set( -32767, 255, 255, -128, -128, -128, -32767, 0 );
                else
                    dt.Set( 32767, 255, 255, 127, 127, 127, 32767, 0 );
                ASSERT_TRUE( 24 == dt.ToIso8601DateTimeString( true, true ).Length() );
                ASSERT_TRUE( 20 == dt.ToIso8601DateTimeString( true, false ).Length() );
                ASSERT_TRUE( 19 == dt.ToIso8601DateTimeString( false, true ).Length() );
                ASSERT_TRUE( 14 == dt.ToIso8601DateTimeString( false, false ).Length() );
                ASSERT_TRUE( 10 == dt.ToIso8601DateString( true ).Length() );
                ASSERT_TRUE( 8 == dt.ToIso8601DateString( false ).Length() );
                ASSERT_TRUE( 13 == dt.ToIso8601TimeString( true ).Length() );
                ASSERT_TRUE( 11 == dt.ToIso8601TimeString( false ).Length() );
                dt.ToUnixEpochBasedTicksInMillisecs();
            }

            // a buffer without room for the text and its terminator is left alone
            const CORE::CDateTime dt( 2024, 2, 29, 23, 59, 58, 7, 0 );
            char buffer[ 32 ];
            for ( UInt32 size=0; size<26; ++size )
            {
                memset( buffer, 'x', sizeof( buffer ) );
                const Int32 written = dt.ToIso8601DateTimeString( buffer, size, true, true );
                ASSERT_TRUE( size > 24 ? ( 24 == written && 0 == strcmp( buffer, "2024-02-29T23:59:58.007Z" ) ) : ( -1 == written && 'x' == buffer[ 0 ] ) );
                ASSERT_TRUE( 'x' == buffer[ size ] );
            }
            ASSERT_TRUE( dt.ToIso8601DateTimeString( false, true ) == "20240229235958.007Z" && dt.ToIso8601DateTimeString( false, false ) == "20240229235958" );
            ASSERT_TRUE( dt.ToIso8601DateString( true ) == "2024-02-29" && dt.ToIso8601TimeString( true ) == "+23:59:58.007" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An ISO 8601 text without a terminator is read up to its size and not beyond it" )
        try
        {
            static const char* const texts[] = { "2024-02-29", "2024-02-29T23:59:58", "2024-02-29T23:59:58.007", "2024-02-29T23:59:58.007+01:30", "20240229", "20240229235958", "20240229T235958", "20240229T235958.007" };
            for ( UInt32 i=0; i<sizeof( texts ) / sizeof( texts[ 0 ] ); ++i )
            {
                // digits behind the text would be taken when a read goes on
                const CORE::CString longer = CORE::CString( texts[ i ] ) + "9999";
                CORE::CDateTime expected;
                CORE::CDateTime dt;
                ASSERT_TRUE( expected.FromIso8601DateTimeString( CORE::CString( texts[ i ] ) ) );
                ASSERT_TRUE( 0 < dt.FromIso8601DateTimeString( longer.C_String(), longer.ByteSize() - 5 ) );
                ASSERT_TRUE( dt == expected && 2024 == dt.GetYear() && 2 == dt.GetMonth() && 29 == dt.GetDay() );
            }
            CORE::CDynamicBuffer buffer( true );
            buffer.Append( "20240229", 8 );
            CORE::CDateTime dt;
            ASSERT_TRUE( 8 == dt.FromIso8601DateTimeString( buffer, 0 ) );
            ASSERT_TRUE( -1 == dt.FromIso8601DateTimeString( buffer, 8 ) && -1 == dt.FromIso8601DateTimeString( buffer, 9 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL DateTime TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
