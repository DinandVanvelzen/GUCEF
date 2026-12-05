/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#include <string.h>
#include <time.h>

#include "gucefCORE_CDate.h"

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"                    /* GetBrokenDownTime() */
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    #include <Windows.h>

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDate::CDate( void )
    : CIDate()
    , m_year( 0 )
    , m_month( 0 )
    , m_day( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDate::CDate( const time_t& src, bool isUtc )
    : CIDate()
    , m_year( 0 )
    , m_month( 0 )
    , m_day( 0 )
{GUCEF_TRACE;

    // not gmtime() and localtime(): they are not thread safe
    struct tm brokenDownTime;
    if ( GetBrokenDownTime( src, isUtc, brokenDownTime ) )
    {
        m_year = (Int16) brokenDownTime.tm_year+1900;
        m_month = (UInt8) brokenDownTime.tm_mon+1;
        m_day = (UInt8) brokenDownTime.tm_mday;
    }
}

/*-------------------------------------------------------------------------*/

CDate::CDate( const CDate& src )
    : CIDate( src )
    , m_year( src.m_year )
    , m_month( src.m_month )
    , m_day( src.m_day )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDate::CDate( UInt16 year, UInt8 month, UInt8 day )
    : CIDate()
    , m_year( year )
    , m_month( month )
    , m_day( day )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDate::~CDate()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDate
CDate::TodaysUTCDate( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::SYSTEMTIME systemTime;
    ::GetSystemTime( &systemTime );
    return CDate( (UInt16) systemTime.wYear, (UInt8) systemTime.wMonth, (UInt8) systemTime.wDay );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    struct timespec time;
    ::memset( &time, 0, sizeof(time) );
    ::clock_gettime( CLOCK_REALTIME, &time );
    struct tm utcTime;
    ::gmtime_r( &time.tv_sec, &utcTime );
    return CDate( (Int16) utcTime.tm_year+1900,
                  (UInt8) utcTime.tm_mon+1,
                  (UInt8) utcTime.tm_mday);

    #else

    // Not supported for the current platform
    return CDate( 0, 0, 0 );
    #endif
}

/*-------------------------------------------------------------------------*/

CDate
CDate::TodaysLocalDate( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::SYSTEMTIME systemTime;
    ::GetLocalTime( &systemTime );
    return CDate( (UInt16) systemTime.wYear, (UInt8) systemTime.wMonth, (UInt8) systemTime.wDay );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    struct timespec time;
    ::memset( &time, 0, sizeof(time) );
    ::clock_gettime( CLOCK_REALTIME, &time );
    struct tm hereTime;
    ::localtime_r( &time.tv_sec, &hereTime );
    return CDate( (Int16) hereTime.tm_year+1900,
                  (UInt8) hereTime.tm_mon+1,
                  (UInt8) hereTime.tm_mday);

    #else

    // Not supported for the current platform
    return CDate( 0, 0, 0 );
    #endif
}

/*-------------------------------------------------------------------------*/

CDate
CDate::UnixEpochDate( void )
{GUCEF_TRACE;

    return CDate( 1970, 1, 1 );
}

/*-------------------------------------------------------------------------*/

bool 
CDate::SetYear( Int16 year )
{GUCEF_TRACE;

    m_year = year;
    return true;
}

/*-------------------------------------------------------------------------*/

Int16
CDate::GetYear( void ) const
{GUCEF_TRACE;

    return m_year;
}

/*-------------------------------------------------------------------------*/

bool 
CDate::SetMonth( UInt8 month )
{GUCEF_TRACE;

    m_month = month;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt8
CDate::GetMonth( void ) const
{GUCEF_TRACE;

    return m_month;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDate::GetMonthName( void ) const
{GUCEF_TRACE;

    static const char* monthNames[] = { "January", "February", "March", "April", "May", "June",
                                        "July", "August", "September", "October", "November", "December" };
    if ( m_month >= 1 && m_month <= 12 )
        return monthNames[ m_month-1 ];
    else
        return "Unknown";
}

/*-------------------------------------------------------------------------*/

bool 
CDate::SetDay( UInt8 day )
{GUCEF_TRACE;

    m_day = day;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt8
CDate::GetDay( void ) const
{GUCEF_TRACE;

    return m_day;
}

/*-------------------------------------------------------------------------*/

CDate&
CDate::operator=( const CDate& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_year = src.m_year;
        m_month = src.m_month;
        m_day = src.m_day;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDate::operator==( const CDate& src ) const
{GUCEF_TRACE;

    return m_year == src.m_year && m_month == src.m_month && m_day == src.m_day;
}

/*-------------------------------------------------------------------------*/

bool
CDate::operator!=( const CDate& src ) const
{GUCEF_TRACE;

    return m_year != src.m_year || m_month != src.m_month || m_day != src.m_day;
}

/*-------------------------------------------------------------------------*/

bool
CDate::operator<( const CDate& src ) const
{GUCEF_TRACE;

    if ( m_year != src.m_year )
        return m_year < src.m_year;
    if ( m_month != src.m_month )
        return m_month < src.m_month;
    return m_day < src.m_day;
}

/*-------------------------------------------------------------------------*/

bool
CDate::operator<=( const CDate& src ) const
{GUCEF_TRACE;

    return !( src < *this );
}

/*-------------------------------------------------------------------------*/

bool
CDate::operator>( const CDate& src ) const
{GUCEF_TRACE;

    return src < *this;
}

/*-------------------------------------------------------------------------*/

bool
CDate::operator>=( const CDate& src ) const
{GUCEF_TRACE;

    return !( *this < src );
}

/*-------------------------------------------------------------------------*/

bool
CDate::IsValid( void ) const
{GUCEF_TRACE;

    return m_month >= 1 && m_month <= 12 && m_day >= 1 && m_day <= GetDaysInMonth();
}

/*-------------------------------------------------------------------------*/

Int32
CDate::ToDaysSinceUnixEpoch( void ) const
{GUCEF_TRACE;

    return (Int32) CivilDateToDaysSinceUnixEpoch( m_year, m_month, m_day );
}

/*-------------------------------------------------------------------------*/

bool
CDate::FromDaysSinceUnixEpoch( Int32 daysSinceUnixEpoch )
{GUCEF_TRACE;

    Int64 y = 0;
    UInt32 m = 0;
    UInt32 d = 0;
    DaysSinceUnixEpochToCivilDate( (Int64) daysSinceUnixEpoch, y, m, d );

    if ( y < -32768 || y > 32767 )
        return false;

    m_year = (Int16) y;
    m_month = (UInt8) m;
    m_day = (UInt8) d;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CDate::GetDaysTowards( const CDate& other ) const
{GUCEF_TRACE;

    return other.ToDaysSinceUnixEpoch() - ToDaysSinceUnixEpoch();
}

/*-------------------------------------------------------------------------*/

bool
CDate::AddDays( Int32 daysToAdd )
{GUCEF_TRACE;

    if ( !IsValid() )
        return false;

    Int64 target = (Int64) ToDaysSinceUnixEpoch() + daysToAdd;
    if ( target > GUCEF_INT32MAX || target < GUCEF_INT32MIN )
        return false;
    return FromDaysSinceUnixEpoch( (Int32) target );
}

/*-------------------------------------------------------------------------*/

bool
CDate::AddWeeks( Int32 weeksToAdd )
{GUCEF_TRACE;

    if ( weeksToAdd > GUCEF_INT32MAX / 7 || weeksToAdd < GUCEF_INT32MIN / 7 )
        return false;
    return AddDays( weeksToAdd * 7 );
}

/*-------------------------------------------------------------------------*/

bool
CDate::AddMonths( Int32 monthsToAdd )
{GUCEF_TRACE;

    if ( !IsValid() )
        return false;

    Int64 monthIndex = (Int64) m_year * 12 + ( m_month - 1 ) + monthsToAdd;
    Int64 newYear = monthIndex / 12;
    Int64 newMonth = monthIndex % 12;
    if ( newMonth < 0 )
    {
        newMonth += 12;
        --newYear;
    }
    if ( newYear < -32768 || newYear > 32767 )
        return false;

    CDate result( 0, (UInt8) ( newMonth + 1 ), 1 );
    result.m_year = (Int16) newYear;
    UInt8 daysInResultMonth = result.GetDaysInMonth();
    result.m_day = m_day > daysInResultMonth ? daysInResultMonth : m_day;
    *this = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDate::AddYears( Int32 yearsToAdd )
{GUCEF_TRACE;

    if ( yearsToAdd > GUCEF_INT32MAX / 12 || yearsToAdd < GUCEF_INT32MIN / 12 )
        return false;
    return AddMonths( yearsToAdd * 12 );
}

/*-------------------------------------------------------------------------*/

CString 
CDate::ToIso8601DateString( bool includeDelimeters ) const
{GUCEF_TRACE;

    return CDateTime( *this, true ).ToIso8601DateString( includeDelimeters );
}

/*-------------------------------------------------------------------------*/

bool 
CDate::IsLeapYear( void ) const
{GUCEF_TRACE;

    return IsLeapYear( (Int64) m_year );
}

/*-------------------------------------------------------------------------*/

bool
CDate::IsLeapYear( Int64 year )
{GUCEF_TRACE;

    return ( 0 == year % 4 && 0 != year % 100 ) || 0 == year % 400;
}

/*-------------------------------------------------------------------------*/

UInt32
CDate::GetDaysInMonthOfYear( Int64 year, UInt32 month )
{GUCEF_TRACE;

    static const UInt32 daysInMonth[ 12 ] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ( month < 1 || month > 12 )
        return 0;
    if ( 2 == month && IsLeapYear( year ) )
        return 29;
    return daysInMonth[ month-1 ];
}

/*-------------------------------------------------------------------------*/

Int64
CDate::CivilDateToDaysSinceUnixEpoch( Int64 year, UInt32 month, UInt32 day )
{GUCEF_TRACE;

    // days from civil: March based years, so the leap day is the last day of the year
    const Int64 y = month <= 2 ? year - 1 : year;
    const Int64 era = ( y >= 0 ? y : y - 399 ) / 400;
    const Int64 yearOfEra = y - era * 400;                                                  // [0, 399]
    const Int64 dayOfYear = ( 153 * ( month > 2 ? (Int64) month - 3 : (Int64) month + 9 ) + 2 ) / 5 + (Int64) day - 1;   // [0, 365]
    const Int64 dayOfEra = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;   // [0, 146096]
    return era * 146097 + dayOfEra - 719468;
}

/*-------------------------------------------------------------------------*/

bool
CDate::TryCivilDateToDaysSinceUnixEpoch( Int32 year, UInt32 month, UInt32 day, Int32& daysSinceUnixEpoch )
{GUCEF_TRACE;

    if ( day < 1 || day > GetDaysInMonthOfYear( year, month ) )
        return false;
    const Int64 days = CivilDateToDaysSinceUnixEpoch( year, month, day );
    if ( days > GUCEF_INT32MAX || days < GUCEF_INT32MIN )
        return false;
    daysSinceUnixEpoch = (Int32) days;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDate::DaysSinceUnixEpochToCivilDate( Int64 daysSinceUnixEpoch, Int64& year, UInt32& month, UInt32& day )
{GUCEF_TRACE;

    const Int64 z = daysSinceUnixEpoch + 719468;
    const Int64 era = z >= 0 ? z / 146097 : ( z - 146096 ) / 146097;
    const Int64 dayOfEra = z - era * 146097;                                                         // [0, 146096]
    const Int64 yearOfEra = ( dayOfEra - dayOfEra / 1460 + dayOfEra / 36524 - dayOfEra / 146096 ) / 365;   // [0, 399]
    const Int64 dayOfYear = dayOfEra - ( 365 * yearOfEra + yearOfEra / 4 - yearOfEra / 100 );        // [0, 365]
    const Int64 marchMonth = ( 5 * dayOfYear + 2 ) / 153;                                            // [0, 11]
    day = (UInt32) ( dayOfYear - ( 153 * marchMonth + 2 ) / 5 + 1 );
    month = (UInt32) ( marchMonth < 10 ? marchMonth + 3 : marchMonth - 9 );
    year = yearOfEra + era * 400 + ( month <= 2 ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

void
CDate::DaysSinceUnixEpochToCivilDate( Int32 daysSinceUnixEpoch, Int32& year, UInt32& month, UInt32& day )
{GUCEF_TRACE;

    Int64 year64 = 0;
    DaysSinceUnixEpochToCivilDate( (Int64) daysSinceUnixEpoch, year64, month, day );
    year = (Int32) year64;
}

/*-------------------------------------------------------------------------*/

UInt32
CDate::GetDayOfWeekOfDaysSinceUnixEpoch( Int64 daysSinceUnixEpoch )
{GUCEF_TRACE;

    // 1970-01-01 was a Thursday
    Int64 weekday = ( daysSinceUnixEpoch + 4 ) % 7;
    if ( weekday < 0 )
        weekday += 7;
    return (UInt32) weekday;
}

/*-------------------------------------------------------------------------*/

UInt8 
CDate::GetDaysInMonth( void ) const
{GUCEF_TRACE;

    static const UInt8 daysInMonth[] = { 31, 28, 31, 30, 31, 30,
                                         31, 31, 30, 31, 30, 31 };
    if ( m_month >= 1 && m_month <= 12 )
    {
        if ( m_month == 2 && IsLeapYear() )
            return 29;
        else
            return daysInMonth[ m_month-1 ];
    }
    else
        return 0;
}

/*-------------------------------------------------------------------------*/

UInt8
CDate::GetDayOfWeek( void ) const
{GUCEF_TRACE;

    // Tomohiko Sakamoto's algorithm. Returns 0=Sunday, 1=Monday, ..., 6=Saturday
    static const int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    int y = (int) m_year;
    int m = (int) m_month;
    int d = (int) m_day;
    if ( m < 3 ) --y;
    return (UInt8) ( ( y + y/4 - y/100 + y/400 + t[m-1] + d ) % 7 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
