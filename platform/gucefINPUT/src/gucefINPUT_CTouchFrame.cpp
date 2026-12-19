/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include "gucefINPUT_CTouchFrame.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTouchFrame::CTouchFrame( void )
    : CORE::CICloneable()
    , m_deviceId( -1 )
    , m_contextId( -1 )
    , m_frameSerial( 0 )
    , m_timestamp( 0 )
    , m_pointCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTouchFrame::CTouchFrame( const CTouchFrame& src )
    : CORE::CICloneable( src )
    , m_deviceId( src.m_deviceId )
    , m_contextId( src.m_contextId )
    , m_frameSerial( src.m_frameSerial )
    , m_timestamp( src.m_timestamp )
    , m_pointCount( src.m_pointCount )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_pointCount; ++i )
        m_points[ i ] = src.m_points[ i ];
}

/*-------------------------------------------------------------------------*/

CTouchFrame::~CTouchFrame()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTouchFrame&
CTouchFrame::operator=( const CTouchFrame& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_deviceId = src.m_deviceId;
        m_contextId = src.m_contextId;
        m_frameSerial = src.m_frameSerial;
        m_timestamp = src.m_timestamp;
        m_pointCount = src.m_pointCount;
        for ( UInt32 i=0; i<m_pointCount; ++i )
            m_points[ i ] = src.m_points[ i ];
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CTouchFrame::Clear( void )
{GUCEF_TRACE;

    m_pointCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
CTouchFrame::AddPoint( const CTouchPoint& point )
{GUCEF_TRACE;

    if ( m_pointCount >= GUCEF_INPUT_MAX_TOUCH_POINTS || FindPoint( point.GetTouchId() ) >= 0 )
        return false;
    m_points[ m_pointCount ] = point;
    ++m_pointCount;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32 CTouchFrame::GetPointCount( void ) const {GUCEF_TRACE; return m_pointCount; }
const CTouchPoint& CTouchFrame::GetPoint( UInt32 index ) const {GUCEF_TRACE; return m_points[ index < GUCEF_INPUT_MAX_TOUCH_POINTS ? index : 0 ]; }
CTouchPoint& CTouchFrame::GetPoint( UInt32 index ) {GUCEF_TRACE; return m_points[ index < GUCEF_INPUT_MAX_TOUCH_POINTS ? index : 0 ]; }
void CTouchFrame::SetDeviceId( Int32 deviceId ) {GUCEF_TRACE; m_deviceId = deviceId; }
Int32 CTouchFrame::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
void CTouchFrame::SetContextId( Int32 contextId ) {GUCEF_TRACE; m_contextId = contextId; }
Int32 CTouchFrame::GetContextId( void ) const {GUCEF_TRACE; return m_contextId; }
void CTouchFrame::SetFrameSerial( UInt64 serial ) {GUCEF_TRACE; m_frameSerial = serial; }
UInt64 CTouchFrame::GetFrameSerial( void ) const {GUCEF_TRACE; return m_frameSerial; }
void CTouchFrame::SetTimestampInMicroseconds( UInt64 timestamp ) {GUCEF_TRACE; m_timestamp = timestamp; }
UInt64 CTouchFrame::GetTimestampInMicroseconds( void ) const {GUCEF_TRACE; return m_timestamp; }

/*-------------------------------------------------------------------------*/

Int32
CTouchFrame::FindPoint( Int32 touchId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_pointCount; ++i )
        if ( m_points[ i ].GetTouchId() == touchId )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CTouchFrame::GetActivePointCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<m_pointCount; ++i )
        if ( m_points[ i ].IsActive() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CTouchFrame::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CTouchFrame( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
